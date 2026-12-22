#include "BVSlidingDoor.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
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
    DoorHalfWidth = SafeWidth * 0.5f;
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
    bool bPlayerInThreshold = false;
    if (ACharacter* Player = UGameplayStatics::GetPlayerCharacter(this, 0))
    {
        const FVector PlayerLocation = Player->GetActorLocation();
        const FVector Difference = PlayerLocation - GetActorLocation();
        const float CapsuleRadius = Player->GetCapsuleComponent()->GetScaledCapsuleRadius();
        const float CapsuleHalfHeight = Player->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
        const FVector LocalPlayer = GetActorTransform().InverseTransformPosition(PlayerLocation);

        // Open early enough for approach, then keep the leaves clear until the full capsule passes.
        bPlayerNearby = FVector(Difference.X, Difference.Y, 0.0f).SizeSquared() < FMath::Square(520.0f)
            && FMath::Abs(Difference.Z) < 360.0f;
        bPlayerInThreshold = FMath::Abs(LocalPlayer.X) < 140.0f + CapsuleRadius
            && FMath::Abs(LocalPlayer.Y) < DoorHalfWidth + CapsuleRadius
            && FMath::Abs(LocalPlayer.Z) < CapsuleHalfHeight + 30.0f;
    }

    const bool bAccessAllowed = !bRequiresKeycard || bKeycardAuthorized;
    const bool bInterlockClear = !InterlockDoor.IsValid() || InterlockDoor->IsFullyClosed();
    const bool bSafeToKeepOpen = bIsOpen && bPlayerInThreshold;
    const bool bCanOpen = bAccessAllowed && !bLocked && !bSafetyLocked && bInterlockClear;
    bIsOpen = bSafeToKeepOpen || (bCanOpen && (bManualOpen || (bPowered && bPlayerNearby)));
    const FVector LeftTarget = bIsOpen ? LeftOpen : LeftClosed;
    const FVector RightTarget = bIsOpen ? RightOpen : RightClosed;
    LeftGlassPanel->SetRelativeLocation(FMath::VInterpTo(LeftGlassPanel->GetRelativeLocation(), LeftTarget, DeltaSeconds, 4.5f));
    RightGlassPanel->SetRelativeLocation(FMath::VInterpTo(RightGlassPanel->GetRelativeLocation(), RightTarget, DeltaSeconds, 4.5f));
}

void ABVSlidingDoor::ToggleDoor()
{
    TryToggleDoor(nullptr);
}

void ABVSlidingDoor::BuildAccessReader()
{
    if (AccessReaderPanel) return;

    UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
    UMaterialInterface* Metal = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));
    UMaterialInterface* Glow = LoadObject<UMaterialInterface>(
        nullptr, TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));

    AccessReaderPanel = NewObject<UStaticMeshComponent>(this, TEXT("AccessReaderPanel"));
    AddInstanceComponent(AccessReaderPanel);
    AccessReaderPanel->SetupAttachment(SceneRoot);
    if (Cube) AccessReaderPanel->SetStaticMesh(Cube);
    if (Metal) AccessReaderPanel->SetMaterial(0, Metal);
    AccessReaderPanel->SetRelativeLocation(FVector(38, -245, 120));
    AccessReaderPanel->SetRelativeScale3D(FVector(0.08f, 0.18f, 0.92f));
    AccessReaderPanel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    AccessReaderPanel->SetCollisionProfileName(TEXT("NoCollision"));
    AccessReaderPanel->RegisterComponent();

    UStaticMeshComponent* ReaderGlass = NewObject<UStaticMeshComponent>(this, TEXT("AccessReaderGlass"));
    AddInstanceComponent(ReaderGlass);
    ReaderGlass->SetupAttachment(SceneRoot);
    if (Cube) ReaderGlass->SetStaticMesh(Cube);
    if (Glow) ReaderGlass->SetMaterial(0, Glow);
    ReaderGlass->SetRelativeLocation(FVector(47, -245, 155));
    ReaderGlass->SetRelativeScale3D(FVector(0.025f, 0.11f, 0.13f));
    ReaderGlass->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ReaderGlass->SetCollisionProfileName(TEXT("NoCollision"));
    ReaderGlass->RegisterComponent();

    AccessIndicator = NewObject<UPointLightComponent>(this, TEXT("AccessIndicator"));
    AddInstanceComponent(AccessIndicator);
    AccessIndicator->SetupAttachment(SceneRoot);
    AccessIndicator->SetMobility(EComponentMobility::Movable);
    AccessIndicator->SetRelativeLocation(FVector(55, -245, 205));
    AccessIndicator->SetIntensity(480.0f);
    AccessIndicator->SetAttenuationRadius(170.0f);
    AccessIndicator->SetCastShadows(false);
    AccessIndicator->SetLightColor(FLinearColor(1.0f, 0.58f, 0.08f));
    AccessIndicator->RegisterComponent();

    RefreshAccessIndicator();
}

