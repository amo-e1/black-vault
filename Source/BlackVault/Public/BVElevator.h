#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVElevator.generated.h"

class ABVSlidingDoor;
class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;
class UPointLightComponent;
class UPrimitiveComponent;

UCLASS()
class BLACKVAULT_API ABVElevator : public AActor
{
    GENERATED_BODY()
public:
    ABVElevator();
    virtual void Tick(float DeltaSeconds) override;
    void CallElevator(int32 RequestedFloor = INDEX_NONE);
    void Interact(UPrimitiveComponent* HitComponent);
    void SetCabinPowerEnabled(bool bEnabled);
    bool IsOperational() const { return bOperational; }
    int32 GetCurrentFloor() const { return CurrentFloor; }
    int32 GetTargetFloor() const { return TargetFloor; }
    bool IsMoving() const { return bMoving; }
    void RegisterLandingDoor(ABVSlidingDoor* Door, int32 FloorIndex);
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LiftPlatform;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> CabinCallPanel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UTextRenderComponent> CabinCallText;
    UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> FloorButtons;
    UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UTextRenderComponent>> FloorButtonLabels;
    UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UPointLightComponent>> FloorButtonLamps;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> CabinLight;
    UPROPERTY(VisibleAnywhere) TArray<TObjectPtr<UStaticMeshComponent>> CabinParts;
    UPROPERTY() TArray<TObjectPtr<ABVSlidingDoor>> LandingDoors;
    TArray<FVector> CabinPartOffsets;
    TArray<int32> LandingDoorFloors;
    int32 CurrentFloor = 0;
    int32 TargetFloor = 0;
    bool bMoving = false;
    bool bOperational = true;
    int32 LastDisplayedFloor = INDEX_NONE;
    bool bLastDisplayedMoving = false;
};
