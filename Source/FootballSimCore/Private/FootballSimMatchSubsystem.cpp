#include "FootballSimMatchSubsystem.h"
#include "FootballSimBallActor.h"
#include "FootballSimPlayerPawn.h"
#include "FootballSimPlayerController.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include <algorithm>
#include <cmath>
#include <exception>
#include <limits>
#include <vector>

void UFootballSimMatchSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{ Super::Initialize(Collection); BootstrapMatch(); }

void UFootballSimMatchSubsystem::Deinitialize()
{
    bMatchInitialized = false; PendingWorldDeltaSeconds = 0.0; PlayerActors.Empty(); LoopState.Reset(); MatchState.Reset();
    Super::Deinitialize();
}

TStatId UFootballSimMatchSubsystem::GetStatId() const
{ RETURN_QUICK_DECLARE_CYCLE_STAT(UFootballSimMatchSubsystem, STATGROUP_Tickables); }

FString UFootballSimMatchSubsystem::GetMatchPhaseLabel() const
{
    if (!MatchState.IsValid()) return TEXT("MATCH NOT READY");
    switch (MatchState->period)
    {
    case footballsim::MatchPeriod::FirstHalf: return TEXT("FIRST HALF");
    case footballsim::MatchPeriod::HalfTime: return TEXT("HALF TIME");
    case footballsim::MatchPeriod::SecondHalf: return TEXT("SECOND HALF");
    case footballsim::MatchPeriod::FullTime: return TEXT("FULL TIME");
    default: return TEXT("MATCH");
    }
}

FString UFootballSimMatchSubsystem::GetPendingRestartLabel() const
{
    if (!MatchState.IsValid() || !MatchState->pendingRestart) return FString();
    const auto& Restart = *MatchState->pendingRestart;
    const TCHAR* Team = Restart.awardedTeamId == 0U ? TEXT("HOME") : TEXT("AWAY");
    const TCHAR* Type = TEXT("RESTART");
    switch (Restart.type)
    {
    case footballsim::MatchRestartType::Kickoff: Type = TEXT("KICK-OFF"); break;
    case footballsim::MatchRestartType::ThrowIn: Type = TEXT("THROW-IN"); break;
    case footballsim::MatchRestartType::CornerKick: Type = TEXT("CORNER"); break;
    case footballsim::MatchRestartType::GoalKick: Type = TEXT("GOAL KICK"); break;
    case footballsim::MatchRestartType::FreeKick: Type = TEXT("FREE KICK"); break;
    default: break;
    }
    return FString::Printf(TEXT("%s  ·  %s"), Team, Type);
}

void UFootballSimMatchSubsystem::BootstrapMatch()
{
    MatchState = MakeUnique<footballsim::MatchState>();
    LoopState = MakeUnique<footballsim::GameplayLoopState>();
    MatchState->ball = {99U, {{0.0, 0.0, 0.11}, 0.11}, {}, 1.0};
    for (std::uint64_t Index = 0; Index < 22U; ++Index)
    {
        footballsim::MatchPlayerState Player{};
        Player.id = Index + 1U;
        Player.teamId = static_cast<std::uint8_t>(Index / 11U);
        const double Lane = static_cast<double>(Index % 11U);
        Player.motion.position = {-15.0 + Lane * 3.0, Player.teamId == 0U ? -9.0 : 9.0};
        Player.movement = {20.0, 7.5, 8.0, 12.0};
        Player.capsuleRadius = 0.3; Player.capsuleHeight = 1.8; Player.inverseMass = 1.0;
        MatchState->players.push_back(Player);
    }
    // The first-half kickoff owner is explicit and persisted by the Core.
    // Put the taker on the centre mark; restart execution below enforces the
    // opposing team's centre-circle distance before play begins.
    if (!MatchState->players.empty())
        MatchState->players.front().motion.position = {0.0, 0.0};
    bMatchInitialized = MatchState->players.size() == 22U;
    Team0Score = Team1Score = 0; MatchTimeSeconds = 0.0f;
    ShotAimX = 52.5; ShotAimY = 0.0; ShotAimNormalized = FVector2D::ZeroVector;
    SelectedPassReceiverId = FindDefaultPassReceiver();
    if (bMatchInitialized)
    {
        try
        {
            *MatchState = footballsim::initializeMatch(*MatchState, 0U);
            ExecutePendingRestart();
        }
        catch (const std::exception& Error)
        {
            bMatchInitialized = false;
            UE_LOG(LogTemp, Error, TEXT("FootballSim match bootstrap failed: %s"), UTF8_TO_TCHAR(Error.what()));
        }
    }
}

FVector UFootballSimMatchSubsystem::GetShotAimWorldPosition() const
{
    return FVector(ShotAimX * 100.0, ShotAimY * 100.0, 25.0);
}

FVector UFootballSimMatchSubsystem::GetSelectedPassReceiverWorldPosition() const
{
    if (!MatchState.IsValid() || SelectedPassReceiverId == 0U) return FVector::ZeroVector;
    const auto Receiver = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P)
        { return P.id == SelectedPassReceiverId && P.teamId == 0U && !P.sentOff; });
    if (Receiver == MatchState->players.end()) return FVector::ZeroVector;
    return FVector(Receiver->motion.position.x * 100.0,
                   Receiver->motion.position.y * 100.0, 125.0);
}


