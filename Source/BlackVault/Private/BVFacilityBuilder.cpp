#include "BVFacilityBuilder.h"
#include "BVSlidingDoor.h"
#include "BVElevator.h"
#include "BVControlConsole.h"
#include "BVVehicleBay.h"
#include "BVAccessCard.h"
#include "BVDesertTerrain.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/SceneComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Engine/World.h"

ABVFacilityBuilder::ABVFacilityBuilder()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.05f;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;
    if (Cylinder.Succeeded()) CylinderMesh = Cylinder.Object;
    if (Cone.Succeeded()) ConeMesh = Cone.Object;

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> CCTVMaterial(TEXT("/Game/BVAssets/Materials/M_BV_CCTV.M_BV_CCTV"));
    if (CCTVMaterial.Succeeded()) MonitorMaterial = CCTVMaterial.Object;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Concrete(TEXT("/Game/BVAssets/Materials/M_BV_Concrete.M_BV_Concrete"));
    if (Concrete.Succeeded()) ConcreteMaterial = Concrete.Object;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Desert(TEXT("/Game/BVAssets/Materials/M_BV_DesertGround.M_BV_DesertGround"));
    if (Desert.Succeeded()) DesertGroundMaterial = Desert.Object;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Gravel(TEXT("/Game/BVAssets/Materials/M_BV_GravelRoad.M_BV_GravelRoad"));
    if (Gravel.Succeeded()) GravelRoadMaterial = Gravel.Object;
}

void ABVFacilityBuilder::BeginPlay()
{
    Super::BeginPlay();
    BuildFacilityShell();
    BuildMountainApproach();
}

void ABVFacilityBuilder::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // Refresh the remote elevator console readouts only when its state changes.
    if (MainElevator)
    {
        const int32 CurrentFloor = MainElevator->GetCurrentFloor();
        const int32 TargetFloor = MainElevator->GetTargetFloor();
        const bool bMoving = MainElevator->IsMoving();
        const bool bOperational = MainElevator->IsOperational();

        if (CurrentFloor != LastConsoleElevatorFloor
            || TargetFloor != LastConsoleElevatorTarget
            || bMoving != bLastConsoleElevatorMoving
            || bOperational != bLastConsoleElevatorOperational)
        {
            LastConsoleElevatorFloor = CurrentFloor;
            LastConsoleElevatorTarget = TargetFloor;
            bLastConsoleElevatorMoving = bMoving;
            bLastConsoleElevatorOperational = bOperational;
            RefreshControlConsoleStatuses();
        }
    }

    if (bVentilationOn && HasFacilityPower())
    {
        for (USceneComponent* Rotor : VentilationRotors)
            if (Rotor) Rotor->AddLocalRotation(FRotator(0.0f, 0.0f, 420.0f * DeltaSeconds));
    }

    if (bAlarmActive && HasFacilityPower())
    {
        AlarmFlashAccumulator += DeltaSeconds;
        if (AlarmFlashAccumulator >= 0.35f)
        {
            AlarmFlashAccumulator = 0.0f;
            bAlarmFlashPhase = !bAlarmFlashPhase;
            for (UPointLightComponent* Beacon : AlarmBeacons)
                if (Beacon) Beacon->SetVisibility(bAlarmFlashPhase, true);
        }
    }
    else
    {
        for (UPointLightComponent* Beacon : AlarmBeacons)
            if (Beacon) Beacon->SetVisibility(false, true);
    }

    if (!HasCriticalEquipmentPower() || !bDisplaysOn || CctvCameras.Num() == 0) return;
    CctvCaptureAccumulator += DeltaSeconds;
    if (CctvCaptureAccumulator >= 0.25f)
    {
        CctvCaptureAccumulator = 0.0f;
        CaptureSecurityFeeds();
    }
}

void ABVFacilityBuilder::CaptureSecurityFeeds()
{
    for (USceneCaptureComponent2D* Camera : CctvCameras)
        if (Camera) Camera->CaptureScene();
}

UStaticMeshComponent* ABVFacilityBuilder::AddBlock(const FVector& Location, const FVector& Scale,
    const FRotator& Rotation, bool bCollision)
{
    if (!CubeMesh) return nullptr;
    UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
    AddInstanceComponent(Part);
    Part->SetStaticMesh(CubeMesh);
    if (ConcreteMaterial) Part->SetMaterial(0, ConcreteMaterial);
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

void ABVFacilityBuilder::AddCeilingFixture(const FVector& Location, float LengthCm, float WidthCm)
{
    static UMaterialInterface* Metal = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));
    static UMaterialInterface* Glow = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));

    // Recessed metal housing with a narrow luminous diffuser face.
    UStaticMeshComponent* Housing = AddBlock(
        Location, FVector(LengthCm / 100.0f, WidthCm / 100.0f, 0.08f),
        FRotator::ZeroRotator, false);
    if (Housing && Metal) Housing->SetMaterial(0, Metal);

    UStaticMeshComponent* Diffuser = AddBlock(
        Location + FVector(0, 0, -5.5f),
        FVector(FMath::Max(50.0f, LengthCm - 24.0f) / 100.0f,
            FMath::Max(20.0f, WidthCm - 18.0f) / 100.0f, 0.025f),
        FRotator::ZeroRotator, false);
    if (Diffuser && Glow)
    {
        Diffuser->SetMaterial(0, Glow);
        Diffuser->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Diffuser->SetCanEverAffectNavigation(false);
        CeilingDiffusers.Add(Diffuser);
    }
}

UStaticMeshComponent* ABVFacilityBuilder::AddMonitor(const FVector& Location, const FVector& Scale,
    const FString& Caption, const FVector& CameraLocation, const FRotator& CameraRotation)
{
    UStaticMeshComponent* Screen = AddBlock(Location, Scale, FRotator::ZeroRotator, false);
    if (!Screen) return nullptr;

    Screen->SetVisibility(HasFacilityPower() && bDisplaysOn, true);
    Screen->SetHiddenInSceneCapture(true);
    MonitorPanels.Add(Screen);

    UTextureRenderTarget2D* Target = NewObject<UTextureRenderTarget2D>(this);
    Target->RenderTargetFormat = ETextureRenderTargetFormat::RTF_RGBA8;
    Target->ClearColor = FLinearColor::Black;
    Target->InitAutoFormat(512, 288);
    Target->UpdateResourceImmediate(true);
    CctvTargets.Add(Target);

    USceneCaptureComponent2D* Camera = NewObject<USceneCaptureComponent2D>(this);
    AddInstanceComponent(Camera);
    Camera->SetupAttachment(SceneRoot);
    Camera->SetRelativeLocation(CameraLocation);
    Camera->SetRelativeRotation(CameraRotation);
    Camera->TextureTarget = Target;
    Camera->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
    Camera->bCaptureEveryFrame = false;
    Camera->bCaptureOnMovement = false;
    Camera->FOVAngle = 88.0f;
    Camera->MaxViewDistanceOverride = 18000.0f;
    Camera->RegisterComponent();
    CctvCameras.Add(Camera);

    if (MonitorMaterial)
    {
        UMaterialInstanceDynamic* FeedMaterial = UMaterialInstanceDynamic::Create(MonitorMaterial, Screen);
        if (FeedMaterial)
        {
            FeedMaterial->SetTextureParameterValue(FName(TEXT("FeedTexture")), Target);
            Screen->SetMaterial(0, FeedMaterial);
        }
    }

    UTextRenderComponent* Label = NewObject<UTextRenderComponent>(this);
    AddInstanceComponent(Label);
    Label->SetupAttachment(SceneRoot);
    Label->SetRelativeLocation(Location + FVector(0, -4.0f, 0));
    Label->SetRelativeRotation(FRotator(90, 0, 0));
    Label->SetWorldSize(12.5f);
    Label->SetTextRenderColor(FColor(65, 220, 255));
    Label->SetText(FText::FromString(Caption));
    Label->SetVisibility(HasFacilityPower() && bDisplaysOn, true);
    Label->SetHiddenInSceneCapture(true);
    Label->RegisterComponent();
    MonitorLabels.Add(Label);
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
    {
        Console->Configure(this, Type, FText::FromString(FString(Label)), ElevatorFloor);
        ControlConsoles.Add(Console);
        Console->UpdateStatus(GetControlStatus(Type, ElevatorFloor));
    }
}

