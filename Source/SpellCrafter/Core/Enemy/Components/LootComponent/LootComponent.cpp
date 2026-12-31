// Fill out your copyright notice in the Description page of Project Settings.


#include "LootComponent.h"

#include "SpellCrafter/Core/GI_Subsystems/LootSystem/LootSubsystem.h"


ULootComponent::ULootComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

TArray<FItemInstance> ULootComponent::GenerateLoot()
{
	ULootSubsystem* LS = GetWorld()->GetGameInstance()->GetSubsystem<ULootSubsystem>();
	if (!LS)
	{
		UE_LOG(LogTemp, Error, TEXT("LootComponent: LootSubsystem not found!"));
		return TArray<FItemInstance>();
	}

	LastLootSeed = LS->GetCurrentSeed();

	TArray<FItemInstance> Loot = LS->GenerateLoot(
		LootTable,
		LootSourceId,
		EnemyTags,
		EnemyLevel,
		bIsBoss,
		MinDrops,
		MaxDrops
	);

	for (USpellBaseDataAsset* Item : GuaranteedLoot)
	{
		if (Item) Loot.Add(LS->CreateItem(Item));
	}

	UE_LOG(LogTemp, Log, TEXT("LootComponent: Generated %d items, Seed: %d"),
		Loot.Num(), LastLootSeed);

	return Loot;
}