TArray<FVector> UFootballSimMatchSubsystem::GetPassTrajectoryWorldPoints() const
{
    TArray<FVector> Points;
    if (!MatchState.IsValid() || !MatchState->possession.playerId ||
        *MatchState->possession.playerId != HumanPlayerId || SelectedPassReceiverId == 0U)
        return Points;

    const auto Passer = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P)
        { return P.id == HumanPlayerId && P.teamId == 0U && !P.sentOff; });
    const auto Receiver = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P)
        { return P.id == SelectedPassReceiverId && P.teamId == 0U && !P.sentOff; });
    if (Passer == MatchState->players.end() || Receiver == MatchState->players.end())
        return Points;

    const double Dx = Receiver->motion.position.x - Passer->motion.position.x;
    const double Dy = Receiver->motion.position.y - Passer->motion.position.y;
    const double Distance = std::hypot(Dx, Dy);
    if (!std::isfinite(Distance) || Distance <= 1.0e-6 ||
        !std::isfinite(MatchState->ball.inverseMass) || MatchState->ball.inverseMass <= 0.0)
        return Points;

    const bool bLofted = HumanInput.throughPass;
    const footballsim::BallPassInput PassInput{
        HumanPlayerId, SelectedPassReceiverId,
        bLofted ? footballsim::PassType::Lofted : footballsim::PassType::Ground,
        {Passer->motion.position.x, Passer->motion.position.y, 0.0},
        {Receiver->motion.position.x, Receiver->motion.position.y, 0.0},
        MatchState->ball.sphere.center, MatchState->ball.velocity,
        {Passer->motion.velocity.x, Passer->motion.velocity.y, 0.0},
        1.0 / MatchState->ball.inverseMass,
        bLofted ? 16.0 : 13.0,
        bLofted ? 0.55 : 0.35
    };

    footballsim::BallPassResult Preview{};
    try
    {
        Preview = footballsim::applyBallPass(PassInput);
    }
    catch (const std::exception&)
    {
        return Points;
    }

    constexpr double Gravity = 9.81;
    constexpr int32 SampleCount = 17;
    const auto& Start = MatchState->ball.sphere.center;
    const auto& Velocity = Preview.launchVelocity;
    const double HorizontalSpeedSquared =
        Velocity.x * Velocity.x + Velocity.y * Velocity.y;
    if (!std::isfinite(HorizontalSpeedSquared) || HorizontalSpeedSquared <= 1.0e-9)
        return Points;

    // End the preview at the selected receiver's projected position, not at
    // the lofted ball's eventual landing point beyond the intended target.
    const double TargetDx = Receiver->motion.position.x - Start.x;
    const double TargetDy = Receiver->motion.position.y - Start.y;
    double Duration = (TargetDx * Velocity.x + TargetDy * Velocity.y) /
                      HorizontalSpeedSquared;
    if (!std::isfinite(Duration) || Duration <= 0.0)
        return Points;
    Duration = FMath::Clamp(Duration, 0.02, 2.5);

    // A lofted pass preview must stop at first ground contact. Continuing the
    // parabola after impact would draw the ball below the playable trajectory.
    if (bLofted)
    {
        const double VerticalSpeed = Velocity.z;
        const double HeightAboveGround = Start.z - MatchState->ball.sphere.radius;
        const double Discriminant = VerticalSpeed * VerticalSpeed +
                                    2.0 * Gravity * HeightAboveGround;
        if (!std::isfinite(Discriminant) || Discriminant < 0.0)
            return Points;
        const double ImpactTime = (VerticalSpeed + std::sqrt(Discriminant)) / Gravity;
        if (std::isfinite(ImpactTime) && ImpactTime > 0.0)
            Duration = FMath::Min(Duration, ImpactTime);
    }

    Points.Reserve(SampleCount);
    for (int32 Index = 0; Index < SampleCount; ++Index)
    {
        const double T = Duration * static_cast<double>(Index) /
                         static_cast<double>(SampleCount - 1);
        const double Z = FMath::Max(MatchState->ball.sphere.radius,
            Start.z + Velocity.z * T - 0.5 * Gravity * T * T);
        Points.Add(FVector((Start.x + Velocity.x * T) * 100.0,
                           (Start.y + Velocity.y * T) * 100.0,
                           Z * 100.0));
    }
    return Points;
}

float UFootballSimMatchSubsystem::GetSelectedPassReceiverDistanceMeters() const
{
    if (!MatchState.IsValid() || SelectedPassReceiverId == 0U)
        return -1.0f;
    const auto Current = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P)
        { return P.id == HumanPlayerId && P.teamId == 0U && !P.sentOff; });
    const auto Receiver = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P)
        { return P.id == SelectedPassReceiverId && P.teamId == 0U && !P.sentOff; });
    if (Current == MatchState->players.end() || Receiver == MatchState->players.end())
        return -1.0f;
    const double Dx = Receiver->motion.position.x - Current->motion.position.x;
    const double Dy = Receiver->motion.position.y - Current->motion.position.y;
    return static_cast<float>(std::sqrt(Dx * Dx + Dy * Dy));
}

