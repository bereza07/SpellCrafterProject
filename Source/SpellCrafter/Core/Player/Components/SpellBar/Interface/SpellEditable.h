// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"
#include "UObject/Interface.h"
#include "SpellEditable.generated.h"

// This class does not need to be modified.
UINTERFACE()
class USpellEditable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class SPELLCRAFTER_API ISpellEditable
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool CanAcceptModifier(const FItemInstance& Modifier, FGuid SpellID) const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool AddModifier(const FItemInstance& Modifier, FGuid SpellID);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	bool RemoveModifier(FGuid ModifierId, FGuid SpellID);
};
