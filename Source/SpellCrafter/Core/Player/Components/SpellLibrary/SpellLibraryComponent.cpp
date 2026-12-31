// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellLibraryComponent.h"

#include "PropertyAccess.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/SaveManagerSubsystem.h"
#include "SpellCrafter/Core/Items/BaseItem.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Modifiers/SpellModifierDataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeData.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Enum/EInventoryChangeType.h"
#include "SpellCrafter/Core/Player/Interfaces/PlayerInterface.h"


void USpellLibraryComponent::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>()->RegisterSavable(this);
}

void USpellLibraryComponent::AddItem(USpellDefinition* Item)
{
	if (!Item) return;

	FItemInstance NewItem = CreateItemWithID(Item);
	SpellInventory.Add(NewItem);

	OnSpellLibraryChanged.Broadcast(
		NewItem.ItemId,
		EInventoryChangeType::Added
	);
}

void USpellLibraryComponent::RemoveItem(FItemInstance Item)
{
	int32 Index = SpellInventory.Find(Item);
	if (Index != INDEX_NONE)
	{
		SpellInventory.RemoveAt(Index);
		OnSpellLibraryChanged.Broadcast(
		Item.ItemId,
		EInventoryChangeType::Removed
	);
	}
}

void USpellLibraryComponent::RemoveItemInSlot(int32 Index)
{
	if (!SpellInventory.IsValidIndex(Index)) return;

	const FGuid ItemId = SpellInventory[Index].ItemId;
	if (!ItemId.IsValid()) return;

	SpellInventory[Index] = FItemInstance();

	OnSpellLibraryChanged.Broadcast(
		ItemId,
		EInventoryChangeType::Removed
	);
}

void USpellLibraryComponent::DropItem(int32 Index)
{
	if (!SpellInventory.IsValidIndex(Index)) return;

	const FItemInstance Item = SpellInventory[Index];
	if (!Item.IsValid()) return;

	SpellInventory[Index] = FItemInstance();

	OnSpellLibraryChanged.Broadcast(
		Item.ItemId,
		EInventoryChangeType::Removed
	);

	AActor* OwnerActor = GetOwner();
	if (!OwnerActor || !Item.Data) return;

	FActorSpawnParameters Params;
	Params.Owner = OwnerActor;
	Params.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ALootPickup* SpawnedPickup = GetWorld()->SpawnActor<ALootPickup>(
		ALootPickup::StaticClass(),
		OwnerActor->GetActorLocation(),
		FRotator::ZeroRotator,
		Params
	);

	if (SpawnedPickup)
	{
		SpawnedPickup->SetLootData(Item);
	}

	IPlayerInterface::Execute_OnItemDropped(OwnerActor);
}

void USpellLibraryComponent::SetItemInSlot(int32 Index, USpellDefinition* NewData)
{
	if (!NewData || Index < 0) return;

	if (Index >= SpellInventory.Num())
	{
		SpellInventory.SetNum(Index + 1);
	}

	FItemInstance NewItem = CreateItemWithID(NewData);
	SpellInventory[Index] = NewItem;

	OnSpellLibraryChanged.Broadcast(
		NewItem.ItemId,
		EInventoryChangeType::Updated
	);
}

FItemInstance USpellLibraryComponent::CreateItemWithID(USpellDefinition* Item)
{
	FItemInstance NewItem;
	NewItem.ItemId = FGuid::NewGuid();
	NewItem.Data = Item;
	NewItem.Quantity = 1;

	USpellRuntimeData* RuntimeData = NewObject<USpellRuntimeData>(this);
	RuntimeData->InitializeFromDefinition(Item);
	NewItem.RuntimeData = RuntimeData;

	return NewItem;
}

FItemInstance USpellLibraryComponent::GetItemInSlot(int32 Index) const
{
	if (SpellInventory.IsValidIndex(Index)) return SpellInventory[Index];
	return FItemInstance();
}

bool USpellLibraryComponent::CanAcceptItem_Implementation(
	const FItemInstance& Item,
	int32 TargetIndex
) const
{
	return Item.Data->IsA<USpellDefinition>() && Item.IsValid();
}

bool USpellLibraryComponent::AddSpellItem_Implementation(
	const FItemInstance& Item,
	int32 TargetIndex
)
{
	if (!Item.IsValid()) return false;

	if (TargetIndex >= SpellInventory.Num())
	{
		SpellInventory.SetNum(TargetIndex + 1);
	}
	if (TargetIndex == -1)
	{
		FItemInstance Empty;
		int32 index = SpellInventory.Find(Empty);
		if (index != INDEX_NONE)
		{
			SpellInventory[index] = Item;
		}
		else
		{
			SpellInventory.Add(Item);
		}
	}
	OnSpellLibraryChanged.Broadcast(Item.ItemId, EInventoryChangeType::Added);
	return true;
}

