#pragma once
#include "SpellCrafter/Core/Player/Components/SpellLibrary/Struct/FSpellLibrarySaveData.h"


USTRUCT(BlueprintType)
struct FSpellBarSaveData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 SpellSlot = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FSpellLibrarySaveData Spell;
};
