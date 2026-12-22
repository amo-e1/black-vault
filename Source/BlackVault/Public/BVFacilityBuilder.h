#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVControlConsole.h"
#include "BVFacilityBuilder.generated.h"

class UPointLightComponent;
class UStaticMeshComponent;
class UStaticMesh;
class UTextRenderComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;
class UMaterialInterface;
class ABVVehicleBay;

UCLASS()
class BLACKVAULT_API ABVFacilityBuilder : public AActor
{
    GENERATED_BODY()
public:
    ABVFacilityBuilder();
    FString OperateControl(EBVControlType Type, int32 ElevatorFloor = INDEX_NONE);
    virtual void Tick(float DeltaSeconds) override;
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY() TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY() TArray<TObjectPtr<UPointLightComponent>> FacilityLights;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> MonitorPanels;
    UPROPERTY() TArray<TObjectPtr<UTextRenderComponent>> MonitorLabels;
    UPROPERTY() TArray<TObjectPtr<USceneCaptureComponent2D>> CctvCameras;
    UPROPERTY() TArray<TObjectPtr<UTextureRenderTarget2D>> CctvTargets;
    UPROPERTY() TObjectPtr<UMaterialInterface> MonitorMaterial;
    float CctvCaptureAccumulator = 0.0f;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> MissileProps;
    UPROPERTY() TArray<TObjectPtr<class ABVSlidingDoor>> SecurityDoors;
    UPROPERTY() TObjectPtr<class ABVElevator> MainElevator;
    UPROPERTY() TObjectPtr<ABVVehicleBay> VehicleBay;
    UPROPERTY() TObjectPtr<UStaticMesh> CubeMesh = nullptr;
    UPROPERTY() TObjectPtr<UStaticMesh> CylinderMesh = nullptr;
    UPROPERTY() TObjectPtr<UStaticMesh> ConeMesh = nullptr;
    bool bPowerOn = true;
    bool bDisplaysOn = true;
    bool bSecurityLocked = false;
    bool bMissileBayOpen = true;
    UStaticMeshComponent* AddBlock(const FVector& Location, const FVector& Scale,
        const FRotator& Rotation = FRotator::ZeroRotator, bool bCollision = true);
    UPointLightComponent* AddFacilityLight(const FVector& Location, float Intensity, float Radius);
    UStaticMeshComponent* AddMonitor(const FVector& Location, const FVector& Scale, const FString& Caption,
        const FVector& CameraLocation, const FRotator& CameraRotation);
    void CaptureSecurityFeeds();
    UStaticMeshComponent* AddMissilePart(UStaticMesh* Mesh, const FVector& Location,
        const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);
    void BuildFacilityShell();
    void BuildRoomInteriors();
    void BuildMissileBay();
    void SpawnControl(EBVControlType Type, const TCHAR* Label, const FVector& Location,
        int32 ElevatorFloor = INDEX_NONE);
};
