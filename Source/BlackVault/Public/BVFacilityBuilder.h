#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVControlConsole.h"
#include "BVFacilityBuilder.generated.h"

class USceneComponent;
class UPointLightComponent;
class UStaticMeshComponent;
class UStaticMesh;
class UTextRenderComponent;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;
class UMaterialInterface;
class UDirectionalLightComponent;
class USkyLightComponent;
class ABVVehicleBay;
class ABVDesertTerrain;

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
    UPROPERTY() TArray<TObjectPtr<ABVControlConsole>> ControlConsoles;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> CeilingDiffusers;
    UPROPERTY() TArray<TObjectPtr<UPointLightComponent>> BackupLights;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> BackupLightLenses;
    UPROPERTY() TArray<TObjectPtr<UPointLightComponent>> GeneratorIndicators;
    UPROPERTY() TArray<TObjectPtr<UPointLightComponent>> AlarmBeacons;
    UPROPERTY() TArray<TObjectPtr<USceneComponent>> VentilationRotors;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> MonitorPanels;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> CriticalEquipmentDisplays;
    UPROPERTY() TArray<TObjectPtr<UPointLightComponent>> CriticalEquipmentIndicators;
    UPROPERTY() TArray<TObjectPtr<UTextRenderComponent>> MonitorLabels;
    UPROPERTY() TArray<TObjectPtr<USceneCaptureComponent2D>> CctvCameras;
    UPROPERTY() TArray<TObjectPtr<UTextureRenderTarget2D>> CctvTargets;
    UPROPERTY() TObjectPtr<UMaterialInterface> MonitorMaterial;
    UPROPERTY() TObjectPtr<UMaterialInterface> ConcreteMaterial;
    UPROPERTY() TObjectPtr<UMaterialInterface> DesertGroundMaterial;
    UPROPERTY() TObjectPtr<UMaterialInterface> GravelRoadMaterial;
    UPROPERTY() TObjectPtr<UDirectionalLightComponent> ExteriorSun;
    UPROPERTY() TObjectPtr<USkyLightComponent> ExteriorSky;
    UPROPERTY() TObjectPtr<ABVDesertTerrain> ExteriorTerrain;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> ExteriorRockComponents;
    float CctvCaptureAccumulator = 0.0f;
    float AlarmFlashAccumulator = 0.0f;
    bool bAlarmFlashPhase = false;
    UPROPERTY() TArray<TObjectPtr<UStaticMeshComponent>> MissileProps;
    UPROPERTY() TArray<TObjectPtr<class ABVSlidingDoor>> SecurityDoors;
    UPROPERTY() TObjectPtr<class ABVElevator> MainElevator;
    UPROPERTY() TObjectPtr<class ABVSlidingDoor> MissileBayDoor;
    UPROPERTY() TObjectPtr<ABVVehicleBay> VehicleBay;
    UPROPERTY() TObjectPtr<UStaticMesh> CubeMesh = nullptr;
    UPROPERTY() TObjectPtr<UStaticMesh> CylinderMesh = nullptr;
    UPROPERTY() TObjectPtr<UStaticMesh> ConeMesh = nullptr;
    bool bPowerOn = true;
    bool bDisplaysOn = true;
    bool bSecurityLocked = false;
    bool bMissileBayOpen = true;
    bool bGeneratorOn = false;
    bool bVentilationOn = true;
    bool bAlarmActive = false;
    bool bCriticalEquipmentOn = true;
    int32 LastConsoleElevatorFloor = INDEX_NONE;
    int32 LastConsoleElevatorTarget = INDEX_NONE;
    bool bLastConsoleElevatorMoving = false;
    bool bLastConsoleElevatorOperational = false;
    bool HasFacilityPower() const { return bPowerOn || bGeneratorOn; }
    bool HasCriticalEquipmentPower() const { return HasFacilityPower() && bCriticalEquipmentOn; }
    void AddCeilingFixture(const FVector& Location, float LengthCm, float WidthCm);
    UStaticMeshComponent* AddBlock(const FVector& Location, const FVector& Scale,
        const FRotator& Rotation = FRotator::ZeroRotator, bool bCollision = true);
    UPointLightComponent* AddFacilityLight(const FVector& Location, float Intensity, float Radius);
    UStaticMeshComponent* AddMonitor(const FVector& Location, const FVector& Scale, const FString& Caption,
        const FVector& CameraLocation, const FRotator& CameraRotation);
    void CaptureSecurityFeeds();
    UStaticMeshComponent* AddMissilePart(UStaticMesh* Mesh, const FVector& Location,
        const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator);
    void BuildFacilityShell();
    void BuildMountainApproach();
    void AddExteriorRock(const TCHAR* AssetPath, const FVector& Location,
        const FRotator& Rotation, const FVector& Scale);
    void BuildRoomInteriors();
    void RefreshCriticalEquipmentPower();
    FString GetControlStatus(EBVControlType Type, int32 ElevatorFloor = INDEX_NONE) const;
    void RefreshControlConsoleStatuses();
    void BuildMissileBay();
    void BuildUtilitySystems();
    USceneComponent* AddVentilationFan(const FVector& Location);
    void SpawnControl(EBVControlType Type, const TCHAR* Label, const FVector& Location,
        int32 ElevatorFloor = INDEX_NONE);
};
