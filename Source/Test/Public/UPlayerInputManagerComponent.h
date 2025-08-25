#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ISkillComponentInterface.h"
#include "IInputSkillComponentInterface.h"
#include "UPlayerInputManagerComponent.generated.h"

class UInputMappingContext;
class UInputAction;
class UPlayerManagerComponent;
class UEventManagerSubsystem;
class UMoveComponent;
class UState;
class USkill;
class USkillComponent;
struct FInputActionInstance;

UCLASS(ClassGroup = (Player), meta = (BlueprintSpawnableComponent))
class TEST_API UPlayerInputManagerComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPlayerInputManagerComponent();

    UPROPERTY(EditAnywhere, Category = "Input") UInputMappingContext* Mapping = nullptr;
    UPROPERTY(EditAnywhere, Category = "Input") UInputAction* IA_Jump = nullptr;
    UPROPERTY(EditAnywhere, Category = "Input") UInputAction* IA_Sprint = nullptr;
    UPROPERTY(EditAnywhere, Category = "Input") UInputAction* IA_Hability1 = nullptr;
    UPROPERTY(EditAnywhere, Category = "Input") UInputAction* IA_Hability2 = nullptr;
    UPROPERTY(EditAnywhere, Category = "Input") UInputAction* IA_MoveX = nullptr;

    UFUNCTION(BlueprintPure) bool IsSprinting() const { return bIsSprinting; }

protected:
    virtual void OnRegister() override;
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    TMap<FName, TArray<TScriptInterface<IInputSkillComponentInterface>>> InputMap;
    TArray<TScriptInterface<ISkillComponentInterface>> ActiveSkillComponents;

    void BindEnhancedInput();

    void OnJumpStarted(const FInputActionInstance& Instance);
    void OnJumpPerformed(const FInputActionInstance& Instance);
    void OnSprintChanged(const FInputActionInstance& Instance);
    void OnHability1(const FInputActionInstance& Instance);
    void OnHability2(const FInputActionInstance& Instance);
    void OnMoveX(const FInputActionInstance& Instance);
    void OnMoveXReleased(const FInputActionInstance& Instance);

    void ExecuteInput(FName InputName);
    UFUNCTION() void HandlePlayerStateChanged(UState* NewState);
    void RebuildSkillsFromState(UState* NewState);
    void ClearAbilities();
    UEventManagerSubsystem* GetEM() const;

    UPROPERTY(EditAnywhere, Category = "Refs") UPlayerManagerComponent* PlayerManager = nullptr;
    UPROPERTY() UMoveComponent* CurrentMover = nullptr;
    float LastMoveX = 0.f;
    bool  bIsSprinting = false;
    float AxisX = 0.f;
};
