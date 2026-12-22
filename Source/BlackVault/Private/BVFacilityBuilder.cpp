#include "BVFacilityBuilder.h"
#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"

ABVFacilityBuilder::ABVFacilityBuilder()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;
}

void ABVFacilityBuilder::BeginPlay()
{
    Super::BeginPlay();
    BuildFacilityShell();
}

void ABVFacilityBuilder::AddBlock(const FVector& Location, const FVector& Scale, const FRotator& Rotation)
{
    if (!CubeMesh) return;

    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
    Part->SetStaticMesh(CubeMesh);
    Part->SetupAttachment(SceneRoot);
    Part->SetRelativeLocation(Location);
    Part->SetRelativeRotation(Rotation);
    Part->SetRelativeScale3D(Scale);
    Part->SetCollisionProfileName(TEXT("BlockAll"));
    Part->RegisterComponent();
}

void ABVFacilityBuilder::BuildFacilityShell()
{
    // Overall footprint: approximately 84m x 60m, with a 10m clear ceiling.
    AddBlock(FVector(0, 0, -30), FVector(42, 30, 0.6f));          // reinforced concrete slab
    AddBlock(FVector(0, 1500, 500), FVector(42, 0.6f, 10));       // perimeter walls
    AddBlock(FVector(0, -1500, 500), FVector(42, 0.6f, 10));
    AddBlock(FVector(2100, 0, 500), FVector(0.6f, 30, 10));
    AddBlock(FVector(-2100, 0, 500), FVector(0.6f, 30, 10));
    AddBlock(FVector(0, 0, 1030), FVector(42, 30, 0.6f));        // service ceiling

    // Main circulation spine; the central 6m corridor stays unobstructed.
    AddBlock(FVector(-900, 0, 500), FVector(0.25f, 15, 10));
    AddBlock(FVector(900, 0, 500), FVector(0.25f, 15, 10));
    AddBlock(FVector(0, 760, 500), FVector(20, 0.25f, 10));
    AddBlock(FVector(0, -760, 500), FVector(20, 0.25f, 10));

    // Secure room modules along the north and south wings.
    const float RoomX[] = {-1500, -500, 500, 1500};
    for (float X : RoomX)
    {
        // North wing: command, surveillance, communications, server suite.
        AddBlock(FVector(X, 1120, 500), FVector(4.8f, 0.18f, 10));
        AddBlock(FVector(X - 250, 930, 500), FVector(0.18f, 1.9f, 10));
        AddBlock(FVector(X + 250, 930, 500), FVector(0.18f, 1.9f, 10));

        // South wing: briefing, medical, workshop, vehicle support.
        AddBlock(FVector(X, -1120, 500), FVector(4.8f, 0.18f, 10));
        AddBlock(FVector(X - 250, -930, 500), FVector(0.18f, 1.9f, 10));
        AddBlock(FVector(X + 250, -930, 500), FVector(0.18f, 1.9f, 10));
    }

    // Architectural rhythm: recessed ceiling coffers and structural cross-beams.
    for (int32 I = -3; I <= 3; ++I)
    {
        const float X = I * 550.0f;
        AddBlock(FVector(X, 0, 980), FVector(0.10f, 29.0f, 0.18f));
    }

    // Repeated service-light housings above the main spine.
    for (int32 I = -5; I <= 5; ++I)
    {
        const float Y = I * 250.0f;
        AddBlock(FVector(0, Y, 1000), FVector(0.10f, 0.9f, 0.035f));
    }

    // Central security vestibule: two paired sliding glass door sets.
    AddBlock(FVector(0, 360, 250), FVector(0.15f, 0.18f, 5));
    AddBlock(FVector(-150, 360, 250), FVector(0.12f, 0.18f, 5));
    AddBlock(FVector(0, -360, 250), FVector(0.15f, 0.18f, 5));

    if (UWorld* World = GetWorld())
    {
        World->SpawnActor<ABVSlidingDoor>(ABVSlidingDoor::StaticClass(), FVector(0, 360, 0), FRotator::ZeroRotator);
        World->SpawnActor<ABVSlidingDoor>(ABVSlidingDoor::StaticClass(), FVector(0, -360, 0), FRotator(0, 180, 0));
    }
}