#include "BVAccessCard.h"
#include "UObject/ConstructorHelpers.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"

ABVAccessCard::ABVAccessCard()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Metal(TEXT("/Game/BVAssets/Materials/M_BV_DarkMetal.M_BV_DarkMetal"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Glow(TEXT("/Game/BVAssets/Materials/M_BV_ScreenGlow.M_BV_ScreenGlow"));
    UStaticMesh* Mesh = Cube.Succeeded() ? Cube.Object : nullptr;

    CardStand = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CardStand"));
    CardStand->SetupAttachment(SceneRoot);
    if (Mesh) CardStand->SetStaticMesh(Mesh);
    if (Metal.Succeeded()) CardStand->SetMaterial(0, Metal.Object);
    CardStand->SetRelativeLocation(FVector(0, 0, -11));
    CardStand->SetRelativeScale3D(FVector(0.16f, 0.12f, 0.18f));
    CardStand->SetCollisionProfileName(TEXT("BlockAll"));

    CardBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CardBody"));
    CardBody->SetupAttachment(SceneRoot);
    if (Mesh) CardBody->SetStaticMesh(Mesh);
    if (Metal.Succeeded()) CardBody->SetMaterial(0, Metal.Object);
    CardBody->SetRelativeLocation(FVector(0, 0, 0.4f));
    CardBody->SetRelativeScale3D(FVector(0.085f, 0.055f, 0.009f));
    CardBody->SetCollisionProfileName(TEXT("BlockAll"));

    CardStripe = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CardStripe"));
    CardStripe->SetupAttachment(SceneRoot);
    if (Mesh) CardStripe->SetStaticMesh(Mesh);
    if (Glow.Succeeded()) CardStripe->SetMaterial(0, Glow.Object);
    CardStripe->SetRelativeLocation(FVector(0, 0, 0.95f));
    CardStripe->SetRelativeScale3D(FVector(0.065f, 0.008f, 0.002f));
    CardStripe->SetCollisionProfileName(TEXT("NoCollision"));

    CardChip = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CardChip"));
    CardChip->SetupAttachment(SceneRoot);
    if (Mesh) CardChip->SetStaticMesh(Mesh);
    if (Glow.Succeeded()) CardChip->SetMaterial(0, Glow.Object);
    CardChip->SetRelativeLocation(FVector(-2.2f, -1.4f, 1.0f));
    CardChip->SetRelativeScale3D(FVector(0.012f, 0.012f, 0.003f));
    CardChip->SetCollisionProfileName(TEXT("NoCollision"));
}
