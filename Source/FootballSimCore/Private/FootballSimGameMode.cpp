#include "FootballSimGameMode.h"

#include "FootballSimPitchActor.h"
#include "FootballSimPlayerController.h"
#include "FootballSimPlayerPawn.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "GameFramework/PlayerController.h"

AFootballSimGameMode::AFootballSimGameMode()
{
    DefaultPawnClass = AFootballSimPlayerPawn::StaticClass();
    PlayerControllerClass = AFootballSimPlayerController::StaticClass();
}

void AFootballSimGameMode::StartPlay()
{
    Super::StartPlay();

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    FActorSpawnParameters SpawnParameters;
    SpawnParameters.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    SpawnParameters.Name = TEXT("FootballSimPitch");
    World->SpawnActor<AFootballSimPitchActor>(
        AFootballSimPitchActor::StaticClass(), FTransform::Identity, SpawnParameters);

    SpawnParameters.Name = TEXT("FootballSimPlayerStart");
    const FTransform StartTransform(FRotator::ZeroRotator, FVector(-3000.0, 0.0, 100.0));
    APlayerStart* RuntimePlayerStart = World->SpawnActor<APlayerStart>(
        APlayerStart::StaticClass(), StartTransform, SpawnParameters);

    // A runtime start point keeps the first prototype usable even in an empty test map.
    if (RuntimePlayerStart)
    {
        for (FConstPlayerControllerIterator It = World->GetPlayerControllerIterator(); It; ++It)
        {
            if (APlayerController* PlayerController = It->Get(); PlayerController && !PlayerController->GetPawn())
            {
                RestartPlayerAtPlayerStart(PlayerController, RuntimePlayerStart);
            }
        }
    }
}
