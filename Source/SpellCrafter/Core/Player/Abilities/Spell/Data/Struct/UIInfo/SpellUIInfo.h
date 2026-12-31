#pragma once
#include "GameplayTagContainer.h"
#include "Enum/ESpellPurposes.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Loot/Rarity/ItemRarity.h"
#include "SpellUIInfo.generated.h"


USTRUCT(BlueprintType)
struct FSpellUIInfo : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell UI Info")
	FString SpellId;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FName SpellName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell UI Info")
	FName SpellDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell UI Info")
	TArray<ESpellPurposes> SpellPurpose;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell UI Info")
	UTexture2D* SpellIcon = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell UI Info")
	FGameplayTag SpellTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell")
	EItemRarity Rarity = EItemRarity::Common;
	
	bool IsValid() const
	{
		return SpellIcon != nullptr || !SpellName.IsNone();
	}
	
};
