#include "FootballSimCore/MatchSimulation.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace footballsim {
namespace {

[[nodiscard]] Vec2 planarPosition(const CapsuleCollider& capsule) noexcept {
    return {
        (capsule.segmentStart.x + capsule.segmentEnd.x) * 0.5,
        (capsule.segmentStart.y + capsule.segmentEnd.y) * 0.5
    };
}

[[nodiscard]] Vec2 planarVelocity(const CollisionBodyState& body) noexcept {
    return {body.velocity.x, body.velocity.y};
}

[[nodiscard]] bool near(double a, double b) noexcept {
    return std::abs(a - b) <= 1e-9 * std::max({1.0, std::abs(a), std::abs(b)});
}

[[nodiscard]] WorldStepInput makeWorldInput(
    const MatchSimulationConfig& config,
    double durationSeconds,
    const SphereCollider& ball,
    const CollisionBodyState& ballBody,
    const std::vector<WorldPlayerBody>& players
) {
    WorldStepInput input{};
    input.durationSeconds = durationSeconds;
    input.ball = ball;
    input.ballBody = ballBody;
    input.ballFilter = config.ballFilter;
    input.players = players;
    input.restitution = config.restitution;
    input.frictionCoefficient = config.frictionCoefficient;
    input.maxContactIterations = config.maxContactIterations;
    input.ballId = config.ballId;
    input.staticPlane = config.staticPlane;
    input.ballAcceleration = config.ballAcceleration;
    return input;
}

}  // namespace

MatchSimulation::MatchSimulation(
    MatchSimulationConfig config,
    MatchSimulationInitialState initialState
)
    : config_(std::move(config)),
      match_(config_.match),
      ball_(initialState.ball),
      ballBody_(initialState.ballBody),
      players_(std::move(initialState.players)) {
    if (!std::isfinite(config_.restitution) || config_.restitution < 0.0 ||
        config_.restitution > 1.0 ||
        !std::isfinite(config_.frictionCoefficient) || config_.frictionCoefficient < 0.0 ||
        config_.maxContactIterations == 0U || !config_.ballAcceleration.isFinite()) {
        throw std::invalid_argument("match simulation physics configuration is invalid");
    }

    if (!config_.playerMotionControllers.empty()) {
        if (!std::isfinite(config_.maximumPlayerMotionSubstepSeconds) ||
            config_.maximumPlayerMotionSubstepSeconds <= 0.0 ||
            !std::isfinite(config_.minimumPlayerMotionSubstepSeconds) ||
            config_.minimumPlayerMotionSubstepSeconds <= 0.0 ||
            config_.minimumPlayerMotionSubstepSeconds >
                config_.maximumPlayerMotionSubstepSeconds ||
            config_.maximumPlayerMotionRetries == 0U ||
            config_.maximumPlayerMotionWorkUnitsPerTick == 0U) {
            throw std::invalid_argument("player motion substep configuration is invalid");
        }

        for (const auto& controller : config_.playerMotionControllers) {
            const auto player = std::find_if(
                players_.begin(), players_.end(),
                [&](const WorldPlayerBody& value) { return value.id == controller.playerId; }
            );
            if (player == players_.end()) {
                throw std::invalid_argument("player motion controller references an unknown player");
            }
            if (std::count_if(
                    players_.begin(), players_.end(),
                    [&](const WorldPlayerBody& value) { return value.id == controller.playerId; }
                ) != 1) {
                throw std::invalid_argument("controlled player IDs must be unique");
            }
            if (std::any_of(
                    playerMotion_.begin(), playerMotion_.end(),
                    [&](const PlayerMotionRuntime& value) { return value.playerId == controller.playerId; }
                )) {
                throw std::invalid_argument("player motion controller IDs must be unique");
            }

            PlayerMotionSimulator simulator(controller.movement);
            (void)simulator;
            if (!std::isfinite(controller.initialHeadingRadians)) {
                throw std::invalid_argument("initial player heading must be finite");
            }

            PlayerMotionRuntime runtime{};
            runtime.playerId = controller.playerId;
            runtime.movement = controller.movement;
            runtime.state.position = planarPosition(player->capsule);
            runtime.state.velocity = planarVelocity(player->body);
            runtime.state.headingRadians = controller.initialHeadingRadians;
            runtime.input = controller.input;
            // Validate initial control intent during construction, before the
            // controller becomes part of persistent simulation state.
            (void)simulator.step(runtime.state, runtime.input, 1e-6);
            playerMotion_.push_back(runtime);
        }
        std::sort(playerMotion_.begin(), playerMotion_.end(),
            [](const PlayerMotionRuntime& a, const PlayerMotionRuntime& b) {
                return a.playerId < b.playerId;
            });
    }
}

