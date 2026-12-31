// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "LootComponent.generated.h"


struct FItemInstance;
class ULootTableAsset;
class USpellBaseDataAsset;

UCLASS(Blueprintable)
class SPELLCRAFTER_API ULootComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULootComponent();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	ULootTableAsset* LootTable;

	// Enemy tags (Enemy.Goblin, Boss.Dragon, etc.)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	FGameplayTagContainer EnemyTags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 EnemyLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	bool bIsBoss = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot", meta = (EditCondition = "bIsBoss"))
	int32 MinDrops = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 MaxDrops = 5;
	
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Loot")
	int32 LootSourceId = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	TArray<TObjectPtr<USpellBaseDataAsset>> GuaranteedLoot;

	UFUNCTION(BlueprintCallable, Category = "Loot")
	TArray<FItemInstance> GenerateLoot();

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Loot")
	int32 GetLastLootSeed() const { return LastLootSeed; }

private:
	int32 LastLootSeed = 0;
};
