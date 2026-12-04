// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

class UCharacterData;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PROJECT_ZENSHIN_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCombatComponent();
	
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void InitializeCharacterData(UCharacterData* NewData);
	
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void RequestAttack();
	
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PerformHitCheck();
	
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UCharacterData> CharacterData;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	int32 ComboIndex = 0;
};
	
