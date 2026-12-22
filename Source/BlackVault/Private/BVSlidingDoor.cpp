#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "BVPlayerCharacter.h"

ABVSlidingDoor::ABVSlidingDoor()
{
    PrimaryActorTick.bCanEverTick = true;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    UStaticMesh* Mesh = Cube.Succeeded() ? Cube.Object : nullptr;
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> GlassMaterial(TEXT("/Game/BVAssets/Materials/M_BV_Glass.M_BV_Glass"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MetalMaterial(TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));

    auto MakePart = [this, Mesh](const TCHAR* Name, const FVector& Location, const FVector& Scale, bool bBlock)
    {
        UStaticMeshComponent* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
        Part->SetupAttachment(SceneRoot);
        if (Mesh) Part->SetStaticMesh(Mesh);
        Part->SetRelativeLocation(Location);
        Part->SetRelativeScale3D(Scale);
        Part->SetCollisionEnabled(bBlock ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
        Part->SetCollisionProfileName(bBlock ? TEXT("BlockAll") : TEXT("NoCollision"));
        return Part;
    };

    LeftGlassPanel = MakePart(TEXT("LeftGlassPanel"), FVector(0, -100, 120), FVector(0.045f, 2.0f, 2.4f), true);
    RightGlassPanel = MakePart(TEXT("RightGlassPanel"), FVector(0, 100, 120), FVector(0.045f, 2.0f, 2.4f), true);
    HeaderFrame = MakePart(TEXT("HeaderFrame"), FVector(0, 0, 250), FVector(0.12f, 4.0f, 0.08f), false);
    LeftFrame = MakePart(TEXT("LeftFrame"), FVector(0, -200, 125), FVector(0.12f, 0.08f, 2.5f), false);
    RightFrame = MakePart(TEXT("RightFrame"), FVector(0, 200, 125), FVector(0.12f, 0.08f, 2.5f), false);

    if (GlassMaterial.Succeeded())
    {
        LeftGlassPanel->SetMaterial(0, GlassMaterial.Object);
        RightGlassPanel->SetMaterial(0, GlassMaterial.Object);
    }
    if (MetalMaterial.Succeeded())
    {
        HeaderFrame->SetMaterial(0, MetalMaterial.Object);
        LeftFrame->SetMaterial(0, MetalMaterial.Object);
        RightFrame->SetMaterial(0, MetalMaterial.Object);
    }

    DoorStatusText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("DoorStatusText"));
    DoorStatusText->SetupAttachment(SceneRoot);
    DoorStatusText->SetRelativeLocation(FVector(0, -230, 250));
    DoorStatusText->SetRelativeRotation(FRotator(90, 0, 0));
    DoorStatusText->SetWorldSize(9.0f);
    DoorStatusText->SetTextRenderColor(FColor(70, 220, 255));
    DoorStatusText->SetText(FText::FromString(TEXT("AUTOMATIC ACCESS")));
}

void ABVSlidingDoor::BeginPlay()
{
    Super::BeginPlay();
    ConfigureDoorWidth(400.0f);
}

void ABVSlidingDoor::ConfigureDoorWidth(float WidthCm)
{
    const float SafeWidth = FMath::Max(200.0f, WidthCm);
    const float PanelCenter = SafeWidth * 0.25f;
    const float PanelScale = SafeWidth / 200.0f;

    LeftClosed = FVector(0, -PanelCenter, 120);
    RightClosed = FVector(0, PanelCenter, 120);
    LeftOpen = LeftClosed + FVector(0, -SafeWidth * 0.5f, 0);
    RightOpen = RightClosed + FVector(0, SafeWidth * 0.5f, 0);

    LeftGlassPanel->SetRelativeLocation(LeftClosed);
    RightGlassPanel->SetRelativeLocation(RightClosed);
    LeftGlassPanel->SetRelativeScale3D(FVector(0.045f, PanelScale, 2.4f));
    RightGlassPanel->SetRelativeScale3D(FVector(0.045f, PanelScale, 2.4f));
    HeaderFrame->SetRelativeScale3D(FVector(0.12f, SafeWidth / 100.0f, 0.08f));
    LeftFrame->SetRelativeLocation(FVector(0, -SafeWidth * 0.5f, 125));
    RightFrame->SetRelativeLocation(FVector(0, SafeWidth * 0.5f, 125));
    DoorStatusText->SetRelativeLocation(FVector(0, -SafeWidth * 0.5f - 30.0f, 265));
    bIsOpen = false;
    bManualOpen = false;
}

void ABVSlidingDoor::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    bool bPlayerNearby = false;
    if (ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0))
    {
        const FVector Difference = Player->GetActorLocation() - GetActorLocation();
        bPlayerNearby = FVector(Difference.X, Difference.Y, 0.0f).SizeSquared() < FMath::Square(340.0f)
            && FMath::Abs(Difference.Z) < 260.0f;
    }

    const bool bAccessAllowed = !bRequiresKeycard || bKeycardAuthorized;
    bIsOpen = bAccessAllowed && !bLocked && !bSafetyLocked
        && (bManualOpen || (bPowered && bPlayerNearby));
    const FVector LeftTarget = bIsOpen ? LeftOpen : LeftClosed;
    const FVector RightTarget = bIsOpen ? RightOpen : RightClosed;
    LeftGlassPanel->SetRelativeLocation(FMath::VInterpTo(LeftGlassPanel->GetRelativeLocation(), LeftTarget, DeltaSeconds, 4.5f));
    RightGlassPanel->SetRelativeLocation(FMath::VInterpTo(RightGlassPanel->GetRelativeLocation(), RightTarget, DeltaSeconds, 4.5f));
}

