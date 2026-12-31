#pragma once
#include "GameplayEffectTypes.h"
#include "FSpellCrafterEffectContext.generated.h"

USTRUCT()
struct FSpellCrafterEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()
    
	FVector HitLocation = FVector::ZeroVector;
    
	// Important: the serialization methods must be overridden
	virtual UScriptStruct* GetScriptStruct() const override
	{
		return StaticStruct();
	}
    
	virtual bool NetSerialize(FArchive& Ar, UPackageMap* Map, bool& bOutSuccess) override
	{
		bool bSuperSuccess = Super::NetSerialize(Ar, Map, bOutSuccess);
		Ar << HitLocation;
		bOutSuccess &= bSuperSuccess;
		return bOutSuccess;
	}
    
	static FSpellCrafterEffectContext* CreateContext()
	{
		return new FSpellCrafterEffectContext();
	}
};

template<>
struct TStructOpsTypeTraits<FSpellCrafterEffectContext> : public TStructOpsTypeTraitsBase2<FSpellCrafterEffectContext>
{
	enum
	{
		WithNetSerializer = true,
	};
};
