// Fill out your copyright notice in the Description page of Project Settings.


#include "SaveManagerSubsystem.h"

#include "Engine/AssetManager.h"
#include "Kismet/GameplayStatics.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"

void USaveManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    LoadMetaData();
    BuildSpellRegistryAsync();
}

void USaveManagerSubsystem::Deinitialize()
{
    if (CurrentRunSave && ActiveSlotIndex >= 0)
    {
        SaveRun(ActiveSlotIndex);
    }

    Super::Deinitialize();
}

void USaveManagerSubsystem::RegisterSavable(TScriptInterface<ISavable> Savable)
{
    if (Savable && !SavableObjects.Contains(Savable))
    {
        SavableObjects.Add(Savable);
    }
}

void USaveManagerSubsystem::UnregisterSavable(TScriptInterface<ISavable> Savable)
{
    SavableObjects.Remove(Savable);
}

URunSaveGame* USaveManagerSubsystem::GetOrCreateCurrentRunSave()
{
    if (!CurrentRunSave)
    {
        CurrentRunSave = Cast<URunSaveGame>(UGameplayStatics::CreateSaveGameObject(URunSaveGame::StaticClass()));
        CurrentRunSave->SaveVersion = CurrentSaveVersion;
        CurrentRunSave->LastSaveTime = FDateTime::Now();
    }
    return CurrentRunSave;
}

bool USaveManagerSubsystem::DoesSaveExist(int32 SlotIndex) const
{
    return UGameplayStatics::DoesSaveGameExist(GetRunSaveSlotName(SlotIndex), 0);
}

URunSaveGame* USaveManagerSubsystem::GetSaveInfo(int32 SlotIndex) const
{
    if (!DoesSaveExist(SlotIndex)) return nullptr;
    
    return Cast<URunSaveGame>(
        UGameplayStatics::LoadGameFromSlot(GetRunSaveSlotName(SlotIndex), 0)
    );
}

TArray<int32> USaveManagerSubsystem::GetAvailableSlots() const
{
    TArray<int32> AvailableSlots;
    for (int32 i = 0; i < 10; ++i)
    {
        if (DoesSaveExist(i))
        {
            AvailableSlots.Add(i);
        }
    }
    return AvailableSlots;
}

bool USaveManagerSubsystem::CanContinue() const
{
    if (CurrentRunSave && ActiveSlotIndex >= 0)
    {
        return true;
    }
    
    return DoesSaveExist(0);
}

bool USaveManagerSubsystem::GetSaveSlotInfo(int32 SlotIndex, FSaveSlotInfo& OutInfo) const
{
    if (!MetaSave) return false;

    if (const FSaveSlotInfo* Info = MetaSave->SlotInfos.Find(SlotIndex))
    {
        OutInfo = *Info;
        return true;
    }
    return false;
}

void USaveManagerSubsystem::LoadMetaData()
{
    MetaSave = Cast<UMetaSaveGame>(
        UGameplayStatics::LoadGameFromSlot("MetaSave", 0)
    );

    if (MetaSave) ActiveSlotIndex = MetaSave->LastActiveSlot;
    
    else
    {
        MetaSave = Cast<UMetaSaveGame>(
            UGameplayStatics::CreateSaveGameObject(UMetaSaveGame::StaticClass())
        );
    }
}

void USaveManagerSubsystem::SaveMetaData()
{
    if (MetaSave)
    {
        UGameplayStatics::SaveGameToSlot(MetaSave, "MetaSave", 0);
    }
}

void USaveManagerSubsystem::StartNewGame()
{
    CurrentRunSave = Cast<URunSaveGame>(UGameplayStatics::CreateSaveGameObject(URunSaveGame::StaticClass()));
    CurrentRunSave->SaveVersion = CurrentSaveVersion;
    CurrentRunSave->LastSaveTime = FDateTime::Now();
    CurrentRunSave->InventoryData.Empty();
    // Add new ISavable Object clear's
    
    ActiveSlotIndex = -1;
    
    for (const auto& Savable : SavableObjects)
    {
        if (Savable.GetInterface() && Savable.GetObject() && IsValid(Savable.GetObject()))
        {
            Savable->Execute_ReadFromSaveGame(Savable.GetObject(), CurrentRunSave);
        }
    }
}

