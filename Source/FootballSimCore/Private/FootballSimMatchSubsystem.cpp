#include "FootballSimMatchSubsystem.h"

#include "FootballSimBallActor.h"
#include "FootballSimPlayerPawn.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

void UFootballSimMatchSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    BootstrapMatch();
}

void UFootballSimMatchSubsystem::Deinitialize()
{
    bMatchInitialized = false;
    PlayerActors.Empty();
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
    MatchState->ball = {99U, {{0.0, 0.0, 0.11}, 0.11}, {}, 1.0};

    for (std::uint64_t Index = 0; Index < 22U; ++Index)
    {
        MatchPlayerState Player{};
        Player.id = Index + 1U;
        Player.teamId = static_cast<std::uint8_t>(Index / 11U);
        const double Lane = static_cast<double>(Index % 11U);
        Player.motion.position = {-15.0 + Lane * 3.0,
                                  Player.teamId == 0U ? -9.0 : 9.0};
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
    ShotAimX = 52.5;
    ShotAimY = 0.0;
    SelectedPassReceiverId = FindDefaultPassReceiver();
}

void UFootballSimMatchSubsystem::SetHumanMovementInput(
    const float MoveX, const float MoveY, const float Braking, const bool bSprint)
{
    HumanInput.moveX = FMath::Clamp(static_cast<double>(MoveX), -1.0, 1.0);
    HumanInput.moveY = FMath::Clamp(static_cast<double>(MoveY), -1.0, 1.0);
    HumanInput.braking = FMath::Clamp(static_cast<double>(Braking), 0.0, 1.0);
    HumanInput.sprint = bSprint;
}

void UFootballSimMatchSubsystem::SetHumanAimInput(const float AimX, const float AimY)
{
    // Team 0 attacks toward +X in this bootstrap match. Aim is constrained to
    // the playable goal mouth/depth corridor, in Core metres.
    ShotAimX = FMath::Clamp(52.5 + static_cast<double>(AimX) * 8.0, 44.5, 52.5);
    ShotAimY = FMath::Clamp(static_cast<double>(AimY) * 30.0, -30.0, 30.0);
    HumanInput.shotAimPoint = {ShotAimX, ShotAimY, 0.11};
}

uint64 UFootballSimMatchSubsystem::FindDefaultPassReceiver() const
{
    if (!MatchState.IsValid()) return 0U;
    const auto Current = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& Player)
        {
            return Player.id == HumanPlayerId && Player.teamId == 0U && !Player.sentOff;
        });
    if (Current == MatchState->players.end()) return 0U;

    uint64 BestId = 0U;
    double BestDistance = std::numeric_limits<double>::max();
    for (const auto& Candidate : MatchState->players)
    {
        if (Candidate.teamId != 0U || Candidate.sentOff || Candidate.id == HumanPlayerId)
            continue;
        const double Dx = Candidate.motion.position.x - Current->motion.position.x;
        const double Dy = Candidate.motion.position.y - Current->motion.position.y;
        const double Distance = Dx * Dx + Dy * Dy;
        if (Distance < BestDistance || (Distance == BestDistance && Candidate.id < BestId))
        {
            BestDistance = Distance;
            BestId = Candidate.id;
        }
    }
    return BestId;
}

uint64 UFootballSimMatchSubsystem::FindDefaultTackleTarget() const
{
    if (!MatchState.IsValid()) return 0U;
    const auto Current = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& Player)
        {
            return Player.id == HumanPlayerId && Player.teamId == 0U && !Player.sentOff;
        });
    if (Current == MatchState->players.end()) return 0U;

    uint64 BestId = 0U;
    double BestDistance = std::numeric_limits<double>::max();
    for (const auto& Candidate : MatchState->players)
    {
        if (Candidate.teamId != 1U || Candidate.sentOff) continue;
        const double Dx = Candidate.motion.position.x - Current->motion.position.x;
        const double Dy = Candidate.motion.position.y - Current->motion.position.y;
        const double Distance = Dx * Dx + Dy * Dy;
        if (Distance < BestDistance || (Distance == BestDistance && Candidate.id < BestId))
        {
            BestDistance = Distance;
            BestId = Candidate.id;
        }
    }
    return BestId;
}

