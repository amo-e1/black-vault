#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVDesertTerrain.generated.h"

class UMaterialInterface;
class UProceduralMeshComponent;

UCLASS()
class BLACKVAULT_API ABVDesertTerrain : public AActor
{
    GENERATED_BODY()

public:
    ABVDesertTerrain();
    virtual void BeginPlay() override;
    void SetGroundMaterial(UMaterialInterface* Material);
    static float SampleHeight(float WorldX, float WorldY);

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UProceduralMeshComponent> TerrainMesh;

    UPROPERTY(Transient)
    TObjectPtr<UMaterialInterface> GroundMaterial;

    void BuildTerrain();
};
