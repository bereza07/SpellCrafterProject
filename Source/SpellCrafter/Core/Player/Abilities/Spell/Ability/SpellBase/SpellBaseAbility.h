// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Ability/Base/BaseAbility.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeData.h"
#include "SpellBaseAbility.generated.h"

UCLASS()
class SPELLCRAFTER_API USpellBaseAbility : public UBaseAbility
{
	GENERATED_BODY()

	
protected:
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<USpellRuntimeData>  RuntimeData;

	UPROPERTY(BlueprintReadWrite, Category = "Spell")
	FSpellRuntimeCtx CastCtx;

	UPROPERTY(BlueprintReadWrite, Category = "Spell")
	TArray<FTransform> PendingSpawns;

	USpellBaseAbility();
	
	UFUNCTION(BlueprintCallable)
	USpellRuntimeData* ConvertSpecToData() const;

	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	UFUNCTION(BlueprintNativeEvent, Category = "Spell") // Calls all the effect hooks
	void StartCast();
	virtual void StartCast_Implementation();

	UFUNCTION(BlueprintCallable, Category = "Spell|Stages")
	void BeginCast();

	UFUNCTION(BlueprintCallable, Category = "Spell|Stages")
	void BeginCastAt(const FTransform& Origin);

	UFUNCTION(BlueprintCallable, Category = "Spell|Stages")
	void RunOnActivate();

	// Hooks that build the spawn pattern (object count)
	UFUNCTION(BlueprintCallable, Category = "Spell|Stages")
	void BuildSpawns();

	// Hooks that modify the spawn transforms
	UFUNCTION(BlueprintCallable, Category = "Spell|Stages")
	void RunOnModifySpawns();

	// Spawns InstanceCount actors with default values
	UFUNCTION(BlueprintCallable, Category = "Spell|Stages")
	TArray<ABaseSpawnableShape*> SpawnShapes();

	UFUNCTION(BlueprintCallable, Category = "Spell|Stages")
	void RunOnAfterCast();

	UFUNCTION(BlueprintNativeEvent, Category = "Spell|Stages")
	ABaseSpawnableShape* SpawnOne(const FTransform& SpawnTM);
	virtual ABaseSpawnableShape* SpawnOne_Implementation(const FTransform& SpawnTM);

	UFUNCTION(BlueprintCallable, Category = "Spell")
	virtual void FinishCast();
	
	UFUNCTION(BlueprintNativeEvent, Category = "Spell")
	TArray<FTransform> BuildSpawnTransforms(const FTransform& Origin, int32 Count, float SpreadDeg) const;
	virtual TArray<FTransform> BuildSpawnTransforms_Implementation(const FTransform& Origin, int32 Count, float SpreadDeg) const;

	UFUNCTION(BlueprintNativeEvent, Category = "Spell")
	FTransform GetSpellOrigin() const;
	virtual FTransform GetSpellOrigin_Implementation() const;

public:
	UFUNCTION(BlueprintCallable, Category = "Spell")
	void RecastEcho(const FTransform& Origin, float PowerScale, int32 NewDepth);

	UPROPERTY(EditDefaultsOnly, Category = "Spell") float EchoDelay = 0.25f;
	FTimerHandle EchoTimer;

	UFUNCTION(BlueprintCallable, Category = "Spell")
	void ScheduleEcho(FTransform Origin, float PowerScale, int32 NewDepth);

	bool bEchoPending = false;
};