FString ABVFacilityBuilder::GetControlStatus(EBVControlType Type, int32 ElevatorFloor) const
{
    switch (Type)
    {
    case EBVControlType::Power:
        return bPowerOn ? TEXT("FACILITY POWER: ONLINE") : TEXT("FACILITY POWER: OFFLINE");
    case EBVControlType::Displays:
        if (!bDisplaysOn) return TEXT("MONITOR WALL: STANDBY");
        return HasCriticalEquipmentPower()
            ? TEXT("MONITOR WALL: ONLINE")
            : TEXT("MONITOR WALL: NO SUPPLY");
    case EBVControlType::Security:
        return bSecurityLocked
            ? TEXT("SECURITY: LOCKDOWN ACTIVE")
            : TEXT("SECURITY: RELEASED");
    case EBVControlType::MissileBay:
        if (bSecurityLocked) return TEXT("MISSILE BAY: LOCKDOWN ACTIVE");
        return bMissileBayOpen
            ? TEXT("MISSILE BAY: OPEN")
            : TEXT("MISSILE BAY: SEALED");
    case EBVControlType::Generator:
        if (!bGeneratorOn) return TEXT("BACKUP GENERATOR: STANDBY");
        return bPowerOn
            ? TEXT("BACKUP GENERATOR: RUNNING / STANDBY")
            : TEXT("BACKUP GENERATOR: RUNNING / SUPPLYING");
    case EBVControlType::Ventilation:
        if (!bVentilationOn) return TEXT("VENTILATION: STOPPED");
        return HasFacilityPower()
            ? TEXT("VENTILATION: RUNNING")
            : TEXT("VENTILATION: NO SUPPLY");
    case EBVControlType::Alarm:
        if (!bAlarmActive) return TEXT("FACILITY ALARM: CLEARED");
        return HasFacilityPower()
            ? TEXT("FACILITY ALARM: ACTIVE")
            : TEXT("ALARM ARMED / NO POWER");
    case EBVControlType::CriticalEquipment:
        if (!bCriticalEquipmentOn) return TEXT("CRITICAL EQUIPMENT BUS: DISABLED");
        return HasFacilityPower()
            ? TEXT("CRITICAL EQUIPMENT BUS: ENABLED")
            : TEXT("CRITICAL EQUIPMENT BUS: NO SUPPLY");
    case EBVControlType::Elevator:
        if (!MainElevator || !MainElevator->IsOperational())
            return TEXT("ELEVATOR POWER OFF");
        if (MainElevator->IsMoving())
        {
            const int32 RequestedFloor = MainElevator->GetTargetFloor();
            const TCHAR* Destination = RequestedFloor == 0 ? TEXT("G")
                : (RequestedFloor == 1 ? TEXT("01") : TEXT("02"));
            return FString::Printf(TEXT("ELEVATOR: TRAVELLING TO %s"), Destination);
        }
        else
        {
            const int32 CurrentFloor = MainElevator->GetCurrentFloor();
            const TCHAR* FloorName = CurrentFloor == 0 ? TEXT("G")
                : (CurrentFloor == 1 ? TEXT("01") : TEXT("02"));
            return FString::Printf(TEXT("ELEVATOR: FLOOR %s / READY"), FloorName);
        }
    }
    return TEXT("UNKNOWN CONTROL");
}

void ABVFacilityBuilder::RefreshControlConsoleStatuses()
{
    for (ABVControlConsole* Console : ControlConsoles)
    {
        if (!Console) continue;
        Console->UpdateStatus(GetControlStatus(
            Console->GetControlType(), Console->GetElevatorFloor()));
    }
}

