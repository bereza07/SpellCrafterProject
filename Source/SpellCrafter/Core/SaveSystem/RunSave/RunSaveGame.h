// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SpellCrafter/Core/Player/Components/AbilitySystem/Struct/AbilitySystemSaveData/FAbilitySystemSaveData.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/SaveSystemStruct/FInventorySlotSaveData.h"
#include "SpellCrafter/Core/Player/Components/SpellBar/Struct/SaveData/FSpellBarSaveData.h"
#include "SpellCrafter/Core/Player/Components/SpellLibrary/Struct/FSpellLibrarySaveData.h"
#include "RunSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API URunSaveGame : public USaveGame
{
	GENERATED_BODY()
	public:
	int32 SaveVersion = 1;
	FDateTime LastSaveTime;

	UPROPERTY()
	TArray<FInventorySlotSaveData> InventoryData;
	UPROPERTY()
	TArray<FSpellLibrarySaveData> SpellLibraryData;
	UPROPERTY()
	TArray<FSpellBarSaveData> SpellBarData;
	UPROPERTY()
	FAbilitySystemSaveData ASCData;
	
};
