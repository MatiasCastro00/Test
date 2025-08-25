#pragma once

#include "CoreMinimal.h"
#include "USkill.h"
#include "UInputSkill.generated.h"

UCLASS(BlueprintType)
class TEST_API UInputSkill : public USkill
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintPure, Category = "Skill|Input")
    const FString& GetActionName() const { return ActionName; }

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Input")
    FString ActionName;
};
