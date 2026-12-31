// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellCrafterGameMode.h"

#include "GI_Subsystems/LootSystem/LootSubsystem.h"
#include "GI_Subsystems/SaveSystem/SaveManagerSubsystem.h"

void ASpellCrafterGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	if (!bIsRandomSeed)
	{
		GetGameInstance()->GetSubsystem<ULootSubsystem>()->SetSeed(Seed);
	}
	else
	{
		int32 RandomSeed = FMath::Rand();
		GetGameInstance()->GetSubsystem<ULootSubsystem>()->SetSeed(RandomSeed);
	}

	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this]()
	{
		GetGameInstance()->GetSubsystem<USaveManagerSubsystem>()->ApplyPendingOperation();
	}, 0.1f, false);
	
}
