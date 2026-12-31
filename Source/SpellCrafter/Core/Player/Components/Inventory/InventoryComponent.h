// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Enum/EInventoryChangeType.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/Interfaces/Savable.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "SpellCrafter/Core/Player/Components/Interfaces/InventoryContainer.h"
#include "SpellCrafter/Core/Player/Components/SpellBar/Interface/SpellEditable.h"
#include "SpellCrafter/Core/Player/Components/SpellLibrary/SpellLibraryComponent.h"
#include "Struct/FItemInstance.h"
#include "InventoryComponent.generated.h"


UCLASS(Blueprintable)
class SPELLCRAFTER_API UInventoryComponent : public UActorComponent, public IInventoryContainer, public ISpellEditable, public ISavable
{
	GENERATED_BODY()

public:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	TArray<FItemInstance> OwnedParts;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	USpellLibraryComponent* CompletedSpells; // TO-DO: Remove unused
	

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Inventory")
	int SlotsPerRow = 6;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	TArray<FItemInstance> GetAllWithTag(FGameplayTag Tag);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddItem(USpellBaseDataAsset* Item);
	
	
	UFUNCTION(BlueprintCallable, Category="Inventory")
	void RemoveItemInSlot(int32 Index);

	UFUNCTION(BlueprintPure, Category="Transform")
	static FName TagsToRowName(FGameplayTag Element, FGameplayTag Shape);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DropItem(int32 Index);

	UFUNCTION(BlueprintPure, Category="Inventory")
	int getLengthOfInv() const { return OwnedParts.Num(); }




	// Interfaces
	// IInventoryContainer
	virtual bool CanAcceptItem_Implementation(const FItemInstance& Item, int32 TargetIndex) const override;
	virtual bool AddSpellItem_Implementation(const FItemInstance& Item, int32 TargetIndex = -1) override;
	
	virtual bool RemoveItemById_Implementation(FGuid ItemId) override;
	virtual FItemInstance GetItemById_Implementation(FGuid ItemId) const override;
	virtual bool HasItem_Implementation(FGuid ItemId) const override;

	virtual bool DropItemFromContainer_Implementation(FGuid ID) override;

	// ISpellEditable
	virtual bool CanAcceptModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID) const override;
	virtual bool AddModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID) override;
	virtual bool RemoveModifier_Implementation(FGuid ModifierId, FGuid SpellID) override;

	// ISavable
	virtual void WriteToSaveGame_Implementation(URunSaveGame* SaveGame) override;
	virtual void ReadFromSaveGame_Implementation(URunSaveGame* LoadSaveGame) override;


	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemSlotChanged, FGuid, ItemID, EInventoryChangeType, ChangeType);
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnItemSlotChanged OnItemSlotChanged;
};