FString ABVFacilityBuilder::OperateControl(EBVControlType Type, int32 ElevatorFloor)
{
    switch (Type)
    {
    case EBVControlType::Power:
        bPowerOn = !bPowerOn;
        for (UPointLightComponent* Light : FacilityLights)
            if (Light) Light->SetVisibility(bPowerOn, true);
        for (UStaticMeshComponent* Diffuser : CeilingDiffusers)
            if (Diffuser) Diffuser->SetVisibility(bPowerOn, true);
        for (UPointLightComponent* Light : BackupLights)
            if (Light) Light->SetVisibility(!bPowerOn && bGeneratorOn, true);
        for (UStaticMeshComponent* Lens : BackupLightLenses)
            if (Lens) Lens->SetVisibility(!bPowerOn && bGeneratorOn, true);
        for (UStaticMeshComponent* Screen : MonitorPanels)
            if (Screen) Screen->SetVisibility(HasFacilityPower() && bDisplaysOn, true);
        for (UTextRenderComponent* Label : MonitorLabels)
            if (Label) Label->SetVisibility(HasFacilityPower() && bDisplaysOn, true);
        for (ABVSlidingDoor* Door : SecurityDoors)
            if (Door) Door->SetPowered(HasFacilityPower());
        if (MainElevator) MainElevator->SetCabinPowerEnabled(HasFacilityPower());
        RefreshCriticalEquipmentPower();
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::Displays:
        bDisplaysOn = !bDisplaysOn;
        RefreshCriticalEquipmentPower();
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::Security:
        bSecurityLocked = !bSecurityLocked;
        for (ABVSlidingDoor* Door : SecurityDoors)
            if (Door) Door->SetLocked(bSecurityLocked);
        if (MissileBayDoor)
            MissileBayDoor->SetLocked(bSecurityLocked || !bMissileBayOpen);
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::MissileBay:
        bMissileBayOpen = !bMissileBayOpen;
        for (UStaticMeshComponent* Part : MissileProps)
            if (Part) Part->SetVisibility(bMissileBayOpen, true);
        if (MissileBayDoor)
        {
            MissileBayDoor->SetLocked(bSecurityLocked || !bMissileBayOpen);
            MissileBayDoor->SetDoorStatus(
                bMissileBayOpen ? TEXT("MISSILE BAY / ACCESS GRANTED") : TEXT("MISSILE BAY / SEALED"));
        }
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::Generator:
        bGeneratorOn = !bGeneratorOn;
        for (UPointLightComponent* Light : GeneratorIndicators)
            if (Light) Light->SetVisibility(bGeneratorOn, true);
        for (UPointLightComponent* Light : BackupLights)
            if (Light) Light->SetVisibility(!bPowerOn && bGeneratorOn, true);
        for (UStaticMeshComponent* Lens : BackupLightLenses)
            if (Lens) Lens->SetVisibility(!bPowerOn && bGeneratorOn, true);
        for (UStaticMeshComponent* Screen : MonitorPanels)
            if (Screen) Screen->SetVisibility(HasFacilityPower() && bDisplaysOn, true);
        for (UTextRenderComponent* Label : MonitorLabels)
            if (Label) Label->SetVisibility(HasFacilityPower() && bDisplaysOn, true);
        for (ABVSlidingDoor* Door : SecurityDoors)
            if (Door) Door->SetPowered(HasFacilityPower());
        if (MainElevator) MainElevator->SetCabinPowerEnabled(HasFacilityPower());
        RefreshCriticalEquipmentPower();
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::Ventilation:
        bVentilationOn = !bVentilationOn;
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::Alarm:
        bAlarmActive = !bAlarmActive;
        bAlarmFlashPhase = bAlarmActive;
        for (UPointLightComponent* Beacon : AlarmBeacons)
            if (Beacon) Beacon->SetVisibility(bAlarmActive && HasFacilityPower(), true);
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::CriticalEquipment:
        bCriticalEquipmentOn = !bCriticalEquipmentOn;
        RefreshCriticalEquipmentPower();
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    case EBVControlType::Elevator:
        if (!MainElevator || !MainElevator->IsOperational()) return TEXT("ELEVATOR POWER OFF");
        MainElevator->CallElevator(ElevatorFloor);
        RefreshControlConsoleStatuses();
        return GetControlStatus(Type, ElevatorFloor);
    }
    return TEXT("UNKNOWN CONTROL");
}

USceneComponent* ABVFacilityBuilder::AddVentilationFan(const FVector& Location)
{
    USceneComponent* Rotor = NewObject<USceneComponent>(this);
    AddInstanceComponent(Rotor);
    Rotor->SetupAttachment(SceneRoot);
    Rotor->SetRelativeLocation(Location);
    Rotor->RegisterComponent();

    UStaticMeshComponent* BladeA = NewObject<UStaticMeshComponent>(this);
    AddInstanceComponent(BladeA);
    BladeA->SetStaticMesh(CubeMesh);
    BladeA->SetupAttachment(Rotor);
    BladeA->SetRelativeScale3D(FVector(0.08f, 1.25f, 0.08f));
    BladeA->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BladeA->RegisterComponent();

    UStaticMeshComponent* BladeB = NewObject<UStaticMeshComponent>(this);
    AddInstanceComponent(BladeB);
    BladeB->SetStaticMesh(CubeMesh);
    BladeB->SetupAttachment(Rotor);
    BladeB->SetRelativeRotation(FRotator(0, 0, 90));
    BladeB->SetRelativeScale3D(FVector(0.08f, 1.25f, 0.08f));
    BladeB->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BladeB->RegisterComponent();

    UStaticMeshComponent* Hub = NewObject<UStaticMeshComponent>(this);
    AddInstanceComponent(Hub);
    Hub->SetStaticMesh(CylinderMesh);
    Hub->SetupAttachment(Rotor);
    Hub->SetRelativeScale3D(FVector(0.32f, 0.32f, 0.12f));
    Hub->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Hub->RegisterComponent();

    VentilationRotors.Add(Rotor);
    return Rotor;
}

void ABVFacilityBuilder::BuildUtilitySystems()
{
    // Upper-level generator bay: twin display housings, fuel cylinders and status lamps.
    for (int32 Index = 0; Index < 2; ++Index)
    {
        const float X = 1320.0f + Index * 520.0f;
        AddBlock(FVector(X, -980, 1262.5f), FVector(3.0f, 1.1f, 1.25f));
        AddBlock(FVector(X, -1160, 1255.0f), FVector(0.42f, 0.42f, 1.1f));
        UPointLightComponent* Indicator = NewObject<UPointLightComponent>(this);
        AddInstanceComponent(Indicator);
        Indicator->SetupAttachment(SceneRoot);
        Indicator->SetMobility(EComponentMobility::Movable);
        Indicator->SetRelativeLocation(FVector(X - 100, -880, 1420));
        Indicator->SetLightColor(FLinearColor(0.1f, 1.0f, 0.25f));
        Indicator->SetIntensity(700.0f);
        Indicator->SetAttenuationRadius(220.0f);
        Indicator->SetCastShadows(false);
        Indicator->SetVisibility(false);
        Indicator->RegisterComponent();
        GeneratorIndicators.Add(Indicator);
    }

    // Ceiling ventilation rotors in maintenance and research areas.
    AddVentilationFan(FVector(1450, -1180, 485));
    AddVentilationFan(FVector(1450, 1180, 1085));
    AddVentilationFan(FVector(1450, -1180, 1685));

    // Backup corridor lamps run only when the main supply is down and the generator is on.
    for (int32 Level = 0; Level < 3; ++Level)
    {
        UPointLightComponent* Backup = NewObject<UPointLightComponent>(this);
        AddInstanceComponent(Backup);
        Backup->SetupAttachment(SceneRoot);
        Backup->SetMobility(EComponentMobility::Movable);
        Backup->SetRelativeLocation(FVector(0, -1450, Level * 600.0f + 420.0f));
        Backup->SetLightColor(FLinearColor(1.0f, 0.55f, 0.18f));
        Backup->SetIntensity(850.0f);
        Backup->SetAttenuationRadius(500.0f);
        Backup->SetCastShadows(false);
        Backup->SetVisibility(false);
        Backup->RegisterComponent();
        BackupLights.Add(Backup);
    }

    // Four low-power emergency fixtures keep the full mountain tunnel navigable during a main-grid outage.
    for (int32 Index = 0; Index < 4; ++Index)
    {
        UPointLightComponent* TunnelBackup = NewObject<UPointLightComponent>(this);
        AddInstanceComponent(TunnelBackup);
        TunnelBackup->SetupAttachment(SceneRoot);
        TunnelBackup->SetMobility(EComponentMobility::Movable);
        TunnelBackup->SetRelativeLocation(FVector(2750.0f + Index * 850.0f, 0, 430.0f));
        TunnelBackup->SetLightColor(FLinearColor(1.0f, 0.62f, 0.30f));
        TunnelBackup->SetIntensity(950.0f);
        TunnelBackup->SetAttenuationRadius(600.0f);
        TunnelBackup->SetCastShadows(false);
        TunnelBackup->SetVisibility(false);
        TunnelBackup->RegisterComponent();
        BackupLights.Add(TunnelBackup);
    }

    // Red alarm beacons are separate from the normal white-blue facility lighting.
    for (int32 Level = 0; Level < 3; ++Level)
    {
        UPointLightComponent* Beacon = NewObject<UPointLightComponent>(this);
        AddInstanceComponent(Beacon);
        Beacon->SetupAttachment(SceneRoot);
        Beacon->SetMobility(EComponentMobility::Movable);
        Beacon->SetRelativeLocation(FVector(0, 0, Level * 600.0f + 500.0f));
        Beacon->SetLightColor(FLinearColor(1.0f, 0.015f, 0.01f));
        Beacon->SetIntensity(1800.0f);
        Beacon->SetAttenuationRadius(750.0f);
        Beacon->SetCastShadows(false);
        Beacon->SetVisibility(false);
        Beacon->RegisterComponent();
        AlarmBeacons.Add(Beacon);
    }
}