void ABVSlidingDoor::RefreshAccessIndicator()
{
    if (!AccessIndicator) return;
    if (!bRequiresKeycard || !bPowered)
    {
        AccessIndicator->SetVisibility(false, true);
        return;
    }

    AccessIndicator->SetVisibility(true, true);
    if (bLocked || bSafetyLocked)
        AccessIndicator->SetLightColor(FLinearColor(1.0f, 0.025f, 0.01f));
    else if (bKeycardAuthorized)
        AccessIndicator->SetLightColor(FLinearColor(0.04f, 1.0f, 0.18f));
    else
        AccessIndicator->SetLightColor(FLinearColor(1.0f, 0.58f, 0.08f));
}

void ABVSlidingDoor::TryToggleDoor(ACharacter* Character)
{
    if (bLocked || bSafetyLocked)
    {
        SetDoorStatus(TEXT("SECURITY LOCKDOWN"));
        RefreshAccessIndicator();
        return;
    }

    if (bRequiresKeycard && !bKeycardAuthorized)
    {
        ABVPlayerCharacter* Player = Cast<ABVPlayerCharacter>(Character);
        if (!Player || !Player->HasSecurityCard())
        {
            bManualOpen = false;
            SetDoorStatus(TEXT("ACCESS DENIED / KEYCARD REQUIRED"));
            RefreshAccessIndicator();
            if (AccessIndicator)
                AccessIndicator->SetLightColor(FLinearColor(1.0f, 0.025f, 0.01f));
            return;
        }

        bKeycardAuthorized = true;
        SetDoorStatus(TEXT("ACCESS GRANTED"));
        RefreshAccessIndicator();
    }

    const bool bRequestOpen = !bManualOpen;
    if (bRequestOpen && InterlockDoor.IsValid() && !InterlockDoor->IsFullyClosed())
    {
        bManualOpen = false;
        SetDoorStatus(TEXT("AIRLOCK INTERLOCK / WAIT FOR OTHER GATE"));
        return;
    }

    bManualOpen = bRequestOpen;
    if (!bRequiresKeycard)
        SetDoorStatus(bManualOpen ? TEXT("MANUAL OPEN") : TEXT("AUTOMATIC ACCESS"));
}

void ABVSlidingDoor::SetAirlockInterlock(ABVSlidingDoor* OtherDoor)
{
    InterlockDoor = OtherDoor;
}

bool ABVSlidingDoor::IsFullyClosed() const
{
    constexpr float ClosedToleranceSquared = 16.0f;
    return LeftGlassPanel && RightGlassPanel
        && FVector::DistSquared(LeftGlassPanel->GetRelativeLocation(), LeftClosed) <= ClosedToleranceSquared
        && FVector::DistSquared(RightGlassPanel->GetRelativeLocation(), RightClosed) <= ClosedToleranceSquared;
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
    if (bRequired)
        BuildAccessReader();
    SetDoorStatus(bRequired ? TEXT("LEVEL 02 / KEYCARD REQUIRED") : TEXT("AUTOMATIC ACCESS"));
    RefreshAccessIndicator();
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
    RefreshAccessIndicator();
}

void ABVSlidingDoor::SetSafetyLocked(bool bNewLocked)
{
    bSafetyLocked = bNewLocked;
    if (bSafetyLocked) bManualOpen = false;
    RefreshAccessIndicator();
}

void ABVSlidingDoor::SetPowered(bool bNewPowered)
{
    bPowered = bNewPowered;
    RefreshAccessIndicator();
}
