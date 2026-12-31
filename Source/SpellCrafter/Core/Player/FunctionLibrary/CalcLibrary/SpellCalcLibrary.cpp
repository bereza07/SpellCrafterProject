// Fill out your copyright notice in the Description page of Project Settings.


#include "SpellCalcLibrary.h"

void USpellCalcLibrary::CalculateSpellDamage(float BaseDamage, float DamageMultiplier, float Armor, float Lifesteal,
	float CritChance, float CritDamage, float& OutFinalDamage, float& OutHeal, bool& OutWasCrit,
	float ArmorForHalfMitigation, float MaxMitigation)
{
	if (DamageMultiplier <= 0.f) DamageMultiplier = 1.f;
	float Damage = FMath::Abs(BaseDamage) * DamageMultiplier;
	
	OutWasCrit = (CritChance > 0.f) && (FMath::FRand() < CritChance);
	if (OutWasCrit)
	{
		Damage *= (CritDamage > 0.f ? CritDamage : 1.f);
	}
	
	const float TotalArmor = FMath::Max(0.f, Armor);
	const float K = FMath::Max(ArmorForHalfMitigation, 1.f);
	float Mitigation = TotalArmor / (TotalArmor + K);
	Mitigation = FMath::Min(Mitigation, FMath::Clamp(MaxMitigation, 0.f, 0.99f));

	OutFinalDamage = Damage * (1.f - Mitigation);
	OutHeal = (Lifesteal > 0.f) ? OutFinalDamage * Lifesteal : 0.f;

	OutFinalDamage = FMath::RoundToFloat(OutFinalDamage);
	OutHeal        = FMath::RoundToFloat(OutHeal);
}

float USpellCalcLibrary::CalcLifestealHeal(float FinalDamage, float LifestealPercent)
{
	if (LifestealPercent <= 0.f) return 0.f;
	return FMath::Abs(FinalDamage) * LifestealPercent;
}
 
float USpellCalcLibrary::PickResistByElement(FGameplayTag ElementTag, const TMap<FGameplayTag, float>& ResistByElement)
{
	if (const float* Found = ResistByElement.Find(ElementTag))
	{
		return *Found;
	}
	return 0.f;
}
