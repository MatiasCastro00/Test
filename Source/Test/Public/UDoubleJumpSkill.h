#pragma once

#include "CoreMinimal.h"
#include "UJumpSkill.h"
#include "UDoubleJumpSkill.generated.h"

UCLASS(BlueprintType)
class TEST_API UDoubleJumpSkill : public UJumpSkill
{
    GENERATED_BODY()

public:

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Jump", meta = (ClampMin = "0", UIMin = "0"))
    int32 ExtraJumps = 1;
};
