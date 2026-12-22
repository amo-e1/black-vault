#include "BVElevator.h"
#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInterface.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ABVElevator::ABVElevator()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("ElevatorRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded())
    {
        UStaticMesh* CubeAsset = Cube.Object;

        LiftPlatform = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LiftPlatform"));
        LiftPlatform->SetupAttachment(SceneRoot);
        LiftPlatform->SetStaticMesh(CubeAsset);
        LiftPlatform->SetMobility(EComponentMobility::Movable);
        LiftPlatform->SetRelativeScale3D(FVector(5.6f, 5.6f, 0.15f));
        LiftPlatform->SetCollisionProfileName(TEXT("BlockAll"));
        LiftPlatform->SetCanEverAffectNavigation(false);

        auto AddCabinPart = [this, CubeAsset](const TCHAR* Name, const FVector& Offset, const FVector& Scale)
        {
            UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
            Part->SetupAttachment(SceneRoot);
            Part->SetStaticMesh(CubeAsset);
            Part->SetMobility(EComponentMobility::Movable);
            Part->SetRelativeLocation(Offset);
            Part->SetRelativeScale3D(Scale);
            Part->SetCollisionProfileName(TEXT("BlockAll"));
            CabinParts.Add(Part);
            CabinPartOffsets.Add(Offset);
        };

        // Three-sided cabin and roof. The west side remains open to the landing gate.
        AddCabinPart(TEXT("CabinRearWall"), FVector(270, 0, 130), FVector(0.12f, 5.4f, 2.4f));
        AddCabinPart(TEXT("CabinNorthWall"), FVector(0, 270, 130), FVector(5.4f, 0.12f, 2.4f));
        AddCabinPart(TEXT("CabinSouthWall"), FVector(0, -270, 130), FVector(5.4f, 0.12f, 2.4f));
        AddCabinPart(TEXT("CabinCeiling"), FVector(0, 0, 255), FVector(5.4f, 5.4f, 0.12f));

        CabinCallPanel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CabinCallPanel"));
        CabinCallPanel->SetupAttachment(SceneRoot);
        CabinCallPanel->SetStaticMesh(CubeAsset);
        CabinCallPanel->SetMobility(EComponentMobility::Movable);
        CabinCallPanel->SetRelativeScale3D(FVector(0.60f, 0.08f, 0.82f));
        CabinCallPanel->SetCollisionProfileName(TEXT("BlockAll"));

        static ConstructorHelpers::FObjectFinder<UMaterialInterface> ButtonMaterial(
            TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));

        auto AddFloorButton = [this, CubeAsset](
            const TCHAR* ButtonName, const TCHAR* LabelName, const TCHAR* LampName,
            const FVector& ButtonLocation, const TCHAR* LabelText)
        {
            UStaticMeshComponent* Button = CreateDefaultSubobject<UStaticMeshComponent>(ButtonName);
            Button->SetupAttachment(SceneRoot);
            Button->SetStaticMesh(CubeAsset);
            Button->SetMobility(EComponentMobility::Movable);
            Button->SetRelativeLocation(ButtonLocation);
            Button->SetRelativeScale3D(FVector(0.075f, 0.07f, 0.075f));
            Button->SetCollisionProfileName(TEXT("BlockAll"));
            if (ButtonMaterial.Succeeded()) Button->SetMaterial(0, ButtonMaterial.Object);
            FloorButtons.Add(Button);

            UPointLightComponent* Lamp = CreateDefaultSubobject<UPointLightComponent>(LampName);
            Lamp->SetupAttachment(Button);
            Lamp->SetMobility(EComponentMobility::Movable);
            Lamp->SetRelativeLocation(FVector(0, -18, 0));
            Lamp->SetIntensity(180.0f);
            Lamp->SetAttenuationRadius(115.0f);
            Lamp->SetCastShadows(false);
            Lamp->SetLightColor(FLinearColor(0.04f, 0.72f, 1.0f));
            FloorButtonLamps.Add(Lamp);

            UTextRenderComponent* Label = CreateDefaultSubobject<UTextRenderComponent>(LabelName);
            Label->SetupAttachment(SceneRoot);
            Label->SetRelativeRotation(FRotator(-90, 0, 0));
            Label->SetWorldSize(9.0f);
            Label->SetTextRenderColor(FColor(110, 235, 255));
            Label->SetText(FText::FromString(LabelText));
            FloorButtonLabels.Add(Label);
        };

        AddFloorButton(TEXT("GroundFloorButton"), TEXT("GroundFloorLabel"), TEXT("GroundFloorLamp"),
            FVector(90, -250, 135), TEXT("G"));
        AddFloorButton(TEXT("FirstFloorButton"), TEXT("FirstFloorLabel"), TEXT("FirstFloorLamp"),
            FVector(90, -250, 120), TEXT("01"));
        AddFloorButton(TEXT("SecondFloorButton"), TEXT("SecondFloorLabel"), TEXT("SecondFloorLamp"),
            FVector(90, -250, 105), TEXT("02"));
    }

    CabinLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("CabinCeilingLight"));
    CabinLight->SetupAttachment(SceneRoot);
    CabinLight->SetMobility(EComponentMobility::Movable);
    CabinLight->SetIntensity(4200.0f);
    CabinLight->SetAttenuationRadius(650.0f);
    CabinLight->SetLightColor(FLinearColor(0.78f, 0.88f, 1.0f));
    CabinLight->SetCastShadows(false);

    CabinCallText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("CabinCallText"));
    CabinCallText->SetupAttachment(SceneRoot);
    CabinCallText->SetRelativeRotation(FRotator(-90, 0, 0));
    CabinCallText->SetWorldSize(10.0f);
    CabinCallText->SetTextRenderColor(FColor(65, 225, 255));
    CabinCallText->SetText(FText::FromString(TEXT("NEXT LEVEL - E")));
}

