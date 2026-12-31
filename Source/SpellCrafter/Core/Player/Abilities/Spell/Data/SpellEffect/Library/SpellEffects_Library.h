#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellEffect/SpellEffect.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Objects/BaseSpawnableShape.h"
#include "SpellEffects_Library.generated.h"

class UGameplayEffect;

// Tag helpers. The lookup is lazy so the tag registry is not queried during static initialization.
namespace SpellTags
{
	SPELLCRAFTER_API FGameplayTag Pierce();
	SPELLCRAFTER_API FGameplayTag Lifesteal();
	SPELLCRAFTER_API FGameplayTag Duration();
	SPELLCRAFTER_API FGameplayTag BFan();
	SPELLCRAFTER_API FGameplayTag BPierce();
	SPELLCRAFTER_API FGameplayTag PiercePenalty();
}

// Numeric effects (ModifyStats). These can also be created in Blueprint.

/** Flat +N damage. Range/Radius/Speed have analogous effects below. */
UCLASS(DisplayName = "Stat: + Damage (Flat)")
class SPELLCRAFTER_API UEffect_FlatDamage : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PerStack = 10.f;
public:
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{ C.BaseDamage += PerStack * S.Count; }
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%.0f Damage"), PerStack * S.Count)); }
};

/** Multiplies damage. Defaults to +10% per copy. */
UCLASS(DisplayName = "Stat: x Damage")
class SPELLCRAFTER_API UEffect_MultiplyDamage : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PerStackFactor = 0.10f;
public:
	UEffect_MultiplyDamage() { Phase = EEffectPhase::Multiplicative; }
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{ C.DamageMultiplier *= (1.f + PerStackFactor * S.Count); }
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%.0f%% Damage"), 100.f * PerStackFactor * S.Count)); }
};

/** Adds range. */
UCLASS(DisplayName = "Stat: + Range")
class SPELLCRAFTER_API UEffect_AddRange : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PerStack = 100.f;
public:
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{ C.Range += PerStack * S.Count; }
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%.0f Range"), PerStack * S.Count)); }
};

/** Multiplies radius. */
UCLASS(DisplayName = "Stat: x Radius")
class SPELLCRAFTER_API UEffect_MulRadius : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PerStackFactor = 0.25f;
public:
	UEffect_MulRadius() { Phase = EEffectPhase::Multiplicative; }
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{ C.Radius *= (1.f + PerStackFactor * S.Count); }
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%.0f%% Radius"), 100.f * PerStackFactor * S.Count)); }
};

UCLASS(DisplayName = "Stat: + Radius")
class UEffect_AddRadius : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PerStack = 100.f;
public:
	UEffect_AddRadius () { Phase = EEffectPhase::Additive; }
	virtual void ModifyStats_Implementation(FSpellComputeContext& Ctx, const FModifierStack& Stack) override
	{Ctx.Radius += PerStack * Stack.Count;}
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%.0f Radius"), PerStack * S.Count)); }
};

/** Adds flight speed (for projectiles). */
UCLASS(DisplayName = "Stat: + Speed")
class SPELLCRAFTER_API UEffect_AddSpeed : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PerStack = 200.f;
public:
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{ C.Speed += PerStack * S.Count; }
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%.0f Speed"), PerStack * S.Count)); }
};

/** Adds an arbitrary scalar by tag. Example: +3s of laser duration (ScalarTag = Spell.Duration). */
UCLASS(DisplayName = "Stat: + Scalar (by Tag)")
class SPELLCRAFTER_API UEffect_AddScalar : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") FGameplayTag ScalarTag;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PerStack = 3.f;
public:
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{ if (ScalarTag.IsValid()) C.Scalars.FindOrAdd(ScalarTag) += PerStack * S.Count; }
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%.1f (%s)"), PerStack * S.Count, *ScalarTag.ToString())); }
};

/** Multishot: +N instances. The shape itself interprets InstanceCount (projectile/zone). */
UCLASS(DisplayName = "Structure: MultiShot")
class SPELLCRAFTER_API UEffect_AddProjectiles : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") int32 PerStack = 1;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float SpreadDeg = 10.f;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float LateralSpacing = 0;
public:
	UEffect_AddProjectiles() { Phase = EEffectPhase::Structural; }
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{
		C.InstanceCount += PerStack * S.Count;
		if (C.SpreadAngle < SpreadDeg) C.SpreadAngle = SpreadDeg;
	}
	virtual void OnModifySpawns(FSpellRuntimeCtx& R, const FModifierStack& S, TArray<FTransform>& Spawns) const override;
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%d Projectile(s)"), PerStack * S.Count)); }
};

/**
 * Laser fan: splits into BeamCount beams, each dealing BaseShare of the damage,
 * plus SharePerExtra per copy beyond the first (1 copy -> 20%, 2 -> 30%, and so on).
 */
