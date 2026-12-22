#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BVControlConsole.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

UENUM(BlueprintType)
enum class EBVControlType : uint8 { Power, Displays, Security, MissileBay, Elevator };

UCLASS()
class BLACKVAULT_API ABVControlConsole : public AActor
{
    GENERATED_BODY()
public:
    ABVControlConsole();
    void Configure(class ABVFacilityBuilder* InFacility, EBVControlType InType, const FText& InLabel);
    void Interact();
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> ConsoleBody;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> ScreenFace;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UStaticMeshComponent> ConfirmButton;
    UPROPERTY(VisibleAnywhere) TObjectPtr<UTextRenderComponent> DisplayText;
    TWeakObjectPtr<class ABVFacilityBuilder> Facility;
    EBVControlType ControlType = EBVControlType::Power;
    FText ConsoleLabel;
    void SetDisplay(const FString& Message);
};
