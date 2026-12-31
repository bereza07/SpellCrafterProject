// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellEffect/SpellEffect.h"
#include "SpellModifierDataAsset.generated.h"

class UGameplayEffect;
/**
 * 
 */
UCLASS(Blueprintable)
class SPELLCRAFTER_API USpellModifierDataAsset : public USpellBaseDataAsset
{
	GENERATED_BODY()
	public:
	USpellModifierDataAsset()
	{
		SpellUIInfo.SpellTag = FGameplayTag::RequestGameplayTag(FName("Spell.Modifiers"));
	}

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	FGameplayTagContainer CompatibleShapes;
	
	UPROPERTY(EditAnywhere, Instanced, BlueprintReadOnly, Category = "Spell")	
	TArray<TObjectPtr<USpellEffect>> Effects;

	FGameplayTag ModifierTag() const { return SpellUIInfo.SpellTag; }
};
