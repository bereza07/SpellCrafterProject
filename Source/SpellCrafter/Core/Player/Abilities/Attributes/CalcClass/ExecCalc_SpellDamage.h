#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectExecutionCalculation.h"
#include "ExecCalc_SpellDamage.generated.h"

UCLASS()
class SPELLCRAFTER_API UExecCalc_SpellDamage : public UGameplayEffectExecutionCalculation
{
	GENERATED_BODY()
public:
	UExecCalc_SpellDamage();

	virtual void Execute_Implementation(
		const FGameplayEffectCustomExecutionParameters& ExecutionParams,
		FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Mitigation", meta = (ClampMin = "1.0"))
	float ArmorForHalfMitigation = 100.f;

	UPROPERTY(EditDefaultsOnly, Category = "Mitigation", meta = (ClampMin = "0.0", ClampMax = "0.99"))
	float MaxMitigation = 0.8f;
};