void ABVFacilityBuilder::RefreshCriticalEquipmentPower()
{
    const bool bAvailable = HasCriticalEquipmentPower();

    for (UStaticMeshComponent* Display : CriticalEquipmentDisplays)
        if (Display) Display->SetVisibility(bAvailable, true);
    for (UPointLightComponent* Indicator : CriticalEquipmentIndicators)
        if (Indicator) Indicator->SetVisibility(bAvailable, true);

    // The operations monitor wall and its CCTV capture pipeline share the critical bus.
    for (UStaticMeshComponent* Screen : MonitorPanels)
        if (Screen) Screen->SetVisibility(bAvailable && bDisplaysOn, true);
    for (UTextRenderComponent* Label : MonitorLabels)
        if (Label) Label->SetVisibility(bAvailable && bDisplaysOn, true);
}

void ABVFacilityBuilder::BuildMissileBay()
{
    const float BaseX = -1450.0f;
    const float BaseY = -820.0f;
    for (int32 I = 0; I < 3; ++I)
    {
        const float X = BaseX + I * 260.0f;
        AddMissilePart(CubeMesh, FVector(X, BaseY, 35.0f), FVector(0.9f, 0.9f, 0.35f));
        // Decorative display geometry only; no functional weapon or launch mechanism.
        AddMissilePart(CylinderMesh, FVector(X, BaseY, 230.0f), FVector(0.34f, 0.34f, 4.3f));
        AddMissilePart(ConeMesh, FVector(X, BaseY, 475.0f), FVector(0.34f, 0.34f, 0.72f));
        AddMissilePart(CubeMesh, FVector(X + 65.0f, BaseY, 90.0f), FVector(0.75f, 0.045f, 0.28f));
        AddMissilePart(CubeMesh, FVector(X - 65.0f, BaseY, 90.0f), FVector(0.75f, 0.045f, 0.28f));
    }
}

