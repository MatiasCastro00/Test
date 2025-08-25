#pragma once
#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "UState.generated.h"

class USkill;

UCLASS(BlueprintType)
class TEST_API UState : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State") FString StateName;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State") TArray<USkill*> Skills;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State", meta = (ClampMin = "0.0")) float ManaCost = 0.f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "State") TSubclassOf<AActor> ModelClass;


};
