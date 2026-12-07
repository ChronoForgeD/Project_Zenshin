// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatEventSubsystem.h"

void UCombatEventSubsystem::NotifyChainTrigger(AActor* Attacker, AActor* Enemy)
{
	//UE_LOG for testing
	UE_LOG(LogTemp, Log, TEXT("Chain Triggered"));
	
	OnChainTriggered.Broadcast(Attacker, Enemy);
}
