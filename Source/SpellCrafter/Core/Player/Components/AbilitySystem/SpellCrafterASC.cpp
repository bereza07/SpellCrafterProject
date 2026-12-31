// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellCrafterASC.h"
#include "Engine/AssetManager.h"          
#include "Engine/StreamableManager.h" 
#include "SpellCrafter/Core/GI_Subsystems/SaveSystem/SaveManagerSubsystem.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Ability/Base/BaseAbility.h"
#include "Struct/AbilitySystemSaveData/FAbilitySystemSaveData.h"


// Called when the game starts
void USpellCrafterASC::BeginPlay()
{
	Super::BeginPlay();
	GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>()->RegisterSavable(this);
}


void USpellCrafterASC::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);

	if (UBaseAbility* BaseAbility = Cast<UBaseAbility>(AbilitySpec.Ability))
	{
		if (BaseAbility->bActivateOnGive) TryActivateAbility(AbilitySpec.Handle);
	}
}

void USpellCrafterASC::OnTagUpdated(const FGameplayTag& Tag, bool TagExists)
{
	Super::OnTagUpdated(Tag, TagExists);
	OnAnyGameplayTagChange.Broadcast(Tag, TagExists);
}

FGameplayAbilitySpec* USpellCrafterASC::FindAbilitySpecByTag(FGameplayTag Tag)
{
    if (!Tag.IsValid()) return nullptr;

    for (FGameplayAbilitySpec& Spec : GetActivatableAbilities())
    {
        if (Spec.Ability && Spec.Ability->GetAssetTags().HasTag(Tag))
        {
            return &Spec;
        }
    }

    return nullptr;
}





void USpellCrafterASC::ReadFromSaveGame_Implementation(URunSaveGame* SaveGame)
{
	if (!SaveGame) return;
	// USaveManagerSubsystem* SaveManager = GetWorld()->GetGameInstance()->GetSubsystem<USaveManagerSubsystem>();
	// if (!SaveManager) return;
	for (const TPair<FGameplayAttribute, float>& Atr : SaveGame->ASCData.Attributes)
	{
		FGameplayAttribute Attribute = Atr.Key;
		float Value = Atr.Value;
		ApplyModToAttribute(Attribute, EGameplayModOp::Override, Value);
	}
}

void USpellCrafterASC::WriteToSaveGame_Implementation(URunSaveGame* SaveGame)
{
	if (!SaveGame) return;
	SaveGame->ASCData.Attributes.Empty();
	TArray<FGameplayAttribute> Attributes;
	GetAllAttributes(Attributes);
	for (const auto& Attribute : Attributes)
	{
		bool bFound = false;
		float Val = GetGameplayAttributeValue(Attribute, bFound);
		if (bFound)
		{
			SaveGame->ASCData.Attributes.Add(Attribute, Val);
		}
	}
}