void USaveManagerSubsystem::RequestNewGame()
{
    PendingOperation = ESaveOperation::NewGame;
}

void USaveManagerSubsystem::RequestLoadGame(int32 SlotIndex)
{
    PendingOperation = ESaveOperation::LoadGame;
    PendingLoadSlot = SlotIndex;
}

void USaveManagerSubsystem::SaveRun(int32 SlotIndex)
{
    if (bIsSavingOrLoading)
    {
        UE_LOG(LogTemp, Warning, TEXT("Save/load already in progress"));
        return;
    }

    bIsSavingOrLoading = true;

    URunSaveGame* SaveGame = GetOrCreateCurrentRunSave();
    SaveGame->SaveVersion = CurrentSaveVersion;
    SaveGame->LastSaveTime = FDateTime::Now();
    
    for (const auto& Savable : SavableObjects)
    {
        if (Savable.GetInterface() && Savable.GetObject() && IsValid(Savable.GetObject()))
        {
            UE_LOG(LogTemp, Warning, TEXT("Saving object: %s"), *Savable.GetObject()->GetName());
            ISavable::Execute_WriteToSaveGame(Savable.GetObject(), SaveGame);
        }
    }
    
    if (UGameplayStatics::SaveGameToSlot(SaveGame, GetRunSaveSlotName(SlotIndex), 0))
    {
        ActiveSlotIndex = SlotIndex;
        
        if (MetaSave)
        {
            FSaveSlotInfo& Info = MetaSave->SlotInfos.FindOrAdd(SlotIndex);
            Info.SaveTime = FDateTime::Now();
            Info.MapName = GetWorld()->GetMapName();
            
            MetaSave->LastActiveSlot = SlotIndex;
            SaveMetaData();
        }
        UE_LOG(LogTemp, Log, TEXT("Run saved to slot %d"), SlotIndex);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to save run to slot %d"), SlotIndex);
    }

    bIsSavingOrLoading = false;
}

