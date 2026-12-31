// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellRuntimeData.h"

#include "SpellCrafter/Core/Player/Abilities/Spell/Data/Modifiers/SpellModifierDataAsset.h"
#include "SpellCrafter/Core/Player/Components/Inventory/Struct/FItemInstance.h"


namespace SpellStat
{
	static FGameplayTag Tag(const TCHAR* Name) { return FGameplayTag::RequestGameplayTag(FName(Name), false); }
	static FGameplayTag Damage()        { return Tag(TEXT("Spell.Stats.Damage")); }
	static FGameplayTag Range()         { return Tag(TEXT("Spell.Stats.Range")); }
	static FGameplayTag Speed()         { return Tag(TEXT("Spell.Stats.Speed")); }
	static FGameplayTag Radius()        { return Tag(TEXT("Spell.Stats.Radius")); }
	static FGameplayTag InstanceCount() { return Tag(TEXT("Spell.Stats.InstanceCount")); }
}

void USpellRuntimeData::InitializeFromDefinition(USpellDefinition* Definition)
{
	if (!Definition) return;
 
	BaseDefinition = Definition;
	Modifiers.Reset();
 
	for (USpellModifierDataAsset* ModDA : Definition->DefaultModifiers)
	{
		if (!ModDA) continue;
 
		FItemInstance Instance;
		Instance.ItemId = FGuid::NewGuid();
		Instance.Data = ModDA;
		Instance.Quantity = 1;
 
		Modifiers.Add(Instance);
	}
 
	RecalculateStats();
}

void USpellRuntimeData::CalculateWithAttributeSet(UBaseAttributeSet* OwnerSet)
{
	RecalculateStats();
	if (OwnerSet)
	{
		const float Mult = OwnerSet->GetSpellDamageMult();
		Cached.DamageMultiplier *= (Mult > 0.f ? Mult : 1.f);
	}
}

void USpellRuntimeData::RecalculateStats()
{
	if (!BaseDefinition) return;

	FSpellComputeContext C; // Radius = 1, InstanceCount = 1, DamageMultiplier = 1

	// Stats accumulate across shape then element; InstanceCount is a deliberate override
	// because the shape owns the base count until structural effects run.
	auto RouteStat = [&C](const FGameplayTag& Key, float Val)
	{
		if      (Key == SpellStat::Damage())        C.BaseDamage    += Val;
		else if (Key == SpellStat::Range())         C.Range         += Val;
		else if (Key == SpellStat::Speed())         C.Speed         += Val;
		else if (Key == SpellStat::Radius())        C.Radius        += Val;
		else if (Key == SpellStat::InstanceCount()) C.InstanceCount  = FMath::Max(1, FMath::RoundToInt(Val));
		else                                        C.Scalars.FindOrAdd(Key) += Val;
	};

	if (BaseDefinition->Shape)
		for (const TPair<FGameplayTag, float>& KV : BaseDefinition->Shape->BaseStats)   RouteStat(KV.Key, KV.Value);
	if (BaseDefinition->Element)
	{
		for (const TPair<FGameplayTag, float>& KV : BaseDefinition->Element->BaseStats) RouteStat(KV.Key, KV.Value);
		C.DamageEffect = BaseDefinition->Element->DamageEffect;
	}
		

	ActiveEffects.Reset();

	// The element's own effects apply unconditionally; only modifiers stack.
	if (BaseDefinition->Element)
	{
		for (const TObjectPtr<USpellEffect>& E : BaseDefinition->Element->Effects)
		{
			if (!E) continue;
			FActiveEffect AE;
			AE.Effect = E;
			AE.Stack.Count = 1;
			ActiveEffects.Add(AE);
		}
	}

	// Group identical modifiers by tag so each effect runs once with a stack count,
	// instead of adding one ActiveEffect per copy.
	TMap<FGameplayTag, int32> Counts;
	TMap<FGameplayTag, TObjectPtr<USpellModifierDataAsset>> ByTag;
 
	for (const FItemInstance& It : Modifiers)
	{
		if (!It.IsValid()) continue;
		USpellModifierDataAsset* Mod = Cast<USpellModifierDataAsset>(It.Data);
		if (!Mod || Mod->Effects.Num() == 0) continue;
 
		const int32 Q = FMath::Max(1, It.Quantity);
		const FGameplayTag Key = Mod->ModifierTag();
		Counts.FindOrAdd(Key) += Q;
		ByTag.Add(Key, Mod);
	}
 
	for (const TPair<FGameplayTag, TObjectPtr<USpellModifierDataAsset>>& Pair : ByTag)
	{
		for (const TObjectPtr<USpellEffect>& E : Pair.Value->Effects)
		{
			if (!E) continue;
			FActiveEffect AE;
			AE.Effect = E;
			AE.Stack.Count = Counts[Pair.Key];
			ActiveEffects.Add(AE);
		}
	}
 
	// Phase order decides the result, so this sort is load-bearing: additive, then
	// multiplicative, then structural, then final.
	ActiveEffects.Sort([](const FActiveEffect& A, const FActiveEffect& B)
	{
		const uint8 PA = A.Effect ? static_cast<uint8>(A.Effect->Phase) : 0;
		const uint8 PB = B.Effect ? static_cast<uint8>(B.Effect->Phase) : 0;
		return PA < PB;
	});
	for (const FActiveEffect& AE : ActiveEffects)
	{
		if (AE.Effect) AE.Effect->ModifyStats(C, AE.Stack);
	}
	
	Cached = C;
}

