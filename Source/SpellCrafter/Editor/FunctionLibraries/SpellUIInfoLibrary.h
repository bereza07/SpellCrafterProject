// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Struct/UIInfo/SpellUIInfo.h"
#include "SpellUIInfoLibrary.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API USpellUIInfoLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public :
	UFUNCTION(BlueprintPure, Category = "Spell UI Info")
	static bool IsValidUIInfo(const FSpellUIInfo& Info)
	{
		return Info.IsValid();
	}
};
