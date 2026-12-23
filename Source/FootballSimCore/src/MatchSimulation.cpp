#include "FootballSimCore/MatchSimulation.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace footballsim {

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

    WorldStepInput worldInput{};
    worldInput.durationSeconds = requestedWorldSeconds;
    worldInput.ball = ball_;
    worldInput.ballBody = ballBody_;
    worldInput.ballFilter = config_.ballFilter;
    worldInput.players = players_;
    worldInput.restitution = config_.restitution;
    worldInput.frictionCoefficient = config_.frictionCoefficient;
    worldInput.maxContactIterations = config_.maxContactIterations;
    worldInput.ballId = config_.ballId;
    worldInput.staticPlane = config_.staticPlane;
    worldInput.ballAcceleration = config_.ballAcceleration;

    // Compute on copies first: a rejected WorldStep must not advance the match clock
    // or partially mutate the persistent simulation state.
    const WorldStepResult worldResult = stepWorld(worldInput);
    MatchAdvanceResult clockResult{};
    if (worldResult.elapsedSeconds > 0.0) {
        clockResult = match_.advance(worldResult.elapsedSeconds);
    } else {
        clockResult.phaseBefore = phaseBefore;
        clockResult.phaseAfter = phaseBefore;
    }

    ball_ = worldResult.ball;
    ballBody_ = worldResult.ballBody;
    players_ = worldResult.players;

    return {
        phaseBefore,
        match_.state().phase,
        worldResult.status,
        deltaSeconds,
        worldResult.elapsedSeconds,
        deltaSeconds - worldResult.elapsedSeconds,
        worldResult.events
    };
}

void MatchSimulation::abandon() {
    match_.abandon();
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

}  // namespace footballsim
