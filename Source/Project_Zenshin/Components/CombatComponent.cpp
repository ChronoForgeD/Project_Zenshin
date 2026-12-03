// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"
#include "Characters/CharacterBase.h"
#include "Data/CharacterData/CharacterData.h"


// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}


// Called when the game starts
void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


void UCombatComponent::InitializeCharacterData(UCharacterData* NewData)
{
	if (NewData == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: InitializeCharacterData got null data"), *GetName());
		return;
	}
	CharacterData = NewData;
}

void UCombatComponent::RequestAttack()
{
	if (!CharacterData) { UE_LOG(LogTemp, Warning, TEXT("%s: RequestAttack called without valid character data"), *GetName()); return; }

	if (!CharacterData->ComboAttacks.IsValidIndex(0) || !CharacterData->ComboAttacks[0].Montage) return;

	ACharacter* Character = Cast<ACharacter>(GetOwner());
	if (!Character) return;

	Character->PlayAnimMontage(CharacterData->ComboAttacks[0].Montage);
}

// Called every frame
void UCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

