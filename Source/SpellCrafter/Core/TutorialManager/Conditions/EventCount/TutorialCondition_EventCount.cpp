// Fill out your copyright notice in the Description page of Project Settings.


#include "TutorialCondition_EventCount.h"

#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"

void UTutorialCondition_EventCount::Start_Implementation(UTutorialManager* TutorialMan)
{
	TutorialManager = TutorialMan;
	Count = 0;

	if (!TutorialManager || !TutorialManager->GetMessageSubsystem() || !Channel.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("TutorialCondition_EventCount: invalid setup in %s"), *GetName());
		return;
	}

	if (!IsNested())
	{
		TutorialManager->AllowStepTransition(false);
	}

	ListenerHandle.Unregister();
	ListenerHandle = TutorialManager->GetMessageSubsystem()->RegisterListener<FTutorialEventMessage>(
		Channel, this, &UTutorialCondition_EventCount::OnEventReceived);
}

void UTutorialCondition_EventCount::BeginDestroy()
{
	ListenerHandle.Unregister();
	Super::BeginDestroy();
}

void UTutorialCondition_EventCount::OnEventReceived(FGameplayTag InChannel, const FTutorialEventMessage& Message)
{
	if (ItemClass && (!Message.Item || !Message.Item->IsA(ItemClass))) return;

	Count++;
	if (Count >= RequiredCount)
	{
		Complete();
	}
}

void UTutorialCondition_EventCount::Complete()
{
	ListenerHandle.Unregister();
	OnConditionComplete.Broadcast();

	if (IsNested() || !TutorialManager) return;

	TutorialManager->AllowStepTransition(true);
	TutorialManager->ExitCurrentStep();
}
