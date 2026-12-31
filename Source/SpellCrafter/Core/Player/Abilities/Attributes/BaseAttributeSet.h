// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "BaseAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API UBaseAttributeSet : public UAttributeSet
{
		GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="Health", ReplicatedUsing=OnRep_CurrentHealth)
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, CurrentHealth)

	UPROPERTY(BlueprintReadOnly, Category="Health", ReplicatedUsing=OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, MaxHealth)

	UPROPERTY(BlueprintReadOnly, Category="Mana", ReplicatedUsing=OnRep_CurrentMana)
	FGameplayAttributeData CurrentMana;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, CurrentMana)

	UPROPERTY(BlueprintReadOnly, Category="Mana", ReplicatedUsing=OnRep_MaxMana)
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, MaxMana)

	UPROPERTY(BlueprintReadOnly, Category="Mana")
	FGameplayAttributeData ManaRegen;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, ManaRegen)

	UPROPERTY(BlueprintReadOnly, Category="Mana")
	FGameplayAttributeData ManaRegenMult;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, ManaRegenMult)

	UPROPERTY(BlueprintReadOnly, Category="Movement")
	FGameplayAttributeData MoveSpeed;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, MoveSpeed)

	UPROPERTY(BlueprintReadOnly, Category="Movement")
	FGameplayAttributeData MoveSpeedMult;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, MoveSpeedMult)
	

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayAttributeData SpellDamageMult;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, SpellDamageMult)

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayAttributeData CooldownMult;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, CooldownMult)

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayAttributeData ManaCostMult;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, ManaCostMult)

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayAttributeData CastSpeedMult;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, CastSpeedMult)

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayAttributeData CritChance;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, CritChance)

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayAttributeData CritDamage;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, CritDamage)

	UPROPERTY(BlueprintReadOnly, Category="Combat")
	FGameplayAttributeData OmniVamp;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, OmniVamp)

	UPROPERTY(BlueprintReadOnly, Category="Defense")
	FGameplayAttributeData PhysicalArmor;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, PhysicalArmor)

	UPROPERTY(BlueprintReadOnly, Category="Defense")
	FGameplayAttributeData MagicRes;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, MagicRes)

	UPROPERTY(BlueprintReadOnly, Category="Defense")
	FGameplayAttributeData FireRes;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, FireRes)

	UPROPERTY(BlueprintReadOnly, Category="Defense")
	FGameplayAttributeData IceRes;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, IceRes)

	UPROPERTY(BlueprintReadOnly, Category="Defense")
	FGameplayAttributeData ElectricRes;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, ElectricRes)


	// Temp
	UPROPERTY(BlueprintReadOnly, Category="Defense")
	FGameplayAttributeData BlockReduction;
	ATTRIBUTE_ACCESSORS(UBaseAttributeSet, BlockReduction)


protected:
	/** Clamp values before change */
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual bool PreGameplayEffectExecute(struct FGameplayEffectModCallbackData& Data) override;
	
	/** React after GameplayEffect execution */
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	UFUNCTION() void OnRep_CurrentHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_CurrentMana(const FGameplayAttributeData& OldValue);
	UFUNCTION() void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

	UBaseAttributeSet();

	private:
	bool CanBlockDamage(const FGameplayEffectModCallbackData& Data) const;
	
	float CalculateBlockedDamage(const FGameplayEffectModCallbackData& Data, float IncomingDamage) const;
};
