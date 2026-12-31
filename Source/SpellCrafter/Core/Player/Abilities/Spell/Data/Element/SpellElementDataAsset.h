// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellEffect/SpellEffect.h"
#include "SpellElementDataAsset.generated.h"


class USpellElement;
UCLASS(Blueprintable)
class SPELLCRAFTER_API USpellElementDataAsset : public USpellBaseDataAsset
{
	GENERATED_BODY()
	public:
	USpellElementDataAsset()
	{
		SpellUIInfo.SpellTag = FGameplayTag::RequestGameplayTag(FName("Spell.Element"));
	}
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Category = "Spell.Stats"))
	TMap<FGameplayTag, float> BaseStats;

	UPROPERTY(EditAnywhere, Instanced, BlueprintReadOnly)
	TArray<TObjectPtr<USpellEffect>> Effects; // Applied on hit

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	TSubclassOf<UGameplayEffect> DamageEffect;
};
