// Fill out your copyright notice in the Description page of Project Settings.


#include "TutorialCondition_And.h"

#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"

void UTutorialCondition_And::Start_Implementation(UTutorialManager* TutorialMan)
{
	ConditionsCompleted = 0;
	ValidConditionsCount = 0;
	TutorialManager = TutorialMan;

	if (TutorialManager && !IsNested())
	{
		TutorialManager->AllowStepTransition(false);
	}

	for (UTutorialCondition* Cond : Conditions)
	{
		if (!Cond) continue;

		ValidConditionsCount++;

		Cond->OnConditionComplete.AddDynamic(this, &UTutorialCondition_And::OnChildConditionComplete);
		Cond->Start(TutorialMan);
	}
	
	if (ValidConditionsCount == 0)
	{
		CheckAllComplete();
	}
}

void UTutorialCondition_And::OnChildConditionComplete()
{
	ConditionsCompleted++;
	CheckAllComplete();
}

void UTutorialCondition_And::CheckAllComplete()
{
	if (ConditionsCompleted < ValidConditionsCount) return;
	
	for (UTutorialCondition* Cond : Conditions)
	{
		if (Cond)
		{
			Cond->OnConditionComplete.RemoveDynamic(this, &UTutorialCondition_And::OnChildConditionComplete);
		}
	}

	OnConditionComplete.Broadcast();
	if (IsNested() || !TutorialManager) return;

	TutorialManager->AllowStepTransition(true);
	TutorialManager->ExitCurrentStep();
}

