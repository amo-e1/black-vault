#include "BVPlayerHUD.h"
#include "BVControlConsole.h"
#include "BVSlidingDoor.h"
#include "BVElevator.h"
#include "BVVehicleBay.h"
#include "BVPlayerCharacter.h"
#include "BVAccessCard.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

void ABVPlayerHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !PlayerOwner || !GetWorld()) return;

    const float CenterX = Canvas->ClipX * 0.5f;
    const float CenterY = Canvas->ClipY * 0.5f;

    if (GEngine && GEngine->GetSmallFont())
        Canvas->DrawText(GEngine->GetSmallFont(), TEXT("WASD MOVE   SHIFT SPRINT   CTRL CROUCH   E INTERACT"),
            24.0f, Canvas->ClipY - 24.0f);
    if (GEngine && GEngine->GetSmallFont())
        Canvas->DrawText(GEngine->GetSmallFont(), TEXT("ENVIRONMENT ASSETS: POLY HAVEN (CC0)"),
            Canvas->ClipX - 285.0f, Canvas->ClipY - 24.0f);
    if (GEngine && GEngine->GetSmallFont())
        Canvas->DrawText(GEngine->GetSmallFont(), TEXT("+"), CenterX - 4.0f, CenterY - 8.0f);

    if (APawn* CurrentPawn = PlayerOwner->GetPawn())
    {
        if (!CurrentPawn->IsA(ABVPlayerCharacter::StaticClass()))
        {
            if (GEngine && GEngine->GetMediumFont())
                Canvas->DrawText(GEngine->GetMediumFont(), TEXT("F  EXIT VEHICLE"),
                    CenterX - 75.0f, Canvas->ClipY * 0.82f);
            return;
        }
    }

    FVector ViewLocation;
    FRotator ViewRotation;
    PlayerOwner->GetPlayerViewPoint(ViewLocation, ViewRotation);

    const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * 500.0f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(BVHUDInteract), false, PlayerOwner->GetPawn());
    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        Hit, ViewLocation, TraceEnd, ECC_Visibility, Params);

    const bool bIsAccessCard = bHit && Cast<ABVAccessCard>(Hit.GetActor()) != nullptr;
    const bool bIsElevator = bHit && Cast<ABVElevator>(Hit.GetActor()) != nullptr;
    bool bIsParkedVehicle = false;
    if (bHit)
    {
        if (APawn* TargetPawn = Cast<APawn>(Hit.GetActor()))
        {
            for (TActorIterator<ABVVehicleBay> It(GetWorld()); It; ++It)
            {
                if (It->IsParkedVehicle(TargetPawn))
                {
                    bIsParkedVehicle = true;
                    break;
                }
            }
        }
    }

    const bool bCanInteract = bHit && (
        Cast<ABVControlConsole>(Hit.GetActor()) ||
        Cast<ABVSlidingDoor>(Hit.GetActor()) ||
        Cast<ABVElevator>(Hit.GetActor()) ||
        Cast<ABVVehicleBay>(Hit.GetActor()) ||
        bIsAccessCard ||
        bIsParkedVehicle);

    if (bCanInteract && GEngine && GEngine->GetMediumFont())
    {
        const TCHAR* Prompt = bIsAccessCard
            ? TEXT("E  PICK UP SECURITY KEYCARD")
            : (bIsParkedVehicle
                ? TEXT("E  RE-ENTER VEHICLE")
                : (bIsElevator ? TEXT("E  SELECT FLOOR") : TEXT("E  INTERACT")));
        Canvas->DrawText(GEngine->GetMediumFont(), Prompt,
            CenterX - 95.0f, Canvas->ClipY * 0.82f);
    }
}
