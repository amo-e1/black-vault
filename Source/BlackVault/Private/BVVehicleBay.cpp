#include "BVVehicleBay.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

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
            ExitVehicle(PC);
        else
            SetDisplay(TEXT("VEHICLE ALREADY IN USE"));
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
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    APawn* Vehicle = GetWorld()->SpawnActor<APawn>(LoadedVehicleClass, SpawnTransform, SpawnParams);
    if (!Vehicle)
    {
        SetDisplay(TEXT("VEHICLE SPAWN FAILED"));
        return;
    }

    StoredCharacter = Character;
    StoredCharacterTransform = Character->GetActorTransform();
    Character->SetActorEnableCollision(false);
    Character->SetActorHiddenInGame(true);
    Character->SetActorTickEnabled(false);
    Character->GetCharacterMovement()->DisableMovement();

    SpawnedVehicle = Vehicle;
    PC->Possess(Vehicle);

    if (PC->GetPawn() != Vehicle)
    {
        RestoreCharacter(PC);
        Vehicle->Destroy();
        SpawnedVehicle = nullptr;
        SetDisplay(TEXT("VEHICLE POSSESSION FAILED"));
        return;
    }

    SetDisplay(TEXT("DRIVING / PRESS F TO EXIT"));
}

bool ABVVehicleBay::IsDriving(const APawn* Pawn) const
{
    return Pawn && SpawnedVehicle && Pawn == SpawnedVehicle;
}

bool ABVVehicleBay::ExitVehicle(APlayerController* Controller)
{
    if (!Controller || !SpawnedVehicle || Controller->GetPawn() != SpawnedVehicle || !StoredCharacter)
        return false;

    ACharacter* Character = StoredCharacter;
    APawn* Vehicle = SpawnedVehicle;

    const float CapsuleHalfHeight = Character->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    const FVector VehicleLocation = Vehicle->GetActorLocation();
    const FVector Right = Vehicle->GetActorRightVector();
    const FVector Forward = Vehicle->GetActorForwardVector();
    const FVector Candidates[] =
    {
        VehicleLocation + Right * 300.0f + FVector(0, 0, CapsuleHalfHeight),
        VehicleLocation - Right * 300.0f + FVector(0, 0, CapsuleHalfHeight),
        VehicleLocation + Forward * 360.0f + FVector(0, 0, CapsuleHalfHeight),
        VehicleLocation - Forward * 360.0f + FVector(0, 0, CapsuleHalfHeight)
    };

    Character->SetActorHiddenInGame(false);
    Character->SetActorEnableCollision(true);
    bool bFoundClearExit = false;
    for (const FVector& Candidate : Candidates)
    {
        FHitResult SweepHit;
        if (Character->SetActorLocation(Candidate, true, &SweepHit, ETeleportType::TeleportPhysics)
            && !SweepHit.bBlockingHit)
        {
            bFoundClearExit = true;
            break;
        }
    }

    if (!bFoundClearExit)
    {
        Character->SetActorTransform(StoredCharacterTransform, false, nullptr, ETeleportType::TeleportPhysics);
        Character->SetActorHiddenInGame(true);
        Character->SetActorEnableCollision(false);
        SetDisplay(TEXT("EXIT AREA BLOCKED - STORED POSITION RESTORED"));
    }

    Character->SetActorRotation(FRotator(0, Vehicle->GetActorRotation().Yaw, 0));
    Character->SetActorTickEnabled(true);
    Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);

    Controller->Possess(Character);
    if (Controller->GetPawn() != Character)
    {
        Character->SetActorHiddenInGame(true);
        Character->SetActorEnableCollision(false);
        Character->SetActorTickEnabled(false);
        Character->GetCharacterMovement()->DisableMovement();
        return false;
    }

    SpawnedVehicle = nullptr;
    StoredCharacter = nullptr;
    Vehicle->Destroy();
    SetDisplay(TEXT("VEHICLE STORED / PRESS E TO ENTER"));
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
