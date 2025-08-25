// UDashComponent.h
#pragma once

#include "CoreMinimal.h"
#include "USkillComponent.h"
#include "IInputSkillComponentInterface.h"
#include "UDashComponent.generated.h"

class UDashSkill;
class UPrimitiveComponent;

UCLASS(ClassGroup = (Skills), meta = (BlueprintSpawnableComponent))
class TEST_API UDashComponent : public USkillComponent, public IInputSkillComponentInterface
{
    GENERATED_BODY()

public:
    virtual void InitializeFromSkill(class USkill* Skill, AActor* Owner) override;
    virtual void OnRemove() override {}

    virtual void OnInputPerformed() override;

    UFUNCTION(BlueprintCallable, Category = "Dash")
    void DashInDirection(const FVector& Direction);

private:
    UPROPERTY() UPrimitiveComponent* PhysicsRoot = nullptr;
    UPROPERTY() const UDashSkill* DashStats = nullptr;

    bool  bDashReady = true;
    bool  bDashing = false;

    FTimerHandle DashDurationHandle;
    FTimerHandle CooldownHandle;

    FVector ComputeDashDirection() const; 
    void    EndDash();
    void    ResetDash();
};
