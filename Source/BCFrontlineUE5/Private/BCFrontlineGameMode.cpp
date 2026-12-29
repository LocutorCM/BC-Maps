#include "BCFrontlineGameMode.h"
#include "GameFramework/DefaultPawn.h"
#include "GameFramework/PlayerController.h"

ABCFrontlineGameMode::ABCFrontlineGameMode()
{
    // The mobile first-person pawn and touch HUD will be assigned in the next integration stage.
    DefaultPawnClass = ADefaultPawn::StaticClass();
    PlayerControllerClass = APlayerController::StaticClass();
}
