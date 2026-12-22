#include "BVDesertTerrain.h"
#include "ProceduralMeshComponent.h"
#include "Materials/MaterialInterface.h"

ABVDesertTerrain::ABVDesertTerrain()
{
    PrimaryActorTick.bCanEverTick = false;
    TerrainMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("DesertTerrain"));
    SetRootComponent(TerrainMesh);
    TerrainMesh->SetMobility(EComponentMobility::Static);
    TerrainMesh->bUseComplexAsSimpleCollision = true;
    TerrainMesh->bUseAsyncCooking = true;
    TerrainMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    TerrainMesh->SetCollisionProfileName(TEXT("BlockAll"));
    TerrainMesh->SetCanEverAffectNavigation(false);
    TerrainMesh->SetCastShadow(true);
}

void ABVDesertTerrain::BeginPlay()
{
    Super::BeginPlay();
    BuildTerrain();
    if (GroundMaterial && TerrainMesh)
        TerrainMesh->SetMaterial(0, GroundMaterial);
}

void ABVDesertTerrain::SetGroundMaterial(UMaterialInterface* Material)
{
    GroundMaterial = Material;
    if (TerrainMesh && GroundMaterial && TerrainMesh->GetNumSections() > 0)
        TerrainMesh->SetMaterial(0, GroundMaterial);
}

float ABVDesertTerrain::SampleHeight(float WorldX, float WorldY)
{
    // Keep the covered tunnel and gravel road level; blend into natural relief at the sides.
    const float RouteX = 1.0f - FMath::SmoothStep(
        4600.0f, 6400.0f, FMath::Abs(WorldX - 6600.0f));
    const float RouteY = FMath::SmoothStep(350.0f, 1050.0f, FMath::Abs(WorldY));
    const float TerrainBlend = 1.0f - FMath::Clamp(RouteX, 0.0f, 1.0f) * (1.0f - RouteY);

    const float BroadNoise = FMath::PerlinNoise2D(
        FVector2D(WorldX / 3600.0f, WorldY / 2800.0f)) * 250.0f;
    const float DetailNoise = FMath::PerlinNoise2D(
        FVector2D(WorldX / 1150.0f + 21.0f, WorldY / 1300.0f - 7.0f)) * 55.0f;

    // Paired ridges shelter the approach but leave a notch directly behind the outer gate.
    const float RidgeX = FMath::Exp(-FMath::Square((WorldX - 5900.0f) / 2700.0f));
    const float RidgeY = FMath::Exp(-FMath::Square((FMath::Abs(WorldY) - 2200.0f) / 1000.0f));
    const float EntranceCut = 1.0f - FMath::Exp(-FMath::Square(WorldY / 500.0f));
    const float SideRidge = 1750.0f * RidgeX * RidgeY * EntranceCut;

    const float FarShoulder = 450.0f
        * FMath::Exp(-FMath::Square((WorldX - 6000.0f) / 4800.0f))
        * FMath::Exp(-FMath::Square((FMath::Abs(WorldY) - 3500.0f) / 1800.0f));

    return (BroadNoise + DetailNoise + SideRidge + FarShoulder) * TerrainBlend;
}

