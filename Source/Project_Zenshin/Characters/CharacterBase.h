// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/DamageInterface.h"
#include "CharacterBase.generated.h"

class UCharacterData;
class UStatsComponent;
class USpringArmComponent;
class UCameraComponent;
class UCombatComponent;

UCLASS()
class PROJECT_ZENSHIN_API ACharacterBase : public ACharacter, public IDamageInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();
	
	void SetCharacterData(UCharacterData* NewData);

	UStatsComponent* GetStatsComponent() const { return StatsComponent; }
	
	UCombatComponent* GetCombatComponent() const { return CombatComponent; }
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	virtual bool ReceiveDamage_Implementation(const FDamageInfo& DamageInfo) override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character|Data")
	TObjectPtr<UCharacterData> CharacterData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Stats")
	TObjectPtr<UStatsComponent> StatsComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Camera")
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Camera")
	TObjectPtr<UCameraComponent> CameraComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Character|Combat")
	TObjectPtr<UCombatComponent> CombatComponent;

	UFUNCTION(BlueprintNativeEvent, Category = "Character")
	void OnSwappedIn();
	
	UFUNCTION(BlueprintNativeEvent, Category = "Character")
	void OnSwappedOut();
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
