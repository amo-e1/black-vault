#include "BVElevator.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

ABVElevator::ABVElevator()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("ElevatorRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded())
    {
        LiftPlatform = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LiftPlatform"));
        LiftPlatform->SetupAttachment(SceneRoot);
        LiftPlatform->SetStaticMesh(Cube.Object);
        LiftPlatform->SetMobility(EComponentMobility::Movable);
        LiftPlatform->SetRelativeScale3D(FVector(4.5f, 4.5f, 0.15f));
        LiftPlatform->SetCollisionProfileName(TEXT("BlockAll"));
        LiftPlatform->SetCanEverAffectNavigation(false);
    }
}

void ABVElevator::BeginPlay()
{
    Super::BeginPlay();
    CurrentFloor = 0;
    TargetFloor = 0;
    if (LiftPlatform) LiftPlatform->SetRelativeLocation(FVector::ZeroVector);
}

void ABVElevator::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bMoving || !LiftPlatform) return;

    const FVector Target(0, 0, TargetFloor * 1000.0f);
    const FVector Next = FMath::VInterpConstantTo(
        LiftPlatform->GetRelativeLocation(), Target, DeltaSeconds, 260.0f);
    LiftPlatform->SetRelativeLocation(Next);

    if (FVector::DistSquared(Next, Target) < 25.0f)
    {
        LiftPlatform->SetRelativeLocation(Target);
        CurrentFloor = TargetFloor;
        bMoving = false;
    }
}

void ABVElevator::CallElevator()
{
    if (bMoving || !LiftPlatform) return;
    TargetFloor = (CurrentFloor + 1) % 3;
    bMoving = true;
}
