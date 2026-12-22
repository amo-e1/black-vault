#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVVehicleBay.generated.h"

class ACharacter;
class APawn;
class APlayerController;
class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS(Config=Game)
class BLACKVAULT_API ABVVehicleBay : public AActor
{
    GENERATED_BODY()

public:
    ABVVehicleBay();
    void Interact(ACharacter* Character);
    bool IsDriving(const APawn* Pawn) const;
    bool IsParkedVehicle(const APawn* Pawn) const;
    bool InteractWithStoredVehicle(ACharacter* Character, APawn* Vehicle);
    bool ExitVehicle(APlayerController* Controller);

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> ParkingPad;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> AccessPost;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UTextRenderComponent> BayLabel;

    UPROPERTY(Config, EditDefaultsOnly, Category="Vehicle")
    TSoftClassPtr<APawn> VehiclePawnClass;

    UPROPERTY(EditDefaultsOnly, Category="Vehicle")
    FVector VehicleSpawnOffset = FVector(0, 0, 45);

    UPROPERTY(Transient)
    TObjectPtr<ACharacter> StoredCharacter;

    UPROPERTY(Transient)
    TObjectPtr<APawn> SpawnedVehicle;

    FTransform StoredCharacterTransform;
    void SetDisplay(const FString& Message);
    bool EnterVehicle(ACharacter* Character, APlayerController* Controller, APawn* Vehicle);
    void RestoreCharacter(APlayerController* Controller);
};
