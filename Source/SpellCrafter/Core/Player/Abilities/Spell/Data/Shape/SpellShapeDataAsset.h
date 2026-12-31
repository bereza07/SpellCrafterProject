// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "SpellShapeDataAsset.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class SPELLCRAFTER_API USpellShapeDataAsset : public USpellBaseDataAsset
{
	GENERATED_BODY()

	public:
	USpellShapeDataAsset()
	{
		SpellUIInfo.SpellTag = FGameplayTag::RequestGameplayTag(FName("Spell.Shape"));
	}

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Category = "Spell.Stats"))
	TMap<FGameplayTag, float> BaseStats;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (Category = "Spell.Montage"))
	TMap<FGameplayTag, TObjectPtr<UAnimMontage>> MontagePhases;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<class ABaseSpawnableShape> SpawnShape;
	
};
