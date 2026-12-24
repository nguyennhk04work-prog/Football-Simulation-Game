#include "FootballSimGameMode.h"

#include "FootballSimBallActor.h"
#include "FootballSimGoalFrameActor.h"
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

    SpawnParameters.Name = TEXT("FootballSimBall");
    World->SpawnActor<AFootballSimBallActor>(
        AFootballSimBallActor::StaticClass(),
        FTransform(FRotator::ZeroRotator, FVector::ZeroVector), SpawnParameters);

    SpawnParameters.Name = TEXT("FootballSimLeftGoal");
    World->SpawnActor<AFootballSimGoalFrameActor>(
        AFootballSimGoalFrameActor::StaticClass(),
        FTransform(FRotator::ZeroRotator, FVector(-5250.0, 0.0, 0.0)), SpawnParameters);

    SpawnParameters.Name = TEXT("FootballSimRightGoal");
    World->SpawnActor<AFootballSimGoalFrameActor>(
        AFootballSimGoalFrameActor::StaticClass(),
        FTransform(FRotator(0.0, 180.0, 0.0), FVector(5250.0, 0.0, 0.0)), SpawnParameters);

    SpawnParameters.Name = TEXT("FootballSimPlayerStart");
    const FTransform StartTransform(FRotator::ZeroRotator, FVector(-3000.0, 0.0, 100.0));
    APlayerStart* RuntimePlayerStart = World->SpawnActor<APlayerStart>(
        APlayerStart::StaticClass(), StartTransform, SpawnParameters);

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
