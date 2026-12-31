// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "Components/ActorComponent.h"
#include "Interface/SpellEditable.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/Interfaces/Savable.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeData.h"
#include "SpellCrafter/Core/Player/Components/Interfaces/InventoryContainer.h"
#include "SpellBarComponent.generated.h"

// Holds the player's usable spells in the spell bar slots.

class UAbilitySystemComponent;


UCLASS(Blueprintable)
class SPELLCRAFTER_API USpellBarComponent : public UActorComponent, public IInventoryContainer, public ISpellEditable, public ISavable
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	
private:
	UPROPERTY(BlueprintReadOnly, EditAnywhere, meta = (AllowPrivateAccess = true))
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spell bar")
	TMap<int32, FItemInstance> SpellSlots;

	UFUNCTION(BlueprintCallable, Category="Spell bar")
	USpellRuntimeData* GetSpellInfoInSlot(int32 SlotIndex) const;

	UFUNCTION(BlueprintCallable, Category="Spell bar")
	TSubclassOf<UGameplayAbility> GetAbilityInSlot(int32 SlotIndex) const;

	UFUNCTION(BlueprintCallable, Category="Spell bar/Functions")
	void RemoveAbilityFromOwner(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category="Spell bar/Functions")
	void AddOrReplaceAbility(int32 SlotIndex, const FItemInstance& SpellData);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnSpellSlotChanged,
	int32, SlotIndex,
	const FItemInstance&, Item
	);
	UPROPERTY(BlueprintAssignable)
	FOnSpellSlotChanged OnSpellSlotChanged;

private:
	
	UFUNCTION(Category="Spell bar/Functions")
	void AddAbilityToOwner (int32 SlotIndex, const FItemInstance& SpellData);

	UFUNCTION(Category="Spell bar/Functions")
	void ReplaceAbilityOfTheOwner(int32 SlotIndex, const FItemInstance& SpellData);

	UFUNCTION(Category="Spell bar/Functions")
	void GiveAbilityToOwner(int32 SlotIndex, USpellRuntimeData* SpellData);
	


	virtual bool CanAcceptItem_Implementation(
	const FItemInstance& Item,
	int32 TargetIndex
) const override;

	virtual bool AddSpellItem_Implementation(
		const FItemInstance& Item,
		int32 TargetIndex
	) override;

	virtual bool RemoveItemById_Implementation(FGuid ItemId) override;
	virtual FItemInstance GetItemById_Implementation(FGuid ItemId) const override;
	virtual bool HasItem_Implementation(FGuid ItemId) const override;

	virtual bool DropItemFromContainer_Implementation(FGuid ID) override;

	virtual bool CanAcceptModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID) const override;
	virtual bool AddModifier_Implementation(const FItemInstance& Modifier, FGuid SpellID) override;
	virtual bool RemoveModifier_Implementation(FGuid ModifierId, FGuid SpellID) override;

	virtual void ReadFromSaveGame_Implementation(URunSaveGame* SaveGame) override;
	virtual void WriteToSaveGame_Implementation(URunSaveGame* SaveGame) override;

public:
	UFUNCTION(BlueprintCallable, Category="Debug Tools")
	void AddDebugSpell(USpellDefinition* spell, int32 index);

};