void UFootballSimMatchSubsystem::SetHumanMovementInput(
    const float MoveX, const float MoveY, const float Braking, const bool bSprint)
{
    if (HumanPlayerId == 0U)
        return;
    HumanInput.moveX = FMath::Clamp(static_cast<double>(MoveX), -1.0, 1.0);
    HumanInput.moveY = FMath::Clamp(static_cast<double>(MoveY), -1.0, 1.0);
    HumanInput.braking = FMath::Clamp(static_cast<double>(Braking), 0.0, 1.0);
    HumanInput.sprint = bSprint;
}

void UFootballSimMatchSubsystem::SetHumanAimInput(const float AimX, const float AimY)
{
    if (HumanPlayerId == 0U)
        return;
    ShotAimNormalized = FVector2D(FMath::Clamp(AimX, -1.0f, 1.0f),
                                  FMath::Clamp(AimY, -1.0f, 1.0f));
    ShotAimX = FMath::Clamp(52.5 + static_cast<double>(AimX) * 8.0, 44.5, 52.5);
    ShotAimY = FMath::Clamp(static_cast<double>(AimY) * 30.0, -30.0, 30.0);
    HumanInput.shotAimPoint = {ShotAimX, ShotAimY, 0.11};
}

uint64 UFootballSimMatchSubsystem::FindDefaultPassReceiver() const
{
    if (!MatchState.IsValid()) return 0U;
    const auto Current = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P) { return P.id == HumanPlayerId && P.teamId == 0U && !P.sentOff; });
    if (Current == MatchState->players.end()) return 0U;
    uint64 BestId = 0U; double BestDistance = std::numeric_limits<double>::max();
    for (const auto& P : MatchState->players)
    {
        if (P.teamId != 0U || P.sentOff || P.id == HumanPlayerId) continue;
        const double Dx=P.motion.position.x-Current->motion.position.x, Dy=P.motion.position.y-Current->motion.position.y;
        const double D=Dx*Dx+Dy*Dy;
        if (D<BestDistance || (D==BestDistance && P.id<BestId)) { BestDistance=D; BestId=P.id; }
    }
    return BestId;
}

uint64 UFootballSimMatchSubsystem::FindDefaultTackleTarget() const
{
    if (!MatchState.IsValid()) return 0U;
    const auto Current = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P) { return P.id == HumanPlayerId && P.teamId == 0U && !P.sentOff; });
    if (Current == MatchState->players.end()) return 0U;
    uint64 BestId = 0U; double BestDistance = std::numeric_limits<double>::max();
    for (const auto& P : MatchState->players)
    {
        if (P.teamId != 1U || P.sentOff) continue;
        const double Dx=P.motion.position.x-Current->motion.position.x, Dy=P.motion.position.y-Current->motion.position.y;
        const double D=Dx*Dx+Dy*Dy;
        if (D<BestDistance || (D==BestDistance && P.id<BestId)) { BestDistance=D; BestId=P.id; }
    }
    return BestId;
}

void UFootballSimMatchSubsystem::SetHumanActionInput(
    const bool bDribble, const bool bPass, const bool bThroughPass,
    const bool bShoot, const bool bTackle, const bool bSlidingTackle)
{
    if (HumanPlayerId == 0U)
        return;
    HumanInput.dribble=bDribble; HumanInput.pass=bPass; HumanInput.throughPass=bThroughPass;
    HumanInput.passReceiverId=SelectedPassReceiverId!=0U ? SelectedPassReceiverId : FindDefaultPassReceiver();
    HumanInput.shoot=bShoot; HumanInput.tackle=bTackle;
    HumanInput.tackleTargetPlayerId=FindDefaultTackleTarget(); HumanInput.slidingTackle=bSlidingTackle;
}

uint64 UFootballSimMatchSubsystem::SelectNextPassReceiver()
{
    if (!MatchState.IsValid() || HumanPlayerId == 0U) return 0U;
    std::vector<uint64> Candidates;
    for (const auto& P : MatchState->players)
        if (P.teamId==0U && !P.sentOff && P.id!=HumanPlayerId) Candidates.push_back(P.id);
    std::sort(Candidates.begin(), Candidates.end());
    if (Candidates.empty()) return 0U;
    const auto It=std::find(Candidates.begin(),Candidates.end(),SelectedPassReceiverId);
    const std::size_t Next=It==Candidates.end()?0U:
        (static_cast<std::size_t>(std::distance(Candidates.begin(),It))+1U)%Candidates.size();
    SelectedPassReceiverId=Candidates[Next]; HumanInput.passReceiverId=SelectedPassReceiverId;
    return SelectedPassReceiverId;
}

