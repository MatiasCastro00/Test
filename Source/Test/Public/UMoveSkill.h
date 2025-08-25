#pragma once
#include "CoreMinimal.h"
#include "USkill.h"             
#include "UMoveSkill.generated.h"

UCLASS(BlueprintType)
class TEST_API UMoveSkill : public USkill
{
    GENERATED_BODY()
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Move", meta = (ClampMin = "0.0"))
    float WalkSpeed = 300.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill|Move", meta = (ClampMin = "0.0"))
    float RunSpeed = 600.f;
};
