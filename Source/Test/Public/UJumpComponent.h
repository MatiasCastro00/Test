#pragma once

#include "CoreMinimal.h"
#include "USkillComponent.h"
#include "ISkillComponentInterface.h"
#include "IInputSkillComponentInterface.h"
#include "UJumpComponent.generated.h"

class UJumpSkill;
class UGroundDetectorComponent;
class UPrimitiveComponent;

UCLASS(ClassGroup = (Skills), meta = (BlueprintSpawnableComponent))
class TEST_API UJumpComponent : public USkillComponent,
    public IInputSkillComponentInterface
{
    GENERATED_BODY()

public:

    virtual void InitializeFromSkill(class USkill* Skill, AActor* Owner) override;
    virtual void OnRemove() override;

    virtual void OnInputPerformed() override;

private:
    // cache
    UPROPERTY() UGroundDetectorComponent* GroundDetector = nullptr;
    UPROPERTY() UPrimitiveComponent* PhysicsRoot = nullptr;
    float JumpHeight = 0.f;

    void Jump();
};
