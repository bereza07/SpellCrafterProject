#pragma once
#include "AttributeSet.h"
#include "GameplayTagContainer.h"


#include "FAbilitySystemSaveData.generated.h"


USTRUCT(BlueprintType)
struct FActiveGESaveData
{
	GENERATED_BODY()

	UPROPERTY()
	FPrimaryAssetId EffectAssetId;

	UPROPERTY()
	float RemainingTime = 0.f;

	UPROPERTY()
	float Level = 1.f;
};

USTRUCT(BlueprintType)
struct FCooldownSaveData
{
	GENERATED_BODY()

	UPROPERTY()
	FGameplayTag AbilityTag;

	UPROPERTY()
	float RemainingTime = 0.f;
};


USTRUCT(BlueprintType)
struct FAbilitySystemSaveData
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FGameplayAttribute, float> Attributes;

	UPROPERTY()
	TArray<FActiveGESaveData> ActiveEffects;

	UPROPERTY()
	TArray<FCooldownSaveData> Cooldowns;
};
