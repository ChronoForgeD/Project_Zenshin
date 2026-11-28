// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterBase.h"
#include "Data/CharacterData/CharacterData.h"
#include "Components/StatsComponent.h"

// Sets default values
ACharacterBase::ACharacterBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	StatsComponent = CreateDefaultSubobject<UStatsComponent>(TEXT("StatsComponent"));
	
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
	
	StatsComponent->InitializeCharacterData(CharacterData);
	
}

// Called every frame
void ACharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}