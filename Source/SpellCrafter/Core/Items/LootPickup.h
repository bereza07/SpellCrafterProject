// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Actor.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Loot/Rarity/ItemRarity.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"
#include "LootPickup.generated.h"

UCLASS()
class SPELLCRAFTER_API ALootPickup : public AActor
{
	GENERATED_BODY()

public:
	ALootPickup();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* InteractionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UNiagaraComponent* VFX;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Loot")
	FItemInstance LootData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Loot")
	bool bCanBePickedUp = false;

	void EnablePickup();

	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
				   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
				   bool bFromSweep, const FHitResult& SweepResult);

public:
	UFUNCTION(BlueprintCallable, Category = "Loot")
	void SetLootData(const FItemInstance& Item);

	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Loot")
	FItemInstance GetLootData() const { return LootData; }

	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Loot")
	void OnPickedUp(AActor* PickingCharacter);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot|Visual")
	TMap<EItemRarity, TObjectPtr<UNiagaraSystem>> RarityVFX = {
		{EItemRarity::Common,    nullptr},
		{EItemRarity::Uncommon,  nullptr},
		{EItemRarity::Rare,      nullptr},
		{EItemRarity::Epic,      nullptr},
		{EItemRarity::Legendary, nullptr}
	};
};
