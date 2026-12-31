// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseItem.h"

#include "Components/SphereComponent.h"
#include "SpellCrafter/Core/Player/Characters/Base/BaseCharacter.h"
#include "SpellCrafter/Core/Player/Components/Inventory/InventoryComponent.h"
#include "SpellCrafter/Core/Player/Interfaces/PlayerInterface.h"


// Sets default values
ABaseItem::ABaseItem()
{
	PrimaryActorTick.bCanEverTick = false;
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->SetupAttachment(RootComponent);
	Collision->SetSphereRadius(50.f);
	Collision->SetCollisionProfileName("OverlapAllDynamic");
	

}

// Called when the game starts or when spawned
void ABaseItem::BeginPlay()
{
	Super::BeginPlay();
	FTimerHandle TimerHandle;
	//CD for pickuping item on respawn
	GetWorldTimerManager().SetTimer(TimerHandle, this, &ABaseItem::EnablePickup, 1.0f, false);
}

void ABaseItem::EnablePickup()
{
	bCanBePickedUp = true;
}

// Called every frame
void ABaseItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABaseItem::OnPickedUp(AActor*  PickingCharacter)
{
	if (!PickingCharacter) return;
	if (!bCanBePickedUp) return;

	if (auto* Inv = PickingCharacter->FindComponentByClass<UInventoryComponent>())
	{
		Inv->AddItem(SpellData);
		if (PickingCharacter->GetClass()->ImplementsInterface(UPlayerInterface::StaticClass()))
		{
			IPlayerInterface::Execute_PlayItemAddedNotify(PickingCharacter, SpellData);
		}
	}

	Destroy();
}

void ABaseItem::InitStats(USpellBaseDataAsset* Data)
{
	if (!Data) return;
	SpellData = Data;
}

