#include "BVControlConsole.h"
#include "BVFacilityBuilder.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"

ABVControlConsole::ABVControlConsole()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Mesh = Cube.Succeeded() ? Cube.Object : nullptr;

    ConsoleBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConsoleBody"));
    ConsoleBody->SetupAttachment(SceneRoot);
    if (Mesh) ConsoleBody->SetStaticMesh(Mesh);
    ConsoleBody->SetRelativeLocation(FVector(0, 0, 55));
    ConsoleBody->SetRelativeScale3D(FVector(0.48f, 0.42f, 0.55f));
    ConsoleBody->SetCollisionProfileName(TEXT("BlockAll"));

    ScreenFace = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScreenFace"));
    ScreenFace->SetupAttachment(SceneRoot);
    if (Mesh) ScreenFace->SetStaticMesh(Mesh);
    ScreenFace->SetRelativeLocation(FVector(0, -39, 112));
    ScreenFace->SetRelativeScale3D(FVector(0.40f, 0.035f, 0.27f));
    ScreenFace->SetCollisionProfileName(TEXT("BlockAll"));

    ConfirmButton = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConfirmButton"));
    ConfirmButton->SetupAttachment(SceneRoot);
    if (Mesh) ConfirmButton->SetStaticMesh(Mesh);
    ConfirmButton->SetRelativeLocation(FVector(0, -43, 48));
    ConfirmButton->SetRelativeScale3D(FVector(0.12f, 0.025f, 0.06f));
    ConfirmButton->SetCollisionProfileName(TEXT("NoCollision"));

    DisplayText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("DisplayText"));
    DisplayText->SetupAttachment(SceneRoot);
    DisplayText->SetRelativeLocation(FVector(0, -42, 112));
    DisplayText->SetRelativeRotation(FRotator(90, 0, 0));
    DisplayText->SetWorldSize(11.0f);
    DisplayText->SetTextRenderColor(FColor(70, 225, 255));
    DisplayText->SetText(FText::FromString(TEXT("BLACK VAULT")));
}

void ABVControlConsole::Configure(ABVFacilityBuilder* InFacility, EBVControlType InType,
    const FText& InLabel, int32 InElevatorFloor)
{
    Facility = InFacility;
    ControlType = InType;
    ElevatorFloor = InElevatorFloor;
    ConsoleLabel = InLabel;
    SetDisplay(ConsoleLabel.ToString() + TEXT("\nREADY - PRESS E"));
}

void ABVControlConsole::Interact()
{
    if (!Facility.IsValid())
    {
        SetDisplay(FString(TEXT("SYSTEM OFFLINE")));
        return;
    }
    SetDisplay(Facility->OperateControl(ControlType, ElevatorFloor));
}

void ABVControlConsole::SetDisplay(const FString& Message)
{
    if (DisplayText) DisplayText->SetText(FText::FromString(Message));
}
