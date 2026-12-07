// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ChainAttackComponent.generated.h"

class UPartyManagerComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECT_ZENSHIN_API UChainAttackComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UChainAttackComponent();
	
	UFUNCTION()
	void HandleChainTriggered(AActor* Enemy, AActor* Attacker);
	
	UFUNCTION(BlueprintCallable)
	void OpenChainWindow(AActor* Enemy);
	
	UFUNCTION(BlueprintCallable)
	void CloseChainWindow();
	
	UFUNCTION(BlueprintPure, Category = "Chain")
	bool IsChainWindowOpen() const { return bChainWindowOpen; }
	
	UFUNCTION(BlueprintCallable, Category = "Chain")
	void SelectChainMember(int32 Slot);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chain")
	float ChainWindowDuration = 3.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Chain")
	float ChainTimeDilation = 0.1f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Chain")
	bool bChainWindowOpen = false;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Party Manager")
	TObjectPtr<UPartyManagerComponent> PartyManager;

	TWeakObjectPtr<AActor> ChainTarget;   // the enemy; becomes null on its own if it dies
	FTimerHandle ChainWindowTimer;
};