void ABVFacilityBuilder::BuildRoomInteriors()
{
    constexpr float FloorHeight = 600.0f;
    // Level 0 east/south: a logistics and maintenance bay blockout.
    AddBlock(FVector(1450, -900, 95), FVector(4.8f, 1.35f, 0.38f));
    AddBlock(FVector(1850, -1180, 115), FVector(1.25f, 0.6f, 1.15f));
    AddBlock(FVector(1850, -860, 115), FVector(1.25f, 0.6f, 1.15f));
    AddBlock(FVector(1000, -1180, 100), FVector(0.75f, 1.1f, 0.75f));

    // Level 1 west/north: command desk beneath the four surveillance display positions.
    AddBlock(FVector(-1420, 1280, FloorHeight + 37.5f), FVector(8.0f, 1.15f, 0.75f));
    for (int32 I = 0; I < 4; ++I)
    {
        const float X = -1840.0f + I * 280.0f;
        AddBlock(FVector(X, 1200, FloorHeight + 50.0f), FVector(0.65f, 0.18f, 0.38f), FRotator::ZeroRotator, false);
    }

    // Level 2 east/north: research benches and equipment cabinets.
    AddBlock(FVector(1450, 880, 2 * FloorHeight + 70.0f), FVector(5.8f, 1.15f, 0.28f));
    AddBlock(FVector(1850, 1120, 2 * FloorHeight + 70.0f), FVector(0.9f, 0.65f, 1.4f));
    AddBlock(FVector(1100, 1120, 2 * FloorHeight + 70.0f), FVector(0.9f, 0.65f, 1.4f));
    AddBlock(FVector(1450, 1220, 2 * FloorHeight + 120.0f), FVector(2.8f, 0.35f, 0.85f));

    // Level 1 east/south: crew-support room blockout, separated from maintenance and generator bays.
    AddBlock(FVector(1450, -850, FloorHeight + 65.0f), FVector(4.8f, 1.05f, 0.24f));
    AddBlock(FVector(1050, -1120, FloorHeight + 110.0f), FVector(1.5f, 0.85f, 0.55f));
    AddBlock(FVector(1780, -1120, FloorHeight + 110.0f), FVector(1.5f, 0.85f, 0.55f));
    AddBlock(FVector(1450, -1220, FloorHeight + 110.0f), FVector(1.0f, 0.8f, 0.55f));

    UMaterialInterface* EquipmentMetal = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));
    UMaterialInterface* InterfaceGlow = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));

    auto ApplyMetal = [EquipmentMetal](UStaticMeshComponent* Component)
    {
        if (Component && EquipmentMetal) Component->SetMaterial(0, EquipmentMetal);
    };
    auto ApplyGlow = [InterfaceGlow](UStaticMeshComponent* Component)
    {
        if (Component && InterfaceGlow) Component->SetMaterial(0, InterfaceGlow);
    };

    auto AddRoomSign = [this, EquipmentMetal, InterfaceGlow](
        const FVector& Location, const TCHAR* Caption, bool bFacePositiveY)
    {
        UStaticMeshComponent* Plate = AddBlock(
            Location, FVector(1.45f, 0.08f, 0.36f), FRotator::ZeroRotator, false);
        if (Plate && EquipmentMetal) Plate->SetMaterial(0, EquipmentMetal);

        UTextRenderComponent* Text = NewObject<UTextRenderComponent>(this);
        AddInstanceComponent(Text);
        Text->SetupAttachment(SceneRoot);
        Text->SetRelativeLocation(Location + FVector(0, bFacePositiveY ? 5.0f : -5.0f, 0));
        Text->SetRelativeRotation(FRotator(90, bFacePositiveY ? 180.0f : 0.0f, 0));
        Text->SetWorldSize(9.0f);
        Text->SetTextRenderColor(FColor(75, 220, 255));
        Text->SetText(FText::FromString(FString(Caption)));
        Text->SetHorizontalAlignment(EHTA_Center);
        Text->SetVerticalAlignment(EVRTA_TextCenter);
        Text->RegisterComponent();

        UStaticMeshComponent* StatusStrip = AddBlock(
            Location + FVector(0, bFacePositiveY ? 6.0f : -6.0f, -20.0f),
            FVector(1.1f, 0.025f, 0.025f), FRotator::ZeroRotator, false);
        if (StatusStrip && InterfaceGlow) StatusStrip->SetMaterial(0, InterfaceGlow);
    };

    // Signs face the actual room side, not the corridor or the opposite wing.
    AddRoomSign(FVector(-1850, -15, 340), TEXT("LEVEL G  /  MISSILE DISPLAY"), false);
    AddRoomSign(FVector(-1850, 15, FloorHeight + 340), TEXT("LEVEL 01  /  OPERATIONS"), true);
    AddRoomSign(FVector(1000, 15, 2 * FloorHeight + 340), TEXT("LEVEL 02  /  RESTRICTED RESEARCH"), true);

    AddRoomSign(FVector(400, -15, 340), TEXT("LEVEL G  /  MAINTENANCE"), false);
    AddRoomSign(FVector(400, -15, FloorHeight + 340), TEXT("LEVEL 01  /  CREW SUPPORT"), false);
    AddRoomSign(FVector(400, -15, 2 * FloorHeight + 340), TEXT("LEVEL 02  /  GENERATOR & POWER"), false);

    // Level 1 operations room: four server cabinets with front status panels and live indicator lamps.
    for (int32 Index = 0; Index < 4; ++Index)
    {
        const float RackY = 260.0f + Index * 255.0f;
        UStaticMeshComponent* Rack = AddBlock(
            FVector(-1970, RackY, FloorHeight + 110), FVector(0.72f, 0.82f, 2.2f));
        ApplyMetal(Rack);

        UStaticMeshComponent* RackFace = AddBlock(
            FVector(-1928, RackY, FloorHeight + 140), FVector(0.035f, 0.54f, 0.72f),
            FRotator::ZeroRotator, false);
        ApplyGlow(RackFace);
        if (RackFace) CriticalEquipmentDisplays.Add(RackFace);

        for (int32 Shelf = 0; Shelf < 3; ++Shelf)
        {
            UStaticMeshComponent* DriveTray = AddBlock(
                FVector(-1925, RackY, FloorHeight + 85.0f + Shelf * 48.0f),
                FVector(0.04f, 0.46f, 0.035f), FRotator::ZeroRotator, false);
            ApplyMetal(DriveTray);
        }

        if (UPointLightComponent* RackIndicator = AddFacilityLight(
            FVector(-1915, RackY - 18, FloorHeight + 175), 95.0f, 90.0f))
        {
            RackIndicator->SetLightColor(FLinearColor(0.08f, 0.95f, 0.35f));
            CriticalEquipmentIndicators.Add(RackIndicator);
        }
    }

    // Level 2 research room: instrument benches and three tall equipment cabinets.
    for (int32 Index = 0; Index < 3; ++Index)
    {
        const float CabinetY = 360.0f + Index * 360.0f;
        UStaticMeshComponent* Cabinet = AddBlock(
            FVector(1990, CabinetY, 2 * FloorHeight + 110), FVector(0.42f, 0.72f, 2.2f));
        ApplyMetal(Cabinet);

        UStaticMeshComponent* CabinetDisplay = AddBlock(
            FVector(1965, CabinetY, 2 * FloorHeight + 145), FVector(0.035f, 0.42f, 0.34f),
            FRotator::ZeroRotator, false);
        ApplyGlow(CabinetDisplay);
        if (CabinetDisplay) CriticalEquipmentDisplays.Add(CabinetDisplay);
    }

    for (int32 Index = 0; Index < 2; ++Index)
    {
        const float BenchX = 1250.0f + Index * 420.0f;
        UStaticMeshComponent* LabBench = AddBlock(
            FVector(BenchX, 360, 2 * FloorHeight + 48), FVector(1.8f, 0.72f, 0.18f));
        ApplyMetal(LabBench);

        UStaticMeshComponent* Instrument = AddBlock(
            FVector(BenchX, 360, 2 * FloorHeight + 96), FVector(0.62f, 0.34f, 0.62f));
        ApplyMetal(Instrument);

        UStaticMeshComponent* InstrumentScreen = AddBlock(
            FVector(BenchX, 323, 2 * FloorHeight + 133), FVector(0.46f, 0.035f, 0.24f),
            FRotator::ZeroRotator, false);
        ApplyGlow(InstrumentScreen);
        if (InstrumentScreen) CriticalEquipmentDisplays.Add(InstrumentScreen);
    }

    // Level 1 crew-support room: two grounded bunks and wall-side personal lockers.
    for (int32 Index = 0; Index < 2; ++Index)
    {
        const float BedX = 1210.0f + Index * 570.0f;
        UStaticMeshComponent* BedBase = AddBlock(
            FVector(BedX, -720, FloorHeight + 12), FVector(1.75f, 0.82f, 0.24f));
        ApplyMetal(BedBase);

        AddBlock(FVector(BedX, -720, FloorHeight + 34), FVector(1.62f, 0.74f, 0.16f));

        UStaticMeshComponent* Locker = AddBlock(
            FVector(BedX + 150, -1260, FloorHeight + 105), FVector(0.52f, 0.62f, 2.1f));
        ApplyMetal(Locker);
    }

    // Lower maintenance bay: two tool cabinets, a service shelf and equipment labels.
    for (int32 Index = 0; Index < 2; ++Index)
    {
        const float CabinetX = 1750.0f + Index * 280.0f;
        UStaticMeshComponent* ToolCabinet = AddBlock(
            FVector(CabinetX, -360, 110), FVector(0.75f, 0.58f, 1.9f));
        ApplyMetal(ToolCabinet);

        UStaticMeshComponent* CabinetLabel = AddBlock(
            FVector(CabinetX, -330, 150), FVector(0.38f, 0.035f, 0.16f),
            FRotator::ZeroRotator, false);
        ApplyGlow(CabinetLabel);
    }

    UStaticMeshComponent* ServiceShelf = AddBlock(
        FVector(1120, -1380, 105), FVector(2.6f, 0.42f, 1.85f));
    ApplyMetal(ServiceShelf);
}

void ABVFacilityBuilder::AddExteriorRock(const TCHAR* AssetPath, const FVector& Location,
    const FRotator& Rotation, const FVector& Scale)
{
    UStaticMesh* RockMesh = LoadObject<UStaticMesh>(nullptr, AssetPath);
    if (!RockMesh)
    {
        UE_LOG(LogTemp, Warning, TEXT("BLACK VAULT: optional exterior rock not imported: %s"), AssetPath);
        return;
    }
    UStaticMeshComponent* Rock = NewObject<UStaticMeshComponent>(this);
    AddInstanceComponent(Rock);
    Rock->SetStaticMesh(RockMesh);
    Rock->SetupAttachment(SceneRoot);
    Rock->SetRelativeLocation(Location);
    Rock->SetRelativeRotation(Rotation);
    Rock->SetRelativeScale3D(Scale);
    Rock->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Rock->SetCollisionProfileName(TEXT("BlockAll"));
    Rock->SetCastShadow(true);
    Rock->SetCanEverAffectNavigation(false);
    Rock->SetCullDistance(18000.0f);
    Rock->RegisterComponent();
    ExteriorRockComponents.Add(Rock);
}

