// Fill out your copyright notice in the Description page of Project Settings.


#include "PartyManagerComponent.h"
#include "Data/CharacterData/CharacterData.h"
#include "Characters/CharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StatsComponent.h"

// Sets default values for this component's properties
UPartyManagerComponent::UPartyManagerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

bool UPartyManagerComponent::CanSwapTo(int32 Slot, bool bIgnoreCooldown) const
{
	if (!PartyMembers.IsValidIndex(Slot) || Slot == ActiveIndex) return false;

	const ACharacterBase* Target = PartyMembers[Slot];
	if (!Target) return false;

	const UStatsComponent* Stats = Target->GetStatsComponent();
	if (!Stats || Stats->IsDead()) return false;
	
	return bIgnoreCooldown || GetWorld()->GetTimeSeconds() - LastSwapTime >= SwapCooldown;
}


bool UPartyManagerComponent::SwapTo(int32 Slot, bool bIgnoreCooldown)
{
	if (!CanSwapTo(Slot, bIgnoreCooldown) || !PartyMembers.IsValidIndex(ActiveIndex)) return false;

	PerformSwap(Slot);
	return true;
}

ACharacterBase* UPartyManagerComponent::GetActiveCharacter() const
{
	return PartyMembers.IsValidIndex(ActiveIndex) ? PartyMembers[ActiveIndex] : nullptr;
}

int32 UPartyManagerComponent::GetActiveIndex() const
{
	return ActiveIndex;
}


// Called when the game starts
void UPartyManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerStart* PlayerStart = Cast<APlayerStart>(
	UGameplayStatics::GetActorOfClass(GetWorld(), APlayerStart::StaticClass())
);

	if (!PlayerStart)
	{
		UE_LOG(LogTemp, Error, TEXT("PartyManager: No player start found"));
		return;
	}
	FTransform const SpawnTransform = PlayerStart->GetActorTransform();
	SpawnParty(SpawnTransform);
}

void UPartyManagerComponent::SetCharacterActive(ACharacterBase* Character, bool bInIsActive)
{
	if (!Character) return;

	Character->SetActorHiddenInGame(!bInIsActive);
	Character->SetActorEnableCollision(bInIsActive);
	Character->SetActorTickEnabled(bInIsActive);
	if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
	{
		if (!bInIsActive)
		{
			Movement->StopMovementImmediately();
		}
		Movement->SetMovementMode(bInIsActive ? MOVE_Walking : MOVE_None);
	}
}

void UPartyManagerComponent::SpawnParty(const FTransform& SpawnTransform)
{
	const int32 Count = FMath::Min(PartyLineup.Num(), MaxPartySize);
	for (int32 i = 0; i < Count; i++)
	{
		UCharacterData* Data = PartyLineup[i];
		if (!Data || !Data->CharacterClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("PartyManager: slot %d has no data or CharacterClass"), i);
			PartyMembers.Add(nullptr);
			continue;
		}

		ACharacterBase* Character = GetWorld()->SpawnActorDeferred<ACharacterBase>(
			Data->CharacterClass, SpawnTransform, GetOwner(), nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Character)
		{
			PartyMembers.Add(nullptr);
			continue;
		}

		Character->SetCharacterData(Data);
		Character->FinishSpawning(SpawnTransform);
		UStatsComponent* Stats = Character->GetStatsComponent();
		if (Stats)
		{
			Stats->OnCharacterDeath.AddDynamic(this, &UPartyManagerComponent::HandleCharacterDeath);
		}
		SetCharacterActive(Character, false);
		PartyMembers.Add(Character);
	}

	// Activate slot 0 if it spawned
	if (PartyMembers.IsValidIndex(0) && PartyMembers[0])
	{
		ActiveIndex = 0;
		SetCharacterActive(PartyMembers[0], true);
		if (AController* Controller = Cast<AController>(GetOwner()))
		{
			Controller->Possess(PartyMembers[0]);
		}
	}
}

void UPartyManagerComponent::PerformSwap(int32 Slot)
{
	ACharacterBase* OldCharacter = GetActiveCharacter();
	ACharacterBase* NewCharacter = PartyMembers[Slot];
	AController* Controller = Cast<AController>(GetOwner());
	if (!OldCharacter || !NewCharacter || !Controller) return;
	
	const FTransform SavedTransform = OldCharacter->GetActorTransform();
	const FRotator SavedRotation = Controller->GetControlRotation();
	
	OldCharacter->OnSwappedOut();
	SetCharacterActive(OldCharacter, false);
	NewCharacter->SetActorTransform(SavedTransform, false, nullptr, ETeleportType::TeleportPhysics);
	SetCharacterActive(NewCharacter, true);
	Controller->Possess(NewCharacter);
	NewCharacter->OnSwappedIn();
	Controller->SetControlRotation(SavedRotation);
	ActiveIndex = Slot;
	LastSwapTime = GetWorld()->GetTimeSeconds();
}

void UPartyManagerComponent::HandleCharacterDeath(AActor* DeadActor)
{
	if (!DeadActor) return;
	
	SetCharacterActive(Cast<ACharacterBase>(DeadActor), false);
	
	if (GetActiveCharacter() == DeadActor)
	{
		// Try to swap to the next available character
		for (int32 i = 0; i < PartyMembers.Num(); ++i)
		{
			UStatsComponent* Stats = PartyMembers[i] ? PartyMembers[i]->GetStatsComponent() : nullptr;
			if (Stats && !Stats->IsDead())
			{
				PerformSwap(i);
				return;
			}
		}
		
		// If no characters are available, handle game over logic here
		UE_LOG(LogTemp, Warning, TEXT("All party members are dead! Game Over."));
	}
}
