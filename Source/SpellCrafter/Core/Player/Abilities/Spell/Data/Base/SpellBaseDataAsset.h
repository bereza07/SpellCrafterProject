// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "SpellCrafter/Core/Items/LootPickup.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Struct/UIInfo/SpellUIInfo.h"
#include "SpellBaseDataAsset.generated.h"

enum class EItemRarity : uint8;
/**
 * 
 */
UCLASS(Blueprintable, abstract)
class SPELLCRAFTER_API USpellBaseDataAsset : public UDataAsset
{
	GENERATED_BODY()

	public:

	USpellBaseDataAsset()
	{
		SpellUIInfo.SpellTag.MatchesTag(FGameplayTag::RequestGameplayTag(FName("Spell.Modifiers"))) ? MaxQuantity = 99 : MaxQuantity = 1;
	}

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell UI Info")
	FSpellUIInfo SpellUIInfo;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	int MaxQuantity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	int CurrentQuantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	TSubclassOf<ALootPickup> DropItemClass;

	// Primary Data Asset link
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId(FPrimaryAssetType(TEXT("SpellItem")), GetFName());
	}
	FGameplayTag GetItemTag() const { return SpellUIInfo.SpellTag; }
	
};
