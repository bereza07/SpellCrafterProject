// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"
#include "ItemUtils.generated.h"

UCLASS()
class SPELLCRAFTER_API UItemUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()


	UFUNCTION(BlueprintPure, Category = "ItemUtils")
	static bool IsValidSpellBarItem(FItemInstance Slot);

	UFUNCTION(BlueprintPure, Category = "ItemUtils")
	static FItemInstance CreateItem(USpellBaseDataAsset* Item);

public:
	// May later switch to an FItemInstance& OutVal parameter if the memory cost becomes too high
	UFUNCTION(BlueprintCallable, Category = "ItemUtils | SpellBar")
	static FItemInstance CreateSpellBarItemFromSave(
		UObject* WorldContext,
		FGameplayTag SpellTag,
		const TArray<FGameplayTag>& ModifierTags
	);
};
