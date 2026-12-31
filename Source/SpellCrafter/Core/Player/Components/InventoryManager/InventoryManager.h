// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <Programs/UnrealBuildAccelerator/Core/Public/UbaBase.h>

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"
#include "InventoryManager.generated.h"


UCLASS(Blueprintable)
class SPELLCRAFTER_API UInventoryManager : public UActorComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	bool Transfer(UObject* FromContainer, UObject* ToContainer, FGuid ItemId, int32 TargetIndex);

	UFUNCTION(BlueprintCallable)
	bool DropItem(UObject* TargetContainer, FGuid ID);
	

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDragEventStarted, FGameplayTag, ItemTag);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FDragEventStarted DragEventStarted;


	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDragEventEnded);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FDragEventEnded DragEventEnded;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemClicked, FItemInstance, Item);
	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = "Events")
	FOnItemClicked OnItemClicked;
};
