#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"

ABVSlidingDoor::ABVSlidingDoor()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
    DoorPanel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GlassDoorPanel"));
    DoorPanel->SetupAttachment(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) DoorPanel->SetStaticMesh(Cube.Object);
    DoorPanel->SetRelativeScale3D(FVector(0.08f, 1.35f, 2.35f));
    DoorPanel->SetCollisionProfileName(TEXT("BlockAll"));
    DoorPanel->SetMobility(EComponentMobility::Movable);
}

void ABVSlidingDoor::BeginPlay()
{
    Super::BeginPlay();
    ClosedLocation = GetActorLocation();
    OpenLocation = ClosedLocation + GetActorRightVector() * 175.0f;
}

void ABVSlidingDoor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const FVector Target = bIsOpen ? OpenLocation : ClosedLocation;
    SetActorLocation(FMath::VInterpTo(GetActorLocation(), Target, DeltaSeconds, 3.2f));
}

void ABVSlidingDoor::ToggleDoor()
{
    bIsOpen = !bIsOpen;
}