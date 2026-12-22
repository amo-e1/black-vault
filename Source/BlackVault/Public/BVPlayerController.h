#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BVPlayerController.generated.h"

UCLASS()
class BLACKVAULT_API ABVPlayerController : public APlayerController
{
    GENERATED_BODY()
protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
private:
    void ExitVehicle();
};