APawn* UFootballSimMatchSubsystem::SwitchHumanPlayerToNextActiveTeammate()
{
    if (!MatchState.IsValid() || !GetWorld()) return nullptr;

    // Input can arrive before the subsystem's next regular tick. Reconcile the
    // representation map here rather than treating its raw entry count as proof
    // that every teammate pawn is ready to possess.
    EnsurePlayerRepresentations();
    const auto Current=std::find_if(MatchState->players.begin(),MatchState->players.end(),
        [this](const footballsim::MatchPlayerState& P){return P.id==HumanPlayerId&&P.teamId==0U;});
    if(HumanPlayerId != 0U && Current==MatchState->players.end()) return nullptr;

    // ID zero means control was intentionally cleared after the entire human
    // team was dismissed. If an active player is later added to the roster,
    // restart the deterministic search from the end so the first roster
    // entry is considered without depending on the retired player ID.
    const std::size_t Start = HumanPlayerId == 0U
        ? MatchState->players.size() - 1U
        : static_cast<std::size_t>(std::distance(MatchState->players.begin(),Current));
    for(std::size_t Offset=1;Offset<=MatchState->players.size();++Offset)
    {
        const auto& P=MatchState->players[(Start+Offset)%MatchState->players.size()];
        if(P.teamId!=0U||P.sentOff) continue;
        const auto* Found=PlayerActors.Find(P.id);
        AFootballSimPlayerPawn* Pawn=Found?Found->Get():nullptr;
        if(!Pawn || Pawn->SimulationPlayerId != P.id) continue;
        HumanPlayerId=P.id; HumanInput=footballsim::PlayerInputSnapshot{};
        ShotAimX=52.5; ShotAimY=0.0; ShotAimNormalized=FVector2D::ZeroVector;
        SelectedPassReceiverId=FindDefaultPassReceiver(); SetHumanAimInput(0.0f,0.0f);
        return Pawn;
    }
    return nullptr;
}

void UFootballSimMatchSubsystem::EnsurePlayerRepresentations()
{
    if (!GetWorld() || !bMatchInitialized || !MatchState.IsValid())
        return;

    APlayerController* LocalPlayerController = nullptr;
    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = It->Get();
        if (PC && PC->IsLocalController())
        {
            LocalPlayerController = PC;
            break;
        }
    }

    // Remove stale or mismatched entries before deciding whether the roster is complete.
    // TMap::Num() alone is insufficient: a destroyed pawn can leave an invalid entry
    // behind and permanently suppress retries after a partial spawn failure.
    bool bRemovedStaleRepresentation = false;
    for (auto It = PlayerActors.CreateIterator(); It; ++It)
    {
        AFootballSimPlayerPawn* ExistingPawn = It.Value().Get();
        if (!ExistingPawn || ExistingPawn->SimulationPlayerId != It.Key())
        {
            It.RemoveCurrent();
            bRemovedStaleRepresentation = true;
        }
    }
    if (bRemovedStaleRepresentation)
        bRepresentationsCreated = false;

    // A roster may grow after initial bootstrap (for example, when a future
    // substitution flow registers a replacement). Detect missing entries even
    // when the original 22-player representation set was already complete.
    for (const auto& Player : MatchState->players)
    {
        const auto* Existing = PlayerActors.Find(Player.id);
        AFootballSimPlayerPawn* Pawn = Existing ? Existing->Get() : nullptr;
        if (!Pawn || Pawn->SimulationPlayerId != Player.id)
        {
            bRepresentationsCreated = false;
            break;
        }
    }

    // A local controller can be created after the world subsystem's first tick.
    // Once all representations exist, still repair possession if that happens.
    if (!bRepresentationsCreated)
    {
        AFootballSimPlayerPawn* ExistingHumanPawn = LocalPlayerController
            ? Cast<AFootballSimPlayerPawn>(LocalPlayerController->GetPawn())
            : nullptr;

        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        for (const auto& Player : MatchState->players)
        {
            if (const auto* Existing = PlayerActors.Find(Player.id))
            {
                if (Existing->IsValid())
                    continue;
            }

            AFootballSimPlayerPawn* Pawn = nullptr;
            if (Player.id == HumanPlayerId && ExistingHumanPawn)
            {
                Pawn = ExistingHumanPawn;
            }
            else
            {
                Pawn = GetWorld()->SpawnActor<AFootballSimPlayerPawn>(
                    AFootballSimPlayerPawn::StaticClass(),
                    FVector(Player.motion.position.x * 100.0,
                            Player.motion.position.y * 100.0, 90.0),
                    FRotator::ZeroRotator, Params);
            }

            if (Pawn)
            {
                Pawn->SetSimulationPlayerId(Player.id);
                PlayerActors.Add(Player.id, Pawn);
            }
        }

        bRepresentationsCreated = true;
        for (const auto& Player : MatchState->players)
        {
            const auto* Entry = PlayerActors.Find(Player.id);
            AFootballSimPlayerPawn* Pawn = Entry ? Entry->Get() : nullptr;
            if (!Pawn || Pawn->SimulationPlayerId != Player.id)
            {
                bRepresentationsCreated = false;
                break;
            }
        }
    }

    if (!bRepresentationsCreated || !LocalPlayerController)
        return;

    const auto* HumanPawnEntry = PlayerActors.Find(HumanPlayerId);
    AFootballSimPlayerPawn* HumanPawn = HumanPawnEntry ? HumanPawnEntry->Get() : nullptr;
    APawn* PreviouslyPossessedPawn = LocalPlayerController->GetPawn();
    if (HumanPawn && PreviouslyPossessedPawn != HumanPawn)
    {
        LocalPlayerController->Possess(HumanPawn);

        // If the controller's default pawn appeared after the 22 simulation
        // representations were created, it is not part of the authoritative
        // roster. Retire that orphan only after possession has succeeded, and
        // never destroy a pawn that is still registered for another player.
        if (LocalPlayerController->GetPawn() == HumanPawn)
        {
            if (AFootballSimPlayerPawn* PreviousFootballPawn =
                    Cast<AFootballSimPlayerPawn>(PreviouslyPossessedPawn))
            {
                bool bPreviouslyRegistered = false;
                for (const auto& Entry : PlayerActors)
                {
                    if (Entry.Value.Get() == PreviousFootballPawn)
                    {
                        bPreviouslyRegistered = true;
                        break;
                    }
                }
                if (!bPreviouslyRegistered)
                    PreviousFootballPawn->Destroy();
            }
        }
    }
}