void ABVFacilityBuilder::BuildMountainApproach()
{
    constexpr float TunnelStartX = 2100.0f;
    constexpr float OuterGateX = 5900.0f;
    constexpr float TunnelLength = OuterGateX - TunnelStartX;
    constexpr float TunnelCenterX = (TunnelStartX + OuterGateX) * 0.5f;

    // Covered pedestrian/service tunnel, 6m wide and 5.4m clear.
    AddBlock(FVector(TunnelCenterX, 0, -30), FVector(TunnelLength / 100.0f, 6.0f, 0.6f));
    AddBlock(FVector(TunnelCenterX, 300, 270), FVector(TunnelLength / 100.0f, 0.6f, 5.4f));
    AddBlock(FVector(TunnelCenterX, -300, 270), FVector(TunnelLength / 100.0f, 0.6f, 5.4f));
    AddBlock(FVector(TunnelCenterX, 0, 570), FVector(TunnelLength / 100.0f, 6.0f, 0.6f));

    for (int32 Index = 0; Index < 5; ++Index)
    {
        const float X = 2450.0f + Index * 750.0f;
        AddFacilityLight(FVector(X, 0, 455), 2800.0f, 720.0f);
        AddCeilingFixture(FVector(X, 0, 515), 170.0f, 85.0f);
    }

    // Independent low-level emergency luminaires along the tunnel, powered by the backup generator.
    for (int32 Index = 0; Index < 3; ++Index)
    {
        const float X = 2800.0f + Index * 1400.0f;
        const float SideY = (Index % 2 == 0) ? -255.0f : 255.0f;

        UPointLightComponent* EmergencyLamp = NewObject<UPointLightComponent>(this);
        AddInstanceComponent(EmergencyLamp);
        EmergencyLamp->SetupAttachment(SceneRoot);
        EmergencyLamp->SetMobility(EComponentMobility::Movable);
        EmergencyLamp->SetRelativeLocation(FVector(X, SideY * 0.78f, 215.0f));
        EmergencyLamp->SetLightColor(FLinearColor(1.0f, 0.42f, 0.10f));
        EmergencyLamp->SetIntensity(680.0f);
        EmergencyLamp->SetAttenuationRadius(440.0f);
        EmergencyLamp->SetCastShadows(false);
        EmergencyLamp->SetVisibility(!bPowerOn && bGeneratorOn, true);
        EmergencyLamp->RegisterComponent();
        BackupLights.Add(EmergencyLamp);

        UStaticMeshComponent* EmergencyLens = AddBlock(
            FVector(X, SideY, 245.0f), FVector(0.08f, 0.20f, 0.24f),
            FRotator(0, SideY > 0 ? 180.0f : 0.0f, 0), false);
        if (EmergencyLens)
        {
            UMaterialInterface* Glow = LoadObject<UMaterialInterface>(
                nullptr, TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));
            if (Glow)
            {
                UMaterialInstanceDynamic* LensMaterial = UMaterialInstanceDynamic::Create(Glow, EmergencyLens);
                if (LensMaterial)
                {
                    LensMaterial->SetVectorParameterValue(
                        FName(TEXT("GlowTint")), FLinearColor(1.6f, 0.38f, 0.045f));
                    EmergencyLens->SetMaterial(0, LensMaterial);
                }
            }
            EmergencyLens->SetVisibility(!bPowerOn && bGeneratorOn, true);
            BackupLightLenses.Add(EmergencyLens);
        }
    }

    ABVSlidingDoor* InnerGate = GetWorld()->SpawnActor<ABVSlidingDoor>(
        ABVSlidingDoor::StaticClass(), FVector(TunnelStartX, 0, 0), FRotator::ZeroRotator);
    if (InnerGate)
    {
        InnerGate->ConfigureDoorWidth(600.0f);
        SecurityDoors.Add(InnerGate);
    }

    ABVSlidingDoor* OuterGate = GetWorld()->SpawnActor<ABVSlidingDoor>(
        ABVSlidingDoor::StaticClass(), FVector(OuterGateX, 0, 0), FRotator::ZeroRotator);
    if (OuterGate)
    {
        OuterGate->ConfigureDoorWidth(600.0f);
        OuterGate->SetBlastDoorAppearance();
        SecurityDoors.Add(OuterGate);
    }

    // The two mountain doors share a hard interlock: only one gate may be open at a time.
    if (InnerGate && OuterGate)
    {
        InnerGate->SetAirlockInterlock(OuterGate);
        OuterGate->SetAirlockInterlock(InnerGate);
    }

    // One low-cost procedural mesh replaces the old flat apron and supplies walkable terrain.
    ExteriorTerrain = GetWorld()->SpawnActor<ABVDesertTerrain>(
        ABVDesertTerrain::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
    if (ExteriorTerrain)
        ExteriorTerrain->SetGroundMaterial(DesertGroundMaterial);

    // Dark gravel service road connects the spawn apron to the outer blast gate.
    UStaticMeshComponent* AccessRoad = AddBlock(
        FVector(8450, 0, 1), FVector(53.0f, 5.0f, 0.02f), FRotator::ZeroRotator, true);
    if (AccessRoad && GravelRoadMaterial)
        AccessRoad->SetMaterial(0, GravelRoadMaterial);

    // Low concrete edge strips define the service lane without intruding into the clear drive width.
    UStaticMeshComponent* SouthCurb = AddBlock(
        FVector(8450, -512, 8), FVector(53.0f, 0.12f, 0.08f), FRotator::ZeroRotator, true);
    UStaticMeshComponent* NorthCurb = AddBlock(
        FVector(8450, 512, 8), FVector(53.0f, 0.12f, 0.08f), FRotator::ZeroRotator, true);
    if (SouthCurb && ConcreteMaterial) SouthCurb->SetMaterial(0, ConcreteMaterial);
    if (NorthCurb && ConcreteMaterial) NorthCurb->SetMaterial(0, ConcreteMaterial);

    UMaterialInterface* ReflectorMaterial = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));

    // Reflective low bollards sit beyond the road kerbs, not in the vehicle swept path.
    for (int32 Index = 0; Index < 6; ++Index)
    {
        const float X = 6500.0f + Index * 900.0f;
        for (int32 SideIndex = 0; SideIndex < 2; ++SideIndex)
        {
            const float Side = SideIndex == 0 ? -1.0f : 1.0f;
            const FVector BollardLocation(X, Side * 610.0f, 22.5f);
            UStaticMeshComponent* Bollard = NewObject<UStaticMeshComponent>(this);
            AddInstanceComponent(Bollard);
            Bollard->SetStaticMesh(CylinderMesh);
            Bollard->SetupAttachment(SceneRoot);
            Bollard->SetRelativeLocation(BollardLocation);
            Bollard->SetRelativeScale3D(FVector(0.12f, 0.12f, 0.45f));
            Bollard->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Bollard->SetCollisionProfileName(TEXT("NoCollision"));
            Bollard->SetCanEverAffectNavigation(false);
            Bollard->RegisterComponent();

            UStaticMeshComponent* Reflector = NewObject<UStaticMeshComponent>(this);
            AddInstanceComponent(Reflector);
            Reflector->SetStaticMesh(CubeMesh);
            Reflector->SetupAttachment(SceneRoot);
            Reflector->SetRelativeLocation(BollardLocation + FVector(0, 0, 20));
            Reflector->SetRelativeScale3D(FVector(0.13f, 0.13f, 0.035f));
            Reflector->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Reflector->SetCollisionProfileName(TEXT("NoCollision"));
            if (ReflectorMaterial) Reflector->SetMaterial(0, ReflectorMaterial);
            Reflector->RegisterComponent();
        }
    }

    // Two visible CCTV housings inside the tunnel, mounted high on the wall side.
    auto AddTunnelCamera = [this, ReflectorMaterial](const FVector& Location)
    {
        UStaticMeshComponent* Pole = NewObject<UStaticMeshComponent>(this);
        AddInstanceComponent(Pole);
        Pole->SetStaticMesh(CylinderMesh);
        Pole->SetupAttachment(SceneRoot);
        Pole->SetRelativeLocation(Location + FVector(0, 0, -180));
        Pole->SetRelativeScale3D(FVector(0.10f, 0.10f, 3.0f));
        Pole->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Pole->SetCollisionProfileName(TEXT("NoCollision"));
        Pole->RegisterComponent();

        UStaticMeshComponent* Housing = NewObject<UStaticMeshComponent>(this);
        AddInstanceComponent(Housing);
        Housing->SetStaticMesh(CubeMesh);
        Housing->SetupAttachment(SceneRoot);
        Housing->SetRelativeLocation(Location);
        Housing->SetRelativeRotation(FRotator(0, 0, 0));
        Housing->SetRelativeScale3D(FVector(0.28f, 0.18f, 0.12f));
        Housing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Housing->SetCollisionProfileName(TEXT("NoCollision"));
        Housing->RegisterComponent();

        UStaticMeshComponent* Lens = NewObject<UStaticMeshComponent>(this);
        AddInstanceComponent(Lens);
        Lens->SetStaticMesh(CubeMesh);
        Lens->SetupAttachment(SceneRoot);
        Lens->SetRelativeLocation(Location + FVector(29, 0, 0));
        Lens->SetRelativeScale3D(FVector(0.035f, 0.07f, 0.07f));
        Lens->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Lens->SetCollisionProfileName(TEXT("NoCollision"));
        if (ReflectorMaterial) Lens->SetMaterial(0, ReflectorMaterial);
        Lens->RegisterComponent();
    };
    AddTunnelCamera(FVector(2450, -235, 330));
    AddTunnelCamera(FVector(5350, 235, 330));

    ExteriorSun = NewObject<UDirectionalLightComponent>(this);
    AddInstanceComponent(ExteriorSun);
    ExteriorSun->SetupAttachment(SceneRoot);
    ExteriorSun->SetMobility(EComponentMobility::Movable);
    ExteriorSun->SetRelativeRotation(FRotator(-32.0f, -28.0f, 0.0f));
    ExteriorSun->SetIntensity(85000.0f);
    ExteriorSun->SetLightColor(FLinearColor(1.0f, 0.84f, 0.68f));
    ExteriorSun->SetCastShadows(true);
    ExteriorSun->RegisterComponent();

    ExteriorSky = NewObject<USkyLightComponent>(this);
    AddInstanceComponent(ExteriorSky);
    ExteriorSky->SetupAttachment(SceneRoot);
    ExteriorSky->SetMobility(EComponentMobility::Movable);
    ExteriorSky->SourceType = ESkyLightSourceType::SLS_CapturedScene;
    ExteriorSky->SetIntensity(0.65f);
    ExteriorSky->SetCastShadows(false);
    ExteriorSky->RegisterComponent();
    ExteriorSky->RecaptureSky();

    // Optional Poly Haven rocks: tunnel remains functional if they have not yet been imported.
    AddExteriorRock(TEXT("/Game/BVAssets/External/PolyHaven/namaqualand_cliff_01/namaqualand_cliff_01.namaqualand_cliff_01"),
        FVector(5700, 1200, ABVDesertTerrain::SampleHeight(5700, 1200) - 60.0f), FRotator(0, 22, 0), FVector(1.25f));
    AddExteriorRock(TEXT("/Game/BVAssets/External/PolyHaven/namaqualand_cliff_02/namaqualand_cliff_02.namaqualand_cliff_02"),
        FVector(5700, -1200, ABVDesertTerrain::SampleHeight(5700, -1200) - 60.0f), FRotator(0, 198, 0), FVector(0.75f));
    AddExteriorRock(TEXT("/Game/BVAssets/External/PolyHaven/namaqualand_boulder_03/namaqualand_boulder_03.namaqualand_boulder_03"),
        FVector(6250, 650, ABVDesertTerrain::SampleHeight(6250, 650) - 20.0f), FRotator(0, 35, 0), FVector(1.8f));
    AddExteriorRock(TEXT("/Game/BVAssets/External/PolyHaven/namaqualand_boulder_03/namaqualand_boulder_03.namaqualand_boulder_03"),
        FVector(6250, -650, ABVDesertTerrain::SampleHeight(6250, -650) - 20.0f), FRotator(0, -35, 0), FVector(1.8f));
}

