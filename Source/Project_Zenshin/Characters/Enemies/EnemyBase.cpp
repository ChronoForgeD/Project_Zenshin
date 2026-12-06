// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyBase.h"
#include "Components/StatsComponent.h"
#include "Data/CharacterData/CharacterData.h"
#include "Components/StaggerComponent.h"


// Sets default values
AEnemyBase::AEnemyBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	StatsComponent = CreateDefaultSubobject<UStatsComponent>(TEXT("StatsComponent"));
	StaggerComponent = CreateDefaultSubobject<UStaggerComponent>(TEXT("StaggerComponent"));
}

// Called when the game starts or when spawned
void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();

	if (!StatsComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: StatsComponent is null"), *GetNameSafe(this));
		return;
	}

	StatsComponent->OnCharacterDeath.AddDynamic(this, &AEnemyBase::HandleDeath);

	if (!CharacterData)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s: CharacterData is null"), *GetNameSafe(this));
		return;
	}

	StatsComponent->InitializeCharacterData(CharacterData);
}

bool AEnemyBase::ReceiveDamage_Implementation(const FDamageInfo& DamageInfo)
{
	if (!StatsComponent) return false;
	FDamageInfo ModifiedDamageInfo = DamageInfo;
	if (StaggerComponent)
	{
		if (StaggerComponent->IsStaggered())
		{
			ModifiedDamageInfo.DamageAmount *= StaggerComponent->GetStaggeredDamageMultiplier();
		}
		StaggerComponent->AddStagger(ModifiedDamageInfo.StaggerAmount);
	}
	
	return StatsComponent->ApplyDamage(ModifiedDamageInfo);
}

void AEnemyBase::HandleDeath(AActor* DeadActor)
{
	UE_LOG(LogTemp, Log, TEXT("%s died"), *GetName());
	Destroy();
}
