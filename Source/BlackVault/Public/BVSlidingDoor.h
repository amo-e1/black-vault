#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVSlidingDoor.generated.h"

class ACharacter;
class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;
class UPointLightComponent;

UCLASS()
class BLACKVAULT_API ABVSlidingDoor : public AActor
{
    GENERATED_BODY()
public:
    ABVSlidingDoor();
    virtual void Tick(float DeltaSeconds) override;
    void ToggleDoor();
    void TryToggleDoor(ACharacter* Character);
    void SetRequiresKeycard(bool bRequired);
    void SetBlastDoorAppearance();
    void SetLocked(bool bNewLocked);
    void SetSafetyLocked(bool bNewLocked);
    void SetPowered(bool bNewPowered);
    void SetDoorStatus(const FString& Message);
    void BuildAccessReader();
    void RefreshAccessIndicator();
    void ConfigureDoorWidth(float WidthCm);
    void SetAirlockInterlock(ABVSlidingDoor* OtherDoor);
    bool IsFullyClosed() const;
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LeftGlassPanel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> RightGlassPanel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> HeaderFrame;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LeftFrame;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> RightFrame;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UTextRenderComponent> DoorStatusText;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> AccessReaderPanel;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UPointLightComponent> AccessIndicator;
    FVector LeftClosed;
    FVector RightClosed;
    FVector LeftOpen;
    FVector RightOpen;
    float DoorHalfWidth = 200.0f;
    TWeakObjectPtr<ABVSlidingDoor> InterlockDoor;
    bool bIsOpen = false;
    bool bManualOpen = false;
    bool bLocked = false;
    bool bSafetyLocked = false;
    bool bPowered = true;
    bool bRequiresKeycard = false;
    bool bKeycardAuthorized = false;

};
