// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AbilityUtils.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API UAbilityUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	UFUNCTION(BlueprintCallable, Category="GAS|Ability")
	static float GetAbilityBaseCooldown(
		TSubclassOf<UGameplayAbility> AbilityClass);

	UFUNCTION(BlueprintCallable, Category="GAS|Ability")
	static float GetAbilityManaCost(
		TSubclassOf<UGameplayAbility> AbilityClass);
	
};
