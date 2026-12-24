#include "FootballSimMatchSubsystem.h"

#include <algorithm>
#include <vector>

void UFootballSimMatchSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    BootstrapMatch();
}

void UFootballSimMatchSubsystem::Deinitialize()
{
    bMatchInitialized = false;
    LoopState.Reset();
    MatchState.Reset();
    Super::Deinitialize();
}

TStatId UFootballSimMatchSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(UFootballSimMatchSubsystem, STATGROUP_Tickables);
}

void UFootballSimMatchSubsystem::BootstrapMatch()
{
    using namespace footballsim;

    MatchState = MakeUnique<footballsim::MatchState>();
    LoopState = MakeUnique<footballsim::GameplayLoopState>();

    MatchState->ball = {
        99U,
        {{0.0, 0.0, 0.11}, 0.11},
        {},
        1.0
    };

    // Deterministic 11-v-11 prototype formation. Coordinates are metres
    // in Simulation Core; the Unreal presentation adapter will convert to cm.
    for (std::uint64_t Index = 0; Index < 22U; ++Index)
    {
        MatchPlayerState Player{};
        Player.id = Index + 1U;
        Player.teamId = static_cast<std::uint8_t>(Index / 11U);
        const double Lane = static_cast<double>(Index % 11U);
        Player.motion.position = {
            -15.0 + Lane * 3.0,
            Player.teamId == 0U ? -9.0 : 9.0
        };
        Player.movement = {20.0, 7.5, 8.0, 12.0};
        Player.capsuleRadius = 0.3;
        Player.capsuleHeight = 1.8;
        Player.inverseMass = 1.0;
        MatchState->players.push_back(Player);
    }

    bMatchInitialized = MatchState->players.size() == 22U;
    Team0Score = 0;
    Team1Score = 0;
    MatchTimeSeconds = 0.0f;
}

void UFootballSimMatchSubsystem::Tick(const float DeltaTime)
{
    if (!bMatchInitialized || !MatchState.IsValid() || !LoopState.IsValid() ||
        !FMath::IsFinite(DeltaTime) || DeltaTime <= 0.0f)
    {
        return;
    }

    using namespace footballsim;
    GameplayLoopConfig Config{};
    Config.maxCatchUpSteps = 8U;
    Config.maxFrameDeltaSeconds = 0.25;
    Config.runtime.gravityAcceleration = 9.81;

    // Split long world hitches into accepted chunks instead of silently
    // dropping elapsed simulation time at the per-frame input validation cap.
    double RemainingDelta = static_cast<double>(DeltaTime);
    while (RemainingDelta > 1.0e-9)
    {
        const double Chunk = std::min(RemainingDelta, Config.maxFrameDeltaSeconds);
        const auto Frame = advanceGameplayFrame(
            *MatchState, *LoopState, Chunk, {}, 0U, Config);
        *MatchState = Frame.state;
        *LoopState = Frame.loopState;
        RemainingDelta -= Chunk;
    }

    Team0Score = static_cast<int32>(MatchState->score.team0);
    Team1Score = static_cast<int32>(MatchState->score.team1);
    MatchTimeSeconds = static_cast<float>(MatchState->timeSeconds);
}
