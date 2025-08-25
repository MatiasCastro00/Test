#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "USkill.generated.h"

class USkillComponent;

UCLASS(BlueprintType)
class TEST_API USkill : public UDataAsset
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Skill")
    virtual USkillComponent* InstantiateComponent(AActor* Owner);

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    FString SkillName;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
    TSubclassOf<USkillComponent> SkillComponentClass;
};
