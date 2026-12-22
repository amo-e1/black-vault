#include "BVElevator.h"
#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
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
        LiftPlatform = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LiftPlatform"));
        LiftPlatform->SetupAttachment(SceneRoot);
        LiftPlatform->SetStaticMesh(Cube.Object);
        LiftPlatform->SetMobility(EComponentMobility::Movable);
        LiftPlatform->SetRelativeScale3D(FVector(4.5f, 4.5f, 0.15f));
        LiftPlatform->SetCollisionProfileName(TEXT("BlockAll"));
        LiftPlatform->SetCanEverAffectNavigation(false);

        CabinCallPanel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CabinCallPanel"));
        CabinCallPanel->SetupAttachment(SceneRoot);
        CabinCallPanel->SetStaticMesh(Cube.Object);
        CabinCallPanel->SetRelativeScale3D(FVector(0.38f, 0.06f, 0.52f));
        CabinCallPanel->SetCollisionProfileName(TEXT("BlockAll"));
    }

    CabinCallText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("CabinCallText"));
    CabinCallText->SetupAttachment(SceneRoot);
    CabinCallText->SetRelativeRotation(FRotator(90, 0, 0));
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

    for (int32 Index = 0; Index < LandingDoors.Num(); ++Index)
    {
        if (LandingDoors[Index])
            LandingDoors[Index]->SetSafetyLocked(bMoving || CurrentFloor != LandingDoorFloors[Index]);
    }

    const float LiftZ = LiftPlatform->GetRelativeLocation().Z;
    if (CabinCallPanel)
        CabinCallPanel->SetRelativeLocation(FVector(0, -215, LiftZ + 105));
    if (CabinCallText)
        CabinCallText->SetRelativeLocation(FVector(0, -250, LiftZ + 105));

    if (ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0))
    {
        const FVector PlayerLocation = Player->GetActorLocation();
        const float PlayerBottom = PlayerLocation.Z - Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
        const FVector PlatformLocation = LiftPlatform->GetComponentLocation();
        const FVector PlatformExtent = LiftPlatform->Bounds.BoxExtent;
        const float PlatformTop = PlatformLocation.Z + PlatformExtent.Z;
        const float SafeHalfWidthX = FMath::Max(0.0f, PlatformExtent.X - 50.0f);
        const float SafeHalfWidthY = FMath::Max(0.0f, PlatformExtent.Y - 50.0f);
        if (FMath::Abs(PlayerBottom - PlatformTop) < 28.0f
            && FMath::Abs(PlayerLocation.X - PlatformLocation.X) < SafeHalfWidthX
            && FMath::Abs(PlayerLocation.Y - PlatformLocation.Y) < SafeHalfWidthY)
            Player->GetCharacterMovement()->SetBase(LiftPlatform, NAME_None, false);
    }

    if (!bMoving) return;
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

void ABVElevator::CallElevator(int32 RequestedFloor)
{
    if (bMoving || !LiftPlatform) return;
    TargetFloor = RequestedFloor == INDEX_NONE
        ? (CurrentFloor + 1) % 3
        : FMath::Clamp(RequestedFloor, 0, 2);
    if (TargetFloor == CurrentFloor) return;
    bMoving = true;
}
