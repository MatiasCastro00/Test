#include "UPlayerInputManagerComponent.h"
#include "UPlayerManagerComponent.h" 

#include "UEventManagerSubsystem.h"
#include "UState.h"
#include "USkill.h"
#include "USkillComponent.h"
#include "UInputSkill.h"
#include "UMoveComponent.h"

#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

UPlayerInputManagerComponent::UPlayerInputManagerComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.bStartWithTickEnabled = true;
    PrimaryComponentTick.TickGroup = TG_PrePhysics;
    bAutoActivate = true;


    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] Ctor"));
}

void UPlayerInputManagerComponent::OnRegister()
{
    Super::OnRegister();
    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] OnRegister"));
}

void UPlayerInputManagerComponent::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] BeginPlay"));

    SetComponentTickEnabled(true);
    BindEnhancedInput();

    if (!PlayerManager)
    {
        if (AActor* Owner = GetOwner())
        {
            PlayerManager = Owner->FindComponentByClass<UPlayerManagerComponent>();
            UE_LOG(LogTemp, Warning, TEXT("[InputMgr] PlayerManager auto-assign -> %p"), PlayerManager);
        }
    }

    if (auto* EM = GetEM())
    {
        EM->OnPlayerStateChanged.AddDynamic(this, &UPlayerInputManagerComponent::HandlePlayerStateChanged);
    }
}

void UPlayerInputManagerComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (auto* EM = GetEM())
    {
        EM->OnPlayerStateChanged.RemoveDynamic(this, &UPlayerInputManagerComponent::HandlePlayerStateChanged);
    }
    ClearAbilities();

    Super::EndPlay(EndPlayReason);
}

void UPlayerInputManagerComponent::TickComponent(
    float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (CurrentMover)
    {
        CurrentMover->MoveAxis(LastMoveX, bIsSprinting, DeltaTime);
    }
}

void UPlayerInputManagerComponent::BindEnhancedInput()
{
    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (!PC)
    {
        UE_LOG(LogTemp, Warning, TEXT("[InputMgr] No PlayerController"));
        return;
    }

    if (ULocalPlayer* LP = PC->GetLocalPlayer())
    {
        if (auto* Sub = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
        {
            if (Mapping) Sub->AddMappingContext(Mapping, /*Priority*/1);
        }
    }

    if (UEnhancedInputComponent* IC = Cast<UEnhancedInputComponent>(PC->InputComponent))
    {
        if (IA_Jump)
        {
            IC->BindAction(IA_Jump, ETriggerEvent::Started, this, &UPlayerInputManagerComponent::OnJumpStarted);
            IC->BindAction(IA_Jump, ETriggerEvent::Triggered, this, &UPlayerInputManagerComponent::OnJumpPerformed);
        }
        if (IA_Sprint)
        {
            IC->BindAction(IA_Sprint, ETriggerEvent::Started, this, &UPlayerInputManagerComponent::OnSprintChanged);
            IC->BindAction(IA_Sprint, ETriggerEvent::Canceled, this, &UPlayerInputManagerComponent::OnSprintChanged);
        }
        if (IA_Hability1)
        {
            IC->BindAction(IA_Hability1, ETriggerEvent::Triggered, this, &UPlayerInputManagerComponent::OnHability1);
        }
        if (IA_Hability2)
        {
            IC->BindAction(IA_Hability2, ETriggerEvent::Triggered, this, &UPlayerInputManagerComponent::OnHability2);
        }
        if (IA_MoveX)
        {
            IC->BindAction(IA_MoveX, ETriggerEvent::Triggered, this, &UPlayerInputManagerComponent::OnMoveX);
            IC->BindAction(IA_MoveX, ETriggerEvent::Completed, this, &UPlayerInputManagerComponent::OnMoveXReleased);
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("[InputMgr] InputComponent no es EnhancedInputComponent"));
    }
}
void UPlayerInputManagerComponent::OnMoveXReleased(const FInputActionInstance& Instance)
{
    LastMoveX = 0.f;
    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] AxisX Released -> %f"), LastMoveX);
}
void UPlayerInputManagerComponent::OnJumpStarted(const FInputActionInstance& Instance)
{
}

