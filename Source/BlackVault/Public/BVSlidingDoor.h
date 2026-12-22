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

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> DoorPanel;

    FVector ClosedLocation;
    FVector OpenLocation;
    bool bIsOpen = false;
};