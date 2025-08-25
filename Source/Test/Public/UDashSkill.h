#pragma once

#include "CoreMinimal.h"
#include "UInputSkill.h"
#include "UDashSkill.generated.h"

UCLASS(BlueprintType)
class TEST_API UDashSkill : public UInputSkill
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dash", meta = (ClampMin = "0"))
    float DashForce = 2000.f;        

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dash", meta = (ClampMin = "0"))
    float DashDuration = 0.15f;    

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dash", meta = (ClampMin = "0"))
    float DashCooldown = 0.6f; 
};
