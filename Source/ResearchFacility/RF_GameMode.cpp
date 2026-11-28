#include "RF_GameMode.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

ARF_GameMode::ARF_GameMode()
{
    static ConstructorHelpers::FClassFinder<APawn>
        PlayerPawnClass(
            TEXT("/Game/Blueprints/BP_RF_PlayerCharacter")
        );

    if (PlayerPawnClass.Class != nullptr)
    {
        DefaultPawnClass = PlayerPawnClass.Class;
    }
}

