#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "CharacterStats.generated.h"

USTRUCT(BlueprintType)
struct FCharacterStats : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CurrentHealth = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MaxHealth = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CurrentMana = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MaxMana = 100.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float ManaRegen = 5.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float ManaRegenMult = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MoveSpeed = 5.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MoveSpeedMult = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) float SpellDamageMult = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CooldownMult = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float ManaCostMult = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CastSpeedMult = 1.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float OmniVamp = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CritChance = 0.05f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float CritDamage = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly) float PhysicalArmor = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float MagicRes = 50.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float FireRes = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float IceRes = 0.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly) float ElectricRes = 0.f;
};
