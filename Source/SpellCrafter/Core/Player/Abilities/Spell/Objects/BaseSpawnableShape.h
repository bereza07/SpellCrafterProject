// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Ability/SpellBase/SpellBaseAbility.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "BaseSpawnableShape.generated.h"

UCLASS()
class SPELLCRAFTER_API ABaseSpawnableShape : public AActor
{
	GENERATED_BODY()

public:
	ABaseSpawnableShape();

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent)
	void OnShapeBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult);
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Collision")
	USphereComponent* SphereCollision;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="VFX")
	UNiagaraComponent* VFXComponent;

	UPROPERTY(BlueprintReadWrite, Category = "Spell")
	FSpellRuntimeCtx ImpactCtx;
public:
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpellData", meta = (ExposeOnSpawn = "true"))
	TObjectPtr<USpellRuntimeData> SpellData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpellData", meta = (ExposeOnSpawn = "true"))
	TObjectPtr<AActor> Caster;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpellData", meta = (ExposeOnSpawn = "true"))
	float PerHitDamage = 0.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SpellData")
	FGameplayTag DamageMagnitudeTag;

	/** How many targets have already been hit (used by the pierce logic). */
	UPROPERTY(BlueprintReadWrite, Category = "SpellData")
	int32 HitCount = 0;

	/** Initialisation when spawned by the ability. */
	UFUNCTION(BlueprintCallable, Category = "SpellData")
	void InitFromRuntime(float InPerHitDamage);

	UFUNCTION(BlueprintCallable, Category = "SpellData")
	void InitRuntimeCtx(FSpellRuntimeCtx Ctx);

	UFUNCTION(BlueprintCallable)
	void HandleImpact(const TArray<AActor*>& Targets, const TArray<FVector>& HitLocations);


	UFUNCTION(BlueprintCallable)
	void ApplyDamageToTarget(AActor* Target, float Damage, FGameplayTag MagnitudeTag, TSubclassOf<UGameplayEffect> DamageEffect, FVector HitLocation);

	UFUNCTION(BlueprintCallable, Category = "Spell|Impact")
	void BeginImpact();

	UFUNCTION(BlueprintCallable, Category = "Spell|Impact")
	void RunOnBeforeImpact();
	
	UFUNCTION(BlueprintNativeEvent, Category = "Spell|Impact")
	float GetDamageFalloff(int32 IndexInList);
	virtual float GetDamageFalloff_Implementation(int32 IndexInList);
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Spell|Impact")
	void ApplyToTarget(AActor* Target, FVector HitLocation, int32 IndexInList);
	virtual void ApplyToTarget_Implementation(AActor* Target, FVector HitLocation, int32 IndexInList);
	
	UFUNCTION(BlueprintNativeEvent, Category = "Spell|Impact")
	void FinishImpact();
	virtual void FinishImpact_Implementation();
};
