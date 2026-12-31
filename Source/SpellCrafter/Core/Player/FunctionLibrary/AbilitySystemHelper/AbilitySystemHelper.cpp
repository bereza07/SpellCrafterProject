// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystemHelper.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffect.h"


const FString UAbilitySystemHelper::TagHitLocationXName = TEXT("Caller.HitLocation.X");
const FString UAbilitySystemHelper::TagHitLocationYName = TEXT("Caller.HitLocation.Y");
const FString UAbilitySystemHelper::TagHitLocationZName = TEXT("Caller.HitLocation.Z");

FGameplayTag UAbilitySystemHelper::GetHitLocationXTag()
{
	static FGameplayTag CachedTag = FGameplayTag::RequestGameplayTag(FName(*TagHitLocationXName));
	return CachedTag;
}

FGameplayTag UAbilitySystemHelper::GetHitLocationYTag()
{
	static FGameplayTag CachedTag = FGameplayTag::RequestGameplayTag(FName(*TagHitLocationYName));
	return CachedTag;
}

FGameplayTag UAbilitySystemHelper::GetHitLocationZTag()
{
	static FGameplayTag CachedTag = FGameplayTag::RequestGameplayTag(FName(*TagHitLocationZName));
	return CachedTag;
}

UAbilitySystemComponent* UAbilitySystemHelper::GetASC(const AActor* Actor, bool bLogWarning)
{
	if (!Actor)
	{
		if (bLogWarning)
		{
			UE_LOG(LogTemp, Warning, TEXT("GetAbilitySystemComponentFromActor: Actor is null!"));
		}
		return nullptr;
	}
	
	const IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(Actor);
	if (ASI)
	{
		UAbilitySystemComponent* ASC = ASI->GetAbilitySystemComponent();
		if (ASC)
		{
			return ASC;
		}
	}
	return nullptr;	
}

bool UAbilitySystemHelper::IsSourceInFrontOfTarget(AActor* Target, AActor* Source, float AngleThreshold)
{
	if (!Target || !Source) return false;
	
	FVector TargetForward = Target->GetActorForwardVector();
	FVector DirectionToSource = (Source->GetActorLocation() - Target->GetActorLocation()).GetSafeNormal();
    
	float DotProduct = FVector::DotProduct(TargetForward, DirectionToSource);
	float AngleDegrees = FMath::RadiansToDegrees(FMath::Acos(DotProduct));
    
	return AngleDegrees <= AngleThreshold;
}

FGameplayTagContainer UAbilitySystemHelper::GetEffectTags(const FGameplayEffectSpec& Spec)
{
	return Spec.Def->GetAssetTags();
}

void UAbilitySystemHelper::SetHitLocation(FGameplayEffectSpecHandle& SpecHandle, const FVector HitLocation)
{
	if (!SpecHandle.IsValid())
	{
		return;
	}
    
	SpecHandle.Data->SetSetByCallerMagnitude(GetHitLocationXTag(), HitLocation.X);
	SpecHandle.Data->SetSetByCallerMagnitude(GetHitLocationYTag(), HitLocation.Y);
	SpecHandle.Data->SetSetByCallerMagnitude(GetHitLocationZTag(), HitLocation.Z);
}

FVector UAbilitySystemHelper::GetHitLocation(FGameplayEffectSpec& Spec)
{
	return FVector(
		Spec.GetSetByCallerMagnitude(GetHitLocationXTag(), false, 0.f),
		Spec.GetSetByCallerMagnitude(GetHitLocationYTag(), false, 0.f),
		Spec.GetSetByCallerMagnitude(GetHitLocationZTag(), false, 0.f)
	);
}

FActiveGameplayEffectHandle UAbilitySystemHelper::ApplyEffectWithSetByCaller(AActor* Target,
	TSubclassOf<UGameplayEffect> EffectClass, float Level, const TMap<FGameplayTag, float>& SetByCallerValues, const FVector HitLocation)
{
	if (!Target || !EffectClass) return FActiveGameplayEffectHandle();
	UAbilitySystemComponent* ASC = GetASC(Target, false);
	if (!ASC) return FActiveGameplayEffectHandle();

	FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
	FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(EffectClass, Level, Context);
	SetHitLocation(Spec, HitLocation);
	if (Spec.IsValid())
	{
		for (const auto& Pair : SetByCallerValues)
		{
			Spec.Data->SetSetByCallerMagnitude(Pair.Key, Pair.Value);
		}
		return ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
	return FActiveGameplayEffectHandle();
}

void UAbilitySystemHelper::SortHitsByDistance(TArray<AActor*>& Actors, TArray<FVector>& Locations,
	TArray<float>& Distances)
{
	const int32 N = Distances.Num();
	if (N < 2) return;
	if (Actors.Num() != N || Locations.Num() != N) return;
	
	TArray<int32> Idx;
	Idx.Reserve(N);
	for (int32 i = 0; i < N; ++i) Idx.Add(i);

	Idx.Sort([&Distances](int32 A, int32 B) { return Distances[A] < Distances[B]; });

	TArray<AActor*> SortedActors; SortedActors.Reserve(N);
	TArray<FVector> SortedLocs;   SortedLocs.Reserve(N);
	TArray<float>   SortedDist;   SortedDist.Reserve(N);

	for (int32 i : Idx)
	{
		SortedActors.Add(Actors[i]);
		SortedLocs.Add(Locations[i]);
		SortedDist.Add(Distances[i]);
	}

	Actors    = MoveTemp(SortedActors);
	Locations = MoveTemp(SortedLocs);
	Distances = MoveTemp(SortedDist);
}

FGameplayTagContainer UAbilitySystemHelper::GetAssetTagsFromSpec(FGameplayEffectSpecHandle Spec)
{
	FGameplayTagContainer Tags;
	Spec.Data->GetAllAssetTags(Tags);
	return Tags;
}



