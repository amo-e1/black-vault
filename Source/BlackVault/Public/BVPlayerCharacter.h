#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BVPlayerCharacter.generated.h"

class UInputComponent;

UCLASS()
class BLACKVAULT_API ABVPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ABVPlayerCharacter();
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    bool HasSecurityCard() const { return bHasSecurityCard; }
    void GrantSecurityCard() { bHasSecurityCard = true; }

private:
    bool bHasSecurityCard = false;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<class UCameraComponent> FirstPersonCamera;

    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void Interact();
    void StartSprint();
    void StopSprint();
    void StartCrouch();
    void StopCrouch();
};
