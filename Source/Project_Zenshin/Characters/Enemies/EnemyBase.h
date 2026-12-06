// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/DamageInterface.h"
#include "Data/Combat/DamageTypes.h"
#include "EnemyBase.generated.h"

class UCharacterData;
class UStatsComponent;
class UStaggerComponent;

UCLASS()
class PROJECT_ZENSHIN_API AEnemyBase : public ACharacter, public IDamageInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyBase();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Stats")
	TObjectPtr<UStatsComponent> StatsComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Data")
	TObjectPtr<UCharacterData> CharacterData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Stagger")
	TObjectPtr<UStaggerComponent> StaggerComponent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual bool ReceiveDamage_Implementation(const FDamageInfo& DamageInfo) override;
	
	UFUNCTION()
	virtual void HandleDeath(AActor* DeadActor);
};
