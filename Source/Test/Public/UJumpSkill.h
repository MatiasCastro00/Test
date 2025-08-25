#pragma once

#include "CoreMinimal.h"
#include "UInputSkill.h"
#include "UJumpSkill.generated.h"

UCLASS(BlueprintType)
class TEST_API UJumpSkill : public UInputSkill
{
    GENERATED_BODY()

public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Jump", meta = (ClampMin = "0.0"))
    float JumpHeight = 300.f;
};