bool USpellRuntimeData::CanAcceptModifier(const FItemInstance& Modifier) const
{
	if (!Modifier.IsValid()) return false;
	if (!Modifier.Data || !Modifier.Data->IsA(USpellModifierDataAsset::StaticClass())) return false;
 
	const USpellModifierDataAsset* ModDA = Cast<USpellModifierDataAsset>(Modifier.Data);
	if (!ModDA) return false;
 
	if (ModDA->CompatibleShapes.IsEmpty()) return true;
 
	const FGameplayTag ShapeTag = (BaseDefinition && BaseDefinition->Shape)
		? BaseDefinition->Shape->GetItemTag()
		: FGameplayTag();
 
	return ShapeTag.IsValid() && ModDA->CompatibleShapes.HasTag(ShapeTag);
}

bool USpellRuntimeData::AddModifier(const FItemInstance& Modifier)
{
	if (!CanAcceptModifier(Modifier)) return false;

	Modifiers.Add(Modifier);
	RecalculateStats();
	return true;
}

bool USpellRuntimeData::RemoveModifierById(FGuid ModifierId)
{
	const int32 Index = Modifiers.IndexOfByPredicate(
		[&](const FItemInstance& M)
		{
			return M.ItemId == ModifierId;
		}
	);
 
	if (Index == INDEX_NONE) return false;
 
	Modifiers.RemoveAt(Index);
	RecalculateStats();
	return true;
}


void USpellRuntimeData::PostInitProperties()
{
	UObject::PostInitProperties();
}

USpellBaseDataAsset* USpellRuntimeData::GetBaseData() const
{
	return BaseDefinition;
}

TArray<FText> USpellRuntimeData::BuildModifierDescriptions()
{
	TArray<FText> Out;
	for (const FActiveEffect& AE : ActiveEffects)
	{
		if (!AE.Effect) continue;
		const FText Desc = AE.Effect->Describe(AE.Stack);
		if (!Desc.IsEmpty()) Out.Add(Desc);
	}
	return Out;
}

TArray<FGameplayTag> USpellRuntimeData::GetModTags() const
{
	TArray<FGameplayTag> ModTags;
	ModTags.Reserve(Modifiers.Num());
	for (const FItemInstance& Mod : Modifiers)
	{
		if (!Mod.IsValid()) continue;
		ModTags.Add(Mod.Data->GetItemTag());
	}
	return ModTags;
}
