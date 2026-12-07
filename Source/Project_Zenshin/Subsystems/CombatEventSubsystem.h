// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CombatEventSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnChainTriggered, AActor*, Attacker, AActor*, Enemy);

/**
 * 
 */
UCLASS()
class PROJECT_ZENSHIN_API UCombatEventSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
	public:
	
	UPROPERTY(BlueprintAssignable)
	FOnChainTriggered OnChainTriggered;

	void NotifyChainTrigger(AActor* Attacker, AActor* Enemy);

	protected:
};
