// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Data/Combat/CombatTypes.h"
#include "CharacterData.generated.h"

class ACharacterBase;
/**
 * 
 */
UCLASS()
class PROJECT_ZENSHIN_API UCharacterData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character")
	FText CharacterName;
	
	UPROPERTY( EditDefaultsOnly, BlueprintReadOnly, Category = "Stats", meta = (ClampMin = 0.0f))
	float MaxHealth = 100.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float Attack = 10.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float Defense = 10.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character", meta = (Categories = "Element"))
	FGameplayTag Element;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character")
	TSubclassOf<ACharacterBase> CharacterClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TArray<FComboAttack> ComboAttacks;
	
};