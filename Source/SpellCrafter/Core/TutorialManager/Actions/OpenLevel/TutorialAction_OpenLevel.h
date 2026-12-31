// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/TutorialManager/TutorialInfo.h"
#include "TutorialAction_OpenLevel.generated.h"

/**
 *
 */
UCLASS(EditInlineNew, Blueprintable, DisplayName = "Action Open Level")
class SPELLCRAFTER_API UTutorialAction_OpenLevel : public UTutorialAction
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Action")
	TSoftObjectPtr<UWorld> Level;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Action")
	FString Options;

	virtual void Execute_Implementation(UTutorialManager* TutorialMan) override;
};
