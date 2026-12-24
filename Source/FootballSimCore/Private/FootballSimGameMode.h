#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FootballSimGameMode.generated.h"

UCLASS()
class AFootballSimGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFootballSimGameMode();
    virtual void StartPlay() override;
};
