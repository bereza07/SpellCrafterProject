// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/Interfaces/Savable.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "SpellCrafter/Core/Player/Components/Interfaces/InventoryContainer.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"
#include "SpellCrafter/Core/SaveSystem/RunSave/RunSaveGame.h"
#include "SpellLibraryComponent.generated.h"

// SpellLibrary is completed spells inventory class

UCLASS(Blueprintable)
class SPELLCRAFTER_API USpellLibraryComponent : public UActorComponent, public IInventoryContainer, public ISavable
{
	GENERATED_BODY()


public:
	virtual void BeginPlay() override;

	// Completed spells inventory
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spells")
	TArray<FItemInstance> SpellInventory;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void AddItem(USpellDefinition* Item);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void RemoveItem(FItemInstance Item);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void RemoveItemInSlot(int32 Index);

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void DropItem(int32 Index);

	UFUNCTION(BlueprintPure, Category="Inventory")
	int32 getLenthOfInv() const { return SpellInventory.Num(); }

	UFUNCTION(BlueprintCallable, Category="Inventory")
	void SetItemInSlot(int32 Index, USpellDefinition* NewData);


	// Helpers
	FItemInstance CreateItemWithID(USpellDefinition* Item);

	

	UFUNCTION(BlueprintCallable, Category="Inventory")
	FItemInstance GetItemInSlot(int32 Index) const;

	//Interfaces
	virtual bool CanAcceptItem_Implementation(const FItemInstance& Item, int32 TargetIndex) const override;

	virtual bool AddSpellItem_Implementation(const FItemInstance& Item, int32 TargetIndex = -1) override;

	virtual bool RemoveItemById_Implementation(FGuid ItemId) override;
	virtual FItemInstance GetItemById_Implementation(FGuid ItemId) const override;
	virtual bool HasItem_Implementation(FGuid ItemId) const override;

	virtual bool DropItemFromContainer_Implementation(FGuid ID) override;

	// ISavable
	virtual void WriteToSaveGame_Implementation(URunSaveGame* SaveGame) override;
	virtual void ReadFromSaveGame_Implementation(URunSaveGame* LoadSaveGame) override;

	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnSpellLibraryChanged,
	FGuid, ItemId,
	EInventoryChangeType, ChangeType
	);
	
	UPROPERTY(BlueprintAssignable, Category="Events")
	FOnSpellLibraryChanged OnSpellLibraryChanged;

};
