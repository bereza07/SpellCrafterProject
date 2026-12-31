#pragma once
#include "GameplayEffect.h"
#include "GameplayTagContainer.h"
#include "SpellRuntimeTypes.generated.h"

class AActor;
class UGameplayEffect;
class USpellEffect;
class USpellBaseAbility;

UENUM(BlueprintType)
enum class EEffectPhase : uint8
{
	Additive       UMETA(DisplayName = "1. Additive"),
	Multiplicative UMETA(DisplayName = "2. Multiplicative"),
	Structural     UMETA(DisplayName = "3. Structural"),
	Final          UMETA(DisplayName = "4. Final")
};

USTRUCT(BlueprintType)
struct FModifierStack
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Spell")
	int32 Count = 1;
};

USTRUCT(BlueprintType)
struct FSpellComputeContext
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, Category = "Spell") int32 InstanceCount = 1; // projectiles / beams / zones
	UPROPERTY(BlueprintReadWrite, Category = "Spell") float SpreadAngle   = 0.f;

	// Stats shared by every spell
	UPROPERTY(BlueprintReadWrite, Category = "Spell") float BaseDamage       = 0.f; // per-instance damage, BEFORE multipliers
	UPROPERTY(BlueprintReadWrite, Category = "Spell") float DamageMultiplier = 1.f;
	UPROPERTY(BlueprintReadWrite, Category = "Spell") float Range            = 0.f;
	UPROPERTY(BlueprintReadWrite, Category = "Spell") float Speed            = 0.f;
	UPROPERTY(BlueprintReadWrite, Category = "Spell") float Radius           = 0.f;

	// Non-universal stats and behaviour flags
	UPROPERTY(BlueprintReadWrite, Category = "Spell") TMap<FGameplayTag, float> Scalars;           // Extra stats that may be specific to an individual spell
	UPROPERTY(BlueprintReadWrite, Category = "Spell") FGameplayTagContainer BehaviourTags;         // Used to alter spell behaviour
	UPROPERTY(BlueprintReadWrite, Category = "Spell") TArray<TSubclassOf<UGameplayEffect>> OnHitEffects; // Effects applied on hit
	UPROPERTY(BlueprintReadWrite, Category = "Spell") TSubclassOf<UGameplayEffect> DamageEffect; // Main damage

	float FinalPerInstanceDamage() const { return BaseDamage * DamageMultiplier; }
	float FinalTotalDamage()       const { return FinalPerInstanceDamage() * FMath::Max(1, InstanceCount); }
};

// Active modifier effects
USTRUCT(BlueprintType)
struct FActiveEffect
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) TObjectPtr<USpellEffect> Effect = nullptr;
	UPROPERTY(BlueprintReadOnly) FModifierStack Stack;
};

// Runtime context passed to the effect hooks
USTRUCT(BlueprintType)
struct FSpellRuntimeCtx
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, Category = "Spell")
	TWeakObjectPtr<AActor> Caster;
	UPROPERTY(BlueprintReadWrite, Category = "Spell")
	TWeakObjectPtr<USpellBaseAbility> Ability;

	UPROPERTY(BlueprintReadWrite, Category = "Spell") FSpellComputeContext Stats; // copy of the cached stats
	UPROPERTY(BlueprintReadWrite, Category = "Spell") FTransform Origin;
	UPROPERTY(BlueprintReadWrite, Category = "Spell") int32 EchoDepth = 0;        // guards against an endless Echo chain
	UPROPERTY(BlueprintReadWrite, Category = "Spell") float PowerScale = 1.f;     // strength multiplier (Echo casts at 40%)
};