// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Loot/LootTable/LootTableEntry.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Loot/Rarity/ItemRarity.h"
#include "LootTableAsset.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class SPELLCRAFTER_API ULootTableAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	// Global drops: for all enemies, filtered by tags and level
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Global")
	TArray<FLootTableEntry> GlobalDrops;

	// Boss unique drops (rolled by chance)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss")
	TArray<FLootTableEntry> BossUniqueDrops;

	// Guaranteed boss drops (100% chance, excluded from the weight roll)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss")
	TArray<FLootTableEntry> BossGuaranteedDrops;

	// Weight multipliers by item rarity
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rarity")
	TMap<EItemRarity, float> RarityWeights = {
		{EItemRarity::Common,    500.0f},
		{EItemRarity::Uncommon,  300.0f},
		{EItemRarity::Rare,      150.0f},
		{EItemRarity::Epic,       50.0f},
		{EItemRarity::Legendary,  10.0f}
	};

	// Base total weight used for the roll
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Roll Settings")
	float TotalWeight = 1000.0f;
};
