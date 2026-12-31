// Fill out your copyright notice in the Description page of Project Settings.


#include "ItemUtils.h"

#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/SaveManagerSubsystem.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Modifiers/SpellModifierDataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeData.h"


bool UItemUtils::IsValidSpellBarItem(FItemInstance Slot)
{
	return Slot.IsValid();
}


FItemInstance UItemUtils::CreateItem(USpellBaseDataAsset* Item)
{
	if (!Item) return {};
	FItemInstance TempItem;
	TempItem.ItemId = FGuid::NewGuid();
	TempItem.Data = Item;
	return TempItem;
}

FItemInstance UItemUtils::CreateSpellBarItemFromSave(UObject* WorldContext, FGameplayTag SpellTag,
	const TArray<FGameplayTag>& ModifierTags)
{
	if (!WorldContext) return {};

	UGameInstance* GI = WorldContext->GetWorld()->GetGameInstance();
	if (!GI) return {};

	USaveManagerSubsystem* SaveManager = GI->GetSubsystem<USaveManagerSubsystem>();
	if (!SaveManager) return {};

	USpellBaseDataAsset* Asset = SaveManager->GetItemByTag(SpellTag);
	USpellDefinition* SpellDef = Cast<USpellDefinition>(Asset);
	if (!SpellDef) return {};

	FItemInstance Item;
	Item.ItemId = FGuid::NewGuid();
	Item.Data = SpellDef;
	Item.Quantity = 1;

	Item.RuntimeData = NewObject<USpellRuntimeData>();
	Item.RuntimeData->InitializeFromDefinition(SpellDef);

	for (const FGameplayTag& ModTag : ModifierTags)
	{
		USpellBaseDataAsset* ModAsset = SaveManager->GetItemByTag(ModTag);
		const USpellModifierDataAsset* ModDef = Cast<USpellModifierDataAsset>(ModAsset);
        
		if (ModDef)
		{
			FItemInstance ModItem;
			ModItem.ItemId = FGuid::NewGuid();
			ModItem.Data = const_cast<USpellModifierDataAsset*>(ModDef);
			ModItem.Quantity = 1;
			Item.RuntimeData->AddModifier(ModItem);
		}
	}

	return Item;
}


