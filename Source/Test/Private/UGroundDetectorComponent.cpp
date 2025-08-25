// UGroundDetectorComponent.cpp
#include "UGroundDetectorComponent.h"
#include "DrawDebugHelpers.h"
#include "CollisionQueryParams.h"

bool UGroundDetectorComponent::IsGrounded() const
{
    UWorld* World = GetWorld();
    if (!World) return false;

    const FVector Up = GetUpVector();
    const FVector Start = GetComponentLocation();
    const FVector End = Start - Up * DistanceToGround;

    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(GroundSweep), false);
    Params.AddIgnoredActor(GetOwner());

    if (const AActor* Owner = GetOwner())
    {
        TInlineComponentArray<UPrimitiveComponent*> PrimComps;
        Owner->GetComponents(PrimComps);
        for (const UPrimitiveComponent* PC : PrimComps)
        {
            if (PC) Params.AddIgnoredComponent(PC);
        }
    }

    const FCollisionShape Shape = FCollisionShape::MakeBox(BoxExtent * 0.5f);
    bool bHit = World->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, TraceChannel, Shape, Params);

    if (bHit)
    {
        const FVector ToImpact = (Hit.ImpactPoint - Start);
        const bool bBelow = FVector::DotProduct(ToImpact.GetSafeNormal(), -Up) > 0.1f;
        const float UpDot = FVector::DotProduct(Hit.ImpactNormal, Up);
        const bool bFloorLike = UpDot > 0.5f;

        if (!bBelow || !bFloorLike) bHit = false;
    }

    const FColor Color = bHit ? FColor::Green : FColor::Red;
    const FVector Center = (Start + End) * 0.5f;
    DrawDebugBox(World, Center, BoxExtent * 0.5f, FQuat::Identity, Color, false, 0.05f);
    DrawDebugLine(World, Start, End, Color, false, 0.05f, 0, 2.f);

    return bHit;
}

