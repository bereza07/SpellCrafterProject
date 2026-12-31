#include "SpellEffects_Library.h"

#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "GameFramework/Actor.h"
#include "CollisionQueryParams.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Ability/SpellBase/SpellBaseAbility.h"
#include "SpellCrafter/Core/Player/FunctionLibrary/AbilitySystemHelper/AbilitySystemHelper.h"

#if ENABLE_DRAW_DEBUG
#include "DrawDebugHelpers.h"
#endif

namespace SpellTags
{
	// bErrorIfNotFound = false: an unregistered tag resolves to an invalid tag instead of
	// crashing. Register these tags in Project Settings -> GameplayTags (see README).
	static FGameplayTag Get(const TCHAR* Name) { return FGameplayTag::RequestGameplayTag(FName(Name), /*bErrorIfNotFound*/ false); }

	FGameplayTag Pierce()    { return Get(TEXT("Spell.Stats.Pierce")); }
	FGameplayTag Lifesteal() { return Get(TEXT("Spell.Stats.Lifesteal")); }
	FGameplayTag Duration()  { return Get(TEXT("Spell.Stats.Duration")); }
	FGameplayTag BFan()      { return Get(TEXT("Spell.Behaviour.Fan")); }
	FGameplayTag BPierce()   { return Get(TEXT("Spell.Behaviour.Pierce")); }
	FGameplayTag PiercePenalty() { return Get(TEXT("Spell.Stats.PiercePenalty")); }
}

void UEffect_ScorchedEarth::OnHit(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Target, const FVector& Loc) const
{
	if (!ZoneActor) return;

	AActor* CasterActor = R.Caster.Get();
	UWorld* World = CasterActor ? CasterActor->GetWorld() : (Target ? Target->GetWorld() : nullptr);
	if (!World) return;

	FActorSpawnParameters Params;
	Params.Owner = CasterActor;
	Params.Instigator = Cast<APawn>(CasterActor);
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ABaseSpawnableShape* SpawnedActor = World->SpawnActor<ABaseSpawnableShape>(ZoneActor, FTransform(Loc), Params);
	if (!SpawnedActor) return;

	SpawnedActor->Caster = CasterActor;
	SpawnedActor->InitRuntimeCtx(R);
	SpawnedActor->InitFromRuntime(R.Stats.FinalPerInstanceDamage() * DamageMult);
}

void UEffect_ZonePull::OnBeforeImpact(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Shape) const
{
	if (!Shape) { UE_LOG(LogTemp, Warning, TEXT("ZonePull: Shape null")); return; }
	UWorld* World = Shape->GetWorld();
	if (!World) return;

	const float Radius = R.Stats.Radius + ExtraRadius;
	const FVector Center = Shape->GetActorLocation();
	TArray<FOverlapResult> Overlaps;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(Radius);
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ZonePull), false, Shape);
	const bool bHit = World->OverlapMultiByChannel(Overlaps, Shape->GetActorLocation(), FQuat::Identity, ECC_Pawn, Sphere, QueryParams);

	UE_LOG(LogTemp, Verbose, TEXT("ZonePull: pos=%s radius=%.0f overlaps=%d hit=%d"),
		*Shape->GetActorLocation().ToString(), Radius, Overlaps.Num(), bHit);

#if ENABLE_DRAW_DEBUG
	DrawDebugSphere(World, Shape->GetActorLocation(), Radius, 16, FColor::Cyan, false, 2.f);
#endif
	AActor* CasterActor = R.Caster.Get();
	for (const FOverlapResult& Ov : Overlaps)
	{
		AActor* Hit = Ov.GetActor();
		if (!Hit || Hit == CasterActor) continue;

		if (ACharacter* Char = Cast<ACharacter>(Hit))
		{
			UCharacterMovementComponent* Move = Char->GetCharacterMovement();

			FVector Dir = Center - Hit->GetActorLocation();
			Dir.Z = 0.f;
			Dir = Dir.GetSafeNormal();

			if (Move->MovementMode == MOVE_None)
			{
				Move->SetMovementMode(MOVE_Walking);
			}

			Char->LaunchCharacter(Dir * PullStrength, true, true);
		}
	}
}

void UEffect_Echo::OnAfterCast(FSpellRuntimeCtx& R, const FModifierStack& S) const
{
	if (R.EchoDepth >= S.Count) return;
	if (USpellBaseAbility* Ab = R.Ability.Get())
	{
		Ab->ScheduleEcho(R.Origin, PowerScale, R.EchoDepth + 1);
	}
}


void UEffect_AddProjectiles::OnModifySpawns(FSpellRuntimeCtx& R, const FModifierStack& S,
	TArray<FTransform>& Spawns) const
{
	// Nova already fans its instances radially, so lateral spacing would fight it.
	// SpellTags::Get resolves with bErrorIfNotFound=false on purpose (see the namespace above).
	const FGameplayTag NovaTag = SpellTags::Get(TEXT("Ability.Nova"));
	const USpellBaseAbility* Ability = R.Ability.Get();
	if (Ability && Ability->GetAssetTags().HasTag(NovaTag))
	{
		return;
	}

	const int32 N = Spawns.Num();
	if (N < 2) return;

	// spacing = diameter + gap, but never less than the configured LateralSpacing
	const float Diameter = R.Stats.Radius * 2.f;
	const float Spacing  = FMath::Max(LateralSpacing, Diameter + 15.f);

	const float Mid = (N - 1) * 0.5f;
	for (int32 i = 0; i < N; ++i)
	{
		const FVector Right = Spawns[i].GetRotation().GetRightVector();
		Spawns[i].AddToTranslation(Right * (i - Mid) * Spacing);
	}
}

void UEffect_Lifesteal::OnHit(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Target, const FVector& Loc) const
{
	AActor* CasterActor = R.Caster.Get();
	if (!CasterActor || !HealGE) return;

	const float Heal = R.Stats.FinalPerInstanceDamage() * Percent * S.Count;
	if (Heal <= 0.f) return;

	TMap<FGameplayTag, float> Sbc;
	if (HealMagnitudeTag.IsValid()) Sbc.Add(HealMagnitudeTag, Heal);
	
	UAbilitySystemHelper::ApplyEffectWithSetByCaller(CasterActor, HealGE, 1.f, Sbc, CasterActor->GetActorLocation());
}
