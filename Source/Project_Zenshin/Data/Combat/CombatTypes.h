#pragma once

#include "CoreMinimal.h"
#include "Data/Combat/DamageTypes.h"
#include "CombatTypes.generated.h"

class UAnimMontage;

USTRUCT(BlueprintType)
struct FComboAttack
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TObjectPtr<UAnimMontage> Montage;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "0"))
	float DamageMultiplier = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "0"))
	float Radius = 100.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "0", ClampMax = "360"))
	float ArcDegrees = 90.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "0"))
	float ForwardOffset = 75.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	EDamageResponse Response = EDamageResponse::HitReaction;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "0"))
	float StaggerValue = 10.f;
};