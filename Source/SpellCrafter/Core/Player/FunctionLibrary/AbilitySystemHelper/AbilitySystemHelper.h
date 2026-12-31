// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AbilitySystemHelper.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API UAbilitySystemHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

private:
	// If initializing with tags game build WILL NOT RUN 
	static const FString TagHitLocationXName;
	static const FString TagHitLocationYName;
	static const FString TagHitLocationZName;
	
	// Tag accessors for the names above (lazy initialization)
	static FGameplayTag GetHitLocationXTag();
	static FGameplayTag GetHitLocationYTag();
	static FGameplayTag GetHitLocationZTag();

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RPG|AbilitySystem", Meta = (DefaultToSelf = "Actor"))
	static UAbilitySystemComponent* GetASC(const AActor* Actor, bool bLogWarning = true);
	
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RPG|AbilitySystem")
	static bool IsSourceInFrontOfTarget(AActor* Target, AActor* Source, float AngleThreshold = 90.f);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RPG|AbilitySystem")
	static FGameplayTagContainer GetEffectTags(const FGameplayEffectSpec& Spec);

	UFUNCTION(BlueprintCallable, Category = "RPG|AbilitySystem")
	static void SetHitLocation(UPARAM(ref) FGameplayEffectSpecHandle& SpecHandle, const FVector HitLocation);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RPG|AbilitySystem")
	static FVector GetHitLocation(UPARAM(ref) FGameplayEffectSpec& Spec);

	UFUNCTION(BlueprintCallable, Category = "RPG|AbilitySystem", meta = (AutoCreateRefTerm = "SetByCallerValues"))
	static FActiveGameplayEffectHandle ApplyEffectWithSetByCaller (
		AActor* Target,
		TSubclassOf<UGameplayEffect> EffectClass,
		float Level,
		const TMap<FGameplayTag, float>& SetByCallerValues,
		FVector HitLocation);

	UFUNCTION(BlueprintCallable, Category = "RPG|AbilitySystem")
	static void SortHitsByDistance(UPARAM(ref) TArray<AActor*>& Actors,
								   UPARAM(ref) TArray<FVector>& Locations,
								   UPARAM(ref) TArray<float>& Distances);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "RPG|AbilitySystem")
	static FGameplayTagContainer GetAssetTagsFromSpec(FGameplayEffectSpecHandle Spec);
	
};