void UPlayerInputManagerComponent::OnJumpPerformed(const FInputActionInstance& Instance)
{
    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] Jump Performed"));
    ExecuteInput("Jump");
}

void UPlayerInputManagerComponent::OnSprintChanged(const FInputActionInstance& Instance)
{
    const ETriggerEvent TE = Instance.GetTriggerEvent();
    if (TE == ETriggerEvent::Started) { bIsSprinting = true;  ExecuteInput("Sprint"); }
    if (TE == ETriggerEvent::Canceled) { bIsSprinting = false; }
}

void UPlayerInputManagerComponent::OnHability1(const FInputActionInstance& Instance)
{
    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] Hability1 Performed"));
    ExecuteInput("Hability1");

    if (PlayerManager)
    {
        PlayerManager->ChangeSkillIndex(0);
    }

}

void UPlayerInputManagerComponent::OnHability2(const FInputActionInstance& Instance)
{
    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] Hability2 Performed"));
    ExecuteInput("Hability2");

    if (PlayerManager)
    {
        PlayerManager->ChangeSkillIndex(1); 
    }
}


void UPlayerInputManagerComponent::OnMoveX(const FInputActionInstance& Instance)
{
    LastMoveX = Instance.GetValue().Get<float>();
}


void UPlayerInputManagerComponent::ExecuteInput(FName InputName)
{
    if (auto* Arr = InputMap.Find(InputName))
    {
        for (auto& It : *Arr)
        {
            if (It) It->OnInputPerformed();
        }
    }
}

void UPlayerInputManagerComponent::HandlePlayerStateChanged(UState* NewState)
{
    RebuildSkillsFromState(NewState);
}

void UPlayerInputManagerComponent::RebuildSkillsFromState(UState* NewState)
{
    ClearAbilities();
    if (!NewState) return;

    UE_LOG(LogTemp, Warning, TEXT("[InputMgr] Estado: %s (Skills: %d)"),
        *NewState->StateName, NewState->Skills.Num());

    AActor* Owner = GetOwner();
    if (!Owner) return;

    for (USkill* Skill : NewState->Skills)
    {
        if (!Skill) continue;

        UE_LOG(LogTemp, Warning, TEXT("  - Skill asset: %s"), *GetNameSafe(Skill));

        if (USkillComponent* Comp = Skill->InstantiateComponent(Owner))
        {
            UE_LOG(LogTemp, Warning, TEXT("    -> Componente: %s"), *GetNameSafe(Comp->GetClass()));

            if (auto* AsSkill = Cast<ISkillComponentInterface>(Comp))
            {
                ActiveSkillComponents.Add(TScriptInterface<ISkillComponentInterface>(Comp));
            }

            if (Comp->GetClass()->ImplementsInterface(UInputSkillComponentInterface::StaticClass()))
            {
                FName Key = "Unbound";
                if (const UInputSkill* AsInputSkill = Cast<UInputSkill>(Skill))
                {
                    Key = FName(*AsInputSkill->GetActionName());
                }

                auto& Bucket = InputMap.FindOrAdd(Key);
                Bucket.Add(TScriptInterface<IInputSkillComponentInterface>(Comp));
            }

            if (UMoveComponent* AsMove = Cast<UMoveComponent>(Comp))
            {
                CurrentMover = AsMove;
                UE_LOG(LogTemp, Warning, TEXT("    -> Mover activo guardado"));
            }
        }
    }
}

void UPlayerInputManagerComponent::ClearAbilities()
{
    for (auto& S : ActiveSkillComponents)
    {
        if (S) S->OnRemove();
    }

    if (AActor* Owner = GetOwner())
    {
        TInlineComponentArray<USkillComponent*> ToKill;
        Owner->GetComponents(ToKill);
        for (USkillComponent* C : ToKill)
        {
            if (C) C->DestroyComponent();
        }
    }

    ActiveSkillComponents.Reset();
    InputMap.Reset();
    CurrentMover = nullptr;
}

UEventManagerSubsystem* UPlayerInputManagerComponent::GetEM() const
{
    if (const UWorld* W = GetWorld())
    {
        if (const UGameInstance* GI = W->GetGameInstance())
        {
            return GI->GetSubsystem<UEventManagerSubsystem>();
        }
    }
    return nullptr;
}
