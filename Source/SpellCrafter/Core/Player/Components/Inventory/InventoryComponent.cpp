// Fill out your copyright notice in the Description page of Project Settings.


#include "InventoryComponent.h"

#include "Kismet/GameplayStatics.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/SaveManagerSubsystem.h"
#include "SpellCrafter/Core/Items/LootPickup.h"
#include "SpellCrafter/Core/Player/Interfaces/PlayerInterface.h"
#include "SpellCrafter/Core/SaveSystem/RunSave/RunSaveGame.h"


void UInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>()->RegisterSavable(this);
}

TArray<FItemInstance> UInventoryComponent::GetAllWithTag(FGameplayTag Tag)
{
	TArray<FItemInstance> Output;
	for (auto Part : OwnedParts)
	{
		
		if (Part.Data->SpellUIInfo.SpellTag.FGameplayTag::MatchesTag(Tag))
		{
			Output.Add(Part);
		}
		
	}
	return Output;
}

void UInventoryComponent::AddItem(USpellBaseDataAsset* Item)
{
	FItemInstance NewItem;
	NewItem.ItemId = FGuid::NewGuid();
	NewItem.Data = Item;
	NewItem.Quantity = 1;
	int32 Index = INDEX_NONE;

	for (int32 i = 0; i < OwnedParts.Num(); ++i)
	{
		if (!OwnedParts[i].IsValid())
		{
			OwnedParts[i] = NewItem;
			Index = i;
			break;
		}
	}
	if (Index == INDEX_NONE)
	{
		Index = OwnedParts.Add(NewItem);
	}
	
	OnItemSlotChanged.Broadcast(NewItem.ItemId, EInventoryChangeType::Added);
}


void UInventoryComponent::RemoveItemInSlot(int32 Index)
{
	if (!OwnedParts.IsValidIndex(Index)) return;
	OnItemSlotChanged.Broadcast(OwnedParts[Index].ItemId,EInventoryChangeType::Removed);
	OwnedParts[Index] = FItemInstance{};
}

FName UInventoryComponent::TagsToRowName(FGameplayTag Element, FGameplayTag Shape)
{
	const FString RowName = Shape.GetTagName().ToString() + TEXT("_") + Element.GetTagName().ToString();
	return FName(*RowName);
}

void UInventoryComponent::DropItem(int32 Index)
{
	
	if (!OwnedParts.IsValidIndex(Index)) return;

	FItemInstance Item = OwnedParts[Index];
	if (!Item.IsValid()) return;
	if (!Item.Data || !Item.Data->DropItemClass) return;

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor) return;

	OnItemSlotChanged.Broadcast(Item.ItemId, EInventoryChangeType::Removed);
	OwnedParts[Index] = FItemInstance();

	FActorSpawnParameters Params;
	Params.Owner = OwnerActor;
	Params.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ALootPickup* SpawnedItem = GetWorld()->SpawnActor<ALootPickup>(
		Item.Data->DropItemClass,
		OwnerActor->GetActorLocation(),
		FRotator::ZeroRotator,
		Params
	);

	if (SpawnedItem)
	{
		SpawnedItem->SetLootData(Item);
	}

	IPlayerInterface::Execute_OnItemDropped(OwnerActor);
}


bool UInventoryComponent::CanAcceptItem_Implementation(
	const FItemInstance& Item,
	int32 TargetIndex
) const
{
	return !Item.Data->IsA<USpellDefinition>() && Item.Data->IsA<USpellBaseDataAsset>();
}

bool UInventoryComponent::AddSpellItem_Implementation(const FItemInstance& Item, int32 TargetIndex)
{
	if (!Item.IsValid()) return false;

	if (TargetIndex >= OwnedParts.Num())
	{
		OwnedParts.SetNum(TargetIndex + 1);
	}
	
	int32 Index = INDEX_NONE;
	if (TargetIndex == -1)
	{
		for (int32 i = 0; i < OwnedParts.Num(); ++i)
		{
			if (!OwnedParts[i].IsValid())
			{
				OwnedParts[i] = Item;
				Index = i;
				break;
			}
		}
		if (Index == INDEX_NONE)
		{
			Index = OwnedParts.Add(Item);
		}
	}
	else
	{
		OwnedParts[TargetIndex] = Item;
	}
	
	OnItemSlotChanged.Broadcast(Item.ItemId, EInventoryChangeType::Added);
	return true;
}

