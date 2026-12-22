#include "BVControlConsole.h"
#include "BVFacilityBuilder.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"

ABVControlConsole::ABVControlConsole()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);
    SceneRoot->SetMobility(EComponentMobility::Movable);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Mesh = Cube.Succeeded() ? Cube.Object : nullptr;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MetalMaterial(TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> ScreenMaterial(TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));

    ConsolePedestal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConsolePedestal"));
    ConsolePedestal->SetupAttachment(SceneRoot);
    ConsolePedestal->SetMobility(EComponentMobility::Movable);
    if (Mesh) ConsolePedestal->SetStaticMesh(Mesh);
    ConsolePedestal->SetRelativeLocation(FVector(0, 0, 13));
    ConsolePedestal->SetRelativeScale3D(FVector(0.34f, 0.42f, 0.26f));
    ConsolePedestal->SetCollisionProfileName(TEXT("BlockAll"));

    ConsoleBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConsoleBody"));
    ConsoleBody->SetupAttachment(SceneRoot);
    ConsoleBody->SetMobility(EComponentMobility::Movable);
    if (Mesh) ConsoleBody->SetStaticMesh(Mesh);
    ConsoleBody->SetRelativeLocation(FVector(0, 0, 55));
    ConsoleBody->SetRelativeScale3D(FVector(0.48f, 0.70f, 0.55f));
    ConsoleBody->SetCollisionProfileName(TEXT("BlockAll"));

    ScreenSupport = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScreenSupport"));
    ScreenSupport->SetupAttachment(SceneRoot);
    ScreenSupport->SetMobility(EComponentMobility::Movable);
    if (Mesh) ScreenSupport->SetStaticMesh(Mesh);
    ScreenSupport->SetRelativeLocation(FVector(0, -33, 96));
    ScreenSupport->SetRelativeScale3D(FVector(0.10f, 0.05f, 0.30f));
    ScreenSupport->SetCollisionProfileName(TEXT("NoCollision"));

    ScreenFace = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ScreenFace"));
    ScreenFace->SetupAttachment(SceneRoot);
    ScreenFace->SetMobility(EComponentMobility::Movable);
    if (Mesh) ScreenFace->SetStaticMesh(Mesh);
    ScreenFace->SetRelativeLocation(FVector(0, -39, 112));
    ScreenFace->SetRelativeScale3D(FVector(0.40f, 0.035f, 0.32f));
    ScreenFace->SetCollisionProfileName(TEXT("BlockAll"));

    ConfirmButton = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ConfirmButton"));
    ConfirmButton->SetupAttachment(SceneRoot);
    ConfirmButton->SetMobility(EComponentMobility::Movable);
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

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(
        TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    StatusLens = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StatusLens"));
    StatusLens->SetupAttachment(SceneRoot);
    StatusLens->SetMobility(EComponentMobility::Movable);
    if (Sphere.Succeeded()) StatusLens->SetStaticMesh(Sphere.Object);
    if (ScreenMaterial.Succeeded())
    {
        StatusMaterial = UMaterialInstanceDynamic::Create(ScreenMaterial.Object, this);
        if (StatusMaterial)
        {
            StatusMaterial->SetVectorParameterValue(
                FName(TEXT("GlowTint")), FLinearColor(0.04f, 0.45f, 0.75f));
            StatusLens->SetMaterial(0, StatusMaterial);
        }
    }
    StatusLens->SetRelativeLocation(FVector(18, -46, 134));
    StatusLens->SetRelativeScale3D(FVector(0.055f, 0.035f, 0.055f));
    StatusLens->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    StatusLens->SetCollisionProfileName(TEXT("NoCollision"));

    StatusLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("StatusLight"));
    StatusLight->SetupAttachment(StatusLens);
    StatusLight->SetMobility(EComponentMobility::Movable);
    StatusLight->SetIntensity(240.0f);
    StatusLight->SetAttenuationRadius(210.0f);
    StatusLight->SetCastShadows(false);
    StatusLight->SetLightColor(FLinearColor(0.08f, 0.65f, 1.0f));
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

void ABVControlConsole::UpdateStatus(const FString& Message)
{
    if (LastStatusMessage == Message) return;
    SetDisplay(Message);
}

void ABVControlConsole::SetDisplay(const FString& Message)
{
    LastStatusMessage = Message;
    if (DisplayText) DisplayText->SetText(FText::FromString(Message));
    if (!StatusLight) return;

    const bool bFault = Message.Contains(TEXT("DENIED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("LOCKDOWN"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("OFFLINE"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("POWER OFF"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("SEALED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("STOPPED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("DISABLED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("ALARM: ACTIVE"), ESearchCase::IgnoreCase);

    const bool bRunning = !bFault && (
        Message.Contains(TEXT("ONLINE"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("RUNNING"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("GRANTED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("ENABLED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("RELEASED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("CLEARED"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("OPEN"), ESearchCase::IgnoreCase)
        || Message.Contains(TEXT("REQUEST SENT"), ESearchCase::IgnoreCase));

    const FLinearColor StatusColor = bFault
        ? FLinearColor(1.0f, 0.025f, 0.01f)
        : (bRunning
            ? FLinearColor(0.06f, 1.0f, 0.22f)
            : FLinearColor(1.0f, 0.58f, 0.08f));
    StatusLight->SetLightColor(StatusColor);
    if (StatusMaterial)
        StatusMaterial->SetVectorParameterValue(FName(TEXT("GlowTint")), StatusColor * 2.0f);
}
