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
        LiftPlatform->SetRelativeScale3D(FVector(3.2f, 3.2f, 0.12f));
        LiftPlatform->SetCollisionProfileName(TEXT("BlockAll"));
    }
}

void ABVElevator::BeginPlay()
{
    Super::BeginPlay();
    LowerStop = GetActorLocation();
    UpperStop = LowerStop + FVector(0, 0, 1000);
}

void ABVElevator::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!bMoving || !LiftPlatform) return;

    const FVector Target = bAtUpperFloor ? UpperStop : LowerStop;
    const FVector Next = FMath::VInterpConstantTo(LiftPlatform->GetComponentLocation(), Target, DeltaSeconds, 260.0f);
    LiftPlatform->SetWorldLocation(Next);

    if (FVector::DistSquared(Next, Target) < 25.0f)
    {
        LiftPlatform->SetWorldLocation(Target);
        bMoving = false;
    }
}

void ABVElevator::CallElevator()
{
    if (bMoving) return;
    bAtUpperFloor = !bAtUpperFloor;
    bMoving = true;
}