#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVAccessCard.generated.h"

class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class BLACKVAULT_API ABVAccessCard : public AActor
{
    GENERATED_BODY()

public:
    ABVAccessCard();

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> CardStand;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> CardBody;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> CardStripe;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UStaticMeshComponent> CardChip;
};
