#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BVPlayerHUD.generated.h"

UCLASS()
class BLACKVAULT_API ABVPlayerHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
