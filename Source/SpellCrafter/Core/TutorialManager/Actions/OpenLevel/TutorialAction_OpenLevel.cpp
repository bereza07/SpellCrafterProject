// Fill out your copyright notice in the Description page of Project Settings.


#include "TutorialAction_OpenLevel.h"

#include "Kismet/GameplayStatics.h"
#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"

void UTutorialAction_OpenLevel::Execute_Implementation(UTutorialManager* TutorialMan)
{
	if (!TutorialMan || Level.IsNull())
	{
		UE_LOG(LogTemp, Error, TEXT("TutorialAction_OpenLevel: level is not set in %s"), *GetName());
		return;
	}

	UWorld* World = TutorialMan->GetWorld();
	TutorialMan->StopSequence();
	UGameplayStatics::OpenLevelBySoftObjectPtr(World, Level, true, Options);
}
