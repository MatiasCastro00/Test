#pragma once
#include "CoreMinimal.h"
#include "USkill.h"
#include "UMouseFollowSkill.generated.h"

UCLASS(BlueprintType)
class TEST_API UMouseFollowSkill : public USkill
{
    GENERATED_BODY()
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mouse Follow")
    float Speed = 1000.f;
};