void ABVFacilityBuilder::BuildFacilityShell()
{
    constexpr float FloorHeight = 600.0f;
    for (int32 Level = 0; Level < 3; ++Level)
    {
        const float Z = Level * FloorHeight;
        AddBlock(FVector(-500, 0, Z - 30), FVector(32, 30, 0.6f));
        AddBlock(FVector(1900, 0, Z - 30), FVector(4, 30, 0.6f));
        AddBlock(FVector(1400, 900, Z - 30), FVector(6, 12, 0.6f));
        AddBlock(FVector(1400, -900, Z - 30), FVector(6, 12, 0.6f));

        AddBlock(FVector(0, 1500, Z + 270), FVector(42, 0.6f, 5.4f));
        AddBlock(FVector(0, -1500, Z + 270), FVector(42, 0.6f, 5.4f));
        if (Level == 0)
        {
            // A 6m opening only through the lower east wall.
            AddBlock(FVector(2100, -900, Z + 270), FVector(0.6f, 12, 5.4f));
            AddBlock(FVector(2100, 900, Z + 270), FVector(0.6f, 12, 5.4f));
        }
        else
        {
            AddBlock(FVector(2100, 0, Z + 270), FVector(0.6f, 30, 5.4f));
        }
        AddBlock(FVector(-2100, 0, Z + 270), FVector(0.6f, 30, 5.4f));

        // Central corridor is 6m wide, with a 4m glazed entry into each wing.
        AddBlock(FVector(-300, -850, Z + 270), FVector(0.25f, 13, 5.4f));
        AddBlock(FVector(-300, 850, Z + 270), FVector(0.25f, 13, 5.4f));
        AddBlock(FVector(300, -850, Z + 270), FVector(0.25f, 13, 5.4f));
        AddBlock(FVector(300, 850, Z + 270), FVector(0.25f, 13, 5.4f));

        // West wing is split into two separate rooms with a cross-corridor door.
        AddBlock(FVector(-1850, 0, Z + 270), FVector(5.0f, 0.18f, 5.4f));
        AddBlock(FVector(-750, 0, Z + 270), FVector(9.0f, 0.18f, 5.4f));

        // East wing separates into north/south rooms; the lift lobby stays open beyond X=1100.
        AddBlock(FVector(400, 0, Z + 270), FVector(2.0f, 0.18f, 5.4f));
        AddBlock(FVector(1000, 0, Z + 270), FVector(2.0f, 0.18f, 5.4f));

        for (int32 I = -3; I <= 3; ++I)
            AddBlock(FVector(I * 550.0f, 0, Z + 530), FVector(0.10f, 29.0f, 0.18f), FRotator::ZeroRotator, false);

        AddFacilityLight(FVector(0, -950, Z + 420), 3200.0f, 1000.0f);
        AddFacilityLight(FVector(0, 250, Z + 420), 3000.0f, 1000.0f);
        AddFacilityLight(FVector(-1400, 850, Z + 420), 2600.0f, 850.0f);
        AddFacilityLight(FVector(1400, -850, Z + 420), 2400.0f, 750.0f);

        // Recessed linear fixtures sit between structural ceiling joists.
        AddCeilingFixture(FVector(275, -950, Z + 515), 320.0f, 55.0f);
        AddCeilingFixture(FVector(-275, 250, Z + 515), 320.0f, 55.0f);
        AddCeilingFixture(FVector(-1375, 850, Z + 515), 260.0f, 50.0f);
        AddCeilingFixture(FVector(1375, -850, Z + 515), 260.0f, 50.0f);

        if (ABVSlidingDoor* WestEntry = GetWorld()->SpawnActor<ABVSlidingDoor>(
            ABVSlidingDoor::StaticClass(), FVector(-300, 0, Z), FRotator::ZeroRotator))
            SecurityDoors.Add(WestEntry);
        if (ABVSlidingDoor* EastEntry = GetWorld()->SpawnActor<ABVSlidingDoor>(
            ABVSlidingDoor::StaticClass(), FVector(300, 0, Z), FRotator::ZeroRotator))
            SecurityDoors.Add(EastEntry);
        if (ABVSlidingDoor* WestCross = GetWorld()->SpawnActor<ABVSlidingDoor>(
            ABVSlidingDoor::StaticClass(), FVector(-1400, 0, Z), FRotator(0, 90, 0)))
        {
            WestCross->ConfigureDoorWidth(400.0f);
            if (Level == 0)
                MissileBayDoor = WestCross;
            SecurityDoors.Add(WestCross);
        }
        if (ABVSlidingDoor* EastCross = GetWorld()->SpawnActor<ABVSlidingDoor>(
            ABVSlidingDoor::StaticClass(), FVector(700, 0, Z), FRotator(0, 90, 0)))
        {
            EastCross->ConfigureDoorWidth(400.0f);
            if (Level == 2)
                EastCross->SetRequiresKeycard(true);
            SecurityDoors.Add(EastCross);
        }
    }

    // The lift shaft is a continuous 6m x 6m volume with an open west-facing landing.
    AddBlock(FVector(1700, 0, 900), FVector(0.18f, 6, 18));
    AddBlock(FVector(1400, 300, 900), FVector(6, 0.18f, 18));
    AddBlock(FVector(1400, -300, 900), FVector(6, 0.18f, 18));
    AddBlock(FVector(0, 0, 1770), FVector(42, 30, 0.6f));

    AddMonitor(FVector(-1750.0f, 1465.0f, FloorHeight + 440.0f), FVector(1.0f, 0.045f, 0.78f),
        TEXT("CAM 01 / MOUNTAIN GATE"), FVector(5600, -250, 350), FRotator(0, 0, 0));
    AddMonitor(FVector(-1520.0f, 1465.0f, FloorHeight + 440.0f), FVector(1.0f, 0.045f, 0.78f),
        TEXT("CAM 02 / LIFT LOBBY"), FVector(900, -250, 260), FRotator(0, 0, 0));
    AddMonitor(FVector(-1290.0f, 1465.0f, FloorHeight + 440.0f), FVector(1.0f, 0.045f, 0.78f),
        TEXT("CAM 03 / OPERATIONS"), FVector(-850, 800, FloorHeight + 240), FRotator(0, 180, 0));
    AddMonitor(FVector(-1060.0f, 1465.0f, FloorHeight + 440.0f), FVector(1.0f, 0.045f, 0.78f),
        TEXT("CAM 04 / DISPLAY BAY"), FVector(-1800, -820, 220), FRotator(0, 0, 0));

    MainElevator = GetWorld()->SpawnActor<ABVElevator>(
        ABVElevator::StaticClass(), FVector(1380, 0, 0), FRotator::ZeroRotator);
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
    BuildRoomInteriors();
    BuildUtilitySystems();

    VehicleBay = GetWorld()->SpawnActor<ABVVehicleBay>(
        ABVVehicleBay::StaticClass(), FVector(1450, 850, 0), FRotator::ZeroRotator);

    // Security credential on a stand in the lower intake/reception corridor.
    GetWorld()->SpawnActor<ABVAccessCard>(
        ABVAccessCard::StaticClass(), FVector(0, -850, 0), FRotator(0, 90, 0));

    // Main control room is on the upper operations level, beside its monitor wall.
    SpawnControl(EBVControlType::Generator, TEXT("BACKUP GENERATOR"), FVector(900, -1250, 1200));
    SpawnControl(EBVControlType::Ventilation, TEXT("VENTILATION SYSTEM"), FVector(1200, -1250, 1200));
    SpawnControl(EBVControlType::Alarm, TEXT("FACILITY ALARM"), FVector(1500, -1250, 1200));
    SpawnControl(EBVControlType::CriticalEquipment, TEXT("CRITICAL EQUIPMENT BUS"), FVector(1800, -1250, 1200));
    SpawnControl(EBVControlType::Power, TEXT("FACILITY POWER"), FVector(-1780, 1280, FloorHeight + 75.0f));
    SpawnControl(EBVControlType::Displays, TEXT("MONITOR WALL"), FVector(-1540, 1280, FloorHeight + 75.0f));
    SpawnControl(EBVControlType::Security, TEXT("SECURITY LOCKDOWN"), FVector(-1300, 1280, FloorHeight + 75.0f));
    SpawnControl(EBVControlType::MissileBay, TEXT("MISSILE DISPLAY BAY"), FVector(-1060, 1280, FloorHeight + 75.0f));

    // A call station at each landing requests that exact level.
    for (int32 Level = 0; Level < 3; ++Level)
        SpawnControl(EBVControlType::Elevator, TEXT("CALL ELEVATOR - THIS LEVEL"),
            FVector(1050, -350, Level * FloorHeight), Level);
}