void ABVElevator::BeginPlay()
{
    Super::BeginPlay();
    CurrentFloor = 0;
    TargetFloor = 0;
    if (LiftPlatform) LiftPlatform->SetRelativeLocation(FVector::ZeroVector);
}

void ABVElevator::RegisterLandingDoor(ABVSlidingDoor* Door, int32 FloorIndex)
{
    if (!Door) return;
    LandingDoors.Add(Door);
    LandingDoorFloors.Add(FMath::Clamp(FloorIndex, 0, 2));
    Door->ConfigureDoorWidth(600.0f);
    Door->SetSafetyLocked(FloorIndex != CurrentFloor || bMoving);
}

void ABVElevator::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!LiftPlatform) return;

    const float LiftZ = LiftPlatform->GetRelativeLocation().Z;
    for (int32 Index = 0; Index < LandingDoors.Num(); ++Index)
    {
        if (LandingDoors[Index])
            LandingDoors[Index]->SetSafetyLocked(bMoving || CurrentFloor != LandingDoorFloors[Index]);
    }

    for (int32 Index = 0; Index < CabinParts.Num(); ++Index)
    {
        if (CabinParts[Index])
            CabinParts[Index]->SetRelativeLocation(CabinPartOffsets[Index] + FVector(0, 0, LiftZ));
    }

    if (CabinCallPanel)
        CabinCallPanel->SetRelativeLocation(FVector(100, -258, LiftZ + 120));
    if (CabinCallText)
    {
        CabinCallText->SetRelativeLocation(FVector(100, -250, LiftZ + 165));
        if (!bOperational)
        {
            CabinCallText->SetText(FText::FromString(TEXT("ELEVATOR POWER OFF")));
        }
        else if (CurrentFloor != LastDisplayedFloor || bMoving != bLastDisplayedMoving)
        {
            const TCHAR* FloorName = CurrentFloor == 0 ? TEXT("G") :
                (CurrentFloor == 1 ? TEXT("01") : TEXT("02"));
            const TCHAR* TargetName = TargetFloor == 0 ? TEXT("G") :
                (TargetFloor == 1 ? TEXT("01") : TEXT("02"));
            const FString Status = bMoving
                ? FString::Printf(TEXT("TRAVELLING TO %s"), TargetName)
                : FString::Printf(TEXT("FLOOR %s / SELECT DESTINATION"), FloorName);
            CabinCallText->SetText(FText::FromString(Status));
            LastDisplayedFloor = CurrentFloor;
            bLastDisplayedMoving = bMoving;
        }
    }
    for (int32 Index = 0; Index < FloorButtons.Num(); ++Index)
    {
        if (FloorButtons[Index])
            FloorButtons[Index]->SetRelativeLocation(
                FVector(90, -250, LiftZ + 135.0f - Index * 15.0f));
        if (FloorButtonLabels.IsValidIndex(Index) && FloorButtonLabels[Index])
            FloorButtonLabels[Index]->SetRelativeLocation(
                FVector(120, -246, LiftZ + 135.0f - Index * 15.0f));

        if (FloorButtonLamps.IsValidIndex(Index) && FloorButtonLamps[Index])
        {
            UPointLightComponent* Lamp = FloorButtonLamps[Index];
            const bool bIsDestination = bMoving && Index == TargetFloor;
            const FLinearColor LampColor = !bOperational
                ? FLinearColor(0.10f, 0.02f, 0.02f)
                : (bIsDestination
                    ? FLinearColor(1.0f, 0.52f, 0.08f)
                    : (Index == CurrentFloor
                        ? FLinearColor(0.08f, 1.0f, 0.28f)
                        : FLinearColor(0.04f, 0.72f, 1.0f)));
            Lamp->SetLightColor(LampColor);
            Lamp->SetVisibility(bOperational, true);
        }
    }
    if (CabinLight)
        CabinLight->SetRelativeLocation(FVector(0, 0, LiftZ + 225));

    if (ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0))
    {
        const FVector PlayerLocation = Player->GetActorLocation();
        const float PlayerBottom = PlayerLocation.Z - Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
        const FVector PlatformLocation = LiftPlatform->GetComponentLocation();
        const FVector PlatformExtent = LiftPlatform->Bounds.BoxExtent;
        const float PlatformTop = PlatformLocation.Z + PlatformExtent.Z;
        const float SafeHalfWidthX = FMath::Max(0.0f, PlatformExtent.X - 50.0f);
        const float SafeHalfWidthY = FMath::Max(0.0f, PlatformExtent.Y - 50.0f);
        const bool bStandingOnLift = FMath::Abs(PlayerBottom - PlatformTop) < 28.0f
            && FMath::Abs(PlayerLocation.X - PlatformLocation.X) < SafeHalfWidthX
            && FMath::Abs(PlayerLocation.Y - PlatformLocation.Y) < SafeHalfWidthY;

        if (bStandingOnLift)
        {
            Player->GetCharacterMovement()->SetBase(LiftPlatform, NAME_None, false);
        }
        else if (Player->GetCharacterMovement()->GetMovementBase() == LiftPlatform)
        {
            // Do not keep the player attached after stepping off the moving platform.
            Player->GetCharacterMovement()->SetBase(nullptr, NAME_None, false);
        }
    }

    if (!bMoving || !bOperational) return;
    const FVector Target(0, 0, TargetFloor * 600.0f);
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

