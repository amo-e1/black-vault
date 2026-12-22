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
    void RestoreCharacter(APlayerController* Controller);
};
