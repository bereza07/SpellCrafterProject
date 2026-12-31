#pragma once
#include "FSaveSlotInfo.generated.h"

USTRUCT(BlueprintType)
struct FSaveSlotInfo
{
	GENERATED_BODY()
public:
	UPROPERTY()
	FDateTime SaveTime;

	UPROPERTY()
	FString MapName;
};
