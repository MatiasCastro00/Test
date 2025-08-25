#include "UMouseFollowComponent.h"
#include "UMouseFollowSkill.h"

#include "Components/PrimitiveComponent.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

UMouseFollowComponent::UMouseFollowComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = true;
    bAutoActivate = true;
}

void UMouseFollowComponent::BeginPlay()
{
    Super::BeginPlay();
    SetComponentTickEnabled(true);
}

void UMouseFollowComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    Super::EndPlay(EndPlayReason);
}

void UMouseFollowComponent::InitializeFromSkill(USkill* InSkill, AActor* InOwner)
{
    TargetActor = InOwner;

    if (const UMouseFollowSkill* As = Cast<UMouseFollowSkill>(InSkill))
    {
        Speed = As->Speed;
    }

    if (TargetActor)
    {
        PhysicsRoot = Cast<UPrimitiveComponent>(TargetActor->GetRootComponent());
        if (!PhysicsRoot)
        {
            PhysicsRoot = TargetActor->FindComponentByClass<UPrimitiveComponent>();
        }

        if (PhysicsRoot)
        {
            bPrevSimulatePhysics = PhysicsRoot->IsSimulatingPhysics();
            bPrevGravityEnabled = PhysicsRoot->IsGravityEnabled();
            PrevCollision = PhysicsRoot->GetCollisionEnabled();

            PhysicsRoot->SetSimulatePhysics(false);
            PhysicsRoot->SetEnableGravity(false);
            PhysicsRoot->SetPhysicsLinearVelocity(FVector::ZeroVector);
            PhysicsRoot->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
            PhysicsRoot->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        }
    }
    PC = UGameplayStatics::GetPlayerController(this, 0);
    if (PC)
    {
        bPrevShowMouseCursor = PC->bShowMouseCursor;
        bPrevEnableClick = PC->bEnableClickEvents;
        bPrevEnableMouseOver = PC->bEnableMouseOverEvents;

        SetCursorVisible(true);
    }
}

void UMouseFollowComponent::OnRemove()
{
    if (PhysicsRoot)
    {
        PhysicsRoot->SetEnableGravity(bPrevGravityEnabled);
        PhysicsRoot->SetSimulatePhysics(bPrevSimulatePhysics);
        PhysicsRoot->SetCollisionEnabled(PrevCollision);
    }

    if (PC)
    {
        PC->bShowMouseCursor = bPrevShowMouseCursor;
        PC->bEnableClickEvents = bPrevEnableClick;
        PC->bEnableMouseOverEvents = bPrevEnableMouseOver;

        FInputModeGameOnly GameOnly;
        GameOnly.SetConsumeCaptureMouseDown(true);
        PC->SetInputMode(GameOnly);
    }
}

void UMouseFollowComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!TargetActor || Speed <= 0.f) return;

    FVector TargetPoint;
    if (!GetMouseHitOnActorPlane(TargetPoint)) return;

    const FVector Current = TargetActor->GetActorLocation();
    const FVector NewLoc = FMath::VInterpConstantTo(Current, TargetPoint, DeltaTime, Speed);
    TargetActor->SetActorLocation(NewLoc);
}

bool UMouseFollowComponent::GetMouseHitOnActorPlane(FVector& OutPoint) const
{
    if (!PC || !TargetActor) return false;

    FVector WorldOrigin, WorldDir;
    if (!PC->DeprojectMousePositionToWorld(WorldOrigin, WorldDir))
        return false;

    const double ActorZ = TargetActor->GetActorLocation().Z;
    const double Den = WorldDir.Z;
    if (FMath::IsNearlyZero(Den, 1e-6)) return false;

    const double T = (ActorZ - WorldOrigin.Z) / Den;
    if (T < 0.0) return false;

    OutPoint = WorldOrigin + WorldDir * T;
    OutPoint.Z = ActorZ;
    return true;
}

void UMouseFollowComponent::SetCursorVisible(bool bVisible)
{
    if (!PC) return;

    PC->bShowMouseCursor = bVisible;
    PC->bEnableClickEvents = bVisible;
    PC->bEnableMouseOverEvents = bVisible;

    if (bVisible)
    {
        FInputModeGameAndUI GameAndUI;
        GameAndUI.SetHideCursorDuringCapture(false);
        GameAndUI.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        PC->SetInputMode(GameAndUI);
    }
    else
    {
        FInputModeGameOnly GameOnly;
        PC->SetInputMode(GameOnly);
    }
}

