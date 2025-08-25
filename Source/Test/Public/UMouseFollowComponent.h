#pragma once
#include "CoreMinimal.h"
#include "USkillComponent.h"
#include "UMouseFollowComponent.generated.h"

class UMouseFollowSkill;
class UPrimitiveComponent;

UCLASS(ClassGroup = (Skills), meta = (BlueprintSpawnableComponent))
class TEST_API UMouseFollowComponent : public USkillComponent
{
    GENERATED_BODY()

public:
    UMouseFollowComponent();

    virtual void InitializeFromSkill(class USkill* Skill, AActor* Owner) override;
    virtual void OnRemove() override;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    UPROPERTY() APlayerController* PC = nullptr;

    bool bPrevShowMouseCursor = false;
    bool bPrevEnableClick = false;
    bool bPrevEnableMouseOver = false;
    bool bPrevHideCursorDuringCapture = true;

    void SetCursorVisible(bool bVisible);

    UPROPERTY() AActor* TargetActor = nullptr;
    UPROPERTY() UPrimitiveComponent* PhysicsRoot = nullptr;

    float Speed = 1000.f;

    bool bPrevSimulatePhysics = false;
    bool bPrevGravityEnabled = true;
    TEnumAsByte<ECollisionEnabled::Type> PrevCollision = ECollisionEnabled::QueryAndPhysics;

    bool GetMouseHitOnActorPlane(FVector& OutPoint) const;
};
