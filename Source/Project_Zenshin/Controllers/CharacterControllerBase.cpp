// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterControllerBase.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Components/PartyManagerComponent.h"
#include "Components/CombatComponent.h"
#include "Characters/CharacterBase.h"
#include "Components/ChainAttackComponent.h"

ACharacterControllerBase::ACharacterControllerBase()
{
	PartyManager = CreateDefaultSubobject<UPartyManagerComponent>(TEXT("PartyManager"));
	ChainAttackComponent = CreateDefaultSubobject<UChainAttackComponent>(TEXT("ChainAttackComponent"));
}

void ACharacterControllerBase::BeginPlay()
{
	Super::BeginPlay();
	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void ACharacterControllerBase::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACharacterControllerBase::Move);
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ACharacterControllerBase::Look);
		EIC->BindAction(SwapAction1, ETriggerEvent::Started, this, &ACharacterControllerBase::SwapToSlot0);
		EIC->BindAction(SwapAction2, ETriggerEvent::Started, this, &ACharacterControllerBase::SwapToSlot1);
		EIC->BindAction(SwapAction3, ETriggerEvent::Started, this, &ACharacterControllerBase::SwapToSlot2);
		EIC->BindAction(SwapAction4, ETriggerEvent::Started, this, &ACharacterControllerBase::SwapToSlot3);
		EIC->BindAction(AttackAction, ETriggerEvent::Started, this, &ACharacterControllerBase::Attack);
	}
}

void ACharacterControllerBase::Move(const FInputActionValue& Value)
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn) return;

	const FVector2D Input = Value.Get<FVector2D>();
	FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
	const FRotationMatrix RotationMatrix(YawRotation);
	const FVector ForwardDirection = RotationMatrix.GetUnitAxis(EAxis::X);
	const FVector RightDirection = RotationMatrix.GetUnitAxis(EAxis::Y);
	
	ControlledPawn->AddMovementInput(ForwardDirection, Input.Y);
	ControlledPawn->AddMovementInput(RightDirection, Input.X);
}

void ACharacterControllerBase::Look(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();
	AddYawInput(Input.X);
	AddPitchInput(Input.Y);
}

void ACharacterControllerBase::SwapToSlot0()
{
	HandleSlotInput(0);
}

void ACharacterControllerBase::SwapToSlot1()
{
	HandleSlotInput(1);
}

void ACharacterControllerBase::SwapToSlot2()
{
	HandleSlotInput(2);
}

void ACharacterControllerBase::SwapToSlot3()
{
	HandleSlotInput(3);
}

void ACharacterControllerBase::Attack()
{
	ACharacterBase* ControlledCharacter = Cast<ACharacterBase>(GetPawn());
	if (!ControlledCharacter) return;

	UCombatComponent* Combat = ControlledCharacter->GetCombatComponent();
	if (!Combat) return;

	Combat->RequestAttack();
}

void ACharacterControllerBase::HandleSlotInput(int32 Slot)
{
	if (ChainAttackComponent && ChainAttackComponent->IsChainWindowOpen())
	{
		ChainAttackComponent->SelectChainMember(Slot);
		return;
	}
	
	if (PartyManager)
	{
		PartyManager->SwapTo(Slot);
	}
}
