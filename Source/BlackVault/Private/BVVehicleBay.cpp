#include "BVVehicleBay.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"

ABVVehicleBay::ABVVehicleBay()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Mesh = Cube.Succeeded() ? Cube.Object : nullptr;

    ParkingPad = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ParkingPad"));
    ParkingPad->SetupAttachment(SceneRoot);
    if (Mesh) ParkingPad->SetStaticMesh(Mesh);
    ParkingPad->SetRelativeLocation(FVector(0, 0, 8));
    ParkingPad->SetRelativeScale3D(FVector(6.0f, 3.0f, 0.16f));
    ParkingPad->SetCollisionProfileName(TEXT("BlockAll"));

    AccessPost = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("AccessPost"));
    AccessPost->SetupAttachment(SceneRoot);
    if (Mesh) AccessPost->SetStaticMesh(Mesh);
    AccessPost->SetRelativeLocation(FVector(-270, -105, 95));
    AccessPost->SetRelativeScale3D(FVector(0.28f, 0.25f, 0.95f));
    AccessPost->SetCollisionProfileName(TEXT("BlockAll"));

    BayLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("BayLabel"));
    BayLabel->SetupAttachment(SceneRoot);
    BayLabel->SetRelativeLocation(FVector(-270, -119, 180));
    BayLabel->SetRelativeRotation(FRotator(90, 0, 0));
    BayLabel->SetWorldSize(16.0f);
    BayLabel->SetTextRenderColor(FColor(65, 220, 255));
    BayLabel->SetText(FText::FromString(TEXT("VEHICLE BAY / PRESS E")));
}

void ABVVehicleBay::Interact(ACharacter* Character)
{
    if (!Character) return;
    APlayerController* PC = Cast<APlayerController>(Character->GetController());
    if (!PC) return;

    if (SpawnedVehicle)
    {
        if (PC->GetPawn() == SpawnedVehicle)
        {
            ExitVehicle(PC);
        }
        else if (!StoredCharacter)
        {
            const float DistanceToVehicle = FVector::Dist(
                Character->GetActorLocation(), SpawnedVehicle->GetActorLocation());
            if (DistanceToVehicle > 650.0f)
            {
                SetDisplay(TEXT("APPROACH PARKED VEHICLE TO RE-ENTER"));
                return;
            }
            EnterVehicle(Character, PC, SpawnedVehicle);
        }
        else
        {
            SetDisplay(TEXT("VEHICLE ALREADY IN USE"));
        }
        return;
    }

    if (VehiclePawnClass.IsNull())
    {
        SetDisplay(TEXT("VEHICLE BLUEPRINT NOT LINKED"));
        return;
    }

    UClass* LoadedVehicleClass = VehiclePawnClass.LoadSynchronous();
    if (!LoadedVehicleClass || !LoadedVehicleClass->IsChildOf(APawn::StaticClass()))
    {
        SetDisplay(TEXT("VEHICLE BLUEPRINT FAILED TO LOAD"));
        return;
    }

    const FTransform SpawnTransform(
        GetActorRotation(),
        GetActorLocation() + GetActorRotation().RotateVector(VehicleSpawnOffset),
        FVector::OneVector);

    FActorSpawnParameters SpawnParams;
    // Never force a vehicle into a wall or another parked object.
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;
    APawn* Vehicle = GetWorld()->SpawnActor<APawn>(LoadedVehicleClass, SpawnTransform, SpawnParams);
    if (!Vehicle)
    {
        SetDisplay(TEXT("VEHICLE BAY BLOCKED / CLEAR PARKING PAD"));
        return;
    }

    if (!EnterVehicle(Character, PC, Vehicle))
    {
        Vehicle->Destroy();
        SpawnedVehicle = nullptr;
        SetDisplay(TEXT("VEHICLE POSSESSION FAILED"));
    }
}

bool ABVVehicleBay::EnterVehicle(ACharacter* Character, APlayerController* Controller, APawn* Vehicle)
{
    if (!Character || !Controller || !Vehicle || StoredCharacter)
        return false;

    StoredCharacter = Character;
    StoredCharacterTransform = Character->GetActorTransform();
    Character->SetActorEnableCollision(false);
    Character->SetActorHiddenInGame(true);
    Character->SetActorTickEnabled(false);
    Character->GetCharacterMovement()->DisableMovement();

    SpawnedVehicle = Vehicle;

    // Make the visible vehicle body discoverable by the E-interaction trace.
    TArray<UPrimitiveComponent*> VehicleComponents;
    Vehicle->GetComponents<UPrimitiveComponent>(VehicleComponents);
    for (UPrimitiveComponent* Component : VehicleComponents)
    {
        if (Component && Component->GetCollisionEnabled() != ECollisionEnabled::NoCollision)
            Component->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    }

    Controller->Possess(Vehicle);

    if (Controller->GetPawn() != Vehicle)
    {
        RestoreCharacter(Controller);
        SetDisplay(TEXT("VEHICLE POSSESSION FAILED"));
        return false;
    }

    SetDisplay(TEXT("DRIVING / PRESS F TO EXIT"));
    return true;
}

