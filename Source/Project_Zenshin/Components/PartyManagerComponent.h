// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PartyManagerComponent.generated.h"

class UCharacterData;
class ACharacterBase;


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECT_ZENSHIN_API UPartyManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UPartyManagerComponent();
	
	UFUNCTION(BlueprintPure, Category = "Party")
	bool CanSwapTo(int32 Slot, bool bIgnoreCooldown = false) const;

	UFUNCTION(BlueprintCallable, Category = "Party")
	bool SwapTo(int32 Slot, bool bIgnoreCooldown = false);

	UFUNCTION(BlueprintPure, Category = "Party")
	ACharacterBase* GetActiveCharacter() const;
	
	UFUNCTION(BlueprintPure, Category = "Party")
	int32 GetActiveIndex() const;
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	void SetCharacterActive(ACharacterBase* Character, bool bInIsActive);

	void SpawnParty(const FTransform& SpawnTransform);
	
	void PerformSwap(int32 Slot);
	
	UFUNCTION(BlueprintCallable, Category = "Party")
	void HandleCharacterDeath(AActor* DeadCharacter);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Party")
	TArray<TObjectPtr<UCharacterData>> PartyLineup;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Party")
	TArray<TObjectPtr<ACharacterBase>> PartyMembers;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Party")
	int32 ActiveIndex = INDEX_NONE;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Party", meta = (ClampMin = "0"))
	float SwapCooldown = 1.f;
	
	

	float LastSwapTime = -1000.f;  // far in the past so the first swap is allowed

	static constexpr int32 MaxPartySize = 4;

private:
};
