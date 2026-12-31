// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TutorialInfo.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Struct/FTutorialEventMessage.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TutorialManager.generated.h"

class STutorialHighlight;
class UWidget;
/**
 *
 */
UCLASS(BlueprintType)
class SPELLCRAFTER_API UTutorialManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category="Tutorial")
	void StartSequence(UTutorialSequence* Seq);

	UFUNCTION(BlueprintCallable, Category="Tutorial")
	void StopSequence();

	UFUNCTION(BlueprintCallable, Category="Tutorial")
	void SkipSequence(TSoftObjectPtr<UWorld> LevelToOpen);

	UFUNCTION(BlueprintCallable, Category="Tutorial")
	void GoToNextStep();

	UFUNCTION(BlueprintCallable, Category="Tutorial")
	void ExitCurrentStep();

	UFUNCTION(BlueprintPure, Category="Tutorial")
	FTutorialStep& GetCurrentStep() const;

	UFUNCTION(BlueprintPure, Category="Tutorial")
	bool IsSequenceActive() const { return CurrentSequence != nullptr; }

	UFUNCTION(BlueprintPure, Category="Tutorial")
	UGameplayMessageSubsystem* GetMessageSubsystem() const;

	UFUNCTION(BlueprintCallable, Category="Tutorial")
	void AllowStepTransition(bool Allow = true);

	UFUNCTION(BlueprintCallable, Category="Tutorial|Highlight")
	void HighlightWidgets(const TArray<FName>& WidgetNames);

	UFUNCTION(BlueprintCallable, Category="Tutorial|Highlight")
	void ClearHighlight();

	UFUNCTION(BlueprintCallable, Category="Tutorial", meta = (WorldContext = "WorldContextObject"))
	static void BroadcastTutorialEvent(const UObject* WorldContextObject, FGameplayTag Channel, const FTutorialEventMessage& Message);

	static UWidget* FindWidgetByName(UWorld* World, FName WidgetName);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSequenceFinished);
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnSequenceFinished OnSequenceFinished;

protected:
	UPROPERTY()
	UTutorialSequence* CurrentSequence;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	int32 CurrentStepIndex = -1;

	void EnterStep(int32 StepIndex);


	UPROPERTY()
	TObjectPtr<UGameplayMessageSubsystem> MessageSubsystem;

private:
	bool CanTransition = true;

	TSharedPtr<STutorialHighlight> HighlightOverlay;
};
