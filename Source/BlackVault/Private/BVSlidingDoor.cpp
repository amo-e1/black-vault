#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

ABVSlidingDoor::ABVSlidingDoor()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Mesh = Cube.Succeeded() ? Cube.Object : nullptr;

    auto MakePart = [this, Mesh](const TCHAR* Name, const FVector& Location, const FVector& Scale, bool bBlock)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Part->SetupAttachment(SceneRoot);
        if (Mesh) Part->SetStaticMesh(Mesh);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(bBlock ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
        Part->SetCollisionProfileName(bBlock ? TEXT("BlockAll") : TEXT("NoCollision"));
        return Part;
    };

    LeftGlassPanel = MakePart(TEXT("LeftGlassPanel"), FVector(0, -65, 120), FVector(0.045f, 0.65f, 1.2f), true);
    RightGlassPanel = MakePart(TEXT("RightGlassPanel"), FVector(0, 65, 120), FVector(0.045f, 0.65f, 1.2f), true);
    HeaderFrame = MakePart(TEXT("HeaderFrame"), FVector(0, 0, 250), FVector(0.12f, 1.42f, 0.08f), false);
    LeftFrame = MakePart(TEXT("LeftFrame"), FVector(0, -142, 125), FVector(0.12f, 0.08f, 1.25f), false);
    RightFrame = MakePart(TEXT("RightFrame"), FVector(0, 142, 125), FVector(0.12f, 0.08f, 1.25f), false);
}

void ABVSlidingDoor::BeginPlay()
{
    Super::BeginPlay();
    LeftClosed = LeftGlassPanel->GetRelativeLocation();
    RightClosed = RightGlassPanel->GetRelativeLocation();
    LeftOpen = LeftClosed + FVector(0, -145, 0);
    RightOpen = RightClosed + FVector(0, 145, 0);
}

void ABVSlidingDoor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const FVector LeftTarget = bIsOpen ? LeftOpen : LeftClosed;
    const FVector RightTarget = bIsOpen ? RightOpen : RightClosed;
    LeftGlassPanel->SetRelativeLocation(FMath::VInterpTo(LeftGlassPanel->GetRelativeLocation(), LeftTarget, DeltaSeconds, 4.5f));
    RightGlassPanel->SetRelativeLocation(FMath::VInterpTo(RightGlassPanel->GetRelativeLocation(), RightTarget, DeltaSeconds, 4.5f));
}

void ABVSlidingDoor::ToggleDoor()
{
    if (!bLocked) bIsOpen = !bIsOpen;
}

void ABVSlidingDoor::SetLocked(bool bNewLocked)
{
    bLocked = bNewLocked;
    if (bLocked) bIsOpen = false;
}
