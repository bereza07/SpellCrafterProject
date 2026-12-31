#pragma once
#include "CoreMinimal.h"
#include "FItemInstance.generated.h"

class USpellBaseDataAsset;
class USpellRuntimeData;




USTRUCT(BlueprintType)
struct FItemInstance
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FGuid ItemId;

	UPROPERTY(BlueprintReadWrite)
	USpellBaseDataAsset* Data = nullptr;

	UPROPERTY(BlueprintReadWrite)
	int32 Quantity = 1;

	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<USpellRuntimeData> RuntimeData;
	
	bool IsValid() const
	{
		return Data != nullptr && ItemId.IsValid();
	}

	bool operator==(const FItemInstance& Other) const
	{
		return ItemId == Other.ItemId;
	}
};
