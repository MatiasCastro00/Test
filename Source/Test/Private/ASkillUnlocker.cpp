// ASkillUnlocker.cpp
#include "ASkillUnlocker.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UEventManagerSubsystem.h"
#include "UState.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

ASkillUnlocker::ASkillUnlocker()
{
    PrimaryActorTick.bCanEverTick = false;
    Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
    SetRootComponent(Trigger);
    Trigger->InitSphereRadius(100.f);
    Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Trigger->SetCollisionResponseToAllChannels(ECR_Overlap);
    Trigger->SetGenerateOverlapEvents(true);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASkillUnlocker::OnTriggerBegin);

    bConsumed = false;
    DestroyDelay = 1.0f;
}

void ASkillUnlocker::BeginPlay()
{
    Super::BeginPlay();

    if (Trigger)
    {
        Trigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        Trigger->SetCollisionResponseToAllChannels(ECR_Overlap);
        Trigger->SetGenerateOverlapEvents(true);

        Trigger->OnComponentBeginOverlap.RemoveAll(this);
        Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASkillUnlocker::OnTriggerBegin);
    }

    UE_LOG(LogTemp, Verbose, TEXT("[Unlocker] BeginPlay: Overlap READY (GenOverlap=%d)"),
        Trigger ? Trigger->GetGenerateOverlapEvents() : -1);
}

void ASkillUnlocker::OnTriggerBegin(UPrimitiveComponent* /*OverlappedComp*/,
    AActor* OtherActor,
    UPrimitiveComponent* /*OtherComp*/,
    int32 /*OtherBodyIndex*/,
    bool /*bFromSweep*/,
    const FHitResult& /*SweepResult*/)
{
    UE_LOG(LogTemp, Verbose, TEXT("[Unlocker] OnTriggerBegin -> %s"), *GetNameSafe(OtherActor));
    HandleCollected(OtherActor);
}

void ASkillUnlocker::HandleCollected(AActor* OtherActor)
{
    if (bConsumed || !OtherActor || OtherActor == this)
        return;

    bConsumed = true;

    if (UEventManagerSubsystem* EM = GetEM())
    {
        UE_LOG(LogTemp, Warning, TEXT("[Unlocker] Emit -> %s"), *GetNameSafe(SkillToUnlock));
        if (SkillToUnlock)
        {
            EM->RaisePlayerGainedNewSkill(SkillToUnlock);
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("[Unlocker] SkillToUnlock es NULL"));
        }
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[Unlocker] GetEM() devolvió NULL"));
    }

    SetActorEnableCollision(false);
    if (Trigger) Trigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    if (Mesh) Mesh->SetVisibility(false, true);

    SetLifeSpan((DestroyDelay <= 0.f) ? 0.01f : DestroyDelay);
}

UEventManagerSubsystem* ASkillUnlocker::GetEM() const
{
    if (const UWorld* W = GetWorld())
        if (const UGameInstance* GI = W->GetGameInstance())
            return GI->GetSubsystem<UEventManagerSubsystem>();
    return nullptr;
}
