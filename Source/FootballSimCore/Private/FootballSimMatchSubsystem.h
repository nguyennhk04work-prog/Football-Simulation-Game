#pragma once

#include "CoreMinimal.h"
#include "Subsystems/TickableWorldSubsystem.h"
#include "FootballSimCore/GameplayLoop.h"
#include "FootballSimCore/MatchRuntime.h"
#include "FootballSimMatchSubsystem.generated.h"

/**
 * Owns the authoritative portable Simulation Core state for one Unreal world.
 * Unreal actors are presentation/input adapters and must not own match truth.
 */
UCLASS()
class UFootballSimMatchSubsystem : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;

    UFUNCTION(BlueprintPure, Category = "Football Simulation")
    bool IsMatchInitialized() const { return bMatchInitialized; }

    UFUNCTION(BlueprintPure, Category = "Football Simulation")
    int32 GetTeam0Score() const { return Team0Score; }

    UFUNCTION(BlueprintPure, Category = "Football Simulation")
    int32 GetTeam1Score() const { return Team1Score; }

    UFUNCTION(BlueprintPure, Category = "Football Simulation")
    float GetMatchTimeSeconds() const { return MatchTimeSeconds; }

private:
    void BootstrapMatch();

    TUniquePtr<footballsim::MatchState> MatchState;
    TUniquePtr<footballsim::GameplayLoopState> LoopState;

    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    bool bMatchInitialized = false;

    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    int32 Team0Score = 0;

    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    int32 Team1Score = 0;

    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    float MatchTimeSeconds = 0.0f;
};
