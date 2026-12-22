#include "BVPlayerController.h"
#include "GameFramework/PlayerInput.h"

void ABVPlayerController::BeginPlay()
{
    Super::BeginPlay();
    bShowMouseCursor = false;
    bEnableClickEvents = false;
    bEnableMouseOverEvents = false;
    SetInputMode(FInputModeGameOnly());
    SetIgnoreMoveInput(false);
    SetIgnoreLookInput(false);
}
