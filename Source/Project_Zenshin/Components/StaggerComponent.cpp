// Fill out your copyright notice in the Description page of Project Settings.


#include "StaggerComponent.h"
#include "TimerManager.h"


// Sets default values for this component's properties
UStaggerComponent::UStaggerComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UStaggerComponent::AddStagger(float StaggerAmount)
{
	if (bIsStaggered || StaggerAmount <= 0.f) return;
	
	CurrentStagger = FMath::Min(CurrentStagger + StaggerAmount, MaxStagger);
	OnStaggerChanged.Broadcast(CurrentStagger, MaxStagger);
	
	if (CurrentStagger >= MaxStagger)
	{
		EnterStagger();
	}
	
}

void UStaggerComponent::EnterStagger()
{
	if (bIsStaggered) return;
	
	bIsStaggered = true;
	GetWorld()->GetTimerManager().SetTimer(StaggerTimerHandle, this, &UStaggerComponent::ExitStagger, StaggerDuration, false);
	
	OnStaggered.Broadcast(GetOwner());
}

void UStaggerComponent::ExitStagger()
{
	if (!bIsStaggered) return;
	
	GetWorld()->GetTimerManager().ClearTimer(StaggerTimerHandle);
	
	CurrentStagger = 0.f;
	bIsStaggered = false;
	
	OnStaggerChanged.Broadcast(CurrentStagger, MaxStagger);
	OnStaggerEnded.Broadcast(GetOwner());
}


bool UStaggerComponent::IsStaggered() const
{
	return bIsStaggered;
}

float UStaggerComponent::GetStaggerPercent() const
{
	return MaxStagger > 0.f ? CurrentStagger / MaxStagger : 0.f;
}

void UStaggerComponent::PauseStaggerTimer()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().PauseTimer(StaggerTimerHandle);
		UE_LOG(LogTemp, Log, TEXT("Stagger PAUSED, %.2fs left"), GetWorld()->GetTimerManager().GetTimerRemaining(StaggerTimerHandle));
	}
}

void UStaggerComponent::ResumeStaggerTimer()
{
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().UnPauseTimer(StaggerTimerHandle);
		UE_LOG(LogTemp, Log, TEXT("Stagger RESUMED, %.2fs left"), GetWorld()->GetTimerManager().GetTimerRemaining(StaggerTimerHandle));
	}
}

// Called when the game starts
void UStaggerComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

