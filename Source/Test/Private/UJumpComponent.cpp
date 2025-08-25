#include "UJumpComponent.h"
#include "UJumpSkill.h"
#include "UState.h"
#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"
#include "UGroundDetectorComponent.h"

void UJumpComponent::InitializeFromSkill(USkill* Skill, AActor* Owner)
{
    if (const UJumpSkill* JumpSkill = Cast<UJumpSkill>(Skill))
    {
        JumpHeight = JumpSkill->JumpHeight;
    }
    if (Owner)
    {
        GroundDetector = Owner->FindComponentByClass<UGroundDetectorComponent>();
        PhysicsRoot = Cast<UPrimitiveComponent>(Owner->GetRootComponent());
        if (!PhysicsRoot)
        {
            TArray<UPrimitiveComponent*> PrimComps;
            Owner->GetComponents<UPrimitiveComponent>(PrimComps);
            for (UPrimitiveComponent* PC : PrimComps)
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

void UJumpComponent::OnRemove()
{
}

void UJumpComponent::OnInputPerformed()
{
    UE_LOG(LogTemp, Warning, TEXT(">> se intento saltar!"));
    if (GroundDetector)
    {
        bool canJump = GroundDetector->IsGrounded();
		UE_LOG(LogTemp, Warning, TEXT(">> canJump=%d"), canJump);
        if (canJump)
        {
            Jump();
        }
    }
    else
    {
        Jump();
    }
}

void UJumpComponent::Jump()
{
    UE_LOG(LogTemp, Warning, TEXT(">> el jugador salto!"));
    if (!PhysicsRoot || !PhysicsRoot->IsSimulatingPhysics()) return;
    FVector V = PhysicsRoot->GetComponentVelocity();
    V.Z = 0.f;
    PhysicsRoot->SetPhysicsLinearVelocity(V, false);

    const float G = FMath::Abs(GetWorld()->GetGravityZ());
    const float Vz = FMath::Sqrt(2.f * G * JumpHeight);
    const float M = PhysicsRoot->GetMass();

    const FVector Impulse = FVector(0, 0, Vz * M);
    PhysicsRoot->AddImpulse(Impulse, NAME_None, true);
}
