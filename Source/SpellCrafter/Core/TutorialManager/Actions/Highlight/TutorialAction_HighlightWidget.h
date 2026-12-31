// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/TutorialManager/TutorialInfo.h"
#include "TutorialAction_HighlightWidget.generated.h"

/**
 *
 */
UCLASS(EditInlineNew, Blueprintable, DisplayName = "Action Highlight Widget")
class SPELLCRAFTER_API UTutorialAction_HighlightWidget : public UTutorialAction
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Action")
	TArray<FName> WidgetNames;

	virtual void Execute_Implementation(UTutorialManager* TutorialMan) override;
};
