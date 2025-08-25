#include "UMoveComponent.h"
#include "UMoveSkill.h"
#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"

void UMoveComponent::InitializeFromSkill(USkill* Skill, AActor* Owner)
{
    if (const UMoveSkill* MoveSkill = Cast<UMoveSkill>(Skill))
    {
        WalkSpeed = MoveSkill->WalkSpeed;
        RunSpeed = MoveSkill->RunSpeed;
    }

    if (Owner)
    {
        PhysicsRoot = Cast<UPrimitiveComponent>(Owner->GetRootComponent());
        if (!PhysicsRoot)
        {
            TArray<UPrimitiveComponent*> Prims;
            Owner->GetComponents<UPrimitiveComponent>(Prims);
            for (UPrimitiveComponent* PC : Prims)
            {
                if (PC && PC->IsSimulatingPhysics())
                {
                    PhysicsRoot = PC;
                    break;
                }
            }
        }
    }
}

void UMoveComponent::MoveAxis(float AxisX, bool bIsSprinting, float DeltaTime)
{
    if (!PhysicsRoot || !PhysicsRoot->IsSimulatingPhysics()) return;
	
    const float TargetSpeed = bIsSprinting ? RunSpeed : WalkSpeed;
    CurrentSpeed = TargetSpeed * FMath::Clamp(AxisX, -1.f, 1.f); 
    const AActor* Owner = GetOwner();
    if (!Owner) return;

    FVector V = PhysicsRoot->GetComponentVelocity();
    const FVector Right = Owner->GetActorRightVector(); 
    const FVector Horizontal = Right * CurrentSpeed;   

    V.X = Horizontal.X;
    V.Y = Horizontal.Y;
    PhysicsRoot->SetPhysicsLinearVelocity(V, false);
}