// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellBaseAbility.h"

#include "Kismet/GameplayStatics.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Objects/BaseSpawnableShape.h"
#include "SpellCrafter/Core/Player/FunctionLibrary/AbilitySystemHelper/AbilitySystemHelper.h"


USpellBaseAbility::USpellBaseAbility()
{
	ActivationOwnedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.State.Active")));
	FGameplayTagContainer AssetTags;
	AssetTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability")));
	SetAssetTags(AssetTags);
	BlockAbilitiesWithTag = FGameplayTagContainer(FGameplayTag::RequestGameplayTag(FName("Ability")));
}

USpellRuntimeData* USpellBaseAbility::ConvertSpecToData() const
{
	if (const FGameplayAbilitySpec* Spec = GetCurrentAbilitySpec())
	{
		
		if (USpellRuntimeData* Data = Cast<USpellRuntimeData>(Spec->SourceObject))
		{
			return Data;
		}

		// SourceObject is a SpellDefinition
		if (const USpellDefinition* Def = Cast<USpellDefinition>(Spec->SourceObject))
		{
			UE_LOG(LogTemp, Warning,
				TEXT("Spell ability %s: SourceObject is a SpellDefinition, expected USpellRuntimeData"),
				*GetName());
		}
	}

	return nullptr;
}

void USpellBaseAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);
	if (!RuntimeData) RuntimeData = ConvertSpecToData();
}

void USpellBaseAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                        const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
                                        const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	if (!RuntimeData)
	{
		UE_LOG(LogTemp, Error, TEXT("Spell ability %s: RuntimeData is not valid"), *GetName());
	}
}

void USpellBaseAbility::StartCast_Implementation()
{
	BeginCast();
	RunOnActivate();
	BuildSpawns();
	RunOnModifySpawns();
	SpawnShapes();
	RunOnAfterCast();
	FinishCast();
}

void USpellBaseAbility::BeginCast()
{
	BeginCastAt(GetSpellOrigin());
}

void USpellBaseAbility::BeginCastAt(const FTransform& Origin)
{
	CastCtx = FSpellRuntimeCtx();
	CastCtx.Caster = GetOwningActorFromActorInfo();
	CastCtx.Ability = this;
	CastCtx.Stats = RuntimeData ? RuntimeData->Cached : FSpellComputeContext();
	CastCtx.Origin = Origin;
	CastCtx.EchoDepth = 0;
	CastCtx.PowerScale = 1.f;
 
	PendingSpawns.Reset();
}

void USpellBaseAbility::RunOnActivate()
{
	if (!RuntimeData) return;
	for (FActiveEffect& AE : RuntimeData->ActiveEffects)
		if (AE.Effect) AE.Effect->OnActivate(CastCtx, AE.Stack);
}

void USpellBaseAbility::BuildSpawns()
{
	PendingSpawns = BuildSpawnTransforms(CastCtx.Origin, CastCtx.Stats.InstanceCount, CastCtx.Stats.SpreadAngle);
}

void USpellBaseAbility::RunOnModifySpawns()
{
	if (!RuntimeData) return;
	for (FActiveEffect& AE : RuntimeData->ActiveEffects)
		if (AE.Effect) AE.Effect->OnModifySpawns(CastCtx, AE.Stack, PendingSpawns);
}

TArray<ABaseSpawnableShape*> USpellBaseAbility::SpawnShapes()
{
	TArray<ABaseSpawnableShape*> SpawnedShapes;
	SpawnedShapes.Reserve(PendingSpawns.Num());
	for (const FTransform& TM : PendingSpawns)
	{
		if (ABaseSpawnableShape* SpawnedOne = SpawnOne(TM)) SpawnedShapes.Add(SpawnedOne);
	}
	return SpawnedShapes;
}

void USpellBaseAbility::RunOnAfterCast()
{
	if (!RuntimeData) return;
	for (FActiveEffect& AE : RuntimeData->ActiveEffects)
		if (AE.Effect) AE.Effect->OnAfterCast(CastCtx, AE.Stack);
}


