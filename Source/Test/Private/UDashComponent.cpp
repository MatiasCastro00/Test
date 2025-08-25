// UDashComponent.cpp
#include "UDashComponent.h"
#include "UDashSkill.h"
#include "GameFramework/Actor.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UDashComponent::InitializeFromSkill(USkill* Skill, AActor* Owner)
{
    DashStats = Cast<UDashSkill>(Skill);

    if (Owner)
    {
        TInlineComponentArray<UPrimitiveComponent*> Prims;
        Owner->GetComponents(Prims);
        for (UPrimitiveComponent* P : Prims)
        {
            if (P && P->IsSimulatingPhysics())
            {
                PhysicsRoot = P;
                break;
            }
        }
    }

    if (!PhysicsRoot)
    {
        UE_LOG(LogTemp, Warning, TEXT("[Dash] No PhysicsRoot simulando en %s"), *GetNameSafe(Owner));
    }
}

void UDashComponent::OnInputPerformed()
{
    UE_LOG(LogTemp, Warning, TEXT("[Dash] Attempting to dash"));
    if (!DashStats || !PhysicsRoot) return;
    if (!bDashReady || bDashing)     return;

    const FVector Dir = ComputeDashDirection();
    DashInDirection(Dir);
}

void UDashComponent::DashInDirection(const FVector& Direction)
{
    if (!DashStats || !PhysicsRoot) return;
    if (!bDashReady || bDashing)     return;
	UE_LOG(LogTemp, Warning, TEXT("[Dash] do a Dash"));
    const FVector Impulse = Direction.GetSafeNormal() * DashStats->DashForce;
    PhysicsRoot->AddImpulse(Impulse, NAME_None, /*velChange=*/true);

    bDashing = true;
    bDashReady = false;

    if (UWorld* W = GetWorld())
    {
        W->GetTimerManager().SetTimer(
            DashDurationHandle,
            this, &UDashComponent::EndDash,
            DashStats->DashDuration, /*bLoop=*/false
        );

        W->GetTimerManager().SetTimer(
            CooldownHandle,
            this, &UDashComponent::ResetDash,
            DashStats->DashCooldown, /*bLoop=*/false
        );
    }

    UE_LOG(LogTemp, Warning, TEXT("[Dash] Start (Force=%.1f, Duration=%.2fs, CD=%.2fs)"),
        DashStats->DashForce, DashStats->DashDuration, DashStats->DashCooldown);
}

FVector UDashComponent::ComputeDashDirection() const
{
    const AActor* Owner = GetOwner();
    if (!Owner || !PhysicsRoot) return FVector::RightVector;

    const FVector Vel = PhysicsRoot->GetComponentVelocity();
    const float   SignX = (FMath::Abs(Vel.X) > KINDA_SMALL_NUMBER) ? FMath::Sign(Vel.X) : 1.f;
    return FVector(SignX, 0.f, 0.f);
}

void UDashComponent::EndDash()
{
    if (!PhysicsRoot) { bDashing = false; return; }
    const FVector V = PhysicsRoot->GetComponentVelocity();
    PhysicsRoot->SetPhysicsLinearVelocity(FVector(0.f, V.Y, V.Z));

    bDashing = false;
    UE_LOG(LogTemp, Warning, TEXT("[Dash] End"));
}

void UDashComponent::ResetDash()
{
    bDashReady = true;
    UE_LOG(LogTemp, Verbose, TEXT("[Dash] Ready again"));
}
