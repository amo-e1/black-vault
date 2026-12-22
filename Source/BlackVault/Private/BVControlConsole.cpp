#include "BVControlConsole.h"
#include "BVFacilityBuilder.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Materials/MaterialInterface.h"

ABVControlConsole::ABVControlConsole()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Mesh = Cube.Succeeded() ? Cube.Object : nullptr;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MetalMaterial(TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> ScreenMaterial(TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));

    ConsolePedestal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConsolePedestal"));
    ConsolePedestal->SetupAttachment(SceneRoot);
    if (Mesh) ConsolePedestal->SetStaticMesh(Mesh);
    ConsolePedestal->SetRelativeLocation(FVector(0, 0, 13));
    ConsolePedestal->SetRelativeScale3D(FVector(0.34f, 0.42f, 0.26f));
    ConsolePedestal->SetCollisionProfileName(TEXT("BlockAll"));

    ConsoleBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConsoleBody"));
    ConsoleBody->SetupAttachment(SceneRoot);
    if (Mesh) ConsoleBody->SetStaticMesh(Mesh);
    ConsoleBody->SetRelativeLocation(FVector(0, 0, 55));
    ConsoleBody->SetRelativeScale3D(FVector(0.48f, 0.70f, 0.55f));
    ConsoleBody->SetCollisionProfileName(TEXT("BlockAll"));

    ScreenSupport = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScreenSupport"));
    ScreenSupport->SetupAttachment(SceneRoot);
    if (Mesh) ScreenSupport->SetStaticMesh(Mesh);
    ScreenSupport->SetRelativeLocation(FVector(0, -33, 96));
    ScreenSupport->SetRelativeScale3D(FVector(0.10f, 0.05f, 0.30f));
    ScreenSupport->SetCollisionProfileName(TEXT("NoCollision"));

    ScreenFace = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScreenFace"));
    ScreenFace->SetupAttachment(SceneRoot);
    if (Mesh) ScreenFace->SetStaticMesh(Mesh);
    ScreenFace->SetRelativeLocation(FVector(0, -39, 112));
    ScreenFace->SetRelativeScale3D(FVector(0.40f, 0.035f, 0.32f));
    ScreenFace->SetCollisionProfileName(TEXT("BlockAll"));

    ConfirmButton = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConfirmButton"));
    ConfirmButton->SetupAttachment(SceneRoot);
    if (Mesh) ConfirmButton->SetStaticMesh(Mesh);
    ConfirmButton->SetRelativeLocation(FVector(0, -36, 78));
    ConfirmButton->SetRelativeScale3D(FVector(0.12f, 0.025f, 0.06f));
    ConfirmButton->SetCollisionProfileName(TEXT("NoCollision"));

    DisplayText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("DisplayText"));
    DisplayText->SetupAttachment(SceneRoot);
    DisplayText->SetRelativeLocation(FVector(0, -41, 112));
    DisplayText->SetRelativeRotation(FRotator(90, 0, 0));
    DisplayText->SetWorldSize(11.0f);
    DisplayText->SetTextRenderColor(FColor(70, 225, 255));
    DisplayText->SetText(FText::FromString(TEXT("BLACK VAULT")));

    if (MetalMaterial.Succeeded())
    {
        ConsolePedestal->SetMaterial(0, MetalMaterial.Object);
        ConsoleBody->SetMaterial(0, MetalMaterial.Object);
        ScreenSupport->SetMaterial(0, MetalMaterial.Object);
        ConfirmButton->SetMaterial(0, MetalMaterial.Object);
    }
    if (ScreenMaterial.Succeeded())
        ScreenFace->SetMaterial(0, ScreenMaterial.Object);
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
