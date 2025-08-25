#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ASkillUnlocker.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UState;
class UEventManagerSubsystem;

UCLASS()
class TEST_API ASkillUnlocker : public AActor
{
    GENERATED_BODY()

public:
    ASkillUnlocker();

protected:
    UFUNCTION()
    void OnTriggerBegin(
        UPrimitiveComponent* OverlappedComp,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);

    UEventManagerSubsystem* GetEM() const;
    virtual void BeginPlay() override;
    virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;

private:
    UPROPERTY(VisibleAnywhere) USphereComponent* Trigger = nullptr;
    UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Mesh = nullptr;
    bool bConsumed = false;
    void HandleCollected(AActor* OtherActor);

public:
    UPROPERTY(EditAnywhere, Category = "Unlock") UState* SkillToUnlock = nullptr;
    UPROPERTY(EditAnywhere, Category = "Unlock") float DestroyDelay = 1.0f;
};