void UFootballSimMatchSubsystem::SetHumanActionInput(
    const bool bDribble, const bool bPass, const bool bThroughPass,
    const bool bShoot, const bool bTackle, const bool bSlidingTackle)
{
    HumanInput.dribble = bDribble;
    HumanInput.pass = bPass;
    HumanInput.throughPass = bThroughPass;
    HumanInput.passReceiverId = SelectedPassReceiverId != 0U
        ? SelectedPassReceiverId : FindDefaultPassReceiver();
    HumanInput.shoot = bShoot;
    HumanInput.tackle = bTackle;
    HumanInput.tackleTargetPlayerId = FindDefaultTackleTarget();
    HumanInput.slidingTackle = bSlidingTackle;
}

uint64 UFootballSimMatchSubsystem::SelectNextPassReceiver()
{
    if (!MatchState.IsValid()) return 0U;
    const auto Current = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& Player)
        {
            return Player.id == HumanPlayerId && Player.teamId == 0U;
        });
    if (Current == MatchState->players.end()) return 0U;

    std::vector<uint64> Candidates;
    for (const auto& Player : MatchState->players)
    {
        if (Player.teamId == 0U && !Player.sentOff && Player.id != HumanPlayerId)
            Candidates.push_back(Player.id);
    }
    std::sort(Candidates.begin(), Candidates.end());
    if (Candidates.empty()) return 0U;

    const auto It = std::find(Candidates.begin(), Candidates.end(), SelectedPassReceiverId);
    const std::size_t Next = It == Candidates.end()
        ? 0U : (static_cast<std::size_t>(std::distance(Candidates.begin(), It)) + 1U)
            % Candidates.size();
    SelectedPassReceiverId = Candidates[Next];
    HumanInput.passReceiverId = SelectedPassReceiverId;
    return SelectedPassReceiverId;
}

APawn* UFootballSimMatchSubsystem::SwitchHumanPlayerToNextActiveTeammate()
{
    if (!MatchState.IsValid() || !GetWorld() || PlayerActors.Num() != 22)
        return nullptr;

    const auto Current = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& Player)
        {
            return Player.id == HumanPlayerId && Player.teamId == 0U;
        });
    if (Current == MatchState->players.end()) return nullptr;

    const std::size_t StartIndex = static_cast<std::size_t>(
        std::distance(MatchState->players.begin(), Current));
    for (std::size_t Offset = 1; Offset <= MatchState->players.size(); ++Offset)
    {
        const auto& Candidate = MatchState->players[
            (StartIndex + Offset) % MatchState->players.size()];
        if (Candidate.teamId != 0U || Candidate.sentOff) continue;

        const TWeakObjectPtr<AFootballSimPlayerPawn>* Found = PlayerActors.Find(Candidate.id);
        AFootballSimPlayerPawn* Pawn = Found ? Found->Get() : nullptr;
        if (!Pawn) continue;

        HumanPlayerId = Candidate.id;
        HumanInput = footballsim::PlayerInputSnapshot{};
        ShotAimX = 52.5;
        ShotAimY = 0.0;
        SelectedPassReceiverId = FindDefaultPassReceiver();
        SetHumanAimInput(0.0f, 0.0f);
        return Pawn;
    }
    return nullptr;
}

