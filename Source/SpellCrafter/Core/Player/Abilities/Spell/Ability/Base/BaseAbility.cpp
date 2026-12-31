// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseAbility.h"

UBaseAbility::UBaseAbility()
{
	ActivationBlockedTags.AddTag(FGameplayTag::RequestGameplayTag("State.Dead"));
}

void UBaseAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnGiveAbility(ActorInfo, Spec);
	OnAbilityGiven();
}

