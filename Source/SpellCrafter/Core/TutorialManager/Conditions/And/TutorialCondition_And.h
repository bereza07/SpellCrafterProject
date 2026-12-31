// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/TutorialManager/TutorialInfo.h"
#include "TutorialCondition_And.generated.h"

/**
 * 
 */
UCLASS(EditInlineNew, Blueprintable, DisplayName = "Condition AND")
class SPELLCRAFTER_API UTutorialCondition_And : public UTutorialCondition
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Instanced, Category = "Conditions")
	TArray<TObjectPtr<UTutorialCondition>> Conditions;

	virtual void Start_Implementation(UTutorialManager* TutorialMan) override;

	UPROPERTY()
	TObjectPtr<UTutorialManager> TutorialManager;
private:
	
	int32 ConditionsCompleted = 0;
	int32 ValidConditionsCount = 0;

	UFUNCTION()
	void OnChildConditionComplete();

	void CheckAllComplete();
};
