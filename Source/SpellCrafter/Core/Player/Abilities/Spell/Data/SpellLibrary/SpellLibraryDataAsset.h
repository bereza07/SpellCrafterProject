// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "SpellLibraryDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API USpellLibraryDataAsset : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Spells")
	TArray<USpellDefinition*> Spells;

	UFUNCTION(BlueprintCallable)
	USpellDefinition* FindSpell(
		USpellShapeDataAsset* Shape,
		USpellElementDataAsset* Element
	) const;
};
