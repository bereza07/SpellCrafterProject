// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseSpawnableShape.h"
#include "Components/SphereComponent.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellEffect/Library/SpellEffects_Library.h"
#include "SpellCrafter/Core/Player/FunctionLibrary/AbilitySystemHelper/AbilitySystemHelper.h"


ABaseSpawnableShape::ABaseSpawnableShape()
{
	PrimaryActorTick.bCanEverTick = true;

	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	RootComponent = SphereCollision;

	SphereCollision->OnComponentBeginOverlap.AddDynamic(this, &ABaseSpawnableShape::OnShapeBeginOverlap);

	VFXComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("VFX"));
	VFXComponent->SetupAttachment(RootComponent);
}

void ABaseSpawnableShape::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABaseSpawnableShape::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
		
}

void ABaseSpawnableShape::InitFromRuntime(float InPerHitDamage)
{
	PerHitDamage = -InPerHitDamage;
	HitCount = 0;
}

void ABaseSpawnableShape::InitRuntimeCtx(FSpellRuntimeCtx Ctx)
{
	ImpactCtx = Ctx;
}

void ABaseSpawnableShape::HandleImpact(const TArray<AActor*>& Targets, const TArray<FVector>& HitLocations)
{
	if (!SpellData || Targets.Num() == 0) return;
	
	FSpellRuntimeCtx R;
	R.Caster= Caster;
	R.Ability= nullptr; 
	R.Stats = SpellData->Cached; 
	R.Origin = GetActorTransform();
	R.PowerScale = 1.f;
 
	TArray<FActiveEffect>& FX = SpellData->ActiveEffects;
 
	// 1) OnBeforeImpact runs once per touch, not per target: it depends on the shape.
	for (const FActiveEffect& AE : FX)
		if (AE.Effect) AE.Effect->OnBeforeImpact(R, AE.Stack, this);
 
	// Falloff is driven by the TOUCH index (HitCount), so it is the same for every target of that touch.
	const float Penalty = R.Stats.Scalars.FindRef(
		FGameplayTag::RequestGameplayTag(FName("Spell.Stats.PiercePenalty"), false));
	const float Falloff = FMath::Max(0.f, 1.f - Penalty * HitCount);
	const float ThisDamage = PerHitDamage * Falloff;
 
	UE_LOG(LogTemp, Display, TEXT("HandleImpact: targets=%d, HitCount=%d, Falloff=%.2f, Damage=%.1f"),
		Targets.Num(), HitCount, Falloff, ThisDamage);
 
	// 2-4) applied identically to EVERY target of the touch
	for (int32 i = 0; i < Targets.Num(); ++i)
	{
		AActor* Target = Targets[i];
		if (!Target) continue;
 
		const FVector Loc = HitLocations.IsValidIndex(i) ? HitLocations[i] : Target->GetActorLocation();
 
		// main element damage (the instigator is set inside ApplyDamageToTarget). !IsNearlyZero lets
		// negative damage and positive healing through, but rejects a zero falloff.
		if (R.Stats.DamageEffect && !FMath::IsNearlyZero(ThisDamage))
		{
			ApplyDamageToTarget(Target, ThisDamage, DamageMagnitudeTag, R.Stats.DamageEffect, Loc);
		}
 
		// secondary effects (lifesteal, DoT, statuses). SetByCaller carries the damage plus every scalar by tag.
		TMap<FGameplayTag, float> SbcValues = R.Stats.Scalars;
		if (DamageMagnitudeTag.IsValid())
			SbcValues.Add(DamageMagnitudeTag, ThisDamage);
 
		for (const TSubclassOf<UGameplayEffect>& GE : R.Stats.OnHitEffects)
		{
			if (!GE) continue;
			UAbilitySystemHelper::ApplyEffectWithSetByCaller(Target, GE, 1.f, SbcValues, Loc);
		}
		
		for (const FActiveEffect& AE : FX)
			if (AE.Effect) AE.Effect->OnHit(R, AE.Stack, Target, Loc);
	}
}

void ABaseSpawnableShape::ApplyDamageToTarget(AActor* Target, float Damage,
                                              FGameplayTag MagnitudeTag, TSubclassOf<UGameplayEffect> DamageEffect, FVector HitLocation)
{
	if (!Target || !DamageEffect) return;
    
	UAbilitySystemComponent* ASC = UAbilitySystemHelper::GetASC(Target);
	if (!ASC) return;

	FGameplayEffectContextHandle ContextHandle = ASC->MakeEffectContext();
	ContextHandle.AddInstigator(Caster, this);

	FGameplayEffectSpecHandle SpecHandle = ASC->MakeOutgoingSpec(DamageEffect, 1.0f, ContextHandle);
    
	if (SpecHandle.IsValid())
	{
		SpecHandle.Data->SetSetByCallerMagnitude(MagnitudeTag, Damage);
        
		UAbilitySystemHelper::SetHitLocation(SpecHandle, HitLocation);
		
		ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
	}
}

void ABaseSpawnableShape::BeginImpact()
{
	ImpactCtx = FSpellRuntimeCtx();
	if (!SpellData) return;
 
	ImpactCtx.Caster     = Caster;
	ImpactCtx.Ability    = nullptr;
	ImpactCtx.Stats      = SpellData->Cached;
	ImpactCtx.Origin     = GetActorTransform();
	ImpactCtx.PowerScale = 1.f;
}
 
void ABaseSpawnableShape::RunOnBeforeImpact()
{
	if (!SpellData) return;
	for (FActiveEffect& AE : SpellData->ActiveEffects)
		if (AE.Effect) AE.Effect->OnBeforeImpact(ImpactCtx, AE.Stack, this);
}

float ABaseSpawnableShape::GetDamageFalloff_Implementation(int32 IndexInList)
{
	const float Penalty = ImpactCtx.Stats.Scalars.FindRef(SpellTags::PiercePenalty());
	return FMath::Max(0.f, 1.f - Penalty * IndexInList);
}

void ABaseSpawnableShape::ApplyToTarget_Implementation(AActor* Target, FVector HitLocation, int32 IndexInList)
{
	if (!Target || !SpellData) return;
 
	const float ThisDamage = PerHitDamage * GetDamageFalloff(IndexInList);
 
	if (ImpactCtx.Stats.DamageEffect && !FMath::IsNearlyZero(ThisDamage))
	{
		ApplyDamageToTarget(Target, ThisDamage, DamageMagnitudeTag, ImpactCtx.Stats.DamageEffect, HitLocation);
	}
 
	TMap<FGameplayTag, float> Sbc = ImpactCtx.Stats.Scalars;
	if (DamageMagnitudeTag.IsValid())
		Sbc.Add(DamageMagnitudeTag, ThisDamage);
 
	for (const TSubclassOf<UGameplayEffect>& GE : ImpactCtx.Stats.OnHitEffects)
	{
		if (!GE) continue;
		UAbilitySystemHelper::ApplyEffectWithSetByCaller(Target, GE, 1.f, Sbc, HitLocation);
	}
 
	for (FActiveEffect& AE : SpellData->ActiveEffects)
		if (AE.Effect) AE.Effect->OnHit(ImpactCtx, AE.Stack, Target, HitLocation);
}

void ABaseSpawnableShape::FinishImpact_Implementation()
{
	const int32 PierceLimit = FMath::RoundToInt(ImpactCtx.Stats.Scalars.FindRef(SpellTags::Pierce()));
	if (HitCount++ < PierceLimit) return;
	Destroy();
}