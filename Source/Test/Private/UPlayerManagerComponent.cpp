// PlayerManagerComponent.cpp
#include "UPlayerManagerComponent.h"
#include "UState.h"
#include "UEventManagerSubsystem.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

void UPlayerManagerComponent::BeginPlay()
{
    Super::BeginPlay();

    if (auto* EM = GetEM())
    {
        EM->OnPlayerGainedNewSkill.AddDynamic(this, &UPlayerManagerComponent::AddSkill);
    }

    UE_LOG(LogTemp, Warning, TEXT(">> BeginPlay PlayerManagerComponent! BaseState=%s"),
        *(BaseState ? BaseState->StateName : FString("None")));
    if (UWorld* W = GetWorld())
    {
        W->GetTimerManager().SetTimerForNextTick(
            FTimerDelegate::CreateUObject(this, &UPlayerManagerComponent::InitInitialState)
        );
    }
}
void UPlayerManagerComponent::InitInitialState()
{
    if (!BaseState)
    {
        UE_LOG(LogTemp, Warning, TEXT("[PMC] InitInitialState abort: BaseState == nullptr"));
        return;
    }

    ChangeCurrentState(BaseState);

    if (auto* EM = GetEM())
    {
        EM->RaisePlayerHealthUpdated(100);
    }

    UE_LOG(LogTemp, Warning, TEXT("[PMC] InitInitialState done."));
}
void UPlayerManagerComponent::AddSkill(UState* NewSkill)
{
    if (!NewSkill) return;

    if (Skills.Contains(NewSkill))
    {
        UE_LOG(LogTemp, Warning, TEXT("[PMC] Skill ya poseída: %s"), *GetNameSafe(NewSkill));
        return;
    }

    Skills.Add(NewSkill);
    UE_LOG(LogTemp, Warning, TEXT("[PMC] Skill añadida: %s"), *GetNameSafe(NewSkill));
}

void UPlayerManagerComponent::UseMana(float Cost)
{
    CurrentMana = FMath::Clamp(CurrentMana - Cost, 0.f, MaxMana);
    if (auto* EM = GetEM())
        EM->RaiseManaUpdated(CurrentMana, MaxMana);
}
UEventManagerSubsystem* UPlayerManagerComponent::GetEM() const
{
    if (const UWorld* W = GetWorld())
        if (const UGameInstance* GI = W->GetGameInstance())
            return GI->GetSubsystem<UEventManagerSubsystem>();
    return nullptr;
}
void UPlayerManagerComponent::ChangeSkillIndex(int32 Index)
{
	UE_LOG(LogTemp, Warning, TEXT("[PMC] ChangeSkillIndex %d"), Index);
    if (Skills.Num() == 0) return;
    if (!Skills.IsValidIndex(Index)) return;

    UState* Target = Skills[Index];
    if (PlayerCurrentState == Target) ChangeCurrentState(BaseState);
    else ChangeCurrentState(Target);
}

void UPlayerManagerComponent::ChangeCurrentState(UState* NewState)
{
    if (!NewState) return;
    if (!HasEnoughMana(NewState->ManaCost)) return;

    PlayerCurrentState = NewState;
    SpawnNewModel(NewState->ModelClass);
    UseMana(NewState->ManaCost);

    if (auto* EM = GetEM()) EM->RaisePlayerStateChanged(NewState);
}

void UPlayerManagerComponent::SpawnNewModel(TSubclassOf<AActor> ModelClass)
{
    AActor* Owner = GetOwner(); if (!Owner || !ModelClass) return;
    UWorld* W = Owner->GetWorld(); if (!W) return;

    if (SpawnedModel) { SpawnedModel->Destroy(); SpawnedModel = nullptr; }

    FActorSpawnParameters P; P.Owner = Owner; P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    SpawnedModel = W->SpawnActor<AActor>(ModelClass, Owner->GetActorTransform(), P);
    if (SpawnedModel) { SpawnedModel->AttachToActor(Owner, FAttachmentTransformRules::KeepWorldTransform); }
}

