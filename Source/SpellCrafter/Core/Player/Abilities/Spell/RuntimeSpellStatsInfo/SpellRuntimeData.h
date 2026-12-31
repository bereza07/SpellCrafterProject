// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Abilities/Attributes/BaseAttributeSet.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "UObject/Object.h"



#include "SpellRuntimeData.generated.h"

struct FItemInstance;
UCLASS(Blueprintable)
class SPELLCRAFTER_API USpellRuntimeData : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<USpellDefinition> BaseDefinition;

	// Runtime data holding the spell's computed stats
	UPROPERTY(BlueprintReadOnly)
	FSpellComputeContext Cached;
	
	// Active modifier effects
	UPROPERTY(BlueprintReadOnly)
	TArray<FActiveEffect> ActiveEffects;

	UPROPERTY(BlueprintReadWrite)
	TArray<FItemInstance> Modifiers;

	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	float GetTotalDamage() const { return Cached.FinalTotalDamage(); }
 
	/** Damage of a single instance (projectile/beam/zone), including the multiplier. */
	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	float GetPerHitDamage() const { return Cached.FinalPerInstanceDamage(); }
 
	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	float GetRange() const { return Cached.Range; }
 
	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	float GetSpeed() const { return Cached.Speed; }
 
	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	float GetRadius() const { return Cached.Radius; }
 
	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	int32 GetInstanceCount() const { return FMath::Max(1, Cached.InstanceCount); }
 
	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	float GetSpreadAngle() const { return Cached.SpreadAngle; }
	
	UFUNCTION(BlueprintPure, Category = "Spell|Stats")
	float GetScalar(FGameplayTag StatTag) const { return Cached.Scalars.FindRef(StatTag); }

	UFUNCTION(BlueprintCallable)
	void InitializeFromDefinition(USpellDefinition* Definition);

	UFUNCTION(BlueprintCallable)
	void CalculateWithAttributeSet(UBaseAttributeSet* OwnerSet);

	UFUNCTION(BlueprintCallable)
	void RecalculateStats();

	UFUNCTION(BlueprintCallable)
	bool CanAcceptModifier(const FItemInstance& Modifier) const;

	UFUNCTION(BlueprintCallable)
	bool AddModifier(const FItemInstance& Modifier);

	UFUNCTION(BlueprintCallable)
	bool RemoveModifierById(FGuid ModifierId);

	UFUNCTION(BlueprintCallable)
	USpellBaseDataAsset* GetBaseData() const;

	// Description strings for all modifiers, for the UI
	UFUNCTION(BlueprintCallable)
	TArray<FText> BuildModifierDescriptions();
	
	TArray<FGameplayTag> GetModTags() const;
	
	virtual void PostInitProperties() override;
};
