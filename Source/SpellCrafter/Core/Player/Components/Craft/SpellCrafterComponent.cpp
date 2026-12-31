// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellCrafterComponent.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeData.h"
#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"


FItemInstance USpellCrafterComponent::CraftSpell()
{
	if (!ShapeSlot.IsSet() || !ElementSlot.IsSet())
		return {};

	// SpellLibraryDataAsset is EditAnywhere, so a Blueprint can leave it empty.
	if (!SpellLibraryDataAsset)
	{
		UE_LOG(LogTemp, Error, TEXT("SpellCrafter: SpellLibraryDataAsset is not set on %s"), *GetName());
		return {};
	}

	USpellDefinition* Def =
		SpellLibraryDataAsset->FindSpell(
			Cast<USpellShapeDataAsset>(ShapeSlot->Data),
			Cast<USpellElementDataAsset>(ElementSlot->Data)
		);

	if (!Def) return {};

	FItemInstance Result;
	Result.ItemId = FGuid::NewGuid();
	Result.Data = Def;
	Result.RuntimeData = NewObject<USpellRuntimeData>(this);
	Result.RuntimeData->InitializeFromDefinition(Def);
	ResultSpell = Result;

	ShapeSlot.Reset();
	ElementSlot.Reset();
	
	OnSlotChanged.Broadcast({}, 0);
	OnSlotChanged.Broadcast({}, 1);

	FTutorialEventMessage Message;
	Message.Item = Def;
	Message.Instigator = GetOwner();
	UTutorialManager::BroadcastTutorialEvent(this, FGameplayTag::RequestGameplayTag("Tutorial.CraftSpell.Crafted"), Message);

	return Result;
}

bool USpellCrafterComponent::CanAcceptItem_Implementation(const FItemInstance& Item, int32 TargetIndex) const
{
	if (!Item.IsValid()) return false;

	if (TargetIndex == 0)
	{
		return Item.Data->IsA(USpellShapeDataAsset::StaticClass())
			&& !ShapeSlot.IsSet();
	}

	if (TargetIndex == 1)
	{
		return Item.Data->IsA(USpellElementDataAsset::StaticClass())
			&& !ElementSlot.IsSet();
	}

	return false;
}

bool USpellCrafterComponent::AddSpellItem_Implementation(const FItemInstance& Item, int32 TargetIndex)
{
	if (!CanAcceptItem_Implementation(Item, TargetIndex)) return false;

	if (TargetIndex == 0)
	{
		ShapeSlot = Item;
		OnSlotChanged.Broadcast(Item, TargetIndex);
		return true;
	}

	if (TargetIndex == 1)
	{
		ElementSlot = Item;
		OnSlotChanged.Broadcast(Item, TargetIndex);
		return true;
	}

	return false;
}

bool USpellCrafterComponent::RemoveItemById_Implementation(FGuid ItemId)
{
	if (ShapeSlot.IsSet() && ShapeSlot->ItemId == ItemId)
	{
		ShapeSlot.Reset();
		OnSlotChanged.Broadcast({}, 0);
		return true;
	}

	if (ElementSlot.IsSet() && ElementSlot->ItemId == ItemId)
	{
		
		ElementSlot.Reset();
		OnSlotChanged.Broadcast({}, 1);
		return true;
	}
	if (ResultSpell.IsSet() && ResultSpell->ItemId == ItemId)
	{
		ResultSpell.Reset();
		OnSlotChanged.Broadcast({}, 2);
		return true;
	}

	return false;
}

bool USpellCrafterComponent::HasItem_Implementation(FGuid ItemId) const
{
	return
		(ShapeSlot.IsSet() && ShapeSlot->ItemId == ItemId) ||
		(ElementSlot.IsSet() && ElementSlot->ItemId == ItemId) ||
		(ResultSpell.IsSet() && ResultSpell->ItemId == ItemId);
}

FItemInstance USpellCrafterComponent::GetItemById_Implementation(FGuid ItemId) const
{
	if (ShapeSlot.IsSet() && ShapeSlot->ItemId == ItemId)
		return ShapeSlot.GetValue();

	if (ElementSlot.IsSet() && ElementSlot->ItemId == ItemId)
		return ElementSlot.GetValue();
	if (ResultSpell.IsSet() && ResultSpell->ItemId == ItemId)
		return ResultSpell.GetValue();
	return {};
}

bool USpellCrafterComponent::DropItemFromContainer_Implementation(FGuid ItemId)
{
	return RemoveItemById_Implementation(ItemId);
}



