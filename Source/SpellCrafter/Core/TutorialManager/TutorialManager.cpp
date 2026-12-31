// Fill out your copyright notice in the Description page of Project Settings.


#include "TutorialManager.h"

#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Blueprint/WidgetTree.h"
#include "Engine/GameViewportClient.h"
#include "Kismet/GameplayStatics.h"
#include "UI/STutorialHighlight.h"

static FAutoConsoleCommandWithWorld DumpTutorialWidgetsCommand(
	TEXT("Tutorial.DumpWidgets"),
	TEXT("Prints names of widgets that are currently on screen"),
	FConsoleCommandWithWorldDelegate::CreateLambda([](UWorld* World)
	{
		TArray<UUserWidget*> Widgets;
		UWidgetBlueprintLibrary::GetAllWidgetsOfClass(World, Widgets, UUserWidget::StaticClass(), false);

		for (UUserWidget* UserWidget : Widgets)
		{
			if (!UserWidget || !UserWidget->WidgetTree || !STutorialHighlight::IsWidgetOnScreen(UserWidget)) continue;

			UE_LOG(LogTemp, Display, TEXT("[%s] %s"), *UserWidget->GetClass()->GetName(), *UserWidget->GetName());
			UserWidget->WidgetTree->ForEachWidget([](UWidget* Widget)
			{
				if (STutorialHighlight::IsWidgetOnScreen(Widget))
				{
					UE_LOG(LogTemp, Display, TEXT("    %s (%s)"), *Widget->GetName(), *Widget->GetClass()->GetName());
				}
			});
		}
	}));

void UTutorialManager::StartSequence(UTutorialSequence* Seq)
{
	if (!Seq) return;
	ClearHighlight();
	CurrentSequence = DuplicateObject<UTutorialSequence>(Seq, this);
	CurrentStepIndex = -1;
	CanTransition = true;
	GoToNextStep();
}

void UTutorialManager::StopSequence()
{
	if (!CurrentSequence) return;
	ClearHighlight();
	CurrentSequence = nullptr;
	CurrentStepIndex = -1;
	CanTransition = true;
	OnSequenceFinished.Broadcast();
}

void UTutorialManager::SkipSequence(TSoftObjectPtr<UWorld> LevelToOpen)
{
	UWorld* World = GetWorld();
	StopSequence();
	if (LevelToOpen.IsNull()) return;
	UGameplayStatics::OpenLevelBySoftObjectPtr(World, LevelToOpen);
}

void UTutorialManager::GoToNextStep()
{
	if (!CurrentSequence) return;
	int32 NextIndex = CurrentStepIndex + 1;
	if (!CurrentSequence->TutorialSteps.IsValidIndex(NextIndex))
	{
		StopSequence();
		return;
	}
	CurrentStepIndex = NextIndex;
	EnterStep(CurrentStepIndex);
}

FTutorialStep& UTutorialManager::GetCurrentStep() const
{
	return CurrentSequence->TutorialSteps[CurrentStepIndex];
}

UGameplayMessageSubsystem* UTutorialManager::GetMessageSubsystem() const
{
	return MessageSubsystem;
}

void UTutorialManager::AllowStepTransition(bool Allow)
{
	CanTransition = Allow;
}

void UTutorialManager::HighlightWidgets(const TArray<FName>& WidgetNames)
{
	ClearHighlight();
	if (!GEngine || !GEngine->GameViewport || WidgetNames.IsEmpty()) return;

	SAssignNew(HighlightOverlay, STutorialHighlight)
		.World(GetWorld())
		.TargetNames(WidgetNames);
	GEngine->GameViewport->AddViewportWidgetContent(HighlightOverlay.ToSharedRef(), 1000);
}

void UTutorialManager::ClearHighlight()
{
	if (!HighlightOverlay.IsValid()) return;
	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(HighlightOverlay.ToSharedRef());
	}
	HighlightOverlay.Reset();
}

void UTutorialManager::BroadcastTutorialEvent(const UObject* WorldContextObject, FGameplayTag Channel, const FTutorialEventMessage& Message)
{
	if (!Channel.IsValid() || !UGameplayMessageSubsystem::HasInstance(WorldContextObject)) return;
	UGameplayMessageSubsystem::Get(WorldContextObject).BroadcastMessage(Channel, Message);
}

UWidget* UTutorialManager::FindWidgetByName(UWorld* World, FName WidgetName)
{
	if (!World || WidgetName.IsNone()) return nullptr;

	TArray<UUserWidget*> Widgets;
	UWidgetBlueprintLibrary::GetAllWidgetsOfClass(World, Widgets, UUserWidget::StaticClass(), false);

	UWidget* Fallback = nullptr;
	for (UUserWidget* UserWidget : Widgets)
	{
		if (!UserWidget) continue;

		UWidget* Found = UserWidget->GetFName() == WidgetName ? UserWidget : nullptr;
		if (!Found && UserWidget->WidgetTree)
		{
			Found = UserWidget->WidgetTree->FindWidget(WidgetName);
		}
		if (!Found) continue;

		if (STutorialHighlight::IsWidgetOnScreen(Found)) return Found;
		if (!Fallback) Fallback = Found;
	}
	return Fallback;
}

void UTutorialManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	MessageSubsystem = &UGameplayMessageSubsystem::Get(this);
}

void UTutorialManager::Deinitialize()
{
	ClearHighlight();
	Super::Deinitialize();
}

void UTutorialManager::EnterStep(int32 StepIndex)
{
	if (!CurrentSequence || !CurrentSequence->TutorialSteps.IsValidIndex(StepIndex)) return;

	CanTransition = true;

	for (const auto& Action : GetCurrentStep().OnEnterAction)
	{
		if (Action) Action->Execute(this);
	}

	if (!CurrentSequence || CurrentStepIndex != StepIndex) return;
	if (!GetCurrentStep().TutorialCondition) return;

	if (GetCurrentStep().TutorialCondition->IsAlreadyDone())
	{
		ExitCurrentStep();
		return;
	}

	GetCurrentStep().TutorialCondition->Start(this);
}

void UTutorialManager::ExitCurrentStep()
{
	if (!CanTransition || !CurrentSequence) return;
	ClearHighlight();
	for (const auto& Action : GetCurrentStep().OnExitAction)
	{
		if (Action) Action->Execute(this);
	}
	if (!CurrentSequence) return;
	GoToNextStep();
}