void ABVElevator::Interact(UPrimitiveComponent* HitComponent)
{
    if (HitComponent)
    {
        for (int32 Index = 0; Index < FloorButtons.Num(); ++Index)
        {
            if (FloorButtons[Index] == HitComponent)
            {
                CallElevator(Index);
                return;
            }
        }
    }
    CallElevator();
}

void ABVElevator::SetCabinPowerEnabled(bool bEnabled)
{
    bOperational = bEnabled;
    if (CabinLight) CabinLight->SetVisibility(bEnabled, true);

    if (CabinCallText)
    {
        CabinCallText->SetVisibility(true, true);
        if (!bEnabled)
        {
            CabinCallText->SetText(FText::FromString(TEXT("ELEVATOR POWER OFF")));
            LastDisplayedFloor = CurrentFloor;
            bLastDisplayedMoving = bMoving;
        }
        else
        {
            LastDisplayedFloor = INDEX_NONE;
        }
    }

    // Keep the physical panel visible; only the selector buttons and their labels lose power.
    for (UStaticMeshComponent* Button : FloorButtons)
    {
        if (!Button) continue;
        Button->SetVisibility(bEnabled, true);
        Button->SetCollisionEnabled(bEnabled ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
    }
    for (UTextRenderComponent* Label : FloorButtonLabels)
        if (Label) Label->SetVisibility(bEnabled, true);
    for (UPointLightComponent* Lamp : FloorButtonLamps)
        if (Lamp) Lamp->SetVisibility(bEnabled, true);
}

void ABVElevator::CallElevator(int32 RequestedFloor)
{
    if (!bOperational || bMoving || !LiftPlatform) return;
    TargetFloor = RequestedFloor == INDEX_NONE
        ? (CurrentFloor + 1) % 3
        : FMath::Clamp(RequestedFloor, 0, 2);
    if (TargetFloor == CurrentFloor) return;
    bMoving = true;
}
