// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Element/SpellElementDataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Shape/SpellShapeDataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Struct/UIInfo/SpellUIInfo.h"
#include "SpellDefinition.generated.h"

class USpellModifierDataAsset;
class UNiagaraSystem;
/**
 * 
 */
UCLASS(BlueprintType)
class SPELLCRAFTER_API USpellDefinition : public USpellBaseDataAsset
{
	GENERATED_BODY()
public:
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Spell")
	TObjectPtr<USpellShapeDataAsset> Shape;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Spell")
	TObjectPtr<USpellElementDataAsset> Element;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Spell")
	TArray<TObjectPtr<USpellModifierDataAsset>> DefaultModifiers;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Spell")
	TSubclassOf<UGameplayAbility> Ability;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Spell")
	TMap<FGameplayTag, TObjectPtr<UNiagaraSystem>> Vfx;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category = "Spell")
	TMap<FGameplayTag, TObjectPtr<USoundBase>> Sounds;

	UFUNCTION(BlueprintPure, Category = "Spell|Definition")
	UNiagaraSystem* GetVFX(FGameplayTag Event) const
	{
		if (UNiagaraSystem* Own = Vfx.FindRef(Event)) return Own;
		return nullptr;
	}

	UFUNCTION(BlueprintPure, Category = "Spell|Definition")
	USoundBase* GetSound(FGameplayTag Event) const
	{
		if (USoundBase* Own = Sounds.FindRef(Event)) return Own;
		return nullptr;
	}

	UFUNCTION(BlueprintPure, Category = "Spell|Definition")
	UAnimMontage* GetMontage(FGameplayTag Phase) const
	{
		if (!Shape) return nullptr;
		if (UAnimMontage* Mon = Shape->MontagePhases.FindRef(Phase)) return Mon;
		return nullptr;
	}
	
	// Row name used to look this spell up in the library. Returns NAME_None for a
	// partially-authored definition instead of dereferencing a null Shape/Element.
	FName MakeRowName() const
	{
		if (!Shape || !Element) return NAME_None;

		const FGameplayTag ShapeTag = Shape->SpellUIInfo.SpellTag;
		const FGameplayTag ElementTag = Element->SpellUIInfo.SpellTag;
		if (!ShapeTag.IsValid() || !ElementTag.IsValid()) return NAME_None;

		return FName(*(ShapeTag.GetTagName().ToString() + TEXT("_") + ElementTag.GetTagName().ToString()));
	}
};