ABaseSpawnableShape* USpellBaseAbility::SpawnOne_Implementation(const FTransform& SpawnTM)
{
	if (!RuntimeData || !RuntimeData->BaseDefinition || !RuntimeData->BaseDefinition->Shape) return nullptr;
 
	TSubclassOf<ABaseSpawnableShape> ShapeClass = RuntimeData->BaseDefinition->Shape->SpawnShape;
	if (!ShapeClass) return nullptr;
 
	UWorld* World = GetWorld();
	if (!World) return nullptr;
 
	AActor* CasterActor = CastCtx.Caster.Get();
	ABaseSpawnableShape* Shape = World->SpawnActorDeferred<ABaseSpawnableShape>(
		ShapeClass, SpawnTM, CasterActor, Cast<APawn>(CasterActor));
	if (!Shape) return nullptr;
 
	Shape->SpellData = RuntimeData;
	Shape->Caster = CasterActor;
	Shape->DamageMagnitudeTag = FGameplayTag::RequestGameplayTag(TEXT("Caller.Damage"));
	Shape->InitFromRuntime(CastCtx.Stats.FinalPerInstanceDamage() * CastCtx.PowerScale);
 
	UGameplayStatics::FinishSpawningActor(Shape, SpawnTM);
 
	return Shape;
}

void USpellBaseAbility::FinishCast()
{
	if (bEchoPending) return;
	EndAbility(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), true, false);
}

TArray<FTransform> USpellBaseAbility::BuildSpawnTransforms_Implementation(const FTransform& Origin, int32 Count,
	float SpreadDeg) const
{
	TArray<FTransform> Out;
	Count = FMath::Max(1, Count);
 
	const float Start = -SpreadDeg * 0.5f;
	const float Step = (Count > 1) ? (SpreadDeg / (Count - 1)) : 0.f;
 
	for (int32 i = 0; i < Count; ++i)
	{
		const float Yaw = (Count > 1) ? (Start + Step * i) : 0.f;
		FTransform TM = Origin;
		TM.SetRotation((Origin.Rotator() + FRotator(0.f, Yaw, 0.f)).Quaternion());
		Out.Add(TM);
	}
	return Out;
}

FTransform USpellBaseAbility::GetSpellOrigin_Implementation() const
{
	if (const AActor* Avatar = GetAvatarActorFromActorInfo())
	{
		const FVector Loc = Avatar->GetActorLocation() + Avatar->GetActorForwardVector() * 100.f;
		return FTransform(Avatar->GetActorRotation(), Loc);
	}
	return FTransform::Identity;
}

void USpellBaseAbility::RecastEcho(const FTransform& Origin, float PowerScale, int32 NewDepth)
{
	if (!RuntimeData) return;

	const FTransform OriginCopy = Origin;   // copy taken BEFORE CastCtx is reset
	const int32 DepthCopy = NewDepth;
	const float PowerCopy = PowerScale;

	const FSpellRuntimeCtx SavedCtx = CastCtx;
	const TArray<FTransform> SavedSpawns = PendingSpawns;

	CastCtx = FSpellRuntimeCtx();
	CastCtx.Caster = GetOwningActorFromActorInfo();
	CastCtx.Ability = this;
	CastCtx.Stats = RuntimeData->Cached;
	CastCtx.Origin = OriginCopy;
	CastCtx.EchoDepth = DepthCopy;
	CastCtx.PowerScale = PowerCopy;
	PendingSpawns.Reset();

	RunOnActivate();
	BuildSpawns();
	RunOnModifySpawns();
	SpawnShapes();
	bEchoPending = false;
	RunOnAfterCast();

	CastCtx = SavedCtx;
	PendingSpawns = SavedSpawns;

	if (!bEchoPending)
	{
		FinishCast();
	}
}

void USpellBaseAbility::ScheduleEcho(FTransform Origin, float PowerScale, int32 NewDepth)
{
	UWorld* World = GetWorld();
	if (!World) { RecastEcho(Origin, PowerScale, NewDepth); return; }

	// everything is captured by value, so RecastEcho runs later with valid parameters
	FTimerDelegate Del = FTimerDelegate::CreateWeakLambda(this,
		[this, Origin, PowerScale, NewDepth]()
		{
			RecastEcho(Origin, PowerScale, NewDepth);
		});

	World->GetTimerManager().SetTimer(EchoTimer, Del, FMath::Max(EchoDelay, 0.01f), false);
	bEchoPending = true;
}


