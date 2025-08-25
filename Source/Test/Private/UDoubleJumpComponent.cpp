#include "UDoubleJumpComponent.h"

#include "UDoubleJumpSkill.h"
#include "UJumpSkill.h"
#include "UGroundDetectorComponent.h"

#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"

UDoubleJumpComponent::UDoubleJumpComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = true;
    bAutoActivate = true;
}

void UDoubleJumpComponent::BeginPlay()
{
    Super::BeginPlay();
    SetComponentTickEnabled(true);
}

void UDoubleJumpComponent::InitializeFromSkill(USkill* Skill, AActor* Owner)
{
    if (const UJumpSkill* JumpSkill = Cast<UJumpSkill>(Skill))
    {
        JumpHeight = JumpSkill->JumpHeight;
    }

    if (const UDoubleJumpSkill* DJ = Cast<UDoubleJumpSkill>(Skill))
    {
        MaxExtraJumps = FMath::Max(0, DJ->ExtraJumps);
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

    bWasGrounded = GroundDetector ? GroundDetector->IsGrounded() : false;
    ExtraJumpsRemaining = bWasGrounded ? MaxExtraJumps : 0;

    UE_LOG(LogTemp, Warning, TEXT("[DoubleJump] Init -> JumpHeight=%.1f, MaxExtra=%d"), JumpHeight, MaxExtraJumps);
}

void UDoubleJumpComponent::OnRemove()
{

}

void UDoubleJumpComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    RefreshGroundAndResetIfNeeded();
}

void UDoubleJumpComponent::RefreshGroundAndResetIfNeeded()
{
    const bool bGrounded = GroundDetector ? GroundDetector->IsGrounded() : false;

    if (bGrounded && !bWasGrounded)
    {
        ExtraJumpsRemaining = MaxExtraJumps;
        UE_LOG(LogTemp, Verbose, TEXT("[DoubleJump] Grounded -> reset extra=%d"), ExtraJumpsRemaining);
    }

    bWasGrounded = bGrounded;
}

void UDoubleJumpComponent::OnInputPerformed()
{
    const bool bGrounded = GroundDetector ? GroundDetector->IsGrounded() : false;
    if (!bGrounded && ExtraJumpsRemaining > 0)
    {
        UE_LOG(LogTemp, Warning, TEXT("[DoubleJump] Perform -> extra antes=%d"), ExtraJumpsRemaining);
        ExtraJumpsRemaining--;
        Jump();
    }
}

void UDoubleJumpComponent::Jump()
{
    if (!PhysicsRoot || !PhysicsRoot->IsSimulatingPhysics()) return;

    FVector V = PhysicsRoot->GetComponentVelocity();
    V.Z = 0.f;
    PhysicsRoot->SetPhysicsLinearVelocity(V, false);

    const float G = FMath::Abs(GetWorld()->GetGravityZ());
    const float Vz = FMath::Sqrt(2.f * G * JumpHeight);
    const float M = PhysicsRoot->GetMass();

    const FVector Impulse(0.f, 0.f, Vz * M);
    PhysicsRoot->AddImpulse(Impulse, NAME_None, true);

    UE_LOG(LogTemp, Warning, TEXT("[DoubleJump] Jump! extra restantes=%d"), ExtraJumpsRemaining);
}
