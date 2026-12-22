#include "BVFacilityBuilder.h"
#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"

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
    Part->SetWorldLocation(Location);
    Part->SetWorldRotation(Rotation);
    Part->SetWorldScale3D(Scale);
    Part->SetCollisionProfileName(TEXT("BlockAll"));
    Part->RegisterComponent();
    Part->AttachToComponent(SceneRoot, FAttachmentTransformRules::KeepWorldTransform);
}

void ABVFacilityBuilder::BuildFacilityShell()
{
    // Layout dimensions are in centimetres. This is a navigable blockout, not the final art pass.
    AddBlock(FVector(0, 0, -30), FVector(42, 30, 0.6f));                 // main floor
    AddBlock(FVector(0, 1500, 500), FVector(42, 0.6f, 10));              // north wall
    AddBlock(FVector(0, -1500, 500), FVector(42, 0.6f, 10));             // south wall
    AddBlock(FVector(2100, 0, 500), FVector(0.6f, 30, 10));             // east wall
    AddBlock(FVector(-2100, 0, 500), FVector(0.6f, 30, 10));             // west wall
    AddBlock(FVector(0, 0, 1030), FVector(42, 30, 0.6f));                // ceiling

    // Cross corridors and partitioned operational wings.
    AddBlock(FVector(-900, 0, 500), FVector(0.25f, 15, 10));
    AddBlock(FVector(900, 0, 500), FVector(0.25f, 15, 10));
    AddBlock(FVector(0, 760, 500), FVector(20, 0.25f, 10));
    AddBlock(FVector(0, -760, 500), FVector(20, 0.25f, 10));

    // Doorway frames and actual sliding door actors at the central security threshold.
    AddBlock(FVector(0, 360, 250), FVector(0.15f, 0.18f, 5));
    AddBlock(FVector(-150, 360, 250), FVector(0.12f, 0.18f, 5));
    if (UWorld* World = GetWorld())
    {
        World->SpawnActor<ABVSlidingDoor>(ABVSlidingDoor::StaticClass(), FVector(0, 360, 250), FRotator::ZeroRotator);
        World->SpawnActor<ABVSlidingDoor>(ABVSlidingDoor::StaticClass(), FVector(0, -360, 250), FRotator(0, 180, 0));
    }
}