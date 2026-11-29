// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/Combat/DamageTypes.h"
#include "StatsComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCharacterHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterDeath, AActor*, DeadActor);

class UCharacterData;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECT_ZENSHIN_API UStatsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UStatsComponent();
	
	UFUNCTION(BlueprintCallable, Category = "Stats")
	void InitializeCharacterData(UCharacterData* NewCharacterData);
	
	UFUNCTION(BlueprintCallable, Category = "Stats")
	bool ApplyDamage(const FDamageInfo& DamageInfo);
	
	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetCurrentHealth() const;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetMaxHealth() const;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetAttack() const;
	
	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetDefense() const;
	
	UFUNCTION(BlueprintPure, Category = "Stats")
	bool IsDead() const;
	
	UPROPERTY(BlueprintAssignable, Category = "Stats")
	FOnCharacterHealthChanged OnCharacterHealthChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "Stats")
	FOnCharacterDeath OnCharacterDeath;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character")
	TObjectPtr<UCharacterData> CharacterData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	float CurrentHealth = 100.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	bool bIsDead = false;

};
