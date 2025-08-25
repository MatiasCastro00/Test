#include "USkill.h"
#include "USkillComponent.h"
#include "Components/ActorComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"          
#include "TimerManager.h"          

USkillComponent* USkill::InstantiateComponent(AActor* Owner)
{
    if (!SkillComponentClass || !Owner)
    {
        UE_LOG(LogTemp, Error, TEXT("Tipo inválido en skill %s"), *SkillName);
        return nullptr;
    }

    USkillComponent* NewComponent = NewObject<USkillComponent>(Owner, SkillComponentClass);
    if (!NewComponent)
    {
        UE_LOG(LogTemp, Error, TEXT("No se pudo crear componente %s"), *SkillComponentClass->GetName());
        return nullptr;
    }

    Owner->AddInstanceComponent(NewComponent);   
    NewComponent->OnComponentCreated();         
    NewComponent->RegisterComponent();           

    NewComponent->InitializeFromSkill(this, Owner);

    UE_LOG(LogTemp, Warning, TEXT("[Skill] Instanciado %s en %s"),
        *GetNameSafe(SkillComponentClass), *GetNameSafe(Owner));

    return NewComponent;
}
