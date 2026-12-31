// Fill out your copyright notice in the Description page of Project Settings.


#include "LootSubsystem.h"

#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Base/SpellBaseDataAsset.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/Data/SpellDefinition/SpellDefinition.h"
#include "SpellCrafter/Core/Player/Abilities/Spell/RuntimeSpellStatsInfo/SpellRuntimeData.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Loot/LootTable/LootTableEntry.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"


void ULootSubsystem::SetSeed(int32 Seed)
{
    RunSeed = Seed;
    UE_LOG(LogTemp, Log, TEXT("LootSubsystem: Run seed set to %d"), Seed);
}



bool ULootSubsystem::RollWeight(FRandomStream& Stream, float Weight, float TotalWeight)
{
    if (Weight <= 0.0f) return false;
    if (Weight >= TotalWeight) return true;

    const float Roll = Stream.FRandRange(0.0f, TotalWeight);
    return Roll <= Weight;
}

int32 ULootSubsystem::RandomQuantity(FRandomStream& Stream, FIntPoint Range)
{
    if (Range.X >= Range.Y) return Range.X;
    return Stream.RandRange(Range.X, Range.Y);
}

FItemInstance ULootSubsystem::CreateItem(USpellBaseDataAsset* Data, int32 Quantity)
{
	FItemInstance Item;
	Item.ItemId = FGuid::NewGuid();
	Item.Data = Data;
	Item.Quantity = Quantity;
	
	if (USpellDefinition* SpellInfo = Cast<USpellDefinition>(Data))
	{
	    TObjectPtr<USpellRuntimeData> SpellData = NewObject<USpellRuntimeData>();
	    SpellData->InitializeFromDefinition(SpellInfo);
	    Item.RuntimeData = SpellData;
	}
	return Item;
}

TArray<FItemInstance> ULootSubsystem::GenerateLoot(ULootTableAsset* LootTable, int32 LootSourceId,
    FGameplayTagContainer EnemyTags, int32 EnemyLevel, bool bIsBoss, int32 MinDrops, int32 MaxDrops)
{
    TArray<FItemInstance> Result;
    if (!LootTable)
    {
        UE_LOG(LogTemp, Error, TEXT("LootSubsystem::GenerateLoot - LootTable is null!"));
        return Result;
    }
    
    const int32 DerivedSeed = int32(HashCombine(uint32(RunSeed), uint32(LootSourceId)));
    FRandomStream Stream(DerivedSeed);

    // Step 1: guaranteed drops
    for (const FLootTableEntry& Entry : LootTable->BossGuaranteedDrops)
    {
        if (!Entry.Item) continue;
        const bool bTagMatch = Entry.RequiredTags.IsEmpty() || EnemyTags.HasAny(Entry.RequiredTags);
        const bool bLevelMatch = EnemyLevel >= Entry.MinLevel && EnemyLevel <= Entry.MaxLevel;
        if (bTagMatch && bLevelMatch)
            Result.Add(CreateItem(Entry.Item, RandomQuantity(Stream, Entry.QuantityRange)));
    }

    // Step 2: unique boss drops
    if (bIsBoss)
    {
        for (const FLootTableEntry& Entry : LootTable->BossUniqueDrops)
        {
            if (!Entry.Item) continue;
            const bool bTagMatch = Entry.RequiredTags.IsEmpty() || EnemyTags.HasAny(Entry.RequiredTags);
            const bool bLevelMatch = EnemyLevel >= Entry.MinLevel && EnemyLevel <= Entry.MaxLevel;
            if (bTagMatch && bLevelMatch && RollWeight(Stream, Entry.Weight, LootTable->TotalWeight))
                Result.Add(CreateItem(Entry.Item, RandomQuantity(Stream, Entry.QuantityRange)));
        }
    }

    // Step 3: filter global drops
    TArray<FLootTableEntry> ValidEntries;
    float EffectiveTotalWeight = 0.0f;
    for (const FLootTableEntry& Entry : LootTable->GlobalDrops)
    {
        if (!Entry.Item) continue;
        const bool bTagMatch = Entry.RequiredTags.IsEmpty() || EnemyTags.HasAny(Entry.RequiredTags);
        const bool bLevelMatch = EnemyLevel >= Entry.MinLevel && EnemyLevel <= Entry.MaxLevel;
        if (!bTagMatch || !bLevelMatch) continue;

        FLootTableEntry WeightedEntry = Entry;
        if (const float* RarityWeight = LootTable->RarityWeights.Find(Entry.Item->SpellUIInfo.Rarity))
            WeightedEntry.Weight *= *RarityWeight;

        EffectiveTotalWeight += WeightedEntry.Weight;
        ValidEntries.Add(WeightedEntry);
    }

    // Step 4: roll
    for (const FLootTableEntry& Entry : ValidEntries)
    {
        if (RollWeight(Stream, Entry.Weight, EffectiveTotalWeight))
            Result.Add(CreateItem(Entry.Item, RandomQuantity(Stream, Entry.QuantityRange)));
    }

    // Step 5: top up to the minimum
    while (Result.Num() < MinDrops && ValidEntries.Num() > 0)
    {
        float Ticket = Stream.FRandRange(0.0f, EffectiveTotalWeight);
        int32 Picked = ValidEntries.Num() - 1;
        for (int32 i = 0; i < ValidEntries.Num(); ++i)
        {
            Ticket -= ValidEntries[i].Weight;
            if (Ticket <= 0.0f) { Picked = i; break; }
        }

        const FLootTableEntry E = ValidEntries[Picked];
        Result.Add(CreateItem(E.Item, RandomQuantity(Stream, E.QuantityRange)));
        
        EffectiveTotalWeight -= E.Weight;
        ValidEntries.RemoveAt(Picked);
    }

    // Step 6: trim to the maximum
    if (Result.Num() > MaxDrops)
    {
        Result.Sort([](const FItemInstance& A, const FItemInstance& B) {
            if (!A.Data || !B.Data) return false;
            return static_cast<uint8>(A.Data->SpellUIInfo.Rarity) > static_cast<uint8>(B.Data->SpellUIInfo.Rarity);
        });
        Result.SetNum(MaxDrops);
    }

    return Result;
}