void MatchSimulation::kickOff() {
    match_.kickOff();
}

void MatchSimulation::startSecondHalf() {
    match_.startSecondHalf();
}

MatchSimulationTickResult MatchSimulation::tick(double deltaSeconds) {
    if (!std::isfinite(deltaSeconds) || deltaSeconds <= 0.0) {
        throw std::invalid_argument("match simulation delta must be finite and positive");
    }
    const MatchPhase phaseBefore = match_.state().phase;
    if (phaseBefore != MatchPhase::FirstHalf && phaseBefore != MatchPhase::SecondHalf) {
        throw std::logic_error("match simulation can only tick during a playing period");
    }

    const double periodRemaining =
        config_.match.halfDurationSeconds - match_.state().periodClockSeconds;
    const double requestedWorldSeconds = std::min(deltaSeconds, periodRemaining);

    if (playerMotion_.empty()) {
        const WorldStepInput worldInput = makeWorldInput(
            config_, requestedWorldSeconds, ball_, ballBody_, players_);
        const WorldStepResult worldResult = stepWorld(worldInput);
        if (worldResult.elapsedSeconds > 0.0) {
            (void)match_.advance(worldResult.elapsedSeconds);
        }
        ball_ = worldResult.ball;
        ballBody_ = worldResult.ballBody;
        players_ = worldResult.players;
        return {
            worldResult.status == WorldStepStatus::Completed
                ? MatchSimulationTickStatus::Completed
                : MatchSimulationTickStatus::ContactIterationLimitReached,
            phaseBefore,
            match_.state().phase,
            worldResult.status,
            deltaSeconds,
            worldResult.elapsedSeconds,
            deltaSeconds - worldResult.elapsedSeconds,
            worldResult.events
        };
    }

    double remaining = requestedWorldSeconds;
    double simulated = 0.0;
    WorldStepStatus finalStatus = WorldStepStatus::Completed;
    MatchSimulationTickStatus tickStatus = MatchSimulationTickStatus::Completed;
    std::size_t workUnits = 0U;
    bool stopForBudget = false;
    bool stopForProgressInvariant = false;
    std::vector<WorldContactEvent> committedEvents{};
    const double minimumStep = config_.minimumPlayerMotionSubstepSeconds;

    while (remaining > 0.0 &&
           (match_.state().phase == MatchPhase::FirstHalf ||
            match_.state().phase == MatchPhase::SecondHalf)) {
        const double periodLeft =
            config_.match.halfDurationSeconds - match_.state().periodClockSeconds;
        const double requestedSubstep = std::min({
            remaining, periodLeft, config_.maximumPlayerMotionSubstepSeconds
        });
        if (requestedSubstep <= 0.0) {
            break;
        }

        double attemptSeconds = requestedSubstep;
        bool committed = false;
        for (std::size_t retry = 0U; ; ++retry) {
            if (workUnits >= config_.maximumPlayerMotionWorkUnitsPerTick) {
                tickStatus = MatchSimulationTickStatus::WorkBudgetExhausted;
                stopForBudget = true;
                break;
            }
            std::vector<PlayerMotionState> candidateStates{};
            candidateStates.reserve(playerMotion_.size());
            std::vector<WorldPlayerBody> candidatePlayers = players_;

            for (const auto& runtime : playerMotion_) {
                PlayerMotionSimulator simulator(runtime.movement);
                candidateStates.push_back(
                    simulator.step(runtime.state, runtime.input, attemptSeconds)
                );
                const auto body = std::find_if(
                    candidatePlayers.begin(), candidatePlayers.end(),
                    [&](const WorldPlayerBody& value) { return value.id == runtime.playerId; }
                );
                if (body == candidatePlayers.end()) {
                    throw std::logic_error("controlled player disappeared from world state");
                }
                const Vec2 velocity = candidateStates.back().velocity;
                body->body.velocity.x = velocity.x;
                body->body.velocity.y = velocity.y;
            }

            const WorldStepInput worldInput = makeWorldInput(
                config_, attemptSeconds, ball_, ballBody_, candidatePlayers);
            ++workUnits;
            const WorldStepResult worldResult = stepWorld(worldInput);

            if (worldResult.status == WorldStepStatus::Completed &&
                near(worldResult.elapsedSeconds, attemptSeconds)) {
                const double nextSimulated = simulated + worldResult.elapsedSeconds;
                const double nextRemaining = std::max(0.0, requestedWorldSeconds - nextSimulated);
                // A committed substep must make representable progress in both
                // accumulated and remaining time; otherwise stop without mutation.
                if (!(worldResult.elapsedSeconds > 0.0) ||
                    !(nextSimulated > simulated) || !(nextRemaining < remaining)) {
                    tickStatus = MatchSimulationTickStatus::ProgressInvariantViolation;
                    stopForProgressInvariant = true;
                    break;
                }
                // Prepare all reconciled state before mutating persistent state.
                // WorldStep owns the final collision-resolved velocity.
                std::vector<PlayerMotionState> reconciledStates = candidateStates;
                for (std::size_t i = 0U; i < playerMotion_.size(); ++i) {
                    const auto body = std::find_if(
                        worldResult.players.begin(), worldResult.players.end(),
                        [&](const WorldPlayerBody& value) {
                            return value.id == playerMotion_[i].playerId;
                        }
                    );
                    if (body == worldResult.players.end()) {
                        throw std::logic_error("controlled player missing after world step");
                    }
                    reconciledStates[i].position = planarPosition(body->capsule);
                    reconciledStates[i].velocity = planarVelocity(body->body);
                }

                // Stage every potentially allocating operation before mutating
                // persistent state. This keeps vector allocation failures from
                // splitting the world/match/event commit.
                std::vector<WorldPlayerBody> committedPlayers = worldResult.players;
                std::vector<WorldContactEvent> nextCommittedEvents = committedEvents;
                nextCommittedEvents.reserve(
                    nextCommittedEvents.size() + worldResult.events.size());
                for (auto event : worldResult.events) {
                    event.timeSeconds += simulated;
                    nextCommittedEvents.push_back(event);
                }

                // All validation and allocations are complete. Commit the clock,
                // world, motion state, and event stream as one substep transaction.
                (void)match_.advance(worldResult.elapsedSeconds);
                ball_ = worldResult.ball;
                ballBody_ = worldResult.ballBody;
                players_ = std::move(committedPlayers);
                for (std::size_t i = 0U; i < playerMotion_.size(); ++i) {
                    playerMotion_[i].state = reconciledStates[i];
                }
                committedEvents = std::move(nextCommittedEvents);
                simulated = nextSimulated;
                remaining = nextRemaining;
                // A successful retry resolves the earlier iteration-limit attempt.
                // Only an ultimately unprocessed remainder should surface the limit.
                finalStatus = WorldStepStatus::Completed;
                tickStatus = MatchSimulationTickStatus::Completed;
                committed = true;
                break;
            }

            finalStatus = WorldStepStatus::ContactIterationLimitReached;
            tickStatus = MatchSimulationTickStatus::ContactIterationLimitReached;
            // maximumPlayerMotionRetries counts retries after the initial attempt.
            if (retry >= config_.maximumPlayerMotionRetries) {
                break;
            }
            const double nextAttempt = attemptSeconds * 0.5;
            if (nextAttempt < minimumStep || near(nextAttempt, attemptSeconds)) {
                break;
            }
            attemptSeconds = nextAttempt;
        }

        if (stopForBudget || stopForProgressInvariant) {
            break;
        }
        if (!committed) {
            finalStatus = WorldStepStatus::ContactIterationLimitReached;
            tickStatus = MatchSimulationTickStatus::ContactIterationLimitReached;
            break;
        }
    }

    return {
        tickStatus,
        phaseBefore,
        match_.state().phase,
        finalStatus,
        deltaSeconds,
        simulated,
        deltaSeconds - simulated,
        committedEvents
    };
}

