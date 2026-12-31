// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "TutorialInfo.generated.h"

class UTutorialManager;
/**
 *
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnConditionComplete);

UCLASS(EditInlineNew, Blueprintable, Abstract, HideCategories = ("Internal"))
class SPELLCRAFTER_API UTutorialCondition : public UObject
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintNativeEvent)
	void Start(UTutorialManager* TutorialMan);
	virtual void Start_Implementation(UTutorialManager* TutorialMan) {}

	UFUNCTION(BlueprintNativeEvent)
	bool IsAlreadyDone() const;
	virtual bool IsAlreadyDone_Implementation() const { return false; }

	UFUNCTION(BlueprintPure)
	bool IsNested() const { return GetOuter() && GetOuter()->IsA<UTutorialCondition>(); }

	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnConditionComplete OnConditionComplete;
};



UCLASS(EditInlineNew, Blueprintable, Abstract, HideCategories = ("Internal"))
class SPELLCRAFTER_API UTutorialAction : public UObject
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintNativeEvent)
	void Execute(UTutorialManager* TutorialMan);
	virtual void Execute_Implementation(UTutorialManager* TutorialMan) {}
};

USTRUCT(BlueprintType)
struct FTutorialStep
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere) FName StepID;
	UPROPERTY(EditAnywhere) FText HintText;
	UPROPERTY(Instanced, EditAnywhere) TArray<UTutorialAction*> OnEnterAction;
	UPROPERTY(Instanced, EditAnywhere) UTutorialCondition* TutorialCondition = nullptr;
	UPROPERTY(Instanced, EditAnywhere) TArray<UTutorialAction*> OnExitAction;
};


UCLASS(BlueprintType) class UTutorialSequence : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere) TArray<FTutorialStep> TutorialSteps;
};