void USaveManagerSubsystem::LoadRun(int32 SlotIndex)
{
    if (bIsSavingOrLoading)
    {
        UE_LOG(LogTemp, Warning, TEXT("Save/load already in progress"));
        return;
    }

    bIsSavingOrLoading = true;

    URunSaveGame* Loaded = Cast<URunSaveGame>(
        UGameplayStatics::LoadGameFromSlot(GetRunSaveSlotName(SlotIndex), 0));

    if (!Loaded)
    {
        UE_LOG(LogTemp, Warning, TEXT("No save found in slot %d"), SlotIndex);
        bIsSavingOrLoading = false;
        return;
    }

    // Apply migrations if needed
    if (Loaded->SaveVersion < CurrentSaveVersion)
    {
        MigrateSaveGame(Loaded);
        Loaded->SaveVersion = CurrentSaveVersion;
    }

    CurrentRunSave = Loaded;
    ActiveSlotIndex = SlotIndex;
    
    for (const auto& Savable : SavableObjects)
    {
        if (Savable.GetObject() && IsValid(Savable.GetObject()))
        {
            UE_LOG(LogTemp, Warning, TEXT("Loading object: %s"), *Savable.GetObject()->GetName());
            ISavable::Execute_ReadFromSaveGame(Savable.GetObject(), CurrentRunSave);
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Run loaded from slot %d"), SlotIndex);
    bIsSavingOrLoading = false;
}

bool USaveManagerSubsystem::DeleteRun(int32 SlotIndex)
{
    if (MetaSave)
    {
        MetaSave->SlotInfos.Remove(SlotIndex);
        if (MetaSave->LastActiveSlot == SlotIndex)
        {
            MetaSave->LastActiveSlot = -1;
        }
        SaveMetaData();
    }
    
    if (UGameplayStatics::DoesSaveGameExist(GetRunSaveSlotName(SlotIndex), 0))
    {
        return UGameplayStatics::DeleteGameInSlot(GetRunSaveSlotName(SlotIndex), 0);
    }
    return false;
}

USpellBaseDataAsset* USaveManagerSubsystem::GetItemByTag(FGameplayTag Tag) const
{
    if (!Tag.IsValid()) return nullptr;

    const TSoftObjectPtr<USpellBaseDataAsset>* Found = SpellAssetRegistry.Find(Tag);
    if (Found && !Found->IsNull())
    {
        return Found->LoadSynchronous();
    }
    return nullptr;
}

void USaveManagerSubsystem::BuildSpellRegistryAsync()
{
    TArray<FPrimaryAssetId> AssetIdList;
    UAssetManager& AssetManager = UAssetManager::Get();
    AssetManager.GetPrimaryAssetIdList(FPrimaryAssetType(TEXT("SpellItem")), AssetIdList);
    
    FStreamableDelegate OnLoaded = FStreamableDelegate::CreateUObject(
        this,
        &USaveManagerSubsystem::OnSpellAssetsLoaded,
        AssetIdList
    );

    AssetManager.LoadPrimaryAssetsWithType(
        FPrimaryAssetType(TEXT("SpellItem")),
        TArray<FName>(),
        OnLoaded
    );
}

void USaveManagerSubsystem::OnSpellAssetsLoaded(TArray<FPrimaryAssetId> IdList)
{
    if (!IsInGameThread())
    {
        AsyncTask(ENamedThreads::GameThread, [this, IdList]()
        {
            OnSpellAssetsLoaded(IdList);
        });
        return;
    }

    SpellAssetRegistry.Reset();
    UAssetManager& AssetManager = UAssetManager::Get();

    for (const FPrimaryAssetId& Id : IdList)
    {
        UObject* Obj = AssetManager.GetPrimaryAssetObject(Id);
        if (USpellBaseDataAsset* SpellAsset = Cast<USpellBaseDataAsset>(Obj))
        {
            FGameplayTag Tag = SpellAsset->GetItemTag();
            if (Tag.IsValid())
            {
                SpellAssetRegistry.Add(Tag, TSoftObjectPtr<USpellBaseDataAsset>(SpellAsset));
            }
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Spell asset registry built with %d entries"), SpellAssetRegistry.Num());
}

void USaveManagerSubsystem::MigrateSaveGame(URunSaveGame* Save)
{
    /* Example
    if (Save->SaveVersion < 2)
    {
        for (auto& Slot : Save->SpellBarSlots)
        {
            for (auto& ModTag : Slot.Composition.ModifierTags)
            {
                if (ModTag == FGameplayTag::RequestGameplayTag(TEXT("Spell.Modifier.DeprecatedSpeed")))
                {
                    ModTag = FGameplayTag::RequestGameplayTag(TEXT("Spell.Modifier.Speed20"));
                }
            }
        }
        
        Save->InventoryItems.RemoveAll([](const FInventorySlotSaveData& Item)
        {
            return Item.ItemTag == FGameplayTag::RequestGameplayTag(TEXT("Spell.Modifier.RemovedItem"));
        });
        
        Save->SaveVersion = 2;
    }
    */
    // For others version same
}

FString USaveManagerSubsystem::GetRunSaveSlotName(int32 SlotIndex)
{
    return FString::Printf(TEXT("RunSave_%d"), SlotIndex);
}

void USaveManagerSubsystem::ApplyPendingOperation()
{
    if (PendingOperation == ESaveOperation::NewGame)
    {
        StartNewGame();
    }
    else if (PendingOperation == ESaveOperation::LoadGame)
    {
        LoadRun(PendingLoadSlot);
    }
    PendingOperation = ESaveOperation::None;
}


