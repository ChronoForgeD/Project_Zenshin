// Fill out your copyright notice in the Description page of Project Settings.


#include "ChainAttackComponent.h"

#include "Components/StaggerComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Subsystems/CombatEventSubsystem.h"
#include "Components/PartyManagerComponent.h"


// Sets default values for this component's properties
UChainAttackComponent::UChainAttackComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UChainAttackComponent::HandleChainTriggered(AActor* Enemy, AActor* Attacker)
{
	if (!bChainWindowOpen)
	{
		OpenChainWindow(Enemy);
	}
}

void UChainAttackComponent::OpenChainWindow(AActor* Enemy)
{
	if (bChainWindowOpen || !Enemy) return;

	bChainWindowOpen = true;
	ChainTarget = Enemy;
	
	if (ChainTarget.IsValid())
	{
		if (UStaggerComponent* Stagger = ChainTarget->FindComponentByClass<UStaggerComponent>())
		{
			Stagger->PauseStaggerTimer();
		}
	}

	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), ChainTimeDilation);

	// timers run on slowed game time, so scale the duration to get ~3 real seconds
	GetWorld()->GetTimerManager().SetTimer(ChainWindowTimer, this, &UChainAttackComponent::CloseChainWindow,
										   ChainWindowDuration * ChainTimeDilation, false);
}

void UChainAttackComponent::CloseChainWindow()
{
	if (!bChainWindowOpen) return;

	GetWorld()->GetTimerManager().ClearTimer(ChainWindowTimer);
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.f);

	bChainWindowOpen = false;
	if (ChainTarget.IsValid())
	{
		if (UStaggerComponent* Stagger = ChainTarget->FindComponentByClass<UStaggerComponent>())
		{
			Stagger->ResumeStaggerTimer();
		}
	}
	ChainTarget.Reset();
}


void UChainAttackComponent::SelectChainMember(int32 Slot)
{
	if (!bChainWindowOpen || !PartyManager) return;

	if (PartyManager->SwapTo(Slot, true))   // true = ignore the swap cooldown
	{
		CloseChainWindow();                  // piece d replaces this with "play the chain attack"
	}
}

// Called when the game starts
void UChainAttackComponent::BeginPlay()
{
	Super::BeginPlay();

	PartyManager = GetOwner() ? GetOwner()->FindComponentByClass<UPartyManagerComponent>() : nullptr;
	UWorld* World = GetWorld();
	if (!World) return;
	
	if (UCombatEventSubsystem* Events = World->GetSubsystem<UCombatEventSubsystem>())
	{
		Events->OnChainTriggered.AddDynamic(this, &UChainAttackComponent::HandleChainTriggered);
	}
	
}

