#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVControlConsole.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;
class UPointLightComponent;
class UMaterialInstanceDynamic;
class ABVFacilityBuilder;

UENUM(BlueprintType)
enum class EBVControlType : uint8
{
    Power,
    Displays,
    Security,
    MissileBay,
    Elevator,
    Generator,
    Ventilation,
    Alarm,
    CriticalEquipment
};

UCLASS()
class BLACKVAULT_API ABVControlConsole : public AActor
{
    GENERATED_BODY()

public:
    ABVControlConsole();
    void Configure(ABVFacilityBuilder* InFacility, EBVControlType InType,
        const FText& InLabel, int32 InElevatorFloor = INDEX_NONE);
    void Interact();
    EBVControlType GetControlType() const { return ControlType; }
    int32 GetElevatorFloor() const { return ElevatorFloor; }
    void UpdateStatus(const FString& Message);

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ConsolePedestal;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ConsoleBody;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ScreenSupport;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ScreenFace;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ConfirmButton;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UTextRenderComponent> DisplayText;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> StatusLens;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UPointLightComponent> StatusLight;

    UPROPERTY(Transient)
    TObjectPtr<UMaterialInstanceDynamic> StatusMaterial;

    TWeakObjectPtr<ABVFacilityBuilder> Facility;
    EBVControlType ControlType = EBVControlType::Power;
    int32 ElevatorFloor = INDEX_NONE;
    FText ConsoleLabel;
    FString LastStatusMessage;

    void SetDisplay(const FString& Message);
};
