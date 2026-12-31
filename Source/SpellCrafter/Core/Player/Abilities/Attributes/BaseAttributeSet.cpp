// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseAttributeSet.h"
#include "GameplayEffectExtension.h"
#include "Chaos/Convex.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Struct/UIInfo/Enum/ESpellPurposes.h"
#include "SpellCrafter/Core/Player/FunctionLibrary/AbilitySystemHelper/AbilitySystemHelper.h"
#include "SpellCrafter/Core/Player/Interfaces/DamageReceiveInterface.h"


UBaseAttributeSet::UBaseAttributeSet()
{
	BlockReduction = 0.f;
}

bool UBaseAttributeSet::CanBlockDamage(const FGameplayEffectModCallbackData& Data) const
{
	AActor* TargetActor = GetOwningActor();
	if (!TargetActor)
	{
		return false;
	}
    
	UAbilitySystemComponent* TargetASC = GetOwningAbilitySystemComponent();
	if (!TargetASC)
	{
		return false;
	}
    
	FGameplayTag BlockTag = FGameplayTag::RequestGameplayTag("State.Combat.Blocking");
	bool bIsBlocking = TargetASC->HasMatchingGameplayTag(BlockTag);
	
    
	if (!bIsBlocking)
	{
		UE_LOG(LogTemp, Verbose, TEXT("Block check: target is not blocking"));
		return false;
	}
	
	AActor* SourceActor = Data.EffectSpec.GetContext().GetInstigator();
	if (!SourceActor)
	{
		UE_LOG(LogTemp, Warning, TEXT("Block check: instigator is null"));
		return false;
	}
	UE_LOG(LogTemp, Verbose, TEXT("Block check: blocking, testing arc"));
	return UAbilitySystemHelper::IsSourceInFrontOfTarget(TargetActor, SourceActor);
}

float UBaseAttributeSet::CalculateBlockedDamage(const FGameplayEffectModCallbackData& Data, float IncomingDamage) const
{
	float BlockReduce = GetBlockReduction(); 

	float FinalDamage = IncomingDamage * (1.0f - BlockReduce);
    
	return FinalDamage;
}

void UBaseAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UBaseAttributeSet, CurrentHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBaseAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBaseAttributeSet, CurrentMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UBaseAttributeSet, MaxMana, COND_None, REPNOTIFY_Always);
	
}



void UBaseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	if (Attribute == GetCurrentHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetCurrentManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
	else if (Attribute == GetCritChanceAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, 1.f);
	}
	else if (
		Attribute == GetSpellDamageMultAttribute() ||
		Attribute == GetCooldownMultAttribute() ||
		Attribute == GetManaCostMultAttribute() ||
		Attribute == GetCastSpeedMultAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
}

bool UBaseAttributeSet::PreGameplayEffectExecute(struct FGameplayEffectModCallbackData& Data)
{
	Super::PreGameplayEffectExecute(Data);
	
	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute())
	{
		float CurrentChange = Data.EvaluatedData.Magnitude;
		if (CurrentChange < 0.f)
		{
			if (CanBlockDamage(Data))
			{
				float BlockedDamage = CalculateBlockedDamage(Data, -CurrentChange);

				Data.EvaluatedData.Magnitude = -BlockedDamage;

				UE_LOG(LogTemp, Verbose, TEXT("Damage blocked: %.1f -> %.1f"),
					-CurrentChange, BlockedDamage);

				// TODO: play a block gameplay cue here for hit feedback.
				return true;
			}
		}
	}
	return true;
}

void UBaseAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetCurrentHealthAttribute() && Data.EvaluatedData.Magnitude <= 0.f)
	{
		AActor* owner = GetOwningActor();
		if (IDamageReceiveInterface* DamageInterface = Cast<IDamageReceiveInterface>(owner))
		{
			UE_LOG(LogTemp, Verbose, TEXT("Damage received; forwarding to IDamageReceiveInterface"));
			DamageInterface->OnDamageReceived(Data.EvaluatedData.Magnitude, Data.EffectSpec);
		}
		if (Data.EffectSpec.Def->GetAssetTags().HasTag(FGameplayTag::RequestGameplayTag("Effects.HitReaction")))
		{ 
			FGameplayTagContainer HitReactionTag;
			HitReactionTag.AddTag(FGameplayTag::RequestGameplayTag("Ability.HitReaction"));
			GetOwningAbilitySystemComponent()->TryActivateAbilitiesByTag(HitReactionTag);
		}

		if (GetCurrentHealth() <= 0.f)
		{
			FGameplayTagContainer DeathAbiltyTag;
			DeathAbiltyTag.AddTag(FGameplayTag::RequestGameplayTag("Ability.Death"));
			GetOwningAbilitySystemComponent()->TryActivateAbilitiesByTag(DeathAbiltyTag);
		}
	}
}

void UBaseAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);
	if (Attribute == GetCurrentHealthAttribute() && NewValue <= 0.f)
	{
		
	}
}

void UBaseAttributeSet::OnRep_CurrentHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBaseAttributeSet, CurrentHealth, OldValue);
}

void UBaseAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBaseAttributeSet, MaxHealth, OldValue);
}

void UBaseAttributeSet::OnRep_CurrentMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBaseAttributeSet, CurrentMana, OldValue);
}

void UBaseAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldValue)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UBaseAttributeSet, MaxMana, OldValue);
}