void ABVDesertTerrain::BuildTerrain()
{
    if (!TerrainMesh) return;

    // About 12k vertices / 24k triangles: one collision mesh for the low-cost profile.
    constexpr int32 GridX = 121;
    constexpr int32 GridY = 101;
    constexpr float CellSize = 90.0f;
    constexpr float StartX = 2500.0f;
    constexpr float StartY = -4500.0f;

    TArray<FVector> Vertices;
    TArray<int32> Triangles;
    TArray<FVector> Normals;
    TArray<FVector2D> UVs;
    TArray<FLinearColor> Colors;
    TArray<FProcMeshTangent> Tangents;

    const int32 VertexCount = GridX * GridY;
    Vertices.Reserve(VertexCount);
    Normals.Init(FVector::ZeroVector, VertexCount);
    UVs.Reserve(VertexCount);
    Colors.Reserve(VertexCount);
    Tangents.Reserve(VertexCount);
    Triangles.Reserve((GridX - 1) * (GridY - 1) * 6);

    for (int32 Y = 0; Y < GridY; ++Y)
    {
        for (int32 X = 0; X < GridX; ++X)
        {
            const float WorldX = StartX + X * CellSize;
            const float WorldY = StartY + Y * CellSize;
            const float Height = SampleHeight(WorldX, WorldY);
            Vertices.Add(FVector(WorldX, WorldY, Height));
            UVs.Add(FVector2D(WorldX / 14000.0f, WorldY / 14000.0f));

            // Darken exposed slopes and higher shoulders so the terrain reads as rock, not one flat sand colour.
            const float SlopeX = (SampleHeight(WorldX + CellSize, WorldY)
                - SampleHeight(WorldX - CellSize, WorldY)) / (2.0f * CellSize);
            const float SlopeY = (SampleHeight(WorldX, WorldY + CellSize)
                - SampleHeight(WorldX, WorldY - CellSize)) / (2.0f * CellSize);
            const float SlopeMagnitude = FMath::Sqrt(SlopeX * SlopeX + SlopeY * SlopeY);
            const float RockExposure = FMath::SmoothStep(0.12f, 0.68f, SlopeMagnitude);
            const float HeightExposure = FMath::Clamp(Height / 1800.0f, 0.0f, 1.0f);
            const float SandTint = 1.0f - RockExposure * 0.28f - HeightExposure * 0.08f;
            Colors.Add(FLinearColor(
                SandTint,
                SandTint * (1.0f - RockExposure * 0.06f),
                SandTint * (1.0f - RockExposure * 0.15f),
                1.0f));
        }
    }

    auto AddTriangle = [&Vertices, &Triangles, &Normals](int32 A, int32 B, int32 C)
    {
        Triangles.Add(A);
        Triangles.Add(B);
        Triangles.Add(C);
        const FVector FaceNormal = FVector::CrossProduct(
            Vertices[B] - Vertices[A], Vertices[C] - Vertices[A]);
        Normals[A] += FaceNormal;
        Normals[B] += FaceNormal;
        Normals[C] += FaceNormal;
    };

    for (int32 Y = 0; Y < GridY - 1; ++Y)
    {
        for (int32 X = 0; X < GridX - 1; ++X)
        {
            const float CellWorldX = StartX + (X + 0.5f) * CellSize;
            const float CellWorldY = StartY + (Y + 0.5f) * CellSize;

            // Leave a real opening beneath the tunnel; its concrete floor owns this space.
            const bool bInsideTunnel = CellWorldX >= 2100.0f && CellWorldX <= 5900.0f
                && FMath::Abs(CellWorldY) <= 330.0f;
            if (bInsideTunnel)
                continue;

            const int32 A = Y * GridX + X;
            const int32 B = A + 1;
            const int32 C = A + GridX;
            const int32 D = C + 1;
            AddTriangle(A, B, D);
            AddTriangle(A, D, C);
        }
    }

    for (int32 Index = 0; Index < VertexCount; ++Index)
    {
        Normals[Index].Normalize();
        FVector Tangent = FVector(1, 0, 0)
            - Normals[Index] * FVector::DotProduct(Normals[Index], FVector(1, 0, 0));
        Tangent.Normalize();
        Tangents.Add(FProcMeshTangent(Tangent, false));
    }

    TerrainMesh->CreateMeshSection_LinearColor(
        0, Vertices, Triangles, Normals, UVs, Colors, Tangents, true);

    if (GroundMaterial)
        TerrainMesh->SetMaterial(0, GroundMaterial);

    UE_LOG(LogTemp, Log, TEXT("BLACK VAULT: generated desert terrain (%d vertices, %d triangles)"),
        Vertices.Num(), Triangles.Num() / 3);
}
