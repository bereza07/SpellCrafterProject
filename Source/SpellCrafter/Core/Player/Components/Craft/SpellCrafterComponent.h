// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellLibrary/SpellLibraryDataAsset.h"
#include "SpellCrafter/Core/Player/Components/Interfaces/InventoryContainer.h"
#include "SpellCrafterComponent.generated.h"


UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent))
class SPELLCRAFTER_API USpellCrafterComponent : public UActorComponent, public IInventoryContainer
{
	GENERATED_BODY()

public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USpellLibraryDataAsset* SpellLibraryDataAsset;

	UPROPERTY(BlueprintReadOnly)
	TOptional<FItemInstance> ShapeSlot;

	UPROPERTY(BlueprintReadOnly)
	TOptional<FItemInstance> ElementSlot;

	UPROPERTY(BlueprintReadOnly)
	TOptional<FItemInstance> ResultSpell;

	UFUNCTION(BlueprintCallable)
	FItemInstance CraftSpell();

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSlotChanges, FItemInstance, item, int32, ChangedIndex);
	UPROPERTY(BlueprintAssignable, Category ="Events")
	FOnSlotChanges OnSlotChanged;
protected:


public:

	//Interfaces
	virtual bool CanAcceptItem_Implementation(const FItemInstance& Item, int32 TargetIndex = -1) const override;
	virtual bool AddSpellItem_Implementation(const FItemInstance& Item, int32 TargetIndex = -1) override;
	virtual bool RemoveItemById_Implementation(FGuid ItemId) override;
	virtual bool HasItem_Implementation(FGuid ItemId) const override;
	virtual FItemInstance GetItemById_Implementation(FGuid ItemId) const override;
	virtual bool DropItemFromContainer_Implementation(FGuid ItemId) override;
};
