// Fill out your copyright notice in the Description page of Project Settings.


#include "TestingHelper.h"

#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Modifiers/SpellModifierDataAsset.h"

void UTestingHelper::AddAbilityToSpellBar(USpellDefinition* SpellToAdd, TArray<USpellModifierDataAsset*> Modifiers, USpellBarComponent* Comp)
{
	if (!SpellToAdd || !Comp) return;
	USpellRuntimeData* DataOfAbility = NewObject<USpellRuntimeData>();
	DataOfAbility->InitializeFromDefinition(SpellToAdd);
	
	for (USpellModifierDataAsset* mod: Modifiers)
	{
		DataOfAbility->AddModifier(MakeItemInstance(mod, 1));
	}

	Comp->AddOrReplaceAbility(0, MakeItemInstanceWithData(SpellToAdd, 1, DataOfAbility));
}

FItemInstance UTestingHelper::MakeItemInstance(USpellBaseDataAsset* Data, int32 Quantity)
{
	FItemInstance Item;
	Item.ItemId = FGuid::NewGuid();
	Item.Data = Data;
	Item.Quantity = Quantity;
	return Item;
}

FItemInstance UTestingHelper::MakeItemInstanceWithData(USpellBaseDataAsset* Data, int32 Quantity,
	USpellRuntimeData* SpellData)
{
	FItemInstance Item;
	Item.ItemId = FGuid::NewGuid();
	Item.Data = Data;
	Item.Quantity = Quantity;
	Item.RuntimeData = SpellData;
	return Item;
}