void MatchSimulation::abandon() {
    match_.abandon();
}

void MatchSimulation::setPlayerMovementInput(std::uint64_t playerId, MovementInput input) {
    const auto runtime = std::find_if(
        playerMotion_.begin(), playerMotion_.end(),
        [&](const PlayerMotionRuntime& value) { return value.playerId == playerId; }
    );
    if (runtime == playerMotion_.end()) {
        throw std::out_of_range("player has no configured motion controller");
    }
    // Validate the complete input before replacing the persistent control intent.
    PlayerMotionSimulator simulator(runtime->movement);
    (void)simulator.step(runtime->state, input, 1e-6);
    runtime->input = input;
}


PlayerPerceptionSnapshot MatchSimulation::perceptionForPlayer(
    std::uint64_t playerId,
    const PlayerPerceptionConfig& perceptionConfig
) const {
    const auto observer = std::find_if(
        players_.begin(), players_.end(),
        [&](const WorldPlayerBody& player) { return player.id == playerId; }
    );
    if (observer == players_.end()) {
        throw std::out_of_range("perception requested for an unknown player");
    }

    PlayerMotionState observerMotion{};
    const auto runtime = std::find_if(
        playerMotion_.begin(), playerMotion_.end(),
        [&](const PlayerMotionRuntime& value) { return value.playerId == playerId; }
    );
    if (runtime != playerMotion_.end()) {
        observerMotion = runtime->state;
    } else {
        observerMotion.position = planarPosition(observer->capsule);
        observerMotion.velocity = planarVelocity(observer->body);
        // WorldPlayerBody has no facing field when no PlayerMotion controller exists.
        // Zero radians (+X) is the documented neutral fallback.
        observerMotion.headingRadians = 0.0;
    }

    PlayerPerceptionInput input{};
    input.playerId = observer->id;
    input.teamId = observer->teamId;
    input.motion = observerMotion;
    input.ballPosition = ball_.center;
    input.ballVelocity = ballBody_.velocity;
    input.players.reserve(players_.size() > 0U ? players_.size() - 1U : 0U);
    for (const auto& player : players_) {
        if (player.id == playerId) {
            continue;
        }
        input.players.push_back({
            player.id,
            player.teamId,
            planarPosition(player.capsule),
            planarVelocity(player.body)
        });
    }

    return footballsim::perceivePlayer(perceptionConfig, input);
}

const MatchState& MatchSimulation::matchState() const noexcept {
    return match_.state();
}

const SphereCollider& MatchSimulation::ball() const noexcept {
    return ball_;
}

const CollisionBodyState& MatchSimulation::ballBody() const noexcept {
    return ballBody_;
}

const std::vector<WorldPlayerBody>& MatchSimulation::players() const noexcept {
    return players_;
}

const PlayerMotionState* MatchSimulation::playerMotionState(std::uint64_t playerId) const noexcept {
    const auto runtime = std::find_if(
        playerMotion_.begin(), playerMotion_.end(),
        [&](const PlayerMotionRuntime& value) { return value.playerId == playerId; }
    );
    return runtime == playerMotion_.end() ? nullptr : &runtime->state;
}

}  // namespace footballsim
