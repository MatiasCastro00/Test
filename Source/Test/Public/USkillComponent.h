#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ISkillComponentInterface.h"
#include "USkillComponent.generated.h"

UCLASS(Abstract, Blueprintable, ClassGroup = (Skills), meta = (BlueprintSpawnableComponent))
class TEST_API USkillComponent : public UActorComponent, public ISkillComponentInterface
{
    GENERATED_BODY()

public:
    virtual void InitializeFromSkill(class USkill* Skill, AActor* Owner) PURE_VIRTUAL(USkillComponent::InitializeFromSkill, );
    virtual void OnRemove() PURE_VIRTUAL(USkillComponent::OnRemove, );
};
