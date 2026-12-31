// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseCharacter.h"

#include "EnhancedInputComponent.h"
#include "Animation/AnimAttributes.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "SpellCrafter/Core/Player/Abilities/Attributes/CharacterStats.h"
#include "SpellCrafter/Core/Player/Components/AbilitySystem/SpellCrafterASC.h"
#include "SpellCrafter/Core/Player/Components/Inventory/InventoryComponent.h"
#include "SpellCrafter/Core/Player/FunctionLibrary/AbilitySystemHelper/AbilitySystemHelper.h"
#include "SpellCrafter/Core/TutorialManager/TutorialManager.h"

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	AbilitySystemComponent = CreateAbilitySystemComponent();

	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet =
		CreateDefaultSubobject<UBaseAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ABaseCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
	
	BindAttributeDelegates();
	

	
	if (DefaultInitEffect && CharacterStatsTable)
	{
		InitStats();
	}
}


void ABaseCharacter::BindAttributeDelegates()
{
	if (!AbilitySystemComponent || !AttributeSet) return;

	AbilitySystemComponent
		->GetGameplayAttributeValueChangeDelegate(
			AttributeSet->GetCurrentHealthAttribute())
		.AddUObject(this, &ABaseCharacter::HandleHealthChanged);

	AbilitySystemComponent
		->GetGameplayAttributeValueChangeDelegate(
			AttributeSet->GetCurrentManaAttribute())
		.AddUObject(this, &ABaseCharacter::HandleManaChanged);


	AbilitySystemComponent->RegisterGameplayTagEvent(FGameplayTag::RequestGameplayTag("State.Dead"))
		.AddUObject(this, &ABaseCharacter::OnDeathTagChanged);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		AttributeSet->GetMoveSpeedAttribute()
	).AddUObject(this, &ABaseCharacter::OnMoveSpeedChanged);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		AttributeSet->GetMoveSpeedMultAttribute()
	).AddUObject(this, &ABaseCharacter::OnMoveSpeedChanged);
}

void ABaseCharacter::OnMoveSpeedChanged(const FOnAttributeChangeData& OnAttributeChangeData)
{
	if (GetCharacterMovement())
	{
		float Speed = AttributeSet->GetMoveSpeed() * AttributeSet->GetMoveSpeedMult();
		UE_LOG(LogTemp, Error, TEXT("Movement speed: %f | Move speed mult: %f"), AttributeSet->GetMoveSpeed(), AttributeSet->GetMoveSpeedMult());
		GetCharacterMovement()->MaxWalkSpeed = Speed;
	}
}

void ABaseCharacter::OnDeathTagChanged(const FGameplayTag CallbackTag, int32 NewCount)
{
	if (NewCount > 0) // Is Dead
	{
		HandleDeath();

		if (!IsPlayerControlled())
		{
			FTutorialEventMessage Message;
			Message.Instigator = this;
			UTutorialManager::BroadcastTutorialEvent(this, FGameplayTag::RequestGameplayTag("Tutorial.Enemy.Killed"), Message);
		}
	}
}

void ABaseCharacter::HandleDeath_Implementation()
{
	GetMesh()->SetSimulatePhysics(true);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetCharacterMovement()->DisableMovement();

	// Direction from the hit point towards the character
	FVector Direction = (GetActorLocation() - LastHitLocation).GetSafeNormal();
    
	// Impulse: direction * power plus an upward component
	FVector Impulse = Direction * ImpulsePower + FVector(0, 0, ImpulseUpPower);
	
	GetMesh()->AddImpulseAtLocation(Impulse, LastHitLocation);
}

void ABaseCharacter::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
	const float Delta = Data.NewValue - Data.OldValue;
	OnHealthChanged(Delta, FGameplayTagContainer());
}

void ABaseCharacter::HandleManaChanged(const FOnAttributeChangeData& Data)
{
	const float Delta = Data.NewValue - Data.OldValue;
	OnManaChanged(Delta, FGameplayTagContainer());
}


void ABaseCharacter::InitStats()
{
	if (!AbilitySystemComponent || !DefaultInitEffect || !CharacterStatsTable)
	{
		return;
	}

	const FCharacterStats* StatsRow =
		CharacterStatsTable->FindRow<FCharacterStats>(
			CharacterClassRowName,
			TEXT("Init Character Stats"));

	if (!StatsRow)
	{
		UE_LOG(LogTemp, Warning, TEXT("CharacterStatsRow not found: %s"),
			*CharacterClassRowName.ToString());
		return;
	}

	FGameplayEffectContextHandle ContextHandle =
		AbilitySystemComponent->MakeEffectContext();
	ContextHandle.AddSourceObject(this);

	FGameplayEffectSpecHandle SpecHandle =
		AbilitySystemComponent->MakeOutgoingSpec(
			DefaultInitEffect,
			1.f,
			ContextHandle);

	if (!SpecHandle.IsValid()) return;
	UE_LOG(LogTemp, Warning, TEXT("Character Health: %f / %f"), StatsRow->CurrentHealth, StatsRow->MaxHealth);
	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.CurrentHealth")),
		StatsRow->CurrentHealth);
	

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.MaxHealth")),
		StatsRow->MaxHealth);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.CurrentMana")),
		StatsRow->CurrentMana);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.MaxMana")),
		StatsRow->MaxMana);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.ManaRegen")),
		StatsRow->ManaRegen);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.ManaRegenMult")),
		StatsRow->ManaRegenMult);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.MoveSpeed")),
		StatsRow->MoveSpeed);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.MoveSpeedMult")),
		StatsRow->MoveSpeedMult);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.CritChance")),
		StatsRow->CritChance);

	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.CritDamage")),
		StatsRow->CritDamage);
	
	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.PhysicalArmor")),
		StatsRow->PhysicalArmor);
	
	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.MagicRes")),
		StatsRow->MagicRes);
	
	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.FireRes")),
		StatsRow->FireRes);
	
	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.IceRes")),
		StatsRow->IceRes);
	
	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.ElectricRes")),
		StatsRow->ElectricRes);
	
	SpecHandle.Data->SetSetByCallerMagnitude(
		FGameplayTag::RequestGameplayTag(TEXT("Data.OmniVamp")),
		StatsRow->OmniVamp);
	
	AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}


float ABaseCharacter::GetHealth() const
{
	return AttributeSet ? AttributeSet->GetCurrentHealth() : 0.f;
}

float ABaseCharacter::GetMana() const
{
	return AttributeSet ? AttributeSet->GetCurrentMana() : 0.f;
}

float ABaseCharacter::GetMaxHealth() const
{
	return AttributeSet ? AttributeSet->GetMaxHealth() : 0.f;
}

float ABaseCharacter::GetMaxMana() const
{
	return AttributeSet ? AttributeSet->GetMaxMana() : 0.f;
}

UAbilitySystemComponent* ABaseCharacter::CreateAbilitySystemComponent()
{
	UAbilitySystemComponent* ASC = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	return ASC;
}

void ABaseCharacter::OnDamageReceived_Implementation(float FinalDamage, const FGameplayEffectSpec& EffectSpec)
{
	FGameplayEffectSpec SpecCopy = EffectSpec;
	LastHitLocation = UAbilitySystemHelper::GetHitLocation(SpecCopy);
	UE_LOG(LogTemp, Warning, TEXT("Location: %s"), *LastHitLocation.ToString());
}





