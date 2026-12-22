#include "BVPlayerCharacter.h"
#include "BVSlidingDoor.h"
#include "BVElevator.h"
#include "BVControlConsole.h"
#include "BVVehicleBay.h"
#include "BVAccessCard.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"

ABVPlayerCharacter::ABVPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
    FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
    FirstPersonCamera->bUsePawnControlRotation = true;
    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->MaxWalkSpeed = 360.0f;
    GetCharacterMovement()->MaxWalkSpeedCrouched = 150.0f;
    GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
}

void ABVPlayerCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis("MoveForward", this, &ABVPlayerCharacter::MoveForward);
    Input->BindAxis("MoveRight", this, &ABVPlayerCharacter::MoveRight);
    Input->BindAxis("Turn", this, &ABVPlayerCharacter::Turn);
    Input->BindAxis("LookUp", this, &ABVPlayerCharacter::LookUp);
    Input->BindAction("Interact", IE_Pressed, this, &ABVPlayerCharacter::Interact);
    Input->BindAction("Sprint", IE_Pressed, this, &ABVPlayerCharacter::StartSprint);
    Input->BindAction("Sprint", IE_Released, this, &ABVPlayerCharacter::StopSprint);
    Input->BindAction("Crouch", IE_Pressed, this, &ABVPlayerCharacter::StartCrouch);
    Input->BindAction("Crouch", IE_Released, this, &ABVPlayerCharacter::StopCrouch);
}

void ABVPlayerCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.0f) AddMovementInput(GetActorForwardVector(), Value);
}
void ABVPlayerCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.0f) AddMovementInput(GetActorRightVector(), Value);
}
void ABVPlayerCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void ABVPlayerCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }

void ABVPlayerCharacter::Interact()
{
    if (!FirstPersonCamera || !GetWorld()) return;

    const FVector Start = FirstPersonCamera->GetComponentLocation();
    const FVector End = Start + FirstPersonCamera->GetForwardVector() * 500.0f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(BVInteract), false, this);
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params)) return;

    if (ABVControlConsole* Console = Cast<ABVControlConsole>(Hit.GetActor()))
    {
        Console->Interact();
        return;
    }
    if (ABVAccessCard* Card = Cast<ABVAccessCard>(Hit.GetActor()))
    {
        if (!bHasSecurityCard)
        {
            GrantSecurityCard();
            Card->Destroy();
            if (GEngine)
                GEngine->AddOnScreenDebugMessage(-1, 2.8f, FColor(70, 220, 255),
                    TEXT("SECURITY KEYCARD ACQUIRED"));
        }
        return;
    }
    if (ABVSlidingDoor* Door = Cast<ABVSlidingDoor>(Hit.GetActor()))
    {
        Door->TryToggleDoor(this);
        return;
    }
    if (ABVElevator* Elevator = Cast<ABVElevator>(Hit.GetActor()))
    {
        Elevator->Interact(Hit.GetComponent());
        return;
    }
    if (APawn* TargetPawn = Cast<APawn>(Hit.GetActor()))
    {
        for (TActorIterator<ABVVehicleBay> It(GetWorld()); It; ++It)
        {
            if (It->InteractWithStoredVehicle(this, TargetPawn))
                return;
        }
    }
    if (ABVVehicleBay* VehicleBay = Cast<ABVVehicleBay>(Hit.GetActor()))
        VehicleBay->Interact(this);
}

void ABVPlayerCharacter::StartSprint()
{
    if (!GetCharacterMovement()->IsCrouching())
        GetCharacterMovement()->MaxWalkSpeed = 590.0f;
}
void ABVPlayerCharacter::StopSprint() { GetCharacterMovement()->MaxWalkSpeed = 360.0f; }
void ABVPlayerCharacter::StartCrouch()
{
    StopSprint();
    Crouch();
    if (IsCrouched() && FirstPersonCamera)
        FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 38.0f));
}
void ABVPlayerCharacter::StopCrouch()
{
    UnCrouch();
    if (!IsCrouched() && FirstPersonCamera)
        FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
}
