// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerBaseCharacter.h"

#include "SpellCrafter/Core/Player/Components/AbilitySystem/SpellCrafterASC.h"


APlayerBaseCharacter::APlayerBaseCharacter()
{
    SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
    SpringArm->SetupAttachment(RootComponent);
    SpringArm->TargetArmLength = 300.f;
    SpringArm->bUsePawnControlRotation = true;

    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(SpringArm);
    Camera->bUsePawnControlRotation = false;

    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
}

void APlayerBaseCharacter::BeginPlay()
{
    Super::BeginPlay();
    SetupPlayerInputComponent(InputComponent);
}

UAbilitySystemComponent* APlayerBaseCharacter::CreateAbilitySystemComponent()
{
    USpellCrafterASC* ASC = CreateDefaultSubobject<USpellCrafterASC>(TEXT("SpellCrafterASC"));
    return ASC;
}

void APlayerBaseCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerBaseCharacter::Move);
        EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerBaseCharacter::Look);
        EIC->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &APlayerBaseCharacter::Look);  
    }
}

void APlayerBaseCharacter::Move(const FInputActionValue& Value)
{
    FVector2D Movement = Value.Get<FVector2D>();
    DoMove(Movement.X, Movement.Y);
}

void APlayerBaseCharacter::Look(const FInputActionValue& Value)
{
    FVector2D LookAxis = Value.Get<FVector2D>();
    DoLook(LookAxis.X, LookAxis.Y);
}

void APlayerBaseCharacter::DoMove(float Right, float Forward)
{
    if (Controller)
    {
        FRotator YawRotation(0, Controller->GetControlRotation().Yaw, 0);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Forward);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Right);
    }
}

void APlayerBaseCharacter::DoLook(float Yaw, float Pitch)
{
    if (Controller)
    {
        AddControllerYawInput(Yaw);
        AddControllerPitchInput(Pitch);
    }
}

void APlayerBaseCharacter::PlayItemAddedNotify_Implementation(const USpellBaseDataAsset* SpellData) {}

void APlayerBaseCharacter::OnItemAdded_Implementation()
{
    
}

void APlayerBaseCharacter::OnItemDropped_Implementation() {}

