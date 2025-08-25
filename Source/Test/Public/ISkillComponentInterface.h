#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "ISkillComponentInterface.generated.h"

UINTERFACE(MinimalAPI)
class USkillComponentInterface : public UInterface
{
    GENERATED_BODY()
};

class TEST_API ISkillComponentInterface
{
    GENERATED_BODY()

public:
    virtual void InitializeFromSkill(class USkill* Skill, AActor* Owner) = 0;
    virtual void OnRemove() = 0;
};
