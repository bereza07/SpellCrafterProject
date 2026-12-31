#pragma once
#include "GameplayTagContainer.h"
#include "FSpellLibrarySaveData.generated.h"

USTRUCT(BlueprintType)
struct FSpellLibrarySaveData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag SpellTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FGameplayTag> ModifiersTags;
};
