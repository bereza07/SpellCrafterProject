// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interfaces/Savable.h"
#include "SpellCrafter/Core/SaveSystem/MetaSaveData/MetaSaveGame.h"
#include "SpellCrafter/Core/SaveSystem/RunSave/RunSaveGame.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SaveManagerSubsystem.generated.h"

class USpellBaseDataAsset;
enum class ESaveOperation : uint8
{
	None,
	NewGame,
	LoadGame
};

UCLASS()
class SPELLCRAFTER_API USaveManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Save Manager")
	void SaveRun(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "Save Manager")
	void LoadRun(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "Save Manager")
	bool DeleteRun(int32 SlotIndex);

	UFUNCTION(BlueprintPure, Category = "Save Manager")
	URunSaveGame* GetCurrentRunSave() const { return CurrentRunSave; }

	UFUNCTION(BlueprintCallable, Category = "Save Manager")
	void StartNewGame();

	UFUNCTION(BlueprintCallable, Category = "Save Manager")
	bool HasActiveSlotIndex() const { return ActiveSlotIndex != -1; }

	UFUNCTION(BlueprintCallable, Category = "Save Manager | UI")
	void RequestNewGame();

	UFUNCTION(BlueprintCallable, Category = "Save Manager | UI")
	void RequestLoadGame(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "Save Manager | GameMode")
	void ApplyPendingOperation();
	
	// Register/Unregister objects that implement ISavable
	void RegisterSavable(TScriptInterface<ISavable> Savable);
	void UnregisterSavable(TScriptInterface<ISavable> Savable);
	
	USpellBaseDataAsset* GetItemByTag(FGameplayTag Tag) const;

	// For UI
	URunSaveGame* GetOrCreateCurrentRunSave();
	UFUNCTION(BlueprintCallable, Category = "Save Manager | UI")
	const int32& GetActiveSlotIndex() const {return ActiveSlotIndex;};

	UFUNCTION(BlueprintPure, Category = "Save Manager | UI")
	bool DoesSaveExist(int32 SlotIndex) const;
    
	// Returns save meta-info without loading the full save
	UFUNCTION(BlueprintCallable, Category = "Save Manager | UI")
	URunSaveGame* GetSaveInfo(int32 SlotIndex) const;
    
	// Returns the available slot indices for the slot-selection UI
	UFUNCTION(BlueprintCallable, Category = "Save Manager | UI")
	TArray<int32> GetAvailableSlots() const;
    
	// Quick check: can the run be continued?
	UFUNCTION(BlueprintPure, Category = "Save Manager | UI")
	bool CanContinue() const;

	UFUNCTION(BlueprintCallable, Category = "Save Manager | UI")
	bool GetSaveSlotInfo(int32 SlotIndex, FSaveSlotInfo& OutInfo) const;
	
private:
	UPROPERTY()
	URunSaveGame* CurrentRunSave = nullptr;
	
	UPROPERTY()
	TMap<FGameplayTag, TSoftObjectPtr<USpellBaseDataAsset>> SpellAssetRegistry;

	void LoadMetaData();
	void SaveMetaData();

	int32 ActiveSlotIndex = -1; // -1 if new game, slot index when loaded

	static constexpr int32 CurrentSaveVersion = 1;

	bool bIsSavingOrLoading = false;
	
	UPROPERTY()
	TArray<TScriptInterface<ISavable>> SavableObjects;

	void BuildSpellRegistryAsync();
	void OnSpellAssetsLoaded(TArray<FPrimaryAssetId> IdList);
	
	void MigrateSaveGame(URunSaveGame* Save);
	
	static FString GetRunSaveSlotName(int32 SlotIndex);

	ESaveOperation PendingOperation = ESaveOperation::None;
	int32 PendingLoadSlot = -1;


	UPROPERTY()
	UMetaSaveGame* MetaSave;
};