bool ABVVehicleBay::InteractWithStoredVehicle(ACharacter* Character, APawn* Vehicle)
{
    if (!Character || !Vehicle || Vehicle != SpawnedVehicle || StoredCharacter)
        return false;

    APlayerController* PC = Cast<APlayerController>(Character->GetController());
    if (!PC) return false;

    return EnterVehicle(Character, PC, Vehicle);
}

bool ABVVehicleBay::IsDriving(const APawn* Pawn) const
{
    return Pawn && SpawnedVehicle && Pawn == SpawnedVehicle;
}

bool ABVVehicleBay::IsParkedVehicle(const APawn* Pawn) const
{
    return Pawn && SpawnedVehicle && Pawn == SpawnedVehicle && !StoredCharacter;
}

bool ABVVehicleBay::ExitVehicle(APlayerController* Controller)
{
    if (!Controller || !SpawnedVehicle || Controller->GetPawn() != SpawnedVehicle || !StoredCharacter)
        return false;

    ACharacter* Character = StoredCharacter;
    APawn* Vehicle = SpawnedVehicle;
    UWorld* World = GetWorld();
    if (!World) return false;

    const float CapsuleRadius = Character->GetCapsuleComponent()->GetScaledCapsuleRadius();
    const float CapsuleHalfHeight = Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const FVector VehicleLocation = Vehicle->GetActorLocation();
    const FVector Right = Vehicle->GetActorRightVector();
    const FVector Forward = Vehicle->GetActorForwardVector();
    const FVector ExitOffsets[4] =
    {
        Right * 340.0f,
        Right * -340.0f,
        Forward * 440.0f,
        Forward * -440.0f
    };

    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(BVVehicleExit), false, Character);
    QueryParams.AddIgnoredActor(Vehicle);
    QueryParams.AddIgnoredActor(this);

    FVector ExitLocation = FVector::ZeroVector;
    bool bFoundClearExit = false;

    for (const FVector& Offset : ExitOffsets)
    {
        const FVector CandidateXY = VehicleLocation + Offset;
        const FVector TraceStart(CandidateXY.X, CandidateXY.Y, VehicleLocation.Z + 300.0f);
        const FVector TraceEnd(CandidateXY.X, CandidateXY.Y, VehicleLocation.Z - 350.0f);
        FHitResult FloorHit;

        if (!World->LineTraceSingleByChannel(
            FloorHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
            continue;

        const FVector Candidate(
            CandidateXY.X,
            CandidateXY.Y,
            FloorHit.ImpactPoint.Z + CapsuleHalfHeight + 3.0f);

        const FCollisionShape CapsuleShape = FCollisionShape::MakeCapsule(CapsuleRadius, CapsuleHalfHeight);
        const bool bBlocked = World->OverlapBlockingTestByChannel(
            Candidate, FQuat::Identity, ECC_Pawn, CapsuleShape, QueryParams);

        if (!bBlocked)
        {
            ExitLocation = Candidate;
            bFoundClearExit = true;
            break;
        }
    }

    if (!bFoundClearExit)
    {
        Character->SetActorTransform(StoredCharacterTransform, false, nullptr, ETeleportType::TeleportPhysics);
        Character->SetActorHiddenInGame(true);
        Character->SetActorEnableCollision(false);
        Character->SetActorTickEnabled(false);
        Character->GetCharacterMovement()->DisableMovement();
        SetDisplay(TEXT("EXIT AREA BLOCKED / MOVE VEHICLE"));
        return false;
    }

    Character->SetActorLocation(ExitLocation, false, nullptr, ETeleportType::TeleportPhysics);
    Character->SetActorRotation(FRotator(0, Vehicle->GetActorRotation().Yaw, 0));
    Character->SetActorHiddenInGame(false);
    Character->SetActorEnableCollision(true);
    Character->SetActorTickEnabled(true);
    Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);

    Controller->Possess(Character);
    if (Controller->GetPawn() != Character)
    {
        Character->SetActorTransform(StoredCharacterTransform, false, nullptr, ETeleportType::TeleportPhysics);
        Character->SetActorHiddenInGame(true);
        Character->SetActorEnableCollision(false);
        Character->SetActorTickEnabled(false);
        Character->GetCharacterMovement()->DisableMovement();
        Controller->Possess(Vehicle);
        SetDisplay(TEXT("EXIT FAILED / VEHICLE CONTROL RESTORED"));
        return false;
    }

    StoredCharacter = nullptr;
    // Keep the vehicle actor in the world. The player can walk back to it and press E to drive again.
    SetDisplay(TEXT("VEHICLE READY / PRESS E AT VEHICLE TO RE-ENTER"));
    return true;
}

void ABVVehicleBay::RestoreCharacter(APlayerController* Controller)
{
    if (!StoredCharacter || !Controller) return;

    StoredCharacter->SetActorTransform(StoredCharacterTransform, false, nullptr, ETeleportType::TeleportPhysics);
    StoredCharacter->SetActorHiddenInGame(false);
    StoredCharacter->SetActorEnableCollision(true);
    StoredCharacter->SetActorTickEnabled(true);
    StoredCharacter->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    Controller->Possess(StoredCharacter);
    StoredCharacter = nullptr;
}

void ABVVehicleBay::SetDisplay(const FString& Message)
{
    if (BayLabel) BayLabel->SetText(FText::FromString(Message));
}
