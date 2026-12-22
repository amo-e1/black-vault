#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVSlidingDoor.generated.h"

UCLASS()
class BLACKVAULT_API ABVSlidingDoor : public AActor
{
    GENERATED_BODY()
public:
    ABVSlidingDoor();
    virtual void Tick(float DeltaSeconds) override;
    void ToggleDoor();
    void SetLocked(bool bNewLocked);
    void SetSafetyLocked(bool bNewLocked);
    void SetPowered(bool bNewPowered);
    void ConfigureDoorWidth(float WidthCm);
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LeftGlassPanel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> RightGlassPanel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> HeaderFrame;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LeftFrame;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> RightFrame;
    FVector LeftClosed;
    FVector RightClosed;
    FVector LeftOpen;
    FVector RightOpen;
    bool bIsOpen = false;
    bool bManualOpen = false;
    bool bLocked = false;
    bool bSafetyLocked = false;
    bool bPowered = true;
};
