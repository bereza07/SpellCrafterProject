// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "SpellCrafter/Core/TutorialManager/TutorialInfo.h"
#include "SpellCrafter/Core/TutorialManager/Struct/FTutorialEventMessage.h"
#include "TutorialCondition_EventCount.generated.h"

class USpellBaseDataAsset;
/**
 *
 */
UCLASS(EditInlineNew, Blueprintable, DisplayName = "Condition Event Count")
class SPELLCRAFTER_API UTutorialCondition_EventCount : public UTutorialCondition
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Condition", meta = (Categories = "Tutorial"))
	FGameplayTag Channel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Condition", meta = (ClampMin = 1))
	int32 RequiredCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Condition")
	TSubclassOf<USpellBaseDataAsset> ItemClass;

	virtual void Start_Implementation(UTutorialManager* TutorialMan) override;

	UPROPERTY()
	TObjectPtr<UTutorialManager> TutorialManager;

	virtual void BeginDestroy() override;

private:
	int32 Count = 0;

	FGameplayMessageListenerHandle ListenerHandle;

	void OnEventReceived(FGameplayTag InChannel, const FTutorialEventMessage& Message);

	void Complete();
};
