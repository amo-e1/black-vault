#include "BVFacilityBuilder.h"
#include "BVSlidingDoor.h"
#include "BVElevator.h"
#include "BVControlConsole.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/World.h"

ABVFacilityBuilder::ABVFacilityBuilder()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;
    if (Cylinder.Succeeded()) CylinderMesh = Cylinder.Object;
    if (Cone.Succeeded()) ConeMesh = Cone.Object;
}

void ABVFacilityBuilder::BeginPlay()
{
    Super::BeginPlay();
    BuildFacilityShell();
}

UStaticMeshComponent* ABVFacilityBuilder::AddBlock(const FVector& Location, const FVector& Scale,
    const FRotator& Rotation, bool bCollision)
{
    if (!CubeMesh) return nullptr;
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
    AddInstanceComponent(Part);
    Part->SetStaticMesh(CubeMesh);
    Part->SetupAttachment(SceneRoot);
    Part->SetRelativeLocation(Location);
    Part->SetRelativeRotation(Rotation);
    Part->SetRelativeScale3D(Scale);
    Part->SetCollisionEnabled(bCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    Part->SetCollisionProfileName(bCollision ? TEXT("BlockAll") : TEXT("NoCollision"));
    Part->RegisterComponent();
    return Part;
}

UPointLightComponent* ABVFacilityBuilder::AddFacilityLight(const FVector& Location, float Intensity, float Radius)
{
    UPointLightComponent* Light = NewObject<UPointLightComponent>(this);
    AddInstanceComponent(Light);
    Light->SetupAttachment(SceneRoot);
    Light->SetMobility(EComponentMobility::Movable);
    Light->SetRelativeLocation(Location);
    Light->SetIntensity(Intensity);
    Light->SetAttenuationRadius(Radius);
    Light->SetLightColor(FLinearColor(0.68f, 0.82f, 1.0f));
    Light->SetCastShadows(false);
    Light->RegisterComponent();
    FacilityLights.Add(Light);
    return Light;
}

UStaticMeshComponent* ABVFacilityBuilder::AddMonitor(const FVector& Location, const FVector& Scale, const FString& Caption)
{
    UStaticMeshComponent* Screen = AddBlock(Location, Scale, FRotator::ZeroRotator, false);
    if (Screen)
    {
        Screen->SetVisibility(bDisplaysOn, true);
        MonitorPanels.Add(Screen);
        UTextRenderComponent* Label = NewObject<UTextRenderComponent>(this);
        AddInstanceComponent(Label);
        Label->SetupAttachment(SceneRoot);
        Label->SetRelativeLocation(Location + FVector(0, -4.0f, 0));
        Label->SetRelativeRotation(FRotator(90, 0, 0));
        Label->SetWorldSize(27.0f);
        Label->SetTextRenderColor(FColor(65, 220, 255));
        Label->SetText(FText::FromString(Caption));
        Label->SetVisibility(bDisplaysOn, true);
        Label->RegisterComponent();
        MonitorLabels.Add(Label);
    }
    return Screen;
}

UStaticMeshComponent* ABVFacilityBuilder::AddMissilePart(UStaticMesh* Mesh, const FVector& Location,
    const FVector& Scale, const FRotator& Rotation)
{
    if (!Mesh) return nullptr;
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
    AddInstanceComponent(Part);
    Part->SetStaticMesh(Mesh);
    Part->SetupAttachment(SceneRoot);
    Part->SetRelativeLocation(Location);
    Part->SetRelativeRotation(Rotation);
    Part->SetRelativeScale3D(Scale);
    Part->SetCollisionProfileName(TEXT("BlockAll"));
    Part->SetVisibility(bMissileBayOpen, true);
    Part->RegisterComponent();
    MissileProps.Add(Part);
    return Part;
}

void ABVFacilityBuilder::SpawnControl(EBVControlType Type, const TCHAR* Label,
    const FVector& Location, int32 ElevatorFloor)
{
    const FRotator Facing = Type == EBVControlType::Elevator
        ? FRotator(0, 270, 0) : FRotator::ZeroRotator;
    if (ABVControlConsole* Console = GetWorld()->SpawnActor<ABVControlConsole>(
        ABVControlConsole::StaticClass(), Location, Facing))
        Console->Configure(this, Type, FText::FromString(FString(Label)), ElevatorFloor);
}

FString ABVFacilityBuilder::OperateControl(EBVControlType Type, int32 ElevatorFloor)
{
    switch (Type)
    {
    case EBVControlType::Power:
        bPowerOn = !bPowerOn;
        for (UPointLightComponent* Light : FacilityLights)
            if (Light) Light->SetVisibility(bPowerOn, true);
        return bPowerOn ? TEXT("FACILITY POWER: ONLINE") : TEXT("FACILITY POWER: OFFLINE");
    case EBVControlType::Displays:
        bDisplaysOn = !bDisplaysOn;
        for (UStaticMeshComponent* Screen : MonitorPanels)
            if (Screen) Screen->SetVisibility(bDisplaysOn, true);
        for (UTextRenderComponent* Label : MonitorLabels)
            if (Label) Label->SetVisibility(bDisplaysOn, true);
        return bDisplaysOn ? TEXT("MONITOR WALL: ONLINE") : TEXT("MONITOR WALL: STANDBY");
    case EBVControlType::Security:
        bSecurityLocked = !bSecurityLocked;
        for (ABVSlidingDoor* Door : SecurityDoors)
            if (Door) Door->SetLocked(bSecurityLocked);
        return bSecurityLocked ? TEXT("SECURITY LOCKDOWN: ACTIVE") : TEXT("SECURITY LOCKDOWN: RELEASED");
    case EBVControlType::MissileBay:
        bMissileBayOpen = !bMissileBayOpen;
        for (UStaticMeshComponent* Part : MissileProps)
            if (Part) Part->SetVisibility(bMissileBayOpen, true);
        return bMissileBayOpen ? TEXT("MISSILE DISPLAY: VISIBLE") : TEXT("MISSILE DISPLAY: HIDDEN");
    case EBVControlType::Elevator:
        if (MainElevator) MainElevator->CallElevator(ElevatorFloor);
        return TEXT("ELEVATOR REQUEST SENT");
    }
    return TEXT("UNKNOWN CONTROL");
}

void ABVFacilityBuilder::BuildMissileBay()
{
    const float BaseX = -1450.0f;
    const float BaseY = 820.0f;
    for (int32 I = 0; I < 3; ++I)
    {
        const float X = BaseX + I * 260.0f;
        // Decorative display geometry only; no functional weapon or launch mechanism.
        AddMissilePart(CylinderMesh, FVector(X, BaseY, 230.0f), FVector(0.34f, 0.34f, 4.3f));
        AddMissilePart(ConeMesh, FVector(X, BaseY, 475.0f), FVector(0.34f, 0.34f, 0.72f));
        AddMissilePart(CubeMesh, FVector(X + 34.0f, BaseY, 90.0f), FVector(0.55f, 0.045f, 0.28f));
        AddMissilePart(CubeMesh, FVector(X - 34.0f, BaseY, 90.0f), FVector(0.55f, 0.045f, 0.28f));
    }
}

void ABVFacilityBuilder::BuildFacilityShell()
{
    constexpr float FloorHeight = 1000.0f;
    for (int32 Level = 0; Level < 3; ++Level)
    {
        const float Z = Level * FloorHeight;
        AddBlock(FVector(-500, 0, Z - 30), FVector(32, 30, 0.6f));
        AddBlock(FVector(1900, 0, Z - 30), FVector(4, 30, 0.6f));
        AddBlock(FVector(1400, 900, Z - 30), FVector(6, 12, 0.6f));
        AddBlock(FVector(1400, -900, Z - 30), FVector(6, 12, 0.6f));
        AddBlock(FVector(0, 1500, Z + 500), FVector(42, 0.6f, 10));
        AddBlock(FVector(0, -1500, Z + 500), FVector(42, 0.6f, 10));
        AddBlock(FVector(2100, 0, Z + 500), FVector(0.6f, 30, 10));
        AddBlock(FVector(-2100, 0, Z + 500), FVector(0.6f, 30, 10));
        AddBlock(FVector(-700, -850, Z + 500), FVector(0.25f, 13, 10));
        AddBlock(FVector(-700, 850, Z + 500), FVector(0.25f, 13, 10));
        AddBlock(FVector(700, -850, Z + 500), FVector(0.25f, 13, 10));
        AddBlock(FVector(700, 850, Z + 500), FVector(0.25f, 13, 10));
        AddBlock(FVector(-1400, 0, Z + 500), FVector(7, 0.18f, 10));

        for (int32 I = -3; I <= 3; ++I)
            AddBlock(FVector(I * 550.0f, 0, Z + 940), FVector(0.10f, 29.0f, 0.18f), FRotator::ZeroRotator, false);
        AddFacilityLight(FVector(0, -950, Z + 850), 3200.0f, 1000.0f);
        AddFacilityLight(FVector(0, 250, Z + 850), 3000.0f, 1000.0f);
        AddFacilityLight(FVector(-1400, 850, Z + 850), 2600.0f, 850.0f);
        AddFacilityLight(FVector(1400, -850, Z + 850), 2400.0f, 750.0f);

        if (ABVSlidingDoor* LeftDoor = GetWorld()->SpawnActor<ABVSlidingDoor>(
            ABVSlidingDoor::StaticClass(), FVector(-700, 0, Z), FRotator::ZeroRotator))
            SecurityDoors.Add(LeftDoor);
        if (ABVSlidingDoor* RightDoor = GetWorld()->SpawnActor<ABVSlidingDoor>(
            ABVSlidingDoor::StaticClass(), FVector(700, 0, Z), FRotator::ZeroRotator))
            SecurityDoors.Add(RightDoor);
    }

    AddBlock(FVector(1700, 0, 1500), FVector(0.18f, 3, 30));
    AddBlock(FVector(1400, 300, 1500), FVector(6, 0.18f, 30));
    AddBlock(FVector(1400, -300, 1500), FVector(6, 0.18f, 30));
    AddBlock(FVector(0, 0, 3030), FVector(42, 30, 0.6f));

    AddMonitor(FVector(-1750.0f, 1420.0f, 1650.0f), FVector(1.0f, 0.045f, 0.78f), TEXT("CAM 01 // NORTH ACCESS"));
    AddMonitor(FVector(-1520.0f, 1420.0f, 1650.0f), FVector(1.0f, 0.045f, 0.78f), TEXT("CAM 02 // LIFT LOBBY"));
    AddMonitor(FVector(-1290.0f, 1420.0f, 1650.0f), FVector(1.0f, 0.045f, 0.78f), TEXT("CAM 03 // OPERATIONS"));
    AddMonitor(FVector(-1060.0f, 1420.0f, 1650.0f), FVector(1.0f, 0.045f, 0.78f), TEXT("CAM 04 // DISPLAY BAY"));

    MainElevator = GetWorld()->SpawnActor<ABVElevator>(
        ABVElevator::StaticClass(), FVector(1400, 0, 0), FRotator::ZeroRotator);
    if (MainElevator)
    {
        for (int32 Level = 0; Level < 3; ++Level)
        {
            ABVSlidingDoor* LandingDoor = GetWorld()->SpawnActor<ABVSlidingDoor>(
                ABVSlidingDoor::StaticClass(), FVector(1100, 0, Level * FloorHeight), FRotator::ZeroRotator);
            if (LandingDoor)
            {
                SecurityDoors.Add(LandingDoor);
                MainElevator->RegisterLandingDoor(LandingDoor, Level);
            }
        }
    }

    BuildMissileBay();
    SpawnControl(EBVControlType::Power, TEXT("FACILITY POWER"), FVector(-420, -800, 0));
    SpawnControl(EBVControlType::Displays, TEXT("MONITOR WALL"), FVector(-140, -800, 0));
    SpawnControl(EBVControlType::Security, TEXT("SECURITY LOCKDOWN"), FVector(140, -800, 0));
    SpawnControl(EBVControlType::MissileBay, TEXT("MISSILE DISPLAY BAY"), FVector(420, -800, 0));
    for (int32 Level = 0; Level < 3; ++Level)
        SpawnControl(EBVControlType::Elevator, TEXT("CALL ELEVATOR - THIS LEVEL"),
            FVector(900, 0, Level * FloorHeight), Level);
}
