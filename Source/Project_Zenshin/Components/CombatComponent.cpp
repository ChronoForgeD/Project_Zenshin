// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"
#include "Characters/CharacterBase.h"
#include "Data/CharacterData/CharacterData.h"
#include "Engine/OverlapResult.h"
#include "Components/StatsComponent.h"
#include "Data/Combat/DamageTypes.h"
#include "Interfaces/DamageInterface.h"

// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	// Set this component to be initialized when the game starts and to be ticked every frame.  You can turn these features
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

void UCombatComponent::PerformHitCheck()
{
	AActor* Owner = GetOwner();
	if (!Owner) { UE_LOG(LogTemp, Warning, TEXT("%s: PerformHitCheck called without valid owner"), *GetName()); return; }

	if (!CharacterData || !CharacterData->ComboAttacks.IsValidIndex(ComboIndex)) return;
	const FComboAttack& Attack = CharacterData->ComboAttacks[ComboIndex];

	const FVector Forward = Owner->GetActorForwardVector();
	const FVector Center = Owner->GetActorLocation() + Forward * Attack.ForwardOffset;
	
	const FCollisionShape SphereShape = FCollisionShape::MakeSphere(Attack.Radius);

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(Owner);

	TArray<FOverlapResult> OverlapResults;
	GetWorld()->OverlapMultiByChannel(
		OverlapResults,
		Center,
		FQuat::Identity,
		ECC_Pawn, // Target collision channel
		SphereShape,
		QueryParams
	);
	
	TSet<AActor*> HitActors;
	for (const FOverlapResult& Result : OverlapResults)
	{
		if (AActor* HitActor = Result.GetActor())
		{
			HitActors.Add(HitActor);
		}
	}
	
	const UStatsComponent* OwnerStats = Owner->FindComponentByClass<UStatsComponent>();
	const float AttackStat = OwnerStats ? OwnerStats->GetAttack() : 0.f;
	const float CosHalfArc = FMath::Cos(FMath::DegreesToRadians(Attack.ArcDegrees * 0.5f));
	const FVector Origin = Owner->GetActorLocation();
	
	for (AActor* HitActor : HitActors)
	{
		const FVector ToTarget = (HitActor->GetActorLocation() - Origin).GetSafeNormal();
		if (FVector::DotProduct(Forward, ToTarget) < CosHalfArc) continue;   // outside the cone

		if (!HitActor->Implements<UDamageInterface>()) continue;              // can't be damaged

		FDamageInfo Info;
		Info.DamageAmount = AttackStat * Attack.DamageMultiplier;
		Info.DamageCauser = Owner;
		Info.Response = Attack.Response;
		IDamageInterface::Execute_ReceiveDamage(HitActor, Info);
	}
}
