#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVElevator.generated.h"

UCLASS()
class BLACKVAULT_API ABVElevator : public AActor
{
    GENERATED_BODY()
public:
    ABVElevator();
    virtual void Tick(float DeltaSeconds) override;
    void CallElevator();
protected:
    virtual void BeginPlay() override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> LiftPlatform;
    int32 CurrentFloor = 0;
    int32 TargetFloor = 0;
    bool bMoving = false;
};
