// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Loot/LootTableAsset/LootTableAsset.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "LootSubsystem.generated.h"

class USpellBaseDataAsset;
/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API ULootSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// Seed for deterministic loot rolls
	UFUNCTION(BlueprintCallable, Category = "Loot")
	void SetSeed(int32 Seed);

	// Current seed, used when saving the run
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Loot")
	int32 GetCurrentSeed() const { return RunSeed; }

	bool RollWeight(FRandomStream& Stream, float Weight, float TotalWeight);

	int32 RandomQuantity(FRandomStream& Stream, FIntPoint Range);

	FItemInstance CreateItem(USpellBaseDataAsset* Data, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category = "Loot")
	TArray<FItemInstance> GenerateLoot(
		ULootTableAsset* LootTable,
		int32 LootSourceId,
		FGameplayTagContainer EnemyTags,
		int32 EnemyLevel,
		bool bIsBoss,
		int32 MinDrops = 0,
		int32 MaxDrops = 5);

private:
	int32 RunSeed = 0;
};
