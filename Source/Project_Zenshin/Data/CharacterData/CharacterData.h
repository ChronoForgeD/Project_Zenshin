// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "CharacterData.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_ZENSHIN_API UCharacterData : public UDataAsset
{
	GENERATED_BODY()
	
public:
	
	FString CharacterName;
	
	UPROPERTY(EditDefaultsOnly)
	float Health;
	
	UPROPERTY(EditDefaultsOnly)
	float Attack;
	
	UPROPERTY(EditDefaultsOnly)
	float Defense;
	
	UPROPERTY(EditDefaultsOnly)
	FGameplayTag 
	
};