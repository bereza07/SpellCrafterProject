// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "LootTableEntry.generated.h"

class USpellBaseDataAsset;
/**
 * 
 */
USTRUCT(BlueprintType)
struct FLootTableEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	USpellBaseDataAsset* Item = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	float Weight = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 MinLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 MaxLevel = 100;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	FIntPoint QuantityRange = FIntPoint(1, 1);
};
