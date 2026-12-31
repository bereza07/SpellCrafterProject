// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeTypes.h"
#include "UObject/Object.h"
#include "SpellEffect.generated.h"

UCLASS(Abstract, EditInlineNew, DefaultToInstanced, BlueprintType, Blueprintable)
class SPELLCRAFTER_API USpellEffect : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spell|Effect")
	EEffectPhase Phase = EEffectPhase::Additive;

	UFUNCTION(BlueprintNativeEvent, Category = "Spell|Effect")
	void ModifyStats(UPARAM(ref) FSpellComputeContext& Ctx, const FModifierStack& Stack);
	virtual void ModifyStats_Implementation(FSpellComputeContext& Ctx, const FModifierStack& Stack) {}

	UFUNCTION(BlueprintNativeEvent, Category = "Spell|Effect")
	FText Describe(const FModifierStack& Stack);
	virtual FText Describe_Implementation(const FModifierStack& Stack) { return FText::GetEmpty(); }

	// Called on ability activation, before any spawn.
	virtual void OnActivate(FSpellRuntimeCtx& R, const FModifierStack& S) const {}

	// May override the spawn pattern: spawn location, count, and so on.
	virtual void OnModifySpawns(FSpellRuntimeCtx& R, const FModifierStack& S, TArray<FTransform>& Spawns) const {}
	virtual void OnBeforeImpact(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Shape) const {}
	virtual void OnHit(FSpellRuntimeCtx& R, const FModifierStack& S, AActor* Target, const FVector& Loc) const {}
	virtual void OnAfterCast(FSpellRuntimeCtx& R, const FModifierStack& S) const {}
};
