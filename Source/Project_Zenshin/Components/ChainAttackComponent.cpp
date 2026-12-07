// Fill out your copyright notice in the Description page of Project Settings.


#include "ChainAttackComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Subsystems/CombatEventSubsystem.h"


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
	ChainTarget.Reset();   // clear the weak pointer
}


// Called when the game starts
void UChainAttackComponent::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (!World) return;
	
	if (UCombatEventSubsystem* Events = World->GetSubsystem<UCombatEventSubsystem>())
	{
		Events->OnChainTriggered.AddDynamic(this, &UChainAttackComponent::HandleChainTriggered);
	}
	
}

