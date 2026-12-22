#include "BVGameMode.h"
#include "BVPlayerCharacter.h"
#include "BVFacilityBuilder.h"
#include "Engine/World.h"

ABVGameMode::ABVGameMode()
{
    DefaultPawnClass = ABVPlayerCharacter::StaticClass();
}

void ABVGameMode::BeginPlay()
{
    Super::BeginPlay();
    if (UWorld* World = GetWorld())
        World->SpawnActor<ABVFacilityBuilder>(ABVFacilityBuilder::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
}