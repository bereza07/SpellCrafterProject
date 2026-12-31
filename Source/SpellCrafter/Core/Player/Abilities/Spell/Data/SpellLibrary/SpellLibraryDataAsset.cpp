// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellLibraryDataAsset.h"

USpellDefinition* USpellLibraryDataAsset::FindSpell(USpellShapeDataAsset* Shape, USpellElementDataAsset* Element) const
{
	if (!Shape || !Element) return nullptr;

	for (USpellDefinition* Spell : Spells)
	{
		if (!Spell) continue;

		if (Spell->Shape == Shape && Spell->Element == Element)
		{
			return Spell;
		}
	}

	return nullptr;
}