bool UFootballSimMatchSubsystem::ExecutePendingRestart()
{
    if (!MatchState.IsValid() || !MatchState->pendingRestart)
        return false;

    const footballsim::MatchRestart Restart = *MatchState->pendingRestart;
    const std::uint8_t AwardedTeam = Restart.awardedTeamId;
    const auto Taker = std::find_if(MatchState->players.begin(), MatchState->players.end(),
        [AwardedTeam](const footballsim::MatchPlayerState& Player)
        { return Player.teamId == AwardedTeam && !Player.sentOff; });
    if (Taker == MatchState->players.end())
        return false;

    // Prepare the complete restart layout on a copy. If a legal in-pitch
    // position cannot be found, leave the authoritative state untouched and
    // let Tick keep the match safely paused.
    footballsim::MatchState PreparedState = *MatchState;
    auto PreparedTaker = std::find_if(PreparedState.players.begin(), PreparedState.players.end(),
        [TakerId = Taker->id](const footballsim::MatchPlayerState& Player)
        { return Player.id == TakerId; });
    if (PreparedTaker == PreparedState.players.end())
        return false;

    PreparedTaker->motion.position = {Restart.position.x, Restart.position.y};
    if (Restart.type == footballsim::MatchRestartType::Kickoff)
    {
        // Keep the kickoff taker's capsule clear of the ball at the first
        // WorldStep. Team 0 attacks +X; team 1 attacks -X.
        const double ContactClearance =
            PreparedTaker->capsuleRadius + MatchState->ball.sphere.radius + 0.10;
        const double BehindBallDirection = PreparedTaker->teamId == 0U ? -1.0 : 1.0;
        PreparedTaker->motion.position.x += BehindBallDirection * ContactClearance;
    }
    PreparedTaker->motion.velocity = {};

    constexpr double Pi = 3.14159265358979323846;
    constexpr double CentreCircleRadius = 9.15;
    constexpr double GeneralClearance = 9.25;
    constexpr double ThrowInClearance = 2.10;
    constexpr double PenaltyAreaDepth = 16.5;
    constexpr double PenaltyAreaHalfWidth = 20.16;
    constexpr double PitchHalfLength = 52.5;
    constexpr double PitchHalfWidth = 34.0;
    constexpr double PlayerBoundaryMargin = 0.35;
    constexpr double MinimumRelocatedPlayerSpacing = 0.75;

    // Candidate positions must also clear players who will remain stationary.
    const auto IsOpponentAlreadyLegal = [&](const footballsim::MatchPlayerState& Candidate)
    {
        if (Candidate.teamId == AwardedTeam || Candidate.sentOff)
            return true;
        if (Restart.type == footballsim::MatchRestartType::GoalKick)
        {
            const double GoalEnd = Restart.position.x >= 0.0
                ? PitchHalfLength : -PitchHalfLength;
            return !(std::abs(GoalEnd - Candidate.motion.position.x) < PenaltyAreaDepth &&
                     std::abs(Candidate.motion.position.y) < PenaltyAreaHalfWidth);
        }
        double RequiredDistance = GeneralClearance;
        if (Restart.type == footballsim::MatchRestartType::Kickoff)
            RequiredDistance = CentreCircleRadius;
        else if (Restart.type == footballsim::MatchRestartType::ThrowIn)
            RequiredDistance = 2.0;
        const double Dx = Candidate.motion.position.x - Restart.position.x;
        const double Dy = Candidate.motion.position.y - Restart.position.y;
        return Dx * Dx + Dy * Dy >= RequiredDistance * RequiredDistance;
    };
    const auto HasStationaryPlayerClearance = [&](const std::uint64_t MovingPlayerId,
                                                   const footballsim::Vec2& CandidatePosition)
    {
        for (const auto& ExistingPlayer : PreparedState.players)
        {
            if (ExistingPlayer.id == MovingPlayerId || !IsOpponentAlreadyLegal(ExistingPlayer))
                continue;
            const double Dx = CandidatePosition.x - ExistingPlayer.motion.position.x;
            const double Dy = CandidatePosition.y - ExistingPlayer.motion.position.y;
            if (Dx * Dx + Dy * Dy < MinimumRelocatedPlayerSpacing * MinimumRelocatedPlayerSpacing)
                return false;
        }
        return true;
    };

    std::vector<std::pair<std::uint64_t, footballsim::Vec2>> Relocations;
    Relocations.reserve(11U);
    std::size_t OpponentIndex = 0U;

    for (auto& Player : PreparedState.players)
    {
        if (Player.teamId == AwardedTeam || Player.sentOff)
            continue;

        bool bNeedsRelocation = false;
        double RequiredRadius = GeneralClearance;
        switch (Restart.type)
        {
        case footballsim::MatchRestartType::Kickoff:
            RequiredRadius = CentreCircleRadius + 0.10;
            break;
        case footballsim::MatchRestartType::ThrowIn:
            RequiredRadius = ThrowInClearance;
            break;
        case footballsim::MatchRestartType::CornerKick:
        case footballsim::MatchRestartType::FreeKick:
            RequiredRadius = GeneralClearance;
            break;
        case footballsim::MatchRestartType::GoalKick:
        {
            const double GoalEnd = Restart.position.x >= 0.0
                ? PitchHalfLength : -PitchHalfLength;
            const double InfieldSign = GoalEnd > 0.0 ? -1.0 : 1.0;
            const bool bInsidePenaltyArea =
                std::abs(GoalEnd - Player.motion.position.x) < PenaltyAreaDepth &&
                std::abs(Player.motion.position.y) < PenaltyAreaHalfWidth;
            bNeedsRelocation = bInsidePenaltyArea;
            if (bNeedsRelocation)
            {
                const double Lane = static_cast<double>(OpponentIndex % 9U) - 4.0;
                const double DepthOffset = 0.75 + 1.5 * static_cast<double>(OpponentIndex / 9U);
                const footballsim::Vec2 Candidate{
                    GoalEnd + InfieldSign * (PenaltyAreaDepth + DepthOffset),
                    Lane * 4.0
                };
                if (std::abs(Candidate.x) > PitchHalfLength - PlayerBoundaryMargin ||
                    std::abs(Candidate.y) > PitchHalfWidth - PlayerBoundaryMargin ||
                    !HasStationaryPlayerClearance(Player.id, Candidate))
                    return false;
                for (const auto& Existing : Relocations)
                {
                    const double Dx = Candidate.x - Existing.second.x;
                    const double Dy = Candidate.y - Existing.second.y;
                    if (Dx * Dx + Dy * Dy <
                        MinimumRelocatedPlayerSpacing * MinimumRelocatedPlayerSpacing)
                        return false;
                }
                Relocations.emplace_back(Player.id, Candidate);
            }
            break;
        }
        }

        if (Restart.type != footballsim::MatchRestartType::GoalKick)
        {
            const double Dx = Player.motion.position.x - Restart.position.x;
            const double Dy = Player.motion.position.y - Restart.position.y;
            bNeedsRelocation = Dx * Dx + Dy * Dy < RequiredRadius * RequiredRadius;
            if (bNeedsRelocation)
            {
                bool bFoundLegalCandidate = false;
                footballsim::Vec2 BestCandidate{};
                const double StartAngle = 2.0 * Pi *
                    (static_cast<double>(OpponentIndex) + 0.5) / 11.0;

                // Search a deterministic angular fan. Throw-ins are restricted
                // to the field-side half-plane; corners to the inward quadrant.
                for (int CandidateIndex = 0; CandidateIndex < 144; ++CandidateIndex)
                {
                    const double Angle = StartAngle +
                        (2.0 * Pi * static_cast<double>(CandidateIndex) / 144.0);
                    const double UnitX = std::cos(Angle);
                    const double UnitY = std::sin(Angle);

                    if (Restart.type == footballsim::MatchRestartType::ThrowIn)
                    {
                        const double InwardY = Restart.position.y >= 0.0 ? -1.0 : 1.0;
                        if (UnitY * InwardY <= 0.05)
                            continue;
                    }
                    else if (Restart.type == footballsim::MatchRestartType::CornerKick)
                    {
                        const double InwardX = Restart.position.x >= 0.0 ? -1.0 : 1.0;
                        const double InwardY = Restart.position.y >= 0.0 ? -1.0 : 1.0;
                        if (UnitX * InwardX <= 0.05 || UnitY * InwardY <= 0.05)
                            continue;
                    }

                    const footballsim::Vec2 Candidate{
                        Restart.position.x + UnitX * RequiredRadius,
                        Restart.position.y + UnitY * RequiredRadius
                    };
                    if (std::abs(Candidate.x) > PitchHalfLength - PlayerBoundaryMargin ||
                        std::abs(Candidate.y) > PitchHalfWidth - PlayerBoundaryMargin ||
                        !HasStationaryPlayerClearance(Player.id, Candidate))
                        continue;

                    bool bOverlapsRelocation = false;
                    for (const auto& Existing : Relocations)
                    {
                        const double CandidateDx = Candidate.x - Existing.second.x;
                        const double CandidateDy = Candidate.y - Existing.second.y;
                        if (CandidateDx * CandidateDx + CandidateDy * CandidateDy <
                            MinimumRelocatedPlayerSpacing * MinimumRelocatedPlayerSpacing)
                        {
                            bOverlapsRelocation = true;
                            break;
                        }
                    }
                    if (bOverlapsRelocation)
                        continue;

                    BestCandidate = Candidate;
                    bFoundLegalCandidate = true;
                    break;
                }

                if (!bFoundLegalCandidate)
                    return false;
                Relocations.emplace_back(Player.id, BestCandidate);
            }
        }

        ++OpponentIndex;
    }

    for (const auto& Relocation : Relocations)
    {
        const auto Player = std::find_if(PreparedState.players.begin(), PreparedState.players.end(),
            [&Relocation](const footballsim::MatchPlayerState& Entry)
            { return Entry.id == Relocation.first; });
        if (Player == PreparedState.players.end())
            return false;
        Player->motion.position = Relocation.second;
        Player->motion.velocity = {};
    }

    try
    {
        *MatchState = footballsim::restartMatch(PreparedState, PreparedTaker->id);
        return true;
    }
    catch (const std::exception& Error)
    {
        UE_LOG(LogTemp, Error, TEXT("FootballSim restart execution failed: %s"), UTF8_TO_TCHAR(Error.what()));
        return false;
    }
}
void UFootballSimMatchSubsystem::SynchronizePresentation()
{
    if(!MatchState.IsValid()||!GetWorld()) return;
    for(const auto& P:MatchState->players)
    {
        const auto* Found=PlayerActors.Find(P.id); AFootballSimPlayerPawn* Pawn=Found?Found->Get():nullptr;
        if(!Pawn) continue;
        Pawn->SetActorLocationAndRotation(FVector(P.motion.position.x*100.0,P.motion.position.y*100.0,90.0),
            FRotator(0.0f,FMath::RadiansToDegrees(static_cast<float>(P.motion.headingRadians)),0.0f),
            false,nullptr,ETeleportType::TeleportPhysics);
    }
    for(TActorIterator<AFootballSimBallActor> It(GetWorld());It;++It)
    {
        const auto& B=MatchState->ball;
        const FVector Pos(B.sphere.center.x*100.0,B.sphere.center.y*100.0,B.sphere.center.z*100.0);
        const FVector Vel(B.velocity.x,B.velocity.y,B.velocity.z);
        FRotator Rot=It->GetActorRotation(); if(!Vel.IsNearlyZero()) Rot=Vel.Rotation();
        It->SetActorLocationAndRotation(Pos,Rot,false,nullptr,ETeleportType::TeleportPhysics); break;
    }
}

