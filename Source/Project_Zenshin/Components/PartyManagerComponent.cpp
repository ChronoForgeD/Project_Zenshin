// Fill out your copyright notice in the Description page of Project Settings.


#include "PartyManagerComponent.h"
#include "Data/CharacterData/CharacterData.h"
#include "Characters/CharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UPartyManagerComponent::UPartyManagerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

bool UPartyManagerComponent::CanSwapTo(int32 Slot) const
{
	return true;
}


void UPartyManagerComponent::SwapTo(int32 Slot)
{
}

ACharacterBase* UPartyManagerComponent::GetActiveCharacter() const
{
	return nullptr;
}

int32 UPartyManagerComponent::GetActiveIndex() const
{
	return INDEX_NONE;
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
