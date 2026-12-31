#pragma once
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"
#include "InventoryContainer.generated.h"



UINTERFACE(Blueprintable)
class UInventoryContainer: public UInterface
{
	GENERATED_BODY()
	
};

class SPELLCRAFTER_API IInventoryContainer
{
	GENERATED_BODY()

public:

	// === Query ===
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	bool HasItem(FGuid ItemId) const;
	

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	FItemInstance GetItemById(FGuid ItemId) const;

	// === Modify ===
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	bool RemoveItemById(FGuid ItemId);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	bool AddSpellItem(const FItemInstance& Item, int32 TargetIndex = -1);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	bool CanAcceptItem(const FItemInstance& Item, int32 TargetIndex = -1) const;

	// === Optional ===
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="Inventory")
	bool DropItemFromContainer(FGuid ItemId);
};
