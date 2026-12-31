#pragma once
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "InventoryPreset.generated.h"

USTRUCT(BlueprintType)
struct FInventoryPreset : public  FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<USpellBaseDataAsset*> OwnedParts;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UDataTable* CompletedSpells = nullptr;

	
};
