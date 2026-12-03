// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterBase.h"
#include "Data/CharacterData/CharacterData.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/StatsComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CombatComponent.h"

// Sets default values
ACharacterBase::ACharacterBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	StatsComponent = CreateDefaultSubobject<UStatsComponent>(TEXT("StatsComponent"));
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->TargetArmLength = 300.0f; // The camera follows at this distance behind the character
	SpringArmComponent->bUsePawnControlRotation = true; // Rotate the arm based on the
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	CombatComponent = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
}

void ACharacterBase::SetCharacterData(UCharacterData* NewData)
{
	if (NewData == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: SetCharacterData got null data"), *GetName());
		return;
	}
	CharacterData = NewData;
}

// Called when the game starts or when spawned
void ACharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (!StatsComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: StatsComponent is null"), *GetNameSafe(this));
		return;
	}
	
	if (!CharacterData)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: CharacterData is null"), *GetNameSafe(this));
		return;
	}
	
	if (!CombatComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: CombatComponent is null"), *GetNameSafe(this));
		 return;
	}
	StatsComponent->InitializeCharacterData(CharacterData);
	CombatComponent->InitializeCharacterData(CharacterData);
	
}

bool ACharacterBase::ReceiveDamage_Implementation(const FDamageInfo& DamageInfo)
{
	if (!StatsComponent) return false;
	return StatsComponent->ApplyDamage(DamageInfo);
}

void ACharacterBase::OnSwappedIn_Implementation()
{
}

void ACharacterBase::OnSwappedOut_Implementation()
{
}

// Called every frame
void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}