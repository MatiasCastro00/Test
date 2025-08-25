// PlayerManagerComponent.h
#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UPlayerManagerComponent.generated.h"

class UState; class UEventManagerSubsystem;

UCLASS(ClassGroup = (Player), meta = (BlueprintSpawnableComponent))
class TEST_API UPlayerManagerComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, Category = "Player") UState* BaseState = nullptr;
    UPROPERTY(EditAnywhere, Category = "Player") float CurrentMana = 100.f; 
    UPROPERTY(EditAnywhere, Category = "Player") float MaxMana = 100.f;    

    UFUNCTION(BlueprintCallable) void ChangeSkillIndex(int32 Index);
    UFUNCTION(BlueprintCallable) void ChangeCurrentState(UState* NewState);

    UFUNCTION(BlueprintCallable) void AddSkill(UState* NewSkill);

    UFUNCTION(BlueprintPure) UState* GetCurrentState() const { return PlayerCurrentState; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY() UState* PlayerCurrentState = nullptr;
    UPROPERTY(VisibleAnywhere, Category="Player|Debug")
    TArray<UState*> Skills;
    UPROPERTY() AActor* SpawnedModel = nullptr;

    void SpawnNewModel(TSubclassOf<AActor> ModelClass);

    UEventManagerSubsystem* GetEM() const;
    bool HasEnoughMana(float Cost) const { return CurrentMana >= Cost; }
    void InitInitialState();
    void UseMana(float Cost);
};
