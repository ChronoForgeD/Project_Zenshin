// Fill out your copyright notice in the Description page of Project Settings.


#include "StatsComponent.h"
#include "Data/CharacterData/CharacterData.h"


// Sets default values for this component's properties
UStatsComponent::UStatsComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UStatsComponent::InitializeCharacterData(UCharacterData* NewCharacterData)
{
	if (NewCharacterData == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: InitializeCharacterData got null data"), *GetNameSafe(GetOwner()));
		return;
	}
	CharacterData = NewCharacterData;
	CurrentHealth = NewCharacterData->MaxHealth;
	bIsDead = false;
	OnCharacterHealthChanged.Broadcast(CurrentHealth, GetMaxHealth());
}

bool UStatsComponent::ApplyDamage(const FDamageInfo& DamageInfo)
{
	if (bIsDead || DamageInfo.DamageAmount <= 0.f)
	{
		return false;
	}

	CurrentHealth -= FMath::Clamp(DamageInfo.DamageAmount, 0.f, CurrentHealth);
	OnCharacterHealthChanged.Broadcast(CurrentHealth, GetMaxHealth());

	if (CurrentHealth <= 0.f)
	{
		bIsDead = true;
		OnCharacterDeath.Broadcast(GetOwner());
	}
	return true;
}

float UStatsComponent::GetCurrentHealth() const
{
	return CurrentHealth;
}

float UStatsComponent::GetMaxHealth() const
{
	return CharacterData ? CharacterData->MaxHealth : 0.f;
}

float UStatsComponent::GetAttack() const
{
	return CharacterData ? CharacterData->Attack : 0.f;
}

float UStatsComponent::GetDefense() const
{
	return CharacterData ? CharacterData->Defense : 0.f;
}

bool UStatsComponent::IsDead() const
{
	return bIsDead;
}

// Called when the game starts
void UStatsComponent::BeginPlay()
{
	Super::BeginPlay();
}
