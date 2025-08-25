#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Delegates/DelegateCombinations.h" 
#include "UEventManagerSubsystem.generated.h"

class UState;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerStateChanged, UState*, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerHealthUpdated, int32, HP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPlayerTookDamage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPlayerDied);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEnemyDied);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FManaUpdated, float, Current, float, Max);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerGainedNewSkill, UState*, Skill);

UCLASS()
class TEST_API UEventManagerSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintAssignable) FPlayerStateChanged OnPlayerStateChanged;
    UPROPERTY(BlueprintAssignable) FPlayerHealthUpdated OnPlayerHealthUpdated;
    UPROPERTY(BlueprintAssignable) FPlayerTookDamage OnPlayerTookDamage;
    UPROPERTY(BlueprintAssignable) FPlayerDied OnPlayerDied;
    UPROPERTY(BlueprintAssignable) FEnemyDied OnEnemyDied;
    UPROPERTY(BlueprintAssignable) FManaUpdated OnManaUpdated;
    UPROPERTY(BlueprintAssignable) FPlayerGainedNewSkill OnPlayerGainedNewSkill;

    UFUNCTION(BlueprintCallable) void RaisePlayerStateChanged(class UState* S);
    UFUNCTION(BlueprintCallable) void RaisePlayerHealthUpdated(int32 HP) { OnPlayerHealthUpdated.Broadcast(HP); }
    UFUNCTION(BlueprintCallable) void RaisePlayerTookDamage() { OnPlayerTookDamage.Broadcast(); }
    UFUNCTION(BlueprintCallable) void RaisePlayerDied() { OnPlayerDied.Broadcast(); }
    UFUNCTION(BlueprintCallable) void RaiseEnemyDied() { OnEnemyDied.Broadcast(); }
    UFUNCTION(BlueprintCallable) void RaiseManaUpdated(float Current, float Max) { OnManaUpdated.Broadcast(Current, Max); }
    UFUNCTION(BlueprintCallable) void RaisePlayerGainedNewSkill(UState* S) { OnPlayerGainedNewSkill.Broadcast(S); }
};
