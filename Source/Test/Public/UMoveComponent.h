#pragma once
#include "CoreMinimal.h"
#include "USkillComponent.h" 
#include "UMoveComponent.generated.h"

class UMoveSkill;
class UPrimitiveComponent;

UCLASS(ClassGroup = (Skills), meta = (BlueprintSpawnableComponent))
class TEST_API UMoveComponent : public USkillComponent
{
    GENERATED_BODY()

public:
    virtual void InitializeFromSkill(class USkill* Skill, AActor* Owner) override;
    virtual void OnRemove() override {}

    void MoveAxis(float AxisX, bool bIsSprinting, float DeltaTime);

    UFUNCTION(BlueprintPure, Category = "Move")
    float GetCurrentSpeed() const { return CurrentSpeed; }

private:
    UPROPERTY() UPrimitiveComponent* PhysicsRoot = nullptr;
    float WalkSpeed = 300.f;
    float RunSpeed = 600.f; 
    float CurrentSpeed = 0.f;
};
