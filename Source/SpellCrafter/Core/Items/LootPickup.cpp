// Fill out your copyright notice in the Description page of Project Settings.


#include "LootPickup.h"

#include "Components/SphereComponent.h"
#include "SpellCrafter/Core/Player/Components/Inventory/InventoryComponent.h"
#include "SpellCrafter/Core/Player/Interfaces/PlayerInterface.h"
#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"


ALootPickup::ALootPickup()
{
    PrimaryActorTick.bCanEverTick = false;

    InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
    RootComponent = InteractionSphere;
    InteractionSphere->SetSphereRadius(64.0f);
    InteractionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

    VFX = CreateDefaultSubobject<UNiagaraComponent>(TEXT("VFX"));
    VFX->SetupAttachment(RootComponent);
    VFX->SetAutoActivate(false);
}

void ALootPickup::BeginPlay()
{
    Super::BeginPlay();

    InteractionSphere->OnComponentBeginOverlap.AddDynamic(this, &ALootPickup::OnOverlap);

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &ALootPickup::EnablePickup, 1.0f, false);
}

void ALootPickup::EnablePickup()
{
    bCanBePickedUp = true;
}

void ALootPickup::SetLootData(const FItemInstance& Item)
{
    LootData = Item;
    
    if (!LootData.Data || !VFX) return;

    const EItemRarity ItemRarity = LootData.Data->SpellUIInfo.Rarity;

    if (TObjectPtr<UNiagaraSystem>* vfx = RarityVFX.Find(ItemRarity))
    {
        VFX->SetAsset(*vfx);
        VFX->Activate(true);
    }
}

void ALootPickup::OnPickedUp_Implementation(AActor* PickingCharacter)
{
    if (!PickingCharacter || !LootData.IsValid()) return;

    if (LootData.Data->IsA(USpellDefinition::StaticClass()))
    {
        USpellLibraryComponent* Inv = PickingCharacter->FindComponentByClass<USpellLibraryComponent>();
        if (!Inv) return;

        Inv->AddSpellItem_Implementation(LootData);
    }
    else
    {
        UInventoryComponent* Inv = PickingCharacter->FindComponentByClass<UInventoryComponent>();
        if (!Inv) return;
        
        Inv->AddSpellItem_Implementation(LootData);
    }

    // Notify the UI
    if (PickingCharacter->GetClass()->ImplementsInterface(UPlayerInterface::StaticClass()))
    {
        IPlayerInterface::Execute_PlayItemAddedNotify(PickingCharacter, LootData.Data);
    }

    FTutorialEventMessage Message;
    Message.Item = LootData.Data;
    Message.Instigator = PickingCharacter;
    UTutorialManager::BroadcastTutorialEvent(this, FGameplayTag::RequestGameplayTag("Tutorial.Items.Obtained"), Message);

    Destroy();
}

void ALootPickup::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                            UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (bCanBePickedUp)
    {
        OnPickedUp(OtherActor);
    }
}
