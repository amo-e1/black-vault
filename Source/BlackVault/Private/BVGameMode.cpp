#include "BVGameMode.h"
#include "BVPlayerCharacter.h"
#include "BVPlayerController.h"
#include "BVPlayerHUD.h"
#include "BVFacilityBuilder.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

ABVGameMode::ABVGameMode()
{
    DefaultPawnClass = ABVPlayerCharacter::StaticClass();
    PlayerControllerClass = ABVPlayerController::StaticClass();
    HUDClass = ABVPlayerHUD::StaticClass();
}

void ABVGameMode::BeginPlay()
{
    Super::BeginPlay();
    UWorld* World = GetWorld();
    if (!World) return;

    World->SpawnActor<ABVFacilityBuilder>(
        ABVFacilityBuilder::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);

    APlayerStart* Start = World->SpawnActor<APlayerStart>(
        APlayerStart::StaticClass(),
        FVector(10200.0f, 0.0f, 112.0f),
        FRotator(0.0f, 180.0f, 0.0f));

    if (Start)
        if (APlayerController* PC = UGameplayStatics::GetPlayerController(World, 0))
            RestartPlayerAtPlayerStart(PC, Start);
}
