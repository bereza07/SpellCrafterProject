// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryManager.h"

#include "SpellCrafter/Core/Player/Components/Interfaces/InventoryContainer.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"

bool UInventoryManager::Transfer(UObject* FromContainer, UObject* ToContainer, FGuid ItemId, int32 TargetIndex)
{
	if (!FromContainer || !ToContainer)
		return false;

	if (!FromContainer->GetClass()->ImplementsInterface(UInventoryContainer::StaticClass()) ||
		!ToContainer->GetClass()->ImplementsInterface(UInventoryContainer::StaticClass()))
	{
		UE_LOG(LogTemp, Error, TEXT("Transfer: container doesn't implement interface"));
		return false;
	}

	if (!IInventoryContainer::Execute_HasItem(FromContainer, ItemId))
	{
		UE_LOG(LogTemp, Warning, TEXT("Transfer: item not found in source"));
		return false;
	}

	const FItemInstance Item =
		IInventoryContainer::Execute_GetItemById(FromContainer, ItemId);

	if (!Item.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Transfer: retrieved item is invalid: %s"), *ItemId.ToString());
		return false;
	}

	if (!IInventoryContainer::Execute_CanAcceptItem(ToContainer, Item, TargetIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("Transfer: target container rejects item %s, index %d"), *ItemId.ToString(), TargetIndex);
		return false;
	}

	if (!IInventoryContainer::Execute_RemoveItemById(FromContainer, ItemId))
	{
		UE_LOG(LogTemp, Error, TEXT("Transfer: failed to remove item %s from the source"), *ItemId.ToString());
		return false;
	}

	if (!IInventoryContainer::Execute_AddSpellItem(ToContainer, Item, TargetIndex))
	{
		UE_LOG(LogTemp, Error, TEXT("Transfer: failed to add item %s to the target, rolling back"), *ItemId.ToString());
		IInventoryContainer::Execute_AddSpellItem(FromContainer, Item, -1);
		return false;
	}

	UE_LOG(LogTemp, Log, TEXT("Transfer: item %s transferred successfully"), *ItemId.ToString());
	return true;
}

bool UInventoryManager::DropItem(UObject* TargetContainer, FGuid ID)
{
	if (!TargetContainer) return false;
	if (!TargetContainer->GetClass()->ImplementsInterface(UInventoryContainer::StaticClass())) return false;

	if (IInventoryContainer::Execute_DropItemFromContainer(TargetContainer, ID)) return true;
	return false;
}

