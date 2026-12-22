#include "BVFacilityBuilder.h"
#include "BVSlidingDoor.h"
#include "BVElevator.h"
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
    // 84m x 60m underground footprint; all dimensions are centimetres.
    AddBlock(FVector(0, 0, -30), FVector(42, 30, 0.6f));
    AddBlock(FVector(0, 1500, 500), FVector(42, 0.6f, 10));
    AddBlock(FVector(0, -1500, 500), FVector(42, 0.6f, 10));
    AddBlock(FVector(2100, 0, 500), FVector(0.6f, 30, 10));
    AddBlock(FVector(-2100, 0, 500), FVector(0.6f, 30, 10));
    AddBlock(FVector(0, 0, 1030), FVector(42, 30, 0.6f));

    // Main circulation spine and separated secure wings.
    AddBlock(FVector(-900, 0, 500), FVector(0.25f, 15, 10));
    AddBlock(FVector(900, 0, 500), FVector(0.25f, 15, 10));

    const float PartitionX[] = {-1900, -1000, 1000, 1900};
    for (float X : PartitionX)
    {
        AddBlock(FVector(X, 760, 500), FVector(2.0f, 0.25f, 10));
        AddBlock(FVector(X, -760, 500), FVector(2.0f, 0.25f, 10));
    }

    const float RoomX[] = {-1500, -500, 500, 1500};
    for (float X : RoomX)
    {
        AddBlock(FVector(X, 1120, 500), FVector(4.8f, 0.18f, 10));
        AddBlock(FVector(X - 250, 930, 500), FVector(0.18f, 1.9f, 10));
        AddBlock(FVector(X + 250, 930, 500), FVector(0.18f, 1.9f, 10));
        AddBlock(FVector(X, -1120, 500), FVector(4.8f, 0.18f, 10));
        AddBlock(FVector(X - 250, -930, 500), FVector(0.18f, 1.9f, 10));
        AddBlock(FVector(X + 250, -930, 500), FVector(0.18f, 1.9f, 10));
    }

    // Exposed structural beams and service ceiling rails.
    for (int32 I = -3; I <= 3; ++I)
        AddBlock(FVector(I * 550.0f, 0, 980), FVector(0.10f, 29.0f, 0.18f));
    for (int32 I = -5; I <= 5; ++I)
        AddBlock(FVector(0, I * 250.0f, 1000), FVector(0.10f, 0.9f, 0.035f));

    auto AddCeilingLight = [this](const FVector& Location, float Intensity, float Radius)
    {
        UPointLightComponent* Light = NewObject<UPointLightComponent>(this);
        Light->SetupAttachment(SceneRoot);
        Light->SetRelativeLocation(Location);
        Light->SetIntensity(Intensity);
        Light->SetAttenuationRadius(Radius);
        Light->SetLightColor(FLinearColor(0.76f, 0.84f, 1.0f));
        Light->SetCastShadows(false);
        Light->RegisterComponent();
    };

    for (int32 I = -5; I <= 5; ++I)
        AddCeilingLight(FVector(0, I * 250.0f, 900), 2600.0f, 950.0f);
    for (float X : RoomX)
    {
        AddCeilingLight(FVector(X, 1030, 880), 1800.0f, 650.0f);
        AddCeilingLight(FVector(X, -1030, 880), 1800.0f, 650.0f);
    }

    if (UWorld* World = GetWorld())
    {
        World->SpawnActor<ABVSlidingDoor>(ABVSlidingDoor::StaticClass(), FVector(0, 360, 0), FRotator::ZeroRotator);
        World->SpawnActor<ABVSlidingDoor>(ABVSlidingDoor::StaticClass(), FVector(0, -360, 0), FRotator(0, 180, 0));
        World->SpawnActor<ABVElevator>(ABVElevator::StaticClass(), FVector(1650, -250, 0), FRotator::ZeroRotator);
    }
}