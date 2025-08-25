#include "UEventManagerSubsystem.h"
#include "UState.h"
#include "Engine/Engine.h"

void UEventManagerSubsystem::RaisePlayerStateChanged(UState* S)
{
    UE_LOG(LogTemp, Warning, TEXT("[EventManager] RaisePlayerStateChanged: %s"), *GetNameSafe(S));

    ensureMsgf(OnPlayerStateChanged.IsBound(), TEXT("No hay listeners a OnPlayerStateChanged"));

    OnPlayerStateChanged.Broadcast(S);
}
