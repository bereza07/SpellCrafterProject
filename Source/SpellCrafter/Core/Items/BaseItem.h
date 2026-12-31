// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseItem.generated.h"

class USpellBaseDataAsset;

UCLASS()
class SPELLCRAFTER_API ABaseItem : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABaseItem();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Item")
	class USphereComponent* Collision;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Item")
	class UStaticMeshComponent* Mesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Pickup")
	USpellBaseDataAsset* SpellData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Pickup")
	bool bCanBePickedUp = false;

	void EnablePickup();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	

	UFUNCTION(BlueprintCallable, Category="Pickup")
	virtual void OnPickedUp(AActor* PickingCharacter);

	UFUNCTION(BlueprintCallable, Category="Stats")
	virtual void InitStats(USpellBaseDataAsset* Data);

};
