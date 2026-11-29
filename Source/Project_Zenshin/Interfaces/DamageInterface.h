#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Data/Combat/DamageTypes.h"
#include "DamageInterface.generated.h"

UINTERFACE(MinimalAPI, BlueprintType)
class UDamageInterface : public UInterface
{
	GENERATED_BODY()
};

class PROJECT_ZENSHIN_API IDamageInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Damage")
	bool ReceiveDamage(const FDamageInfo& DamageInfo);
};