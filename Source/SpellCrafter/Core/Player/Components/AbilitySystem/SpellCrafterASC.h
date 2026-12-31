// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/Interfaces/Savable.h"
#include "SpellCrafter/Core/Player/Abilities/Attributes/BaseAttributeSet.h"
#include "SpellCrafterASC.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SPELLCRAFTER_API USpellCrafterASC : public UAbilitySystemComponent, public ISavable
{
	GENERATED_BODY()

	public:
	virtual void BeginPlay() override;

	// ISavable
	virtual void ReadFromSaveGame_Implementation(URunSaveGame* SaveGame) override;
	virtual void WriteToSaveGame_Implementation(URunSaveGame* SaveGame) override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAnyGameplayTagChange, const FGameplayTag&, Tag, bool, TagExists);
	UPROPERTY(BlueprintAssignable, Category = "AbilitySystem")
	FOnAnyGameplayTagChange OnAnyGameplayTagChange;
	//Helpers
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Save|Restore")
	TSubclassOf<UGameplayEffect> RestoreAttributesGE;


	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	virtual void OnTagUpdated(const FGameplayTag& Tag, bool TagExists) override;
private:
	FGameplayAbilitySpec* FindAbilitySpecByTag(FGameplayTag Tag);
	
};