bool USpellLibraryComponent::RemoveItemById_Implementation(FGuid ItemId)
{
	FItemInstance Temp;
	Temp.ItemId = ItemId;

	const int32 Index = SpellInventory.Find(Temp);
	if (Index == INDEX_NONE)
	{
		UE_LOG(LogTemp, Warning, TEXT("INTERFACE {SPELLLIBRARY}: Item not found"));
		return false;
	}
	UE_LOG(LogTemp, Warning, TEXT("INTERFACE {SPELLLIBRARY}: Item removed"));
	OnSpellLibraryChanged.Broadcast(
		ItemId,
		EInventoryChangeType::Removed
	);

	SpellInventory[Index] = FItemInstance();
	return true;
}

FItemInstance USpellLibraryComponent::GetItemById_Implementation(FGuid ItemId) const
{
	FItemInstance Temp;
	Temp.ItemId = ItemId;
	const int32 Index = SpellInventory.Find(Temp);
	if (Index == INDEX_NONE) return {};
	return SpellInventory[Index];
}

bool USpellLibraryComponent::HasItem_Implementation(FGuid ItemId) const
{
	FItemInstance Temp;
	Temp.ItemId = ItemId;
	const int32 Index = SpellInventory.Find(Temp);
	if (Index == INDEX_NONE) return false;
	else
	{
		return true;
	}
}

bool USpellLibraryComponent::DropItemFromContainer_Implementation(FGuid ID)
{
	UE_LOG(LogTemp, Warning, TEXT("DropItemFromContainer: looking for ID %s"), *ID.ToString());

	for (int32 i = 0; i < SpellInventory.Num(); ++i)
	{
		UE_LOG(LogTemp, Log, TEXT("Slot %d: ID = %s, Data = %s"),
			i, *SpellInventory[i].ItemId.ToString(),
			SpellInventory[i].Data ? *SpellInventory[i].Data->GetName() : TEXT("null"));

		if (SpellInventory[i].ItemId == ID)
		{
			UE_LOG(LogTemp, Log, TEXT("Found in slot %d, removing"), i);
			DropItem(i);
			return true;
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Item %s not found in inventory"), *ID.ToString());
	return false;
}

void USpellLibraryComponent::WriteToSaveGame_Implementation(URunSaveGame* SaveGame)
{
	if (!SaveGame) return;
	SaveGame->SpellLibraryData.Empty();
	for (const FItemInstance& item : SpellInventory)
	{
		if (item.IsValid())
		{
			FSpellLibrarySaveData SaveData;
			SaveData.SpellTag = item.Data->GetItemTag();
			if (USpellRuntimeData* SpellData = item.RuntimeData)
			{
				SaveData.ModifiersTags = SpellData->GetModTags();
			}
			SaveGame->SpellLibraryData.Add(SaveData);
		}
	}
}

void USpellLibraryComponent::ReadFromSaveGame_Implementation(URunSaveGame* LoadSaveGame)
{
	if (!LoadSaveGame) return;

	USaveManagerSubsystem* SaveManager = GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>();
	if (!SaveManager) return;

	SpellInventory.Empty();

	for (const FSpellLibrarySaveData& SavedItem : LoadSaveGame->SpellLibraryData)
	{
		USpellBaseDataAsset* SpellAsset = SaveManager->GetItemByTag(SavedItem.SpellTag);
		USpellDefinition* SpellDef = Cast<USpellDefinition>(SpellAsset);
        
		if (!SpellDef)
		{
			UE_LOG(LogTemp, Warning, TEXT("SpellLibrary: Failed to find SpellDef for tag %s"), *SavedItem.SpellTag.ToString());
			continue;
		}

		FItemInstance NewItem = CreateItemWithID(SpellDef);
        
		// Modifiers are applied before the item is placed into the inventory
		if (!SavedItem.ModifiersTags.IsEmpty())
		{
			for (const FGameplayTag& ModTag : SavedItem.ModifiersTags)
			{
				USpellBaseDataAsset* ModAsset = SaveManager->GetItemByTag(ModTag);
				const USpellModifierDataAsset* ModDef = Cast<USpellModifierDataAsset>(ModAsset);
                
				if (ModDef)
				{
					FItemInstance ModItem;
					ModItem.ItemId = FGuid::NewGuid();
					ModItem.Data = const_cast<USpellModifierDataAsset*>(ModDef);
					ModItem.Quantity = 1;
                    
					NewItem.RuntimeData->AddModifier(ModItem);
				}
			}
		}

		// Routed through AddSpellItem_Implementation so listeners are notified
		AddSpellItem_Implementation(NewItem, -1);
	}

	UE_LOG(LogTemp, Log, TEXT("SpellLibrary: Loaded %d spells from save"), SpellInventory.Num());
}






