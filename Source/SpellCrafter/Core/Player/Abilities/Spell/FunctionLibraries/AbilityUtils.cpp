// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilityUtils.h"
#include "GameplayEffect.h"

float UAbilityUtils::GetAbilityBaseCooldown(TSubclassOf<UGameplayAbility> AbilityClass)
{
	if (!AbilityClass)
	{
		return 0.f;
	}

	const UGameplayAbility* AbilityCDO =
		AbilityClass->GetDefaultObject<UGameplayAbility>();

	if (!AbilityCDO)
	{
		return 0.f;
	}

	const UGameplayEffect* CooldownGE =
		AbilityCDO->GetCooldownGameplayEffect();

	if (!CooldownGE)
	{
		return 0.f;
	}

	if (!CooldownGE)
	{
		return 0.f;
	}
	
	float BaseCD = 0.f;
	CooldownGE->DurationMagnitude.GetStaticMagnitudeIfPossible(1.f, BaseCD, nullptr);
	return BaseCD;
}

float UAbilityUtils::GetAbilityManaCost(TSubclassOf<UGameplayAbility> AbilityClass)
{
	UE_LOG(LogTemp, Warning, TEXT("ABILITY_UTILS - We are in!"));
	if (!AbilityClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("ABILITY_UTILS - Ability class not valid"));
		return 0.f;
	}

	const UGameplayAbility* AbilityCDO = AbilityClass->GetDefaultObject<UGameplayAbility>();
	if (!AbilityCDO)
	{
		UE_LOG(LogTemp, Warning, TEXT("ABILITY_UTILS - Ability Object not valid"));
		return 0.f;
	}
	
	const UGameplayEffect* CostGE = AbilityCDO->GetCostGameplayEffect();
	if (!CostGE)
	{
		UE_LOG(LogTemp, Warning, TEXT("ABILITY_UTILS - Ability cost effect not valid"));
		return 0.f;
	}


	float mana = 0.f;
	CostGE->DurationMagnitude.GetStaticMagnitudeIfPossible(1.f, mana, nullptr);
	UE_LOG(LogTemp, Warning, TEXT("ABILITY_UTILS - Mana set by caller value: %f"), mana);
	
	// Iterate the modifiers and find the one that affects Mana
	for (const FGameplayModifierInfo& Mod : CostGE->Modifiers)
	{
		UE_LOG(LogTemp, Warning, TEXT("ABILITY_UTILS - Mana: %s"), *Mod.Attribute.GetName());
		if (Mod.Attribute.GetName() == FName("CurrentMana"))
		{
			float ManaCost = 0.f;
			Mod.ModifierMagnitude.GetStaticMagnitudeIfPossible(1.f, ManaCost, nullptr);
			UE_LOG(LogTemp, Warning, TEXT("ABILITY_UTILS - Mana: %f"), ManaCost);
			return ManaCost;
		}
	}

	return 0.f;
}