void UFootballSimMatchSubsystem::Tick(const float DeltaTime)
{
    if(!bMatchInitialized||!MatchState.IsValid()||!LoopState.IsValid()||
       !FMath::IsFinite(DeltaTime)||DeltaTime<=0.0f) return;
    EnsurePlayerRepresentations();

    // Recover automatically if a future roster update adds an eligible human
    // player after the previous controlled player was dismissed and control
    // was cleared (HumanPlayerId == 0).
    if (HumanPlayerId == 0U)
    {
        if (APawn* RecoveredPawn = SwitchHumanPlayerToNextActiveTeammate())
        {
            for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
            {
                APlayerController* Controller = It->Get();
                if (!Controller || !Controller->IsLocalController())
                    continue;
                Controller->Possess(RecoveredPawn);
                if (AFootballSimPlayerController* FootballController =
                        Cast<AFootballSimPlayerController>(Controller))
                    FootballController->ResetGameplayInputState();
                break;
            }
        }
    }

    // A half-time state is a hard pause. Discard wall-clock time accumulated
    // during the break, then create and legally execute the opposite team's
    // second-half kickoff before simulation resumes.
    if (MatchState->period == footballsim::MatchPeriod::FullTime)
    {
        PendingWorldDeltaSeconds = 0.0;
        SynchronizePresentation();
        Team0Score = static_cast<int32>(MatchState->score.team0);
        Team1Score = static_cast<int32>(MatchState->score.team1);
        MatchTimeSeconds = static_cast<float>(MatchState->timeSeconds);
        return;
    }

    if (MatchState->period == footballsim::MatchPeriod::HalfTime)
    {
        PendingWorldDeltaSeconds = 0.0;
        if (HalfTimePresentationRemaining <= 0.0)
            HalfTimePresentationRemaining = 3.0;
        HalfTimePresentationRemaining = FMath::Max(0.0, HalfTimePresentationRemaining - static_cast<double>(DeltaTime));
        if (HalfTimePresentationRemaining > 0.0)
        {
            SynchronizePresentation();
            Team0Score = static_cast<int32>(MatchState->score.team0);
            Team1Score = static_cast<int32>(MatchState->score.team1);
            MatchTimeSeconds = static_cast<float>(MatchState->timeSeconds);
            return;
        }
        *LoopState = footballsim::GameplayLoopState{};
        try
        {
            *MatchState = footballsim::resumeSecondHalf(*MatchState);
        }
        catch (const std::exception& Error)
        {
            UE_LOG(LogTemp, Error, TEXT("FootballSim second-half transition failed: %s"), UTF8_TO_TCHAR(Error.what()));
            SynchronizePresentation();
            return;
        }
    }

    // Resolve any supported pending set piece deterministically before
    // advancing simulation. Unsupported or invalid restarts remain pending
    // and are safely paused below.
    ExecutePendingRestart();
    if (MatchState->pendingRestart)
    {
        // Keep an unresolved restart frozen without accumulating wall-clock
        // or fixed-step backlog.
        SynchronizePresentation();
        Team0Score = static_cast<int32>(MatchState->score.team0);
        Team1Score = static_cast<int32>(MatchState->score.team1);
        MatchTimeSeconds = static_cast<float>(MatchState->timeSeconds);
        return;
    }

    footballsim::GameplayLoopConfig Config{}; Config.maxCatchUpSteps=8U;
    Config.maxFrameDeltaSeconds=0.25; Config.runtime.gravityAcceleration=9.81;
    std::vector<footballsim::ControlledPlayerInput> Inputs;
    if (HumanPlayerId != 0U)
        Inputs.push_back({HumanPlayerId, HumanInput});

    // Queue all elapsed world time, but submit at most one bounded Core frame
    // per engine tick. The Core's own catch-up limit then caps simulation work
    // at maxCatchUpSteps; any unsubmitted time remains queued for later ticks.
    const double IncomingDeltaSeconds = static_cast<double>(DeltaTime);
    if (PendingWorldDeltaSeconds >
        std::numeric_limits<double>::max() - IncomingDeltaSeconds)
    {
        UE_LOG(LogTemp, Error, TEXT("FootballSim pending world time overflowed; preserving the previous queue."));
        return;
    }
    PendingWorldDeltaSeconds += IncomingDeltaSeconds;

    const double MaxWorkSeconds = FMath::Min(
        Config.maxFrameDeltaSeconds,
        Config.runtime.fixedStepSeconds * static_cast<double>(Config.maxCatchUpSteps));
    const double Chunk = FMath::Min(PendingWorldDeltaSeconds, MaxWorkSeconds);
    if (Chunk > 0.0)
    {
        const auto Frame=footballsim::advanceGameplayFrame(*MatchState,*LoopState,Chunk,Inputs,0U,Config);
        *MatchState=Frame.state;
        *LoopState=Frame.loopState;

        // Dismissal can happen during simulation. Transfer local control in
        // the same engine tick so no subsequent frame is driven by an ineligible player.
        const auto ControlledPlayer = std::find_if(
            MatchState->players.begin(), MatchState->players.end(),
            [this](const footballsim::MatchPlayerState& Player)
            { return Player.id == HumanPlayerId && Player.teamId == 0U; });
        if (HumanPlayerId != 0U &&
            ControlledPlayer != MatchState->players.end() && ControlledPlayer->sentOff)
        {
            const bool bHasActiveTeammate = std::any_of(
                MatchState->players.begin(), MatchState->players.end(),
                [this](const footballsim::MatchPlayerState& Player)
                { return Player.teamId == 0U && !Player.sentOff && Player.id != HumanPlayerId; });

            APawn* NextPawn = SwitchHumanPlayerToNextActiveTeammate();
            APlayerController* LocalController = nullptr;
            for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
            {
                APlayerController* Candidate = It->Get();
                if (Candidate && Candidate->IsLocalController())
                {
                    LocalController = Candidate;
                    break;
                }
            }

            if (NextPawn)
            {
                if (LocalController)
                    LocalController->Possess(NextPawn);
            }
            else
            {
                // A missing pawn representation is not the same as having no
                // eligible teammate. Retry selection on the next tick, but
                // neutralize input and release the dismissed pawn meanwhile.
                HumanInput = footballsim::PlayerInputSnapshot{};
                if (!bHasActiveTeammate)
                {
                    HumanPlayerId = 0U;
                    SelectedPassReceiverId = 0U;
                }
                if (LocalController)
                    LocalController->UnPossess();
            }

            if (LocalController)
            {
                if (AFootballSimPlayerController* FootballController =
                        Cast<AFootballSimPlayerController>(LocalController))
                    FootballController->ResetGameplayInputState();
            }
        }
        PendingWorldDeltaSeconds -= Chunk;
        if (PendingWorldDeltaSeconds < 1.0e-9)
            PendingWorldDeltaSeconds = 0.0;
    }
    SynchronizePresentation();
    Team0Score=static_cast<int32>(MatchState->score.team0);
    Team1Score=static_cast<int32>(MatchState->score.team1);
    MatchTimeSeconds=static_cast<float>(MatchState->timeSeconds);
}
