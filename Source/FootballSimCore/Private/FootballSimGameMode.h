#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FootballSimGameMode.generated.h"

/**
 * Minimal runtime entry point for the first playable Unreal prototype.
 * Simulation state remains owned by FootballSimCore, not by presentation actors.
 */
UCLASS()
class AFootballSimGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFootballSimGameMode();
    virtual void StartPlay() override;
};
