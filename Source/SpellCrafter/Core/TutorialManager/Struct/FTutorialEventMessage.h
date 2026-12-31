#pragma once
#include "CoreMinimal.h"
#include "FTutorialEventMessage.generated.h"

class AActor;
class USpellBaseDataAsset;




USTRUCT(BlueprintType)
struct FTutorialEventMessage
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<USpellBaseDataAsset> Item;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<AActor> Instigator;

	UPROPERTY(BlueprintReadWrite)
	int32 SlotIndex = INDEX_NONE;
};
