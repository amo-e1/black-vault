#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BVGameMode.generated.h"

UCLASS()
class BLACKVAULT_API ABVGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ABVGameMode();
protected:
    virtual void BeginPlay() override;
};
