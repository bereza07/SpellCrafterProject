// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "SpellCrafter/Core/Player/Abilities/Attributes/BaseAttributeSet.h"
#include "SpellCrafter/Core/Player/Interfaces/DamageReceiveInterface.h"
#include "SpellCrafter/Test/Inventory/Preset/InventoryPreset.h"
#include "GameplayEffectTypes.h"
#include "BaseCharacter.generated.h"



class UInputAction;
class UInventoryComponent;
struct FGameplayEffectSpec;

UCLASS(abstract)
class SPELLCRAFTER_API ABaseCharacter : public ACharacter, public IAbilitySystemInterface, public IDamageReceiveInterface
{
	GENERATED_BODY()

public:
	ABaseCharacter();

	// GAS interface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	// === Getters ===
	UFUNCTION(BlueprintCallable, Category="Attributes")
	float GetHealth() const;

	UFUNCTION(BlueprintCallable, Category="Attributes")
	float GetMana() const;
	

	UFUNCTION(BlueprintCallable, Category="Attributes")
	float GetMaxHealth() const;

	UFUNCTION(BlueprintCallable, Category="Attributes")
	float GetMaxMana() const;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damage")
	void OnDamageReceived(float FinalDamage, const FGameplayEffectSpec& EffectSpec);

protected:
	virtual UAbilitySystemComponent* CreateAbilitySystemComponent();
	
	// GAS
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS", meta=(AllowPrivateAccess="true"))
	UAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY()
	UBaseAttributeSet* AttributeSet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Attributes")
	UDataTable* CharacterStatsTable;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Attributes")
	FName CharacterClassRowName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Attributes")
	TSubclassOf<class UGameplayEffect> DefaultInitEffect;

	void BindAttributeDelegates();

	
	void OnMoveSpeedChanged(const FOnAttributeChangeData& OnAttributeChangeData);
	// Hooks
	virtual void BeginPlay() override;
	virtual void InitStats();

	// Attribute callbacks
	UFUNCTION(BlueprintImplementableEvent, Category="Attribute")
	void OnHealthChanged(float DeltaValue, const FGameplayTagContainer& EventTags);

	UFUNCTION(BlueprintImplementableEvent, Category="Attribute")
	void OnManaChanged(float DeltaValue, const FGameplayTagContainer& EventTags);
	
	virtual void OnDeathTagChanged(const FGameplayTag CallbackTag, int32 NewCount);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category="State")
	void HandleDeath();

	UPROPERTY(BlueprintReadWrite, Category = "Death")
	FVector LastHitLocation;
    
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Death")
	float ImpulsePower = 60000.f;
    
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Death")
	float ImpulseUpPower = 20000.f;
private:
	void HandleHealthChanged(const FOnAttributeChangeData& Data);
	void HandleManaChanged(const FOnAttributeChangeData& Data);


	
	
};
