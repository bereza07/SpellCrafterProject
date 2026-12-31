// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "SpellCrafter/Core/Player/Components/SpellBar/SpellBarComponent.h"
#include "TestingHelper.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API UTestingHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	UFUNCTION(BlueprintCallable, Category = "Testing Helper")
	static void AddAbilityToSpellBar(USpellDefinition* SpellToAdd, TArray<USpellModifierDataAsset*> Modifiers, USpellBarComponent* Comp);

	UFUNCTION(BlueprintCallable,BlueprintPure, Category = "Testing Helper")
	static FItemInstance MakeItemInstance(USpellBaseDataAsset* Data, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable,BlueprintPure, Category = "Testing Helper")
	static FItemInstance MakeItemInstanceWithData(USpellBaseDataAsset* Data, int32 Quantity = 1, USpellRuntimeData* SpellData = nullptr);
};
