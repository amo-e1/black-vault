#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVFacilityBuilder.generated.h"

UCLASS()
class BLACKVAULT_API ABVFacilityBuilder : public AActor
{
    GENERATED_BODY()
public:
    ABVFacilityBuilder();
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;
    UStaticMesh* CubeMesh = nullptr;
    void AddBlock(const FVector& Location, const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);
    void BuildFacilityShell();
};