#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"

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

    bIsOpen = !bLocked && !bSafetyLocked && (bManualOpen || (bPowered && bPlayerNearby));
    const FVector LeftTarget = bIsOpen ? LeftOpen : LeftClosed;
    const FVector RightTarget = bIsOpen ? RightOpen : RightClosed;
    LeftGlassPanel->SetRelativeLocation(FMath::VInterpTo(LeftGlassPanel->GetRelativeLocation(), LeftTarget, DeltaSeconds, 4.5f));
    RightGlassPanel->SetRelativeLocation(FMath::VInterpTo(RightGlassPanel->GetRelativeLocation(), RightTarget, DeltaSeconds, 4.5f));
}

void ABVSlidingDoor::ToggleDoor()
{
    if (!bLocked && !bSafetyLocked) bManualOpen = !bManualOpen;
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
