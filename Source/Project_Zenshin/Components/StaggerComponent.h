// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaggerComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaggerChanged, float, CurrentStagger, float, MaxStagger);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaggered, AActor*, StaggeredActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaggerEnded, AActor*, StaggeredActor);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECT_ZENSHIN_API UStaggerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UStaggerComponent();
	
	UFUNCTION(BlueprintCallable, Category = "Stagger")
	void AddStagger(float StaggerAmount);
	
	UFUNCTION(BlueprintCallable, Category = "Stagger")
	void EnterStagger();
	
	UFUNCTION(BlueprintCallable, Category = "Stagger")
	void ExitStagger();
	
	UFUNCTION(BlueprintPure, Category = "Stagger")
	bool IsStaggered() const;
	
	UFUNCTION(BlueprintPure, Category = "Stagger")
	float GetStaggerPercent() const;
	
	UPROPERTY(BlueprintAssignable, Category = "Stagger")
	FOnStaggerChanged OnStaggerChanged;

	UPROPERTY(BlueprintAssignable, Category = "Stagger")
	FOnStaggered OnStaggered;

	UPROPERTY(BlueprintAssignable, Category = "Stagger")
	FOnStaggerEnded OnStaggerEnded;
	
	UFUNCTION(BlueprintPure, Category = "Stagger")
	float GetStaggeredDamageMultiplier() const { return StaggerDamageMultiplier; }
	
	void PauseStaggerTimer();    // GetWorld()->GetTimerManager().PauseTimer(StaggerTimerHandle);
	
	void ResumeStaggerTimer();   // ...UnPauseTimer(StaggerTimerHandle);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stagger", meta = (ClampMin = 1.f))
	float MaxStagger = 100.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stagger")
	float StaggerDuration = 5.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stagger")
	float StaggerDamageMultiplier = 1.5f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stagger")
	float CurrentStagger = 0.f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stagger")
	bool bIsStaggered = false;

	FTimerHandle StaggerTimerHandle;

};
