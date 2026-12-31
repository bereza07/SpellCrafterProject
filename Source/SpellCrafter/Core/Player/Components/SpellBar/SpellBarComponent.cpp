// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellBarComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameplayAbilitySpec.h"
#include "GeometryCollection/Facades/CollectionConstraintOverrideFacade.h"
#include "GeometryCollection/Facades/CollectionPositionTargetFacade.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/SaveManagerSubsystem.h"
#include "SpellCrafter/Core/Player/Components/InventoryManager/FunctionLibrary/ItemUtils.h"
#include "SpellCrafter/Core/SaveSystem/RunSave/RunSaveGame.h"
#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"
#include "Struct/SaveData/FSpellBarSaveData.h"


void USpellBarComponent::BeginPlay()
{
	Super::BeginPlay();
	if (AActor * Owner = GetOwner())
	{
		if (IAbilitySystemInterface* ASCInterface = Cast<IAbilitySystemInterface>(Owner))
		{
			AbilitySystemComponent = ASCInterface->GetAbilitySystemComponent();
		}
		if (!AbilitySystemComponent) this->Deactivate();
	}
	GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>()->RegisterSavable(this);
}


USpellRuntimeData* USpellBarComponent::GetSpellInfoInSlot(int32 SlotIndex) const
{
	const FItemInstance* Item = SpellSlots.Find(SlotIndex);
	return Item ? Item->RuntimeData : nullptr;
}

TSubclassOf<UGameplayAbility> USpellBarComponent::GetAbilityInSlot(int32 SlotIndex) const
{
	const USpellRuntimeData* SpellData = GetSpellInfoInSlot(SlotIndex);
	if (SpellData != nullptr) return SpellData->BaseDefinition->Ability;
	return nullptr;
}


void USpellBarComponent::RemoveAbilityFromOwner(int32 SlotIndex)
{
	if (!SpellSlots.Find(SlotIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("Tried to remove not valid index in SpellSlot: %d"), SlotIndex);
		return;
	}
	SpellSlots.Remove(SlotIndex);
	AbilitySystemComponent->ClearAllAbilitiesWithInputID(SlotIndex);
	OnSpellSlotChanged.Broadcast(SlotIndex, {});
}

void USpellBarComponent::AddOrReplaceAbility(int32 SlotIndex, const FItemInstance& SpellData)
{
	USpellDefinition* SpellParameters = Cast<USpellDefinition>(SpellData.Data);
	if (!SpellParameters) return;
	if (!SpellParameters|| !SpellParameters->Ability){
		UE_LOG(LogTemp, Warning, TEXT("Not valid SpellData to add: %d"), SlotIndex);
		return;
	}
	if (SpellSlots.Contains(SlotIndex))
	{
		ReplaceAbilityOfTheOwner(SlotIndex, SpellData);
		UE_LOG(LogTemp, Warning, TEXT("Replaced existing spell slot: %d"), SlotIndex);
	}
	else
	{
		AddAbilityToOwner(SlotIndex, SpellData);
	}
}

void USpellBarComponent::AddAbilityToOwner(int32 SlotIndex, const FItemInstance& SpellData)
{
	if (!SpellData.RuntimeData || !SpellData.RuntimeData->BaseDefinition)
	{
		UE_LOG(LogTemp, Error, TEXT("Invalid ItemInstance in SpellBar"));
		return;
	}

	SpellSlots.Add(SlotIndex, SpellData);

	GiveAbilityToOwner(SlotIndex, SpellData.RuntimeData);
	
	OnSpellSlotChanged.Broadcast(SlotIndex, SpellData);
}

void USpellBarComponent::ReplaceAbilityOfTheOwner(int32 SlotIndex, const FItemInstance& SpellData)
{
	RemoveAbilityFromOwner(SlotIndex);
	AddAbilityToOwner(SlotIndex, SpellData);
}

void USpellBarComponent::GiveAbilityToOwner(int32 SlotIndex, USpellRuntimeData* SpellData)
{
	UE_LOG(LogTemp,Warning, TEXT("GiveAbilityToOwner: SlotIndex: %d"), SlotIndex);
	FGameplayAbilitySpec Spec(
		SpellData->BaseDefinition->Ability,
		1,
		SlotIndex,
		SpellData
	);
	AbilitySystemComponent->GiveAbility(Spec);
}


bool USpellBarComponent::CanAcceptItem_Implementation(const FItemInstance& Item, int32 TargetIndex) const
{
	if (!Item.IsValid()) return false;

	// Assumes Data holds a USpellDefinition or a reference to one
	return Item.Data->IsA(USpellDefinition::StaticClass());
}

bool USpellBarComponent::AddSpellItem_Implementation(const FItemInstance& Item, int32 TargetIndex)
{
	if (!CanAcceptItem_Implementation(Item, TargetIndex)) return false;

	auto* SpellDef = Cast<USpellDefinition>(Item.Data);
	if (!SpellDef) return false;

	AddOrReplaceAbility(TargetIndex, Item);

	FTutorialEventMessage Message;
	Message.Item = SpellDef;
	Message.Instigator = GetOwner();
	Message.SlotIndex = TargetIndex;
	UTutorialManager::BroadcastTutorialEvent(this, FGameplayTag::RequestGameplayTag("Tutorial.SpellBar.SpellAdded"), Message);
	return true;
}

