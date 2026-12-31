// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Savable.generated.h"

class URunSaveGame;
// This class does not need to be modified.
UINTERFACE()
class USavable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class SPELLCRAFTER_API ISavable
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Save Manager")
	void WriteToSaveGame(URunSaveGame* SaveGame);

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Save Manager")
	void ReadFromSaveGame(URunSaveGame* SaveGame);
};
