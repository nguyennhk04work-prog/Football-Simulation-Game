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

[[nodiscard]] Vec3 subtract(const Vec3& lhs, const Vec3& rhs) noexcept {
    return {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
}

[[nodiscard]] Vec3 addScaled(const Vec3& origin, const Vec3& direction, double scale) noexcept {
    return {
        origin.x + direction.x * scale,
        origin.y + direction.y * scale,
        origin.z + direction.z * scale
    };
}

[[nodiscard]] double dot(const Vec3& lhs, const Vec3& rhs) noexcept {
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

[[nodiscard]] double magnitude(const Vec3& value) {
    const double squaredMagnitude = dot(value, value);
    if (!std::isfinite(squaredMagnitude) || squaredMagnitude < 0.0) {
        throw std::invalid_argument("possession relative velocity magnitude is invalid");
    }
    const double result = std::sqrt(squaredMagnitude);
    if (!std::isfinite(result)) {
        throw std::invalid_argument("possession relative speed is invalid");
    }
    return result;
}

[[nodiscard]] double distanceToBallCapsuleSurface(
    const SphereCollider& ball,
    const CapsuleCollider& capsule
) {
    const Vec3 segment = subtract(capsule.segmentEnd, capsule.segmentStart);
    const Vec3 fromStart = subtract(ball.center, capsule.segmentStart);
    if (!segment.isFinite() || !fromStart.isFinite()) {
        throw std::invalid_argument("possession geometry difference is not finite");
    }
    const double segmentLengthSquared = dot(segment, segment);
    if (!std::isfinite(segmentLengthSquared)) {
        throw std::invalid_argument("possession capsule segment magnitude overflowed");
    }
    double projection = 0.0;
    if (segmentLengthSquared > 0.0) {
        const double numerator = dot(fromStart, segment);
        if (!std::isfinite(numerator)) {
            throw std::invalid_argument("possession capsule projection overflowed");
        }
        const double rawProjection = numerator / segmentLengthSquared;
        if (!std::isfinite(rawProjection)) {
            throw std::invalid_argument("possession capsule projection is invalid");
        }
        projection = std::clamp(rawProjection, 0.0, 1.0);
    }
    const Vec3 closest = addScaled(capsule.segmentStart, segment, projection);
    const Vec3 separation = subtract(ball.center, closest);
    if (!closest.isFinite() || !separation.isFinite()) {
        throw std::invalid_argument("possession closest-point calculation overflowed");
    }
    const double centerDistance = magnitude(separation);
    const double surfaceDistance = centerDistance - ball.radius - capsule.radius;
    if (!std::isfinite(surfaceDistance)) {
        throw std::invalid_argument("possession surface distance is invalid");
    }
    return std::max(0.0, surfaceDistance);
}

[[nodiscard]] std::vector<BallPossessionCandidate> makePossessionCandidates(
    const SphereCollider& ball,
    const CollisionBodyState& ballBody,
    const std::vector<WorldPlayerBody>& players,
    const std::vector<WorldContactEvent>& events,
    std::uint64_t ballId
) {
    std::vector<BallPossessionCandidate> candidates;
    candidates.reserve(players.size());
    for (const auto& player : players) {
        bool hadPhysicalContact = false;
        double contactImpulse = 0.0;
        for (const auto& event : events) {
            if (event.target == WorldContactTarget::Player &&
                event.ballId == ballId && event.playerId == player.id) {
                hadPhysicalContact = true;
                contactImpulse = std::max(contactImpulse, event.normalImpulse);
            }
        }
        candidates.push_back({
            player.id,
            player.teamId,
            distanceToBallCapsuleSurface(ball, player.capsule),
            magnitude(subtract(ballBody.velocity, player.body.velocity)),
            contactImpulse,
            hadPhysicalContact
        });
    }
    return candidates;
}

[[nodiscard]] bool applyControlledFirstTouch(
    const BallReceptionConfig& reception,
    const BallPossessionConfig& possession,
    const BallPossessionState& currentPossession,
    const SphereCollider& ball,
    CollisionBodyState& ballBody,
    const std::vector<WorldPlayerBody>& players,
    const std::vector<WorldContactEvent>& events,
    std::uint64_t ballId
) {
    const auto candidates = makePossessionCandidates(
        ball, ballBody, players, events, ballId);
    // A competing contact must not perturb the ball while the authoritative
    // owner still satisfies possession hysteresis. Possession retention is
    // evaluated against the committed pre-touch world state.
    if (currentPossession.ownerPlayerId) {
        const auto possessionUpdate = updateBallPossession(
            possession, {currentPossession, 0.0, candidates});
        if (possessionUpdate.transition == BallPossessionTransition::Retained) {
            return false;
        }
    }
    const BallPossessionCandidate* selected = nullptr;
    for (const auto& candidate : candidates) {
        if (!candidate.hadPhysicalContact ||
            candidate.distanceToBall > possession.acquisitionMaxDistance ||
            candidate.relativeSpeed > possession.acquisitionMaxRelativeSpeed ||
            candidate.contactImpulse < possession.minimumContactImpulse ||
            (currentPossession.ownerPlayerId &&
             candidate.playerId == *currentPossession.ownerPlayerId)) {
            continue;
        }
        if (selected == nullptr ||
            candidate.relativeSpeed < selected->relativeSpeed ||
            (candidate.relativeSpeed == selected->relativeSpeed &&
             (candidate.distanceToBall < selected->distanceToBall ||
              (candidate.distanceToBall == selected->distanceToBall &&
               candidate.playerId < selected->playerId)))) {
            selected = &candidate;
        }
    }
    if (selected == nullptr) {
        return false;
    }

    const auto receiver = std::find_if(
        players.begin(), players.end(),
        [&](const WorldPlayerBody& player) { return player.id == selected->playerId; });
    if (receiver == players.end()) {
        throw std::logic_error("first-touch receiver disappeared from committed world state");
    }

    const BallActionResult action = applyBallAction({
        BallActionType::Trap,
        {ball.center, ballBody.velocity},
        receiver->body.velocity,
        {},
        reception.ballMass,
        reception.velocityRetention
    });
    if (!action.applied) {
        return false;
    }
    ballBody.velocity = action.ball.velocity;
    return true;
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
    if (config_.ballPossession) {
        (void)updateBallPossession(*config_.ballPossession, BallPossessionInput{});
    }
    if (config_.ballReception) {
        if (!config_.ballPossession) {
            throw std::invalid_argument("controlled first touch requires configured possession tracking");
        }
        if (!std::isfinite(config_.ballReception->ballMass) ||
            config_.ballReception->ballMass <= 0.0 ||
            !std::isfinite(config_.ballReception->velocityRetention) ||
            config_.ballReception->velocityRetention < 0.0 ||
            config_.ballReception->velocityRetention > 1.0) {
            throw std::invalid_argument("ball reception calibration is invalid");
        }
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
        WorldStepResult worldResult = stepWorld(worldInput);
        if (config_.ballReception && config_.ballPossession &&
            worldResult.elapsedSeconds > 0.0) {
            (void)applyControlledFirstTouch(
                *config_.ballReception, *config_.ballPossession, ballPossession_,
                worldResult.ball, worldResult.ballBody, worldResult.players,
                worldResult.events, config_.ballId);
        }
        BallPossessionState nextPossession = ballPossession_;
        std::vector<BallPossessionEvent> possessionEvents{};
        if (config_.ballPossession && worldResult.elapsedSeconds > 0.0) {
            const auto candidates = makePossessionCandidates(
                worldResult.ball, worldResult.ballBody, worldResult.players,
                worldResult.events, config_.ballId);
            const auto update = updateBallPossession(
                *config_.ballPossession,
                {ballPossession_, worldResult.elapsedSeconds, candidates});
            nextPossession = update.state;
            // Retention is a tick-level status event: publish it only when
            // no earlier possession event has already described this tick.
            // Ownership-changing transitions are always retained in the stream.
            if (update.transition != BallPossessionTransition::None &&
                (update.transition != BallPossessionTransition::Retained ||
                 possessionEvents.empty())) {
                possessionEvents.push_back({
                    worldResult.elapsedSeconds,
                    update.transition,
                    update.previousOwnerPlayerId,
                    update.newOwnerPlayerId
                });
            }
        }
        // Stage every allocating world copy before committing clock or possession.
        std::vector<WorldPlayerBody> nextPlayers = worldResult.players;
        if (worldResult.elapsedSeconds > 0.0) {
            (void)match_.advance(worldResult.elapsedSeconds);
        }
        ball_ = worldResult.ball;
        ballBody_ = worldResult.ballBody;
        players_ = std::move(nextPlayers);
        ballPossession_ = nextPossession;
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
            worldResult.events,
            std::move(possessionEvents)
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
    std::vector<BallPossessionEvent> committedPossessionEvents{};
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
            WorldStepResult worldResult = stepWorld(worldInput);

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

                if (config_.ballReception && config_.ballPossession) {
                    (void)applyControlledFirstTouch(
                        *config_.ballReception, *config_.ballPossession, ballPossession_,
                        worldResult.ball, worldResult.ballBody, worldResult.players,
                        worldResult.events, config_.ballId);
                }

                BallPossessionState nextPossession = ballPossession_;
                std::vector<BallPossessionEvent> nextPossessionEvents = committedPossessionEvents;
                if (config_.ballPossession) {
                    const auto candidates = makePossessionCandidates(
                        worldResult.ball, worldResult.ballBody, worldResult.players,
                        worldResult.events, config_.ballId);
                    const auto update = updateBallPossession(
                        *config_.ballPossession,
                        {ballPossession_, worldResult.elapsedSeconds, candidates});
                    nextPossession = update.state;
                    // Avoid appending a retention status after an earlier
                    // possession event in this same tick/retry transaction.
                    if (update.transition != BallPossessionTransition::None &&
                        (update.transition != BallPossessionTransition::Retained ||
                         nextPossessionEvents.empty())) {
                        nextPossessionEvents.push_back({
                            simulated + worldResult.elapsedSeconds,
                            update.transition,
                            update.previousOwnerPlayerId,
                            update.newOwnerPlayerId
                        });
                    }
                }

                // All validation and allocations are complete. Commit the clock,
                // world, motion, possession and event streams as one substep transaction.
                (void)match_.advance(worldResult.elapsedSeconds);
                ball_ = worldResult.ball;
                ballBody_ = worldResult.ballBody;
                players_ = std::move(committedPlayers);
                for (std::size_t i = 0U; i < playerMotion_.size(); ++i) {
                    playerMotion_[i].state = reconciledStates[i];
                }
                committedEvents = std::move(nextCommittedEvents);
                ballPossession_ = nextPossession;
                committedPossessionEvents = std::move(nextPossessionEvents);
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
        committedEvents,
        committedPossessionEvents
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


PlayerDecision MatchSimulation::decisionForPlayer(
    std::uint64_t playerId,
    const PlayerPerceptionConfig& perceptionConfig,
    Vec2 supportPosition
) const {
    const auto observer = std::find_if(
        players_.begin(), players_.end(),
        [&](const WorldPlayerBody& player) { return player.id == playerId; }
    );
    if (observer == players_.end()) {
        throw std::out_of_range("decision requested for an unknown player");
    }

    const PlayerDecisionContext context{
        observer->teamId,
        ballPossession_.ownerTeamId,
        planarPosition(observer->capsule),
        supportPosition
    };
    return decidePlayerAction(context, perceptionForPlayer(playerId, perceptionConfig));
}


PlayerDecisionExecutionResult MatchSimulation::executePlayerDecision(
    std::uint64_t playerId,
    const PlayerPerceptionConfig& perceptionConfig,
    Vec2 supportPosition,
    const PlayerDecisionExecutionConfig& executionConfig
) {
    if (!std::isfinite(executionConfig.arrivalRadius) ||
        executionConfig.arrivalRadius < 0.0 ||
        !std::isfinite(executionConfig.brakingDistance) ||
        executionConfig.brakingDistance < executionConfig.arrivalRadius) {
        throw std::invalid_argument("player decision execution distances are invalid");
    }

    const auto runtime = std::find_if(
        playerMotion_.begin(), playerMotion_.end(),
        [&](const PlayerMotionRuntime& value) { return value.playerId == playerId; }
    );
    if (runtime == playerMotion_.end()) {
        throw std::out_of_range("decision execution requires a configured player motion controller");
    }

    const PlayerDecision decision =
        decisionForPlayer(playerId, perceptionConfig, supportPosition);
    const Vec2 displacement{
        decision.targetPosition.x - runtime->state.position.x,
        decision.targetPosition.y - runtime->state.position.y
    };
    if (!displacement.isFinite()) {
        throw std::invalid_argument("player decision displacement is not finite");
    }
    const double distance = std::hypot(displacement.x, displacement.y);
    if (!std::isfinite(distance)) {
        throw std::invalid_argument("player decision target distance overflowed");
    }

    MovementInput movementInput{};
    if (distance <= executionConfig.arrivalRadius) {
        movementInput.brakingIntensity = 1.0;
    } else {
        movementInput.desiredHeadingRadians = std::atan2(displacement.y, displacement.x);
        if (distance <= executionConfig.brakingDistance) {
            const double brakingRange =
                executionConfig.brakingDistance - executionConfig.arrivalRadius;
            movementInput.brakingIntensity = brakingRange > 0.0
                ? std::clamp(
                    (executionConfig.brakingDistance - distance) / brakingRange,
                    0.0, 1.0)
                : 1.0;
        } else {
            const double acceleration = runtime->movement.maxAcceleration;
            movementInput.requestedAcceleration = {
                displacement.x / distance * acceleration,
                displacement.y / distance * acceleration
            };
        }
    }

    setPlayerMovementInput(playerId, movementInput);
    return {decision, movementInput};
}


MatchPassExecutionResult MatchSimulation::executePass(
    std::uint64_t playerId,
    const PassExecutionConfig& executionConfig
) {
    if (!config_.ballPossession) {
        throw std::logic_error("passing requires configured possession tracking");
    }
    if (!ballPossession_.ownerPlayerId || *ballPossession_.ownerPlayerId != playerId) {
        throw std::logic_error("passing requires authoritative player possession");
    }
    if (!std::isfinite(executionConfig.impulseMagnitude) ||
        executionConfig.impulseMagnitude < 0.0 ||
        !std::isfinite(executionConfig.loftImpulse) ||
        !std::isfinite(executionConfig.ballMass) ||
        executionConfig.ballMass <= 0.0) {
        throw std::invalid_argument("pass impulse calibration is invalid");
    }

    const auto passer = std::find_if(
        players_.begin(), players_.end(),
        [&](const WorldPlayerBody& value) { return value.id == playerId; }
    );
    if (passer == players_.end()) {
        throw std::logic_error("possession owner is absent from the world");
    }

    const PlayerPerceptionSnapshot perception =
        perceptionForPlayer(playerId, executionConfig.perception);
    const auto target = selectPassTarget(
        executionConfig.selection, passer->teamId,
        planarPosition(passer->capsule), perception);
    if (!target) {
        return {};
    }
    if (target->receiverPlayerId == playerId) {
        throw std::logic_error("pass target cannot be the passer");
    }

    const auto receiver = std::find_if(
        players_.begin(), players_.end(),
        [&](const WorldPlayerBody& value) { return value.id == target->receiverPlayerId; }
    );
    if (receiver == players_.end() || receiver->teamId != passer->teamId) {
        throw std::logic_error("selected pass receiver is not an authoritative teammate");
    }

    const double directionX = target->targetPosition.x - ball_.center.x;
    const double directionY = target->targetPosition.y - ball_.center.y;
    const double directionLength = std::hypot(directionX, directionY);
    if (!std::isfinite(directionLength) || directionLength <= 0.0) {
        throw std::invalid_argument("pass direction from ball to receiver is invalid");
    }
    const Vec3 strikeImpulse{
        directionX / directionLength * executionConfig.impulseMagnitude,
        directionY / directionLength * executionConfig.impulseMagnitude,
        executionConfig.loftImpulse
    };
    if (!strikeImpulse.isFinite()) {
        throw std::overflow_error("pass impulse is not representable");
    }

    const BallActionExecutionResult action = executeBallAction(
        playerId, BallActionType::Pass, strikeImpulse, executionConfig.ballMass, 0.0);
    return {target, action};
}


MatchShotExecutionResult MatchSimulation::executeShot(
    std::uint64_t playerId,
    const ShotExecutionConfig& executionConfig
) {
    if (!config_.ballPossession) {
        throw std::logic_error("shooting requires configured possession tracking");
    }
    if (!ballPossession_.ownerPlayerId || *ballPossession_.ownerPlayerId != playerId) {
        throw std::logic_error("shooting requires authoritative player possession");
    }
    if (!std::isfinite(executionConfig.impulseMagnitude) ||
        executionConfig.impulseMagnitude < 0.0 ||
        !std::isfinite(executionConfig.loftImpulse) ||
        !std::isfinite(executionConfig.ballMass) ||
        executionConfig.ballMass <= 0.0) {
        throw std::invalid_argument("shot impulse calibration is invalid");
    }

    const auto shooter = std::find_if(
        players_.begin(), players_.end(),
        [&](const WorldPlayerBody& value) { return value.id == playerId; }
    );
    if (shooter == players_.end()) {
        throw std::logic_error("possession owner is absent from the world");
    }

    // Team identity, shooter position and perception all come from the
    // authoritative match state; callers provide calibration only.
    const PlayerPerceptionSnapshot perception =
        perceptionForPlayer(playerId, executionConfig.perception);
    const auto target = selectShootingTarget(
        executionConfig.selection, shooter->teamId,
        planarPosition(shooter->capsule), perception);
    if (!target) {
        return {};
    }

    const double directionX = target->targetPosition.x - ball_.center.x;
    const double directionY = target->targetPosition.y - ball_.center.y;
    const double directionLength = std::hypot(directionX, directionY);
    if (!std::isfinite(directionLength) || directionLength <= 0.0) {
        throw std::invalid_argument("shot direction from ball to target is invalid");
    }
    const Vec3 strikeImpulse{
        directionX / directionLength * executionConfig.impulseMagnitude,
        directionY / directionLength * executionConfig.impulseMagnitude,
        executionConfig.loftImpulse
    };
    if (!strikeImpulse.isFinite()) {
        throw std::overflow_error("shot impulse is not representable");
    }

    // Kick is the existing physical strike primitive; shot targeting remains
    // a distinct match-level operation without inventing another action type.
    const BallActionExecutionResult action = executeBallAction(
        playerId, BallActionType::Kick, strikeImpulse, executionConfig.ballMass, 0.0);
    return {target, action};
}

BallActionExecutionResult MatchSimulation::executeTrap(
    std::uint64_t playerId,
    const TrapExecutionConfig& executionConfig
) {
    if (!std::isfinite(executionConfig.ballMass) || executionConfig.ballMass <= 0.0 ||
        !std::isfinite(executionConfig.trapVelocityRetention) ||
        executionConfig.trapVelocityRetention < 0.0 ||
        executionConfig.trapVelocityRetention > 1.0) {
        throw std::invalid_argument("trap calibration is invalid");
    }

    // Trapping is a control action by the current possessor. Receiving a pass
    // or acquiring possession from an opponent is a separate contact-driven flow.
    return executeBallAction(
        playerId, BallActionType::Trap, {}, executionConfig.ballMass,
        executionConfig.trapVelocityRetention);
}

BallActionExecutionResult MatchSimulation::executeBallAction(
    std::uint64_t playerId,
    BallActionType actionType,
    Vec3 strikeImpulse,
    double ballMass,
    double trapVelocityRetention
) {
    if (!config_.ballPossession) {
        throw std::logic_error("ball actions require configured possession tracking");
    }
    if (!ballPossession_.ownerPlayerId ||
        *ballPossession_.ownerPlayerId != playerId) {
        throw std::logic_error("ball action requires authoritative player possession");
    }

    const auto player = std::find_if(
        players_.begin(), players_.end(),
        [&](const WorldPlayerBody& value) { return value.id == playerId; }
    );
    if (player == players_.end()) {
        throw std::logic_error("possession owner is absent from the world");
    }

    const BallActionInput input{
        actionType,
        {ball_.center, ballBody_.velocity},
        player->body.velocity,
        strikeImpulse,
        ballMass,
        trapVelocityRetention
    };
    const BallActionResult action = applyBallAction(input);
    BallActionExecutionResult result{};
    result.action = action;
    if (!action.applied) {
        return result;
    }

    // The action primitive changes velocity only. Preserve the authoritative
    // collision shape and position; WorldStep remains responsible for motion.
    ballBody_.velocity = action.ball.velocity;
    if (actionType == BallActionType::Kick || actionType == BallActionType::Pass) {
        result.possessionTransition = BallPossessionTransition::Lost;
        result.previousOwnerPlayerId = ballPossession_.ownerPlayerId;
        ballPossession_ = {};
    }
    return result;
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

const BallPossessionState& MatchSimulation::ballPossessionState() const noexcept {
    return ballPossession_;
}

const PlayerMotionState* MatchSimulation::playerMotionState(std::uint64_t playerId) const noexcept {
    const auto runtime = std::find_if(
        playerMotion_.begin(), playerMotion_.end(),
        [&](const PlayerMotionRuntime& value) { return value.playerId == playerId; }
    );
    return runtime == playerMotion_.end() ? nullptr : &runtime->state;
}

}  // namespace footballsim