bool UInventoryComponent::RemoveItemById_Implementation(FGuid ItemId)
{
	FItemInstance Temp;
	Temp.ItemId = ItemId;
	const int32 Index = OwnedParts.Find(Temp);
	if (Index == INDEX_NONE) return false;
	OnItemSlotChanged.Broadcast(ItemId, EInventoryChangeType::Removed);
	OwnedParts[Index] = FItemInstance();
	return true;
}

FItemInstance UInventoryComponent::GetItemById_Implementation(FGuid ItemId) const
{
	FItemInstance Temp;
	Temp.ItemId = ItemId;
	const int32 Index = OwnedParts.Find(Temp);
	if (Index == INDEX_NONE) return {};
	return OwnedParts[Index];
}

bool UInventoryComponent::HasItem_Implementation(FGuid ItemId) const
{
	FItemInstance Temp;
	Temp.ItemId = ItemId;
	const int32 Index = OwnedParts.Find(Temp);
	if (Index == INDEX_NONE) return false;
	else
	{
		return true;
	}
}


bool UInventoryComponent::DropItemFromContainer_Implementation(FGuid ID)
{
	UE_LOG(LogTemp, Warning, TEXT("DropItemFromContainer: looking for ID %s"), *ID.ToString());

	for (int32 i = 0; i < OwnedParts.Num(); ++i)
	{
		UE_LOG(LogTemp, Log, TEXT("Slot %d: ID = %s, Data = %s"),
			i, *OwnedParts[i].ItemId.ToString(),
			OwnedParts[i].Data ? *OwnedParts[i].Data->GetName() : TEXT("null"));

		if (OwnedParts[i].ItemId == ID)
		{
			UE_LOG(LogTemp, Log, TEXT("Found in slot %d, removing"), i);
			DropItem(i);
			return true;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Item %s not found in inventory"), *ID.ToString());
	return false;
}

bool UInventoryComponent::CanAcceptModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID) const
{
	return true;
}

bool UInventoryComponent::AddModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID)
{
	if (!CanAcceptModifier_Implementation(Modifier, SpellID)) return false;
	AddSpellItem_Implementation(Modifier);
	return true;
}

bool UInventoryComponent::RemoveModifier_Implementation(FGuid ModifierId, FGuid SpellID)
{
	if (!HasItem_Implementation(ModifierId)) return false;
	return RemoveItemById_Implementation(ModifierId);
}

void UInventoryComponent::WriteToSaveGame_Implementation(URunSaveGame* SaveGame)
{
	if (!SaveGame) return;
	SaveGame->InventoryData.Empty();
	for (const FItemInstance& item : OwnedParts)
	{
		if (item.IsValid())
		{
			FInventorySlotSaveData ItemSaveData;
			ItemSaveData.ItemTag = item.Data->GetItemTag();
			ItemSaveData.Quantity = item.Quantity;
			SaveGame->InventoryData.Add(ItemSaveData);
		}
	}
}

void UInventoryComponent::ReadFromSaveGame_Implementation(URunSaveGame* LoadSaveGame)
{
	if (!LoadSaveGame) return;
	USaveManagerSubsystem* SaveManager = GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>();
	if (!SaveManager) return;

	OwnedParts.Empty();
	
	for (const FInventorySlotSaveData& SavedItem : LoadSaveGame->InventoryData)
	{
		USpellBaseDataAsset* DataAsset = SaveManager->GetItemByTag(SavedItem.ItemTag);
		if (!DataAsset)
		{
			UE_LOG(LogTemp, Warning, TEXT("Could not find asset for tag %s, skipping"), *SavedItem.ItemTag.ToString());
			continue;
		}
		UE_LOG(LogTemp, Display, TEXT("Adding item: %s"), *SavedItem.ItemTag.ToString());
		AddItem(DataAsset);
	}
}










