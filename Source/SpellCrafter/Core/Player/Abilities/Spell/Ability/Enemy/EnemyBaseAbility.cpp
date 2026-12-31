// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBaseAbility.h"

UEnemyBaseAbility::UEnemyBaseAbility()
{
	ActivationOwnedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.State.Active")));
	FGameplayTagContainer AssetTags;
	AssetTags.AddTag(FGameplayTag::RequestGameplayTag(FName("AI.Ability")));
	SetAssetTags(AssetTags);
	BlockAbilitiesWithTag = FGameplayTagContainer(FGameplayTag::RequestGameplayTag(FName("Ability")));
}