UCLASS(DisplayName = "Structure: Beam Fan")
class SPELLCRAFTER_API UEffect_FanBeam : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") int32 BeamCount = 5;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float BaseShare = 0.20f;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float SharePerExtra = 0.10f;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float SpreadDeg = 30.f;
public:
	UEffect_FanBeam() { Phase = EEffectPhase::Structural; }
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{
		C.InstanceCount = FMath::Max(C.InstanceCount, BeamCount);
		if (C.SpreadAngle < SpreadDeg) C.SpreadAngle = SpreadDeg;
		C.DamageMultiplier *= (BaseShare + SharePerExtra * (S.Count - 1));
		if (SpellTags::BFan().IsValid()) C.BehaviourTags.AddTag(SpellTags::BFan());
	}
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{
		const float Pct = 100.f * (BaseShare + SharePerExtra * (S.Count - 1));
		return FText::FromString(FString::Printf(TEXT("Fan of %d; each beam deals %.0f%% damage"), BeamCount, Pct));
	}
};

/** Pierce: +N targets and -DamagePenalty damage (multiplicative per copy). The shape reads Spell.Pierce. */
UCLASS(DisplayName = "Structure: Pierce")
class SPELLCRAFTER_API UEffect_Pierce : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") int32 PerStack = 1;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PenaltyPerStep = 0.25f;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PenaltyLoosePerStack = 0.05f;
public:
	UEffect_Pierce() { Phase = EEffectPhase::Multiplicative; }
	virtual void ModifyStats_Implementation(FSpellComputeContext& C, const FModifierStack& S) override
	{
		if (SpellTags::Pierce().IsValid())   C.Scalars.FindOrAdd(SpellTags::Pierce())   += PerStack * S.Count;
		if (SpellTags::PiercePenalty().IsValid()) C.Scalars.FindOrAdd(SpellTags::PiercePenalty()) += PenaltyPerStep - (S.Count - 1) * PenaltyLoosePerStack;
		if (SpellTags::BPierce().IsValid())  C.BehaviourTags.AddTag(SpellTags::BPierce());
	}
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("+%d Pierce target(s), -%.0f%% per additional"), PerStack * S.Count, 100.f * PenaltyPerStep - (S.Count - 1) * PenaltyLoosePerStack)); }
};

/** Lifesteal: adds a lifesteal GE to OnHitEffects plus the Spell.Lifesteal scalar. */
UCLASS(DisplayName = "Global: Lifesteal")
class SPELLCRAFTER_API UEffect_Lifesteal : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float Percent = 0.15f;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") TSubclassOf<UGameplayEffect> HealGE;       // GE that heals the caster
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") FGameplayTag HealMagnitudeTag;             // SetByCaller tag expected by HealGE
public:
	virtual void OnHit(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Target, const FVector& Loc) const override;
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("%.0f%% Lifesteal"), 100.f * Percent * S.Count)); }
};

// Behavioural effects (C++ hooks). Implemented in the .cpp file.

/** Scorched earth: spawns a periodic-damage zone on hit. */
UCLASS(DisplayName = "Zone: Scorched Earth")
class SPELLCRAFTER_API UEffect_ScorchedEarth : public USpellEffect
{
	GENERATED_BODY()
	// Hook-up point: your zone actor with periodic damage (a GameplayEffect with Period).
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") TSubclassOf<ABaseSpawnableShape> ZoneActor;
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float DamageMult = 0.4f;
public:
	virtual void OnHit(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Target, const FVector& Loc) const override;
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(TEXT("Leaves a zone dealing damage over time")); }
};

/** The zone pulls enemies towards the centre before the hit, within Radius + ExtraRadius. */
UCLASS(DisplayName = "Zone: Pull to Center")
class SPELLCRAFTER_API UEffect_ZonePull : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float ExtraRadius = 500.f;   // +5 m at 100 uu/m
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PullStrength = 150.f;  // how far to pull per call
public:
	virtual void OnBeforeImpact(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Shape) const override;
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(TEXT("Pulls enemies toward the center before impact")); }
};

/** Echo: re-casts the spell at PowerScale strength and no mana cost, once per copy. */
UCLASS(DisplayName = "Global: Echo")
class SPELLCRAFTER_API UEffect_Echo : public USpellEffect
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category = "Spell|Effect") float PowerScale = 0.40f;
public:
	virtual void OnAfterCast(FSpellRuntimeCtx& R, const FModifierStack& S) const override;
	virtual FText Describe_Implementation(const FModifierStack& S) override
	{ return FText::FromString(FString::Printf(TEXT("Repeats the cast x%d at %.0f%% power, no mana cost"), S.Count, 100.f * PowerScale)); }
};

