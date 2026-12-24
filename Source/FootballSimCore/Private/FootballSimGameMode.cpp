#include "FootballSimGameMode.h"

#include "FootballSimPitchActor.h"
#include "Engine/World.h"

AFootballSimGameMode::AFootballSimGameMode()
{
    DefaultPawnClass = nullptr;
    PlayerControllerClass = nullptr;
}

void AFootballSimGameMode::StartPlay()
{
    Super::StartPlay();

    if (UWorld* World = GetWorld())
    {
        FActorSpawnParameters SpawnParameters;
        SpawnParameters.Name = TEXT("FootballSimPitch");
        SpawnParameters.SpawnCollisionHandlingOverride =
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        World->SpawnActor<AFootballSimPitchActor>(
            AFootballSimPitchActor::StaticClass(),
            FTransform::Identity,
            SpawnParameters);
    }
}