void UFootballSimMatchSubsystem::EnsurePlayerRepresentations()
{
    if (bRepresentationsCreated || !GetWorld() || !bMatchInitialized) return;

    AFootballSimPlayerPawn* HumanPawn = nullptr;
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        if (APlayerController* PC = It->Get())
        {
            HumanPawn = Cast<AFootballSimPlayerPawn>(PC->GetPawn());
            if (HumanPawn) break;
        }
    }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    for (const auto& Player : MatchState->players)
    {
        AFootballSimPlayerPawn* Pawn = nullptr;
        if (Player.id == HumanPlayerId && HumanPawn) Pawn = HumanPawn;
        else
        {
            const FVector Start(Player.motion.position.x * 100.0,
                                Player.motion.position.y * 100.0, 90.0);
            Pawn = GetWorld()->SpawnActor<AFootballSimPlayerPawn>(
                AFootballSimPlayerPawn::StaticClass(), Start, FRotator::ZeroRotator, Params);
        }
        if (Pawn)
        {
            Pawn->SetSimulationPlayerId(Player.id);
            PlayerActors.Add(Player.id, Pawn);
        }
    }
    bRepresentationsCreated = PlayerActors.Num() == 22;
}

void UFootballSimMatchSubsystem::SynchronizePresentation()
{
    if (!MatchState.IsValid() || !GetWorld()) return;
    for (const auto& Player : MatchState->players)
    {
        const TWeakObjectPtr<AFootballSimPlayerPawn>* Found = PlayerActors.Find(Player.id);
        AFootballSimPlayerPawn* Pawn = Found ? Found->Get() : nullptr;
        if (!Pawn) continue;
        const FVector Position(Player.motion.position.x * 100.0,
                               Player.motion.position.y * 100.0, 90.0);
        const float HeadingDegrees = FMath::RadiansToDegrees(
            static_cast<float>(Player.motion.headingRadians));
        Pawn->SetActorLocationAndRotation(Position, FRotator(0.0f, HeadingDegrees, 0.0f),
                                           false, nullptr, ETeleportType::TeleportPhysics);
    }

    for (TActorIterator<AFootballSimBallActor> It(GetWorld()); It; ++It)
    {
        const auto& Ball = MatchState->ball;
        const FVector Position(Ball.sphere.center.x * 100.0,
                               Ball.sphere.center.y * 100.0,
                               Ball.sphere.center.z * 100.0);
        const FVector Velocity(Ball.velocity.x, Ball.velocity.y, Ball.velocity.z);
        FRotator Rotation = It->GetActorRotation();
        if (!Velocity.IsNearlyZero()) Rotation = Velocity.Rotation();
        It->SetActorLocationAndRotation(Position, Rotation, false, nullptr,
                                         ETeleportType::TeleportPhysics);
        break;
    }
}

void UFootballSimMatchSubsystem::Tick(const float DeltaTime)
{
    if (!bMatchInitialized || !MatchState.IsValid() || !LoopState.IsValid() ||
        !FMath::IsFinite(DeltaTime) || DeltaTime <= 0.0f) return;

    EnsurePlayerRepresentations();
    using namespace footballsim;
    GameplayLoopConfig Config{};
    Config.maxCatchUpSteps = 8U;
    Config.maxFrameDeltaSeconds = 0.25;
    Config.runtime.gravityAcceleration = 9.81;

    std::vector<ControlledPlayerInput> Inputs;
    Inputs.push_back({HumanPlayerId, HumanInput});
    double RemainingDelta = static_cast<double>(DeltaTime);
    while (RemainingDelta > 1.0e-9)
    {
        const double Chunk = FMath::Min(RemainingDelta, Config.maxFrameDeltaSeconds);
        const auto Frame = advanceGameplayFrame(
            *MatchState, *LoopState, Chunk, Inputs, 0U, Config);
        *MatchState = Frame.state;
        *LoopState = Frame.loopState;
        RemainingDelta -= Chunk;
    }
    SynchronizePresentation();
    Team0Score = static_cast<int32>(MatchState->score.team0);
    Team1Score = static_cast<int32>(MatchState->score.team1);
    MatchTimeSeconds = static_cast<float>(MatchState->timeSeconds);
}
