#pragma once

#include "CoreMinimal.h"
#include "Subsystems/TickableWorldSubsystem.h"
#include "FootballSimCore/GameplayLoop.h"
#include "FootballSimCore/MatchRuntime.h"
#include "FootballSimMatchSubsystem.generated.h"

class AFootballSimPlayerPawn;
class APawn;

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
    FString GetMatchPhaseLabel() const;
    FString GetPendingRestartLabel() const;
    UFUNCTION(BlueprintPure, Category = "Football Simulation")
    int32 GetSelectedPassReceiverId() const { return static_cast<int32>(SelectedPassReceiverId); }
    UFUNCTION(BlueprintPure, Category = "Football Simulation")
    FVector2D GetShotAimNormalized() const { return ShotAimNormalized; }
    FVector GetShotAimWorldPosition() const;
    FVector GetSelectedPassReceiverWorldPosition() const;
    TArray<FVector> GetPassTrajectoryWorldPoints() const;
    float GetSelectedPassReceiverDistanceMeters() const;
    void SetHumanMovementInput(float MoveX, float MoveY, float Braking, bool bSprint);
    void SetHumanAimInput(float AimX, float AimY);
    void SetHumanActionInput(bool bDribble, bool bPass, bool bThroughPass,
                             bool bShoot, bool bTackle, bool bSlidingTackle);
    APawn* SwitchHumanPlayerToNextActiveTeammate();
    uint64 SelectNextPassReceiver();
private:
    void BootstrapMatch();
    void EnsurePlayerRepresentations();
    void SynchronizePresentation();
    bool ExecutePendingRestart();
    uint64 FindDefaultPassReceiver() const;
    uint64 FindDefaultTackleTarget() const;
    TUniquePtr<footballsim::MatchState> MatchState;
    TUniquePtr<footballsim::GameplayLoopState> LoopState;
    TMap<uint64, TWeakObjectPtr<AFootballSimPlayerPawn>> PlayerActors;
    footballsim::PlayerInputSnapshot HumanInput;
    // World time accepted by the subsystem but not yet submitted to the Core.
    // Keeping this remainder bounds per-frame work without discarding hitch time.
    double PendingWorldDeltaSeconds = 0.0;
    double HalfTimePresentationRemaining = 0.0;
    uint64 HumanPlayerId = 1U;
    uint64 SelectedPassReceiverId = 0U;
    double ShotAimX = 52.5;
    double ShotAimY = 0.0;
    FVector2D ShotAimNormalized = FVector2D::ZeroVector;
    bool bRepresentationsCreated = false;
    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    bool bMatchInitialized = false;
    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    int32 Team0Score = 0;
    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    int32 Team1Score = 0;
    UPROPERTY(VisibleAnywhere, Category = "Football Simulation")
    float MatchTimeSeconds = 0.0f;
};
