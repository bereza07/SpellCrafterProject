// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "SpellCrafterGameMode.generated.h"

/**
 * 
 */
UCLASS()
class SPELLCRAFTER_API ASpellCrafterGameMode : public AGameMode
{
	GENERATED_BODY()

	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere)
	int32 Seed = 123456;

	UPROPERTY(EditAnywhere)
	bool bIsRandomSeed = false;
};
