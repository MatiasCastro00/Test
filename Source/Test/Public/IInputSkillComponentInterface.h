#pragma once

#include "CoreMinimal.h"
#include "ISkillComponentInterface.h"
#include "UObject/Interface.h"
#include "IInputSkillComponentInterface.generated.h"

UINTERFACE(MinimalAPI)
class UInputSkillComponentInterface : public USkillComponentInterface
{
    GENERATED_BODY()
};

class TEST_API IInputSkillComponentInterface : public ISkillComponentInterface
{
    GENERATED_BODY()

public:
    virtual void OnInputPerformed() = 0;
};