void ABVSlidingDoor::ToggleDoor()
{
    TryToggleDoor(nullptr);
}

void ABVSlidingDoor::TryToggleDoor(ACharacter* Character)
{
    if (bLocked || bSafetyLocked)
    {
        SetDoorStatus(TEXT("SECURITY LOCKDOWN"));
        return;
    }

    if (bRequiresKeycard && !bKeycardAuthorized)
    {
        ABVPlayerCharacter* Player = Cast<ABVPlayerCharacter>(Character);
        if (!Player || !Player->HasSecurityCard())
        {
            bManualOpen = false;
            SetDoorStatus(TEXT("ACCESS DENIED / KEYCARD REQUIRED"));
            return;
        }

        bKeycardAuthorized = true;
        SetDoorStatus(TEXT("ACCESS GRANTED"));
    }

    bManualOpen = !bManualOpen;
    if (!bRequiresKeycard)
        SetDoorStatus(bManualOpen ? TEXT("MANUAL OPEN") : TEXT("AUTOMATIC ACCESS"));
}

void ABVSlidingDoor::SetBlastDoorAppearance()
{
    UMaterialInterface* BlastMetal = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));
    if (BlastMetal)
    {
        LeftGlassPanel->SetMaterial(0, BlastMetal);
        RightGlassPanel->SetMaterial(0, BlastMetal);
        HeaderFrame->SetMaterial(0, BlastMetal);
        LeftFrame->SetMaterial(0, BlastMetal);
        RightFrame->SetMaterial(0, BlastMetal);
    }
    LeftGlassPanel->SetRelativeScale3D(FVector(0.12f, 3.0f, 2.4f));
    RightGlassPanel->SetRelativeScale3D(FVector(0.12f, 3.0f, 2.4f));
    SetDoorStatus(TEXT("MOUNTAIN BLAST GATE / SEALED"));
}

void ABVSlidingDoor::SetRequiresKeycard(bool bRequired)
{
    bRequiresKeycard = bRequired;
    bKeycardAuthorized = false;
    bManualOpen = false;
    SetDoorStatus(bRequired ? TEXT("LEVEL 02 / KEYCARD REQUIRED") : TEXT("AUTOMATIC ACCESS"));
}

void ABVSlidingDoor::SetDoorStatus(const FString& Message)
{
    if (DoorStatusText)
        DoorStatusText->SetText(FText::FromString(Message));
}

void ABVSlidingDoor::SetLocked(bool bNewLocked)
{
    bLocked = bNewLocked;
    if (bLocked) bManualOpen = false;
}

void ABVSlidingDoor::SetSafetyLocked(bool bNewLocked)
{
    bSafetyLocked = bNewLocked;
    if (bSafetyLocked) bManualOpen = false;
}

void ABVSlidingDoor::SetPowered(bool bNewPowered)
{
    bPowered = bNewPowered;
}
