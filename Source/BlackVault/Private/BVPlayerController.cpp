#include "BVPlayerController.h"
#include "BVVehicleBay.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"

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

void ABVPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (InputComponent)
        InputComponent->BindAction("ExitVehicle", IE_Pressed, this, &ABVPlayerController::ExitVehicle);
}

void ABVPlayerController::ExitVehicle()
{
    APawn* CurrentPawn = GetPawn();
    if (!CurrentPawn || !GetWorld()) return;

    for (TActorIterator<ABVVehicleBay> It(GetWorld()); It; ++It)
    {
        if (It->IsDriving(CurrentPawn) && It->ExitVehicle(this))
            return;
    }
}
