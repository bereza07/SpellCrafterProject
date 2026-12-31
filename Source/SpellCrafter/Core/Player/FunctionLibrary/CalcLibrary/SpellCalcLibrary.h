// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SpellCalcLibrary.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API USpellCalcLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Final damage.
	 * Formula: |BaseDamage| * DamageMultiplier -> mitigation Armor/(Armor+K), Armor = MagicResist + ElementResist.
	 * When Armor == ArmorForHalfMitigation mitigation is exactly 50%. MaxMitigation caps absorption
	 * (0.8 => at least 20% of the damage always gets through). Returns a POSITIVE damage value.
	 */
	UFUNCTION(BlueprintPure, Category = "Spell|Damage")
	static void CalculateSpellDamage(
	float BaseDamage,
	float DamageMultiplier,
	float Armor,             // armor already resolved by the caller: PhysicalArmor OR MagicRes + ElementResist
	float Lifesteal,
	float CritChance,        // 0..1
	float CritDamage,        // multiplier, e.g. 2.0 means x2
	float& OutFinalDamage,
	float& OutHeal,
	bool& OutWasCrit,
	float ArmorForHalfMitigation = 100.f,
	float MaxMitigation = 0.8f);
 
	/** Lifesteal healing derived from an already computed final damage value. */
	UFUNCTION(BlueprintPure, Category = "Spell|Damage")
	static float CalcLifestealHeal(float FinalDamage, float LifestealPercent);
 
	/**
	 * Picks a resistance by element tag. The ResistByElement map is authored in BP:
	 * key is the element tag (Spell.Element.Fire, etc.), value is the target's resistance to that element.
	 * Missing key -> 0. This keeps every element tag in Blueprints instead of C++.
	 */
	UFUNCTION(BlueprintPure, Category = "Spell|Damage")
	static float PickResistByElement(FGameplayTag ElementTag, const TMap<FGameplayTag, float>& ResistByElement);
};
