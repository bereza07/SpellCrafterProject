#include "ExecCalc_SpellDamage.h"

#include "AbilitySystemComponent.h"
#include "SpellCrafter/Core/Player/Abilities/Attributes/BaseAttributeSet.h"
#include "SpellCrafter/Core/Player/FunctionLibrary/CalcLibrary/SpellCalcLibrary.h"

struct FSpellDamageStatics
{
	DECLARE_ATTRIBUTE_CAPTUREDEF(CurrentHealth);
	DECLARE_ATTRIBUTE_CAPTUREDEF(MagicRes);
	DECLARE_ATTRIBUTE_CAPTUREDEF(FireRes);
	DECLARE_ATTRIBUTE_CAPTUREDEF(IceRes);
	DECLARE_ATTRIBUTE_CAPTUREDEF(ElectricRes);
	DECLARE_ATTRIBUTE_CAPTUREDEF(PhysicalArmor);
	DECLARE_ATTRIBUTE_CAPTUREDEF(SpellDamageMult);
	DECLARE_ATTRIBUTE_CAPTUREDEF(OmniVamp);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CritChance);
	DECLARE_ATTRIBUTE_CAPTUREDEF(CritDamage);

	FSpellDamageStatics()
	{
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, CurrentHealth,   Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, MagicRes,     Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, FireRes,      Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, IceRes,       Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, ElectricRes, Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, PhysicalArmor,   Target, false);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, SpellDamageMult, Source, true);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, OmniVamp,             Source, true);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, CritChance,      Source, true);
		DEFINE_ATTRIBUTE_CAPTUREDEF(UBaseAttributeSet, CritDamage,      Source, true);
	}
};

static const FSpellDamageStatics& DmgStatics()
{
	static FSpellDamageStatics S;
	return S;
}

namespace SpellDmgTags
{
	static FGameplayTag Tag(const TCHAR* N) { return FGameplayTag::RequestGameplayTag(FName(N), false); }
	static FGameplayTag Damage()    { return Tag(TEXT("Caller.Damage")); }
	static FGameplayTag Lifesteal() { return Tag(TEXT("Data.OmniVamp")); }
	static FGameplayTag Fire()      { return Tag(TEXT("Element.Fire")); }
	static FGameplayTag Ice()       { return Tag(TEXT("Element.Ice")); }
	static FGameplayTag Electric() { return Tag(TEXT("Element.Electric")); }
	static FGameplayTag Physical()  { return Tag(TEXT("Element.Physical")); }
}

UExecCalc_SpellDamage::UExecCalc_SpellDamage()
{
	RelevantAttributesToCapture.Add(DmgStatics().MagicResDef);
	RelevantAttributesToCapture.Add(DmgStatics().PhysicalArmorDef);
	RelevantAttributesToCapture.Add(DmgStatics().FireResDef);
	RelevantAttributesToCapture.Add(DmgStatics().IceResDef);
	RelevantAttributesToCapture.Add(DmgStatics().ElectricResDef);
	RelevantAttributesToCapture.Add(DmgStatics().SpellDamageMultDef);
	RelevantAttributesToCapture.Add(DmgStatics().OmniVampDef);
	RelevantAttributesToCapture.Add(DmgStatics().CritChanceDef);     
	RelevantAttributesToCapture.Add(DmgStatics().CritDamageDef); 
}

void UExecCalc_SpellDamage::Execute_Implementation(const FGameplayEffectCustomExecutionParameters& ExecutionParams,
    FGameplayEffectCustomExecutionOutput& OutExecutionOutput) const
{
	UAbilitySystemComponent* SourceASC = ExecutionParams.GetSourceAbilitySystemComponent();
	const FGameplayEffectSpec& Spec = ExecutionParams.GetOwningSpec();
	FAggregatorEvaluateParameters EvalParams;
	EvalParams.SourceTags = Spec.CapturedSourceTags.GetAggregatedTags();
	EvalParams.TargetTags = Spec.CapturedTargetTags.GetAggregatedTags();
	const FGameplayTagContainer* SrcTags = EvalParams.SourceTags;
 
	const float BaseDamage = Spec.GetSetByCallerMagnitude(SpellDmgTags::Damage(), false, 0.f);
 
	float DmgMult = 1.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().SpellDamageMultDef, EvalParams, DmgMult);
 
	float Armor = 0.f;
	if (SrcTags && SrcTags->HasTag(SpellDmgTags::Physical()))
	{
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().PhysicalArmorDef, EvalParams, Armor);
	}
	else
	{
		float MagicRes = 0.f, ElementResist = 0.f;
		ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().MagicResDef, EvalParams, MagicRes);
 
		if (SrcTags && SrcTags->HasTag(SpellDmgTags::Fire()))
			ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().FireResDef, EvalParams, ElementResist);
		else if (SrcTags && SrcTags->HasTag(SpellDmgTags::Ice()))
			ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().IceResDef, EvalParams, ElementResist);
		else if (SrcTags && SrcTags->HasTag(SpellDmgTags::Electric()))
			ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().ElectricResDef, EvalParams, ElementResist);
 
		Armor = MagicRes + ElementResist;
	}
 
	float CritChance = 0.f, CritDamage = 0.f, Lifesteal = 0.f;
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().CritChanceDef, EvalParams, CritChance);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().CritDamageDef, EvalParams, CritDamage);
	ExecutionParams.AttemptCalculateCapturedAttributeMagnitude(DmgStatics().OmniVampDef,  EvalParams, Lifesteal);
	Lifesteal += Spec.GetSetByCallerMagnitude(SpellDmgTags::Lifesteal(), false, 0.f); // plus lifesteal provided by the modifier
 
	// Same function the Blueprint path uses, so the whole formula lives in one place.
	float FinalDamage = 0.f;
	float Heal = 0.f;
	bool  bCrit = false;
	USpellCalcLibrary::CalculateSpellDamage(
		BaseDamage, DmgMult, Armor, Lifesteal, CritChance, CritDamage,
		FinalDamage, Heal, bCrit,
		ArmorForHalfMitigation, MaxMitigation);
 
	if (FinalDamage > 0.f)
	{
		OutExecutionOutput.AddOutputModifier(
			FGameplayModifierEvaluatedData(DmgStatics().CurrentHealthProperty, EGameplayModOp::Additive, -FinalDamage));
	}
 
	if (Heal > 0.f && SourceASC)
	{
		SourceASC->ApplyModToAttribute(UBaseAttributeSet::GetCurrentHealthAttribute(), EGameplayModOp::Additive, Heal);
	}
}