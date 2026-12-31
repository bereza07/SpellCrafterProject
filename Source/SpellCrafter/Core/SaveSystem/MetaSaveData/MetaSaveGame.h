// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/Struct/SaveData/FSaveSlotInfo.h"
#include "MetaSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API UMetaSaveGame : public USaveGame
{
	GENERATED_BODY()
	public:
	UPROPERTY()
	TMap<int32, FSaveSlotInfo> SlotInfos;

	UPROPERTY()
	int32 LastActiveSlot = -1;

	UPROPERTY()
	int32 TotalSlot = 10;
};