bool USpellBarComponent::RemoveItemById_Implementation(FGuid ItemId)
{
	for (auto It = SpellSlots.CreateIterator(); It; ++It)
	{
		if (It.Value().ItemId == ItemId)
		{
			int32 SlotIndex = It.Key();
			RemoveAbilityFromOwner(SlotIndex);
			return true;
		}
		for (const auto& mod : It.Value().RuntimeData->Modifiers)
		{
			if (mod.ItemId == ItemId)
			{
				RemoveModifier_Implementation(mod.ItemId, It.Value().ItemId);
				return true;
			}
		}
	}
	return false;
}

FItemInstance USpellBarComponent::GetItemById_Implementation(FGuid ItemId) const
{
	for (const auto& Pair : SpellSlots)
	{
		if (Pair.Value.ItemId == ItemId)
		{
			return Pair.Value;
		}
		for (const auto& mod : Pair.Value.RuntimeData->Modifiers)
		{
			if (mod.ItemId == ItemId) return mod;
		}
	}
	return FItemInstance();
}

bool USpellBarComponent::HasItem_Implementation(FGuid ItemId) const
{
	for (const auto& Pair : SpellSlots)
	{
		if (Pair.Value.ItemId == ItemId)
		{
			return true;
		}
		for (const auto& mod : Pair.Value.RuntimeData->Modifiers)
		{
			if (mod.ItemId == ItemId) return true;
		}
	}
	return false;
}


bool USpellBarComponent::DropItemFromContainer_Implementation(FGuid ID)
{
	return IInventoryContainer::DropItemFromContainer_Implementation(ID);
}

bool USpellBarComponent::CanAcceptModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID) const
{
	for (auto& Pair : SpellSlots)
	{
		if (Pair.Value.ItemId == SpellID)
		{
			return Pair.Value.RuntimeData->CanAcceptModifier(Modifier);
		}
	}
	return false;
}

bool USpellBarComponent::AddModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID)
{
	for (auto& Pair : SpellSlots)
	{
		if (Pair.Value.ItemId == SpellID)
		{
			if (!Pair.Value.RuntimeData->AddModifier(Modifier))
				return false;
			
			OnSpellSlotChanged.Broadcast(Pair.Key, Pair.Value);

			FTutorialEventMessage Message;
			Message.Item = Modifier.Data;
			Message.Instigator = GetOwner();
			Message.SlotIndex = Pair.Key;
			UTutorialManager::BroadcastTutorialEvent(this, FGameplayTag::RequestGameplayTag("Tutorial.SpellBar.ModifierAdded"), Message);
			return true;
		}
	}
	return false;
}



bool USpellBarComponent::RemoveModifier_Implementation(FGuid ModifierId, FGuid SpellID)
{
	for (auto& Pair : SpellSlots)
	{
		if (Pair.Value.ItemId == SpellID)
		{
			Pair.Value.RuntimeData->RemoveModifierById(ModifierId);
			OnSpellSlotChanged.Broadcast(Pair.Key, Pair.Value);
			return true;
		}
	}
	return false;
}

void USpellBarComponent::ReadFromSaveGame_Implementation(URunSaveGame* SaveGame)
{
	if (!SaveGame) return;
	USaveManagerSubsystem* SaveManager = GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>();
	if (!SaveManager) return;
	SpellSlots.Empty();

	for (const auto& SlotData : SaveGame->SpellBarData)
	{
		FItemInstance Spell = UItemUtils::CreateSpellBarItemFromSave(
			this,
			SlotData.Spell.SpellTag,
			SlotData.Spell.ModifiersTags);
		if (Spell.IsValid())
		{
			AddOrReplaceAbility(SlotData.SpellSlot, Spell);
		}
	}
}

void USpellBarComponent::WriteToSaveGame_Implementation(URunSaveGame* SaveGame)
{
	if (!SaveGame) return;
	SaveGame->SpellBarData.Empty();
	for (const auto& Pair : SpellSlots)
	{
		FSpellLibrarySaveData SpellSaveData;
		FSpellBarSaveData SaveData;
		SpellSaveData.SpellTag = Pair.Value.Data->GetItemTag();
		if (Pair.Value.RuntimeData)
		{
			SpellSaveData.ModifiersTags = Pair.Value.RuntimeData->GetModTags();
		}

		SaveData.Spell = SpellSaveData;
		SaveData.SpellSlot = Pair.Key;
		SaveGame->SpellBarData.Add(SaveData);
	}
	
}

void USpellBarComponent::AddDebugSpell(USpellDefinition* spell, int32 index)
{
	FItemInstance NewItem;
	NewItem.ItemId = FGuid::NewGuid();
	NewItem.Data = spell;

	NewItem.RuntimeData = NewObject<USpellRuntimeData>(this);
	auto* SpellDef = Cast<USpellDefinition>(NewItem.Data);
	NewItem.RuntimeData->InitializeFromDefinition(SpellDef);
	AddAbilityToOwner(index, NewItem);
}













