#pragma once

#include "CoreMinimal.h"
#include "USkillComponent.h"
#include "IInputSkillComponentInterface.h"
#include "UDoubleJumpComponent.generated.h"

class UDoubleJumpSkill;
class UGroundDetectorComponent;
class UPrimitiveComponent;

UCLASS(ClassGroup = (Skills), meta = (BlueprintSpawnableComponent))
class TEST_API UDoubleJumpComponent : public USkillComponent, public IInputSkillComponentInterface
{
    GENERATED_BODY()

public:
    UDoubleJumpComponent();


    virtual void InitializeFromSkill(class USkill* Skill, AActor* Owner) override;
    virtual void OnRemove() override;

    virtual void OnInputPerformed() override;

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    UPROPERTY() UGroundDetectorComponent* GroundDetector = nullptr;
    UPROPERTY() UPrimitiveComponent* PhysicsRoot = nullptr;

    float JumpHeight = 0.f;
    int32 MaxExtraJumps = 1;
    int32 ExtraJumpsRemaining = 0;

    bool  bWasGrounded = false;

    void RefreshGroundAndResetIfNeeded();
    void Jump();
};
