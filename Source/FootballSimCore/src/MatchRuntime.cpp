#include "FootballSimCore/MatchRuntime.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>

namespace footballsim {
namespace {

void validateConfig(const MatchRuntimeConfig& config) {
    if (!std::isfinite(config.fixedStepSeconds) || config.fixedStepSeconds <= 0.0 ||
        config.maxSubstepsPerAdvance == 0U ||
        !std::isfinite(config.gravityAcceleration) || config.gravityAcceleration < 0.0 ||
        !std::isfinite(config.groundHeight) ||
        !std::isfinite(config.restitution) || config.restitution < 0.0 || config.restitution > 1.0 ||
        !std::isfinite(config.frictionCoefficient) || config.frictionCoefficient < 0.0 ||
        config.maxContactIterations == 0U ||
        config.maxContactIterations == std::numeric_limits<std::size_t>::max() ||
        !std::isfinite(config.possession.acquisitionRadius) || config.possession.acquisitionRadius <= 0.0 ||
        !std::isfinite(config.possession.retentionRadius) ||
        config.possession.retentionRadius < config.possession.acquisitionRadius ||
        !std::isfinite(config.possession.maxRelativeSpeed) || config.possession.maxRelativeSpeed < 0.0 ||
        !std::isfinite(config.possession.firstTouchVelocityRetention) ||
        config.possession.firstTouchVelocityRetention < 0.0 ||
        config.possession.firstTouchVelocityRetention > 1.0 ||
        !std::isfinite(config.possession.ballMass) || config.possession.ballMass <= 0.0 ||
        !std::isfinite(config.possession.reacquisitionCooldownSeconds) ||
        config.possession.reacquisitionCooldownSeconds < 0.0 ||
        (config.ballCarryAnchor &&
         (!config.ballCarryAnchor->localOffset.isFinite() ||
          std::hypot(config.ballCarryAnchor->localOffset.x,
                     config.ballCarryAnchor->localOffset.y) <= 0.0)) ||
        (config.ballFootProxy &&
         (!std::isfinite(config.ballFootProxy->localOffset.x) ||
          !std::isfinite(config.ballFootProxy->localOffset.y) ||
          !std::isfinite(config.ballFootProxy->centerHeight) ||
          !std::isfinite(config.ballFootProxy->halfSegmentLength) ||
          config.ballFootProxy->halfSegmentLength < 0.0 ||
          !std::isfinite(config.ballFootProxy->radius) ||
          config.ballFootProxy->radius <= 0.0)) ||
        (config.ballSurface &&
         (!std::isfinite(config.ballSurface->restitution) ||
          config.ballSurface->restitution < 0.0 ||
          config.ballSurface->restitution > 1.0 ||
          !std::isfinite(config.ballSurface->impactTangentialRetention) ||
          config.ballSurface->impactTangentialRetention < 0.0 ||
          config.ballSurface->impactTangentialRetention > 1.0 ||
          !std::isfinite(config.ballSurface->rollingDeceleration) ||
          config.ballSurface->rollingDeceleration < 0.0 ||
          !std::isfinite(config.ballSurface->dynamicFrictionCoefficient) ||
          config.ballSurface->dynamicFrictionCoefficient < 0.0))) {
        throw std::invalid_argument("match runtime configuration is invalid");
    }
}

[[nodiscard]] bool ballIsRestingOnGround(const MatchBallState& ball, double groundHeight) {
    const double clearance = ball.sphere.center.z - ball.sphere.radius - groundHeight;
    const double scale = std::max({
        std::abs(ball.sphere.center.z), std::abs(groundHeight), ball.sphere.radius
    });
    const double tolerance = 64.0 * std::numeric_limits<double>::epsilon() * scale;
    const double velocityTolerance = 64.0 * std::numeric_limits<double>::epsilon() *
        std::max(1.0, std::abs(ball.velocity.z));
    return clearance >= -tolerance && clearance <= tolerance &&
        std::abs(ball.velocity.z) <= velocityTolerance;
}

[[nodiscard]] Vec3 computeBallCarryAnchor(
    const PlayerMotionState& motion,
    const Vec2& localOffset,
    double groundHeight,
    double ballRadius) {
    const double cosine = std::cos(motion.headingRadians);
    const double sine = std::sin(motion.headingRadians);
    const Vec3 anchor{
        motion.position.x + localOffset.x * cosine - localOffset.y * sine,
        motion.position.y + localOffset.x * sine + localOffset.y * cosine,
        groundHeight + ballRadius
    };
    if (!anchor.isFinite()) {
        throw std::overflow_error("ball carry anchor position overflowed");
    }
    return anchor;
}

[[nodiscard]] CapsuleCollider translateCapsule(
    const CapsuleCollider& capsule,
    const Vec3& displacement) {
    return {
        {capsule.segmentStart.x + displacement.x,
         capsule.segmentStart.y + displacement.y,
         capsule.segmentStart.z + displacement.z},
        {capsule.segmentEnd.x + displacement.x,
         capsule.segmentEnd.y + displacement.y,
         capsule.segmentEnd.z + displacement.z},
        capsule.radius
    };
}

[[nodiscard]] CapsuleCollider computeBallFootProxy(
    const PlayerMotionState& motion,
    const BallFootProxyConfig& config,
    double groundHeight) {
    const double cosine = std::cos(motion.headingRadians);
    const double sine = std::sin(motion.headingRadians);
    const double centerX = motion.position.x +
        config.localOffset.x * cosine - config.localOffset.y * sine;
    const double centerY = motion.position.y +
        config.localOffset.x * sine + config.localOffset.y * cosine;
    const double centerZ = groundHeight + config.centerHeight;
    const CapsuleCollider proxy{
        {centerX, centerY, centerZ - config.halfSegmentLength},
        {centerX, centerY, centerZ + config.halfSegmentLength},
        config.radius
    };
    if (!proxy.segmentStart.isFinite() || !proxy.segmentEnd.isFinite()) {
        throw std::overflow_error("moving foot proxy position overflowed");
    }
    return proxy;
}

void validateBallCarryAnchorGeometry(
    const MatchPlayerState& owner,
    const MatchBallState& ball,
    const MatchRuntimeConfig& config) {
    if (!config.ballCarryAnchor) return;
    const auto& offset = config.ballCarryAnchor->localOffset;
    const double radialOffset = std::hypot(offset.x, offset.y);
    const double minimumClearance = owner.capsuleRadius + ball.sphere.radius;
    const double ownerDistance = std::hypot(radialOffset, ball.sphere.radius);
    if (!std::isfinite(minimumClearance) || !std::isfinite(ownerDistance) ||
        radialOffset <= minimumClearance ||
        ownerDistance > config.possession.retentionRadius) {
        throw std::invalid_argument(
            "ball carry anchor must clear the owner capsule and remain inside possession retention");
    }
}

void validateState(
    const MatchState& state,
    const MatchRuntimeConfig& config,
    std::array<std::optional<PlayerMotionSimulator>, 22U>& motionSimulators) {
    if (!std::isfinite(state.timeSeconds) || state.timeSeconds < 0.0 ||
        !std::isfinite(state.accumulatedSeconds) || state.accumulatedSeconds < 0.0) {
        throw std::invalid_argument("match clock state is invalid");
    }
    const auto expectedTeamCounts = config.expectedTeamPlayerCounts;
    if (expectedTeamCounts[0] == 0U || expectedTeamCounts[1] == 0U ||
        expectedTeamCounts[0] > std::numeric_limits<std::size_t>::max() - expectedTeamCounts[1] ||
        state.players.size() != expectedTeamCounts[0] + expectedTeamCounts[1] ||
        expectedTeamCounts[0] + expectedTeamCounts[1] > 22U) {
        throw std::invalid_argument("match roster size does not match the configured team profile");
    }
    if (state.ball.id == 0U || !state.ball.sphere.center.isFinite() ||
        !std::isfinite(state.ball.sphere.radius) || state.ball.sphere.radius <= 0.0 ||
        !state.ball.velocity.isFinite() || !std::isfinite(state.ball.inverseMass) ||
        state.ball.inverseMass <= 0.0) {
        throw std::invalid_argument("match ball state is invalid");
    }

    std::size_t teamCounts[2]{};
    for (std::size_t i = 0; i < state.players.size(); ++i) {
        const auto& player = state.players[i];
        if (player.id == 0U || player.id == state.ball.id || player.teamId > 1U) {
            throw std::invalid_argument("match player identity or team assignment is invalid");
        }
        for (std::size_t previous = 0; previous < i; ++previous) {
            if (state.players[previous].id == player.id) {
                throw std::invalid_argument("match player identity or team assignment is invalid");
            }
        }
        ++teamCounts[player.teamId];
        if (!player.motion.position.isFinite() || !player.motion.velocity.isFinite() ||
            !std::isfinite(player.motion.headingRadians) ||
            !std::isfinite(player.capsuleRadius) || player.capsuleRadius <= 0.0 ||
            !std::isfinite(player.capsuleHeight) ||
            player.capsuleHeight < 2.0 * player.capsuleRadius ||
            !std::isfinite(player.inverseMass) || player.inverseMass < 0.0) {
            throw std::invalid_argument("match player physical state is invalid");
        }
        motionSimulators[i].emplace(player.movement);
    }
    if (state.possession.playerId) {
        const auto ownerId = *state.possession.playerId;
        const bool ownerExists = std::any_of(state.players.begin(), state.players.end(),
            [ownerId](const MatchPlayerState& player) { return player.id == ownerId; });
        if (!ownerExists) {
            throw std::invalid_argument("possession owner is not in the match roster");
        }
        if (config.ballCarryAnchor) {
            const auto owner = std::find_if(state.players.begin(), state.players.end(),
                [ownerId](const MatchPlayerState& player) { return player.id == ownerId; });
            validateBallCarryAnchorGeometry(*owner, state.ball, config);
        }
    }
    if (teamCounts[0] != expectedTeamCounts[0] || teamCounts[1] != expectedTeamCounts[1]) {
        throw std::invalid_argument("match team counts do not match the configured roster profile");
    }
}

}  // namespace

MatchAdvanceResult advanceMatch(
    const MatchState& initialState,
    const double elapsedSeconds,
    const std::vector<MatchPlayerCommand>& commands,
    const MatchRuntimeConfig& config) {
    validateConfig(config);
    std::array<std::optional<PlayerMotionSimulator>, 22U> motionSimulators{};
    validateState(initialState, config, motionSimulators);
    if (!std::isfinite(elapsedSeconds) || elapsedSeconds < 0.0) {
        throw std::invalid_argument("elapsedSeconds must be finite and non-negative");
    }

    const double worldRestitution = config.ballSurface
        ? config.ballSurface->restitution : config.restitution;
    const double worldFrictionCoefficient = config.ballSurface
        ? config.ballSurface->dynamicFrictionCoefficient : config.frictionCoefficient;

    // Keep command lookup in a compact, sorted buffer. A tree-based map allocates
    // one node per command and is unnecessary for the configured scenario roster.
    std::vector<std::pair<std::uint64_t, MatchPlayerCommand>> commandByPlayer;
    commandByPlayer.reserve(commands.size());
    for (const auto& command : commands) {
        const auto& movement = command.movement;
        if (!movement.requestedAcceleration.isFinite() ||
            (movement.desiredHeadingRadians &&
             !std::isfinite(*movement.desiredHeadingRadians)) ||
            !std::isfinite(movement.brakingIntensity) ||
            movement.brakingIntensity < 0.0 || movement.brakingIntensity > 1.0) {
            throw std::invalid_argument("player command contains invalid movement input");
        }
        commandByPlayer.emplace_back(command.playerId, command);
    }
    std::sort(commandByPlayer.begin(), commandByPlayer.end(),
        [](const auto& lhs, const auto& rhs) { return lhs.first < rhs.first; });
    for (std::size_t i = 1; i < commandByPlayer.size(); ++i) {
        if (commandByPlayer[i - 1U].first == commandByPlayer[i].first) {
            throw std::invalid_argument("duplicate player command");
        }
    }
    std::size_t ballActionCount = 0U;
    for (const auto& [playerId, command] : commandByPlayer) {
        if (command.ballAction) ++ballActionCount;
        const bool exists = std::any_of(initialState.players.begin(), initialState.players.end(),
            [playerId](const MatchPlayerState& player) { return player.id == playerId; });
        if (!exists) {
            throw std::invalid_argument("command references an unknown player");
        }
    }

    if (ballActionCount > 1U) throw std::invalid_argument("only one ball action may be requested per advance");

    MatchAdvanceResult result{};
    result.state = initialState;
    const long double requestedAccumulator =
        static_cast<long double>(initialState.accumulatedSeconds) +
        static_cast<long double>(elapsedSeconds);
    result.state.accumulatedSeconds = static_cast<double>(requestedAccumulator);
    if (!std::isfinite(result.state.accumulatedSeconds)) {
        throw std::overflow_error("match time accumulator overflowed");
    }
    if (elapsedSeconds > 0.0 &&
        result.state.accumulatedSeconds == initialState.accumulatedSeconds) {
        throw std::overflow_error("elapsed time is below the accumulator's representable precision");
    }

    // Allocate the per-player scratch storage once per advanceMatch call, not
    // once per 60 Hz substep. Capacity is retained while the buffers are reused.
    std::vector<PlayerMotionState> proposedMotion;
    std::vector<WorldPlayerBody> worldPlayers;
    std::vector<BallControlPlayer> controlPlayers;
    proposedMotion.reserve(result.state.players.size());
    worldPlayers.reserve(result.state.players.size());
    controlPlayers.reserve(result.state.players.size());

    // Reuse WorldStep input/output vector capacity across fixed substeps.
    WorldStepInput worldInput{};
    worldInput.players.reserve(result.state.players.size());
    WorldStepResult world{};
    world.players.reserve(result.state.players.size());
    world.ballTrajectory.reserve(config.maxContactIterations + 1U);

    bool ballActionConsumed = false;
    long double remainingAccumulatorSeconds =
        static_cast<long double>(result.state.accumulatedSeconds);
    const long double fixedStep =
        static_cast<long double>(config.fixedStepSeconds);
    const long double stepTolerance =
        4.0L * static_cast<long double>(std::numeric_limits<double>::epsilon()) *
        fixedStep;
    while (remainingAccumulatorSeconds + stepTolerance >= fixedStep &&
           result.substepsExecuted < config.maxSubstepsPerAdvance) {
        const long double nextRemainder = remainingAccumulatorSeconds - fixedStep;
        if (remainingAccumulatorSeconds >= fixedStep &&
            static_cast<double>(nextRemainder) == static_cast<double>(remainingAccumulatorSeconds)) {
            throw std::overflow_error("match accumulator cannot represent a fixed-step subtraction");
        }
        proposedMotion.clear();
        worldPlayers.clear();
        controlPlayers.clear();

        for (std::size_t playerIndex = 0; playerIndex < result.state.players.size(); ++playerIndex) {
            const auto& player = result.state.players[playerIndex];
            const auto command = std::lower_bound(commandByPlayer.begin(), commandByPlayer.end(), player.id,
                [](const auto& entry, std::uint64_t id) { return entry.first < id; });
            const MovementInput movement = command == commandByPlayer.end() || command->first != player.id
                ? MovementInput{} : command->second.movement;
            const PlayerMotionState proposed = motionSimulators[playerIndex]->step(
                player.motion, movement, config.fixedStepSeconds);
            proposedMotion.push_back(proposed);

            const double radius = player.capsuleRadius;
            worldPlayers.push_back({
                player.id,
                {{player.motion.position.x, player.motion.position.y, config.groundHeight + radius},
                 {player.motion.position.x, player.motion.position.y,
                  config.groundHeight + player.capsuleHeight - radius}, radius},
                {{proposed.velocity.x, proposed.velocity.y, 0.0}, player.inverseMass},
                {static_cast<std::uint32_t>(1U << player.teamId), 0xFFFFFFFFU}
            });
        }

        // When explicitly enabled, carry the ball from the owner's current
        // player-local anchor to the anchor implied by this step's proposed
        // player motion. This is a kinematic follow constraint, not a physical
        // dribble/foot animation model. A successful Kick/Pass below overrides it.
        if (config.ballCarryAnchor && result.state.possession.playerId) {
            const auto owner = std::find_if(result.state.players.begin(), result.state.players.end(),
                [&](const MatchPlayerState& player) {
                    return player.id == *result.state.possession.playerId;
                });
            const auto ownerIndex = static_cast<std::size_t>(
                std::distance(result.state.players.begin(), owner));
            const Vec3 startAnchor = computeBallCarryAnchor(
                owner->motion, config.ballCarryAnchor->localOffset,
                config.groundHeight, result.state.ball.sphere.radius);
            const Vec3 endAnchor = computeBallCarryAnchor(
                proposedMotion[ownerIndex], config.ballCarryAnchor->localOffset,
                config.groundHeight, result.state.ball.sphere.radius);
            result.state.ball.sphere.center = startAnchor;
            result.state.ball.velocity = {
                (endAnchor.x - startAnchor.x) / config.fixedStepSeconds,
                (endAnchor.y - startAnchor.y) / config.fixedStepSeconds,
                (endAnchor.z - startAnchor.z) / config.fixedStepSeconds
            };
            if (!result.state.ball.velocity.isFinite()) {
                throw std::overflow_error("ball carry anchor velocity overflowed");
            }
        }

        bool releaseRequestedThisStep = false;
        std::optional<BallFootActionInput> pendingMovingFootAction;
        std::size_t pendingMovingFootPlayerIndex = 0U;
        if (!ballActionConsumed) {
            const auto actionCommand = std::find_if(commandByPlayer.begin(), commandByPlayer.end(),
                [](const auto& entry) { return entry.second.ballAction.has_value(); });
            if (actionCommand != commandByPlayer.end()) {
                ballActionConsumed = true;
                const auto playerIt = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [&](const MatchPlayerState& player) { return player.id == actionCommand->first; });
                const auto playerIndex = static_cast<std::size_t>(
                    std::distance(result.state.players.begin(), playerIt));
                if (config.ballFootProxy) {
                    pendingMovingFootAction = *actionCommand->second.ballAction;
                    pendingMovingFootPlayerIndex = playerIndex;
                } else {
                    BallFootActionInput actionInput = *actionCommand->second.ballAction;
                    actionInput.action.ball = {
                        result.state.ball.sphere.center, result.state.ball.velocity
                    };
                    actionInput.action.playerVelocity = {
                        proposedMotion[playerIndex].velocity.x,
                        proposedMotion[playerIndex].velocity.y, 0.0
                    };
                    actionInput.ballRadius = result.state.ball.sphere.radius;
                    const BallFootActionResult action = applyBallFootAction(actionInput);
                    result.ballActionEvents.push_back(action);
                    if (action.contact && action.action.applied) {
                        result.state.ball.sphere.center = action.action.ball.position;
                        result.state.ball.velocity = action.action.ball.velocity;
                        releaseRequestedThisStep =
                            action.action.type == BallActionType::Kick ||
                            action.action.type == BallActionType::Pass;
                    }
                }
            }
        }

        worldInput.durationSeconds = config.fixedStepSeconds;
        worldInput.ball = result.state.ball.sphere;
        worldInput.ballBody = {result.state.ball.velocity, result.state.ball.inverseMass};
        worldInput.players.assign(worldPlayers.begin(), worldPlayers.end());
        worldInput.restitution = worldRestitution;
        worldInput.frictionCoefficient = worldFrictionCoefficient;
        worldInput.maxContactIterations = config.maxContactIterations;
        worldInput.ballId = result.state.ball.id;
        worldInput.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, config.groundHeight};
        // Preserve static ground support at rest. WorldStep does not yet model a
        // persistent resting-contact constraint; applying inward gravity on every
        // step can otherwise make an already-supported ball penetrate the plane.
        worldInput.ballAcceleration = ballIsRestingOnGround(
            result.state.ball, config.groundHeight)
            ? Vec3{}
            : Vec3{0.0, 0.0, -config.gravityAcceleration};

        if (!pendingMovingFootAction || !config.ballFootProxy) {
            stepWorld(worldInput, world);
            if (world.status != WorldStepStatus::Completed ||
                world.remainingSeconds != 0.0) {
                throw std::runtime_error("match fixed step exceeded its world contact budget");
            }
        } else {
            // One absolute fixed-step clock coordinates WorldStep contacts and the
            // moving-foot candidate. WorldStep is queried for at most its next
            // authoritative contact; after that response, every candidate is rebuilt
            // from the updated ball/player state before any further time is advanced.
            double elapsedInFixedStep = 0.0;
            std::size_t processedWorldContacts = 0U;
            bool movingFootActionResolved = false;
            BallFootActionResult reportedAction{};
            reportedAction.action.type = pendingMovingFootAction->action.type;
            reportedAction.action.ball = {
                worldInput.ball.center, worldInput.ballBody.velocity
            };

            world.status = WorldStepStatus::Completed;
            world.elapsedSeconds = 0.0;
            world.remainingSeconds = config.fixedStepSeconds;
            world.ball = worldInput.ball;
            world.ballBody = worldInput.ballBody;
            world.players = worldInput.players;
            world.events.clear();
            world.ballTrajectory.clear();

            const auto appendWorldPrefix = [&](const WorldStepResult& prefix,
                                               double absoluteOffset) {
                for (auto event : prefix.events) {
                    event.timeSeconds += absoluteOffset;
                    world.events.push_back(event);
                }
                for (auto segment : prefix.ballTrajectory) {
                    segment.startTimeSeconds += absoluteOffset;
                    world.ballTrajectory.push_back(segment);
                }
            };

            while (elapsedInFixedStep < config.fixedStepSeconds) {
                const double remainingSeconds =
                    config.fixedStepSeconds - elapsedInFixedStep;
                worldInput.durationSeconds = remainingSeconds;
                // Ask WorldStep for the next collision only. Contact response remains
                // authoritative there; MatchRuntime arbitrates that event against the
                // moving-foot TOI on the same remaining-time interval.
                worldInput.maxContactIterations = 1U;
                worldInput.stopAfterFirstContact = true;
                WorldStepResult next{};
                stepWorld(worldInput, next);
                if (next.status == WorldStepStatus::UncertainCCD) {
                    throw std::runtime_error(
                        "match fixed step encountered uncertain CCD in unified event scheduler");
                }
                if (next.status == WorldStepStatus::ContactIterationLimitReached &&
                    next.events.empty()) {
                    throw std::runtime_error(
                        "WorldStep exhausted its one-event query without returning the event");
                }

                const bool hasWorldEvent = !next.events.empty();
                const double nextWorldEventTime = hasWorldEvent
                    ? next.events.front().timeSeconds : remainingSeconds;

                std::optional<double> earliestFootTime;
                std::optional<SweptBallFootActionResult> earliestFootAction;
                const std::size_t playerIndex = pendingMovingFootPlayerIndex;
                if (!movingFootActionResolved) {
                    const auto& ownerBody = worldInput.players[playerIndex];
                    const double headingAlpha = std::clamp(
                        elapsedInFixedStep / config.fixedStepSeconds, 0.0, 1.0);
                    const double initialHeading =
                        result.state.players[playerIndex].motion.headingRadians;
                    const double currentHeading = initialHeading +
                        (proposedMotion[playerIndex].headingRadians - initialHeading) *
                            headingAlpha;
                    PlayerMotionState ownerStartMotion{};
                    ownerStartMotion.position = {
                        ownerBody.capsule.segmentStart.x,
                        ownerBody.capsule.segmentStart.y
                    };
                    ownerStartMotion.velocity = {
                        ownerBody.body.velocity.x,
                        ownerBody.body.velocity.y
                    };
                    ownerStartMotion.headingRadians = currentHeading;

                    PlayerMotionState ownerEndMotion = ownerStartMotion;
                    ownerEndMotion.position = {
                        ownerStartMotion.position.x +
                            ownerStartMotion.velocity.x * remainingSeconds,
                        ownerStartMotion.position.y +
                            ownerStartMotion.velocity.y * remainingSeconds
                    };
                    ownerEndMotion.headingRadians =
                        proposedMotion[playerIndex].headingRadians;
                    const CapsuleCollider proxyStart = computeBallFootProxy(
                        ownerStartMotion, *config.ballFootProxy, config.groundHeight);
                    const CapsuleCollider proxyEnd = computeBallFootProxy(
                        ownerEndMotion, *config.ballFootProxy, config.groundHeight);
                    const Vec3 proxyDisplacement{
                        proxyEnd.segmentStart.x - proxyStart.segmentStart.x,
                        proxyEnd.segmentStart.y - proxyStart.segmentStart.y,
                        proxyEnd.segmentStart.z - proxyStart.segmentStart.z
                    };
                    const Vec3 proxyVelocity{
                        proxyDisplacement.x / remainingSeconds,
                        proxyDisplacement.y / remainingSeconds,
                        proxyDisplacement.z / remainingSeconds
                    };
                    if (!proxyVelocity.isFinite()) {
                        throw std::overflow_error(
                            "moving foot proxy velocity overflowed in unified event scheduler");
                    }

                    for (const auto& segment : next.ballTrajectory) {
                        if (segment.durationSeconds <= 0.0) continue;
                        const Vec3 segmentFootOffset{
                            proxyVelocity.x * segment.startTimeSeconds,
                            proxyVelocity.y * segment.startTimeSeconds,
                            proxyVelocity.z * segment.startTimeSeconds
                        };
                        SweptBallFootActionInput sweptInput{};
                        sweptInput.action = pendingMovingFootAction->action;
                        sweptInput.action.ball = {
                            segment.start.position, segment.start.velocity
                        };
                        sweptInput.action.playerVelocity = {
                            ownerBody.body.velocity.x,
                            ownerBody.body.velocity.y,
                            ownerBody.body.velocity.z
                        };
                        sweptInput.startPosition = segment.start.position;
                        sweptInput.endPosition = segment.end.position;
                        sweptInput.foot = translateCapsule(
                            proxyStart, segmentFootOffset);
                        sweptInput.ballRadius = worldInput.ball.radius;
                        sweptInput.footDisplacement = {
                            proxyVelocity.x * segment.durationSeconds,
                            proxyVelocity.y * segment.durationSeconds,
                            proxyVelocity.z * segment.durationSeconds
                        };
                        sweptInput.ballAcceleration = segment.acceleration;
                        const bool acceleratedSegment =
                            segment.acceleration.x != 0.0 ||
                            segment.acceleration.y != 0.0 ||
                            segment.acceleration.z != 0.0;
                        sweptInput.durationSeconds = acceleratedSegment
                            ? segment.durationSeconds : 0.0;
                        auto candidate = applySweptBallFootAction(sweptInput);
                        if (!candidate.hit) continue;
                        if (candidate.hit->timeFraction == 0.0) {
                            const BallMotionState impactBallState =
                                integrateConstantAcceleration(
                                    segment.start, segment.acceleration, 0.0);
                            const Vec3 relativeVelocity{
                                impactBallState.velocity.x - proxyVelocity.x,
                                impactBallState.velocity.y - proxyVelocity.y,
                                impactBallState.velocity.z - proxyVelocity.z
                            };
                            const Vec3& normal = candidate.hit->contact.normal;
                            const double normalSpeed =
                                relativeVelocity.x * normal.x +
                                relativeVelocity.y * normal.y +
                                relativeVelocity.z * normal.z;
                            // A zero-time overlap is actionable only while closing.
                            // In particular, a WorldStep-first tie may leave the ball
                            // touching the proxy but already separating after response.
                            if (normalSpeed >= 0.0) continue;
                        }
                        const double impactTime = segment.startTimeSeconds +
                            candidate.hit->timeFraction * segment.durationSeconds;
                        if (!earliestFootTime || impactTime < *earliestFootTime) {
                            earliestFootTime = impactTime;
                            earliestFootAction = std::move(candidate);
                        }
                    }
                }

                const double tieTolerance =
                    64.0 * std::numeric_limits<double>::epsilon() *
                    std::max({1.0, config.fixedStepSeconds,
                              std::abs(nextWorldEventTime),
                              earliestFootTime ? std::abs(*earliestFootTime) : 0.0});
                const bool footWins = earliestFootTime && earliestFootAction &&
                    (!hasWorldEvent ||
                     *earliestFootTime < nextWorldEventTime - tieTolerance);

                if (footWins) {
                    const double impactAdvance = *earliestFootTime;
                    WorldStepResult prefix{};
                    if (impactAdvance > 0.0) {
                        WorldStepInput prefixInput = worldInput;
                        prefixInput.durationSeconds = impactAdvance;
                        prefixInput.maxContactIterations = 1U;
                        prefixInput.stopAfterFirstContact = false;
                        stepWorld(prefixInput, prefix);
                        if (prefix.status != WorldStepStatus::Completed ||
                            prefix.remainingSeconds != 0.0 ||
                            !prefix.events.empty()) {
                            throw std::runtime_error(
                                "moving-foot event prefix disagreed with the earlier WorldStep candidate");
                        }
                    } else {
                        prefix.status = WorldStepStatus::Completed;
                        prefix.elapsedSeconds = 0.0;
                        prefix.remainingSeconds = 0.0;
                        prefix.ball = worldInput.ball;
                        prefix.ballBody = worldInput.ballBody;
                        prefix.players = worldInput.players;
                    }
                    appendWorldPrefix(prefix, elapsedInFixedStep);
                    elapsedInFixedStep += impactAdvance;
                    worldInput.ball = prefix.ball;
                    worldInput.ballBody = prefix.ballBody;
                    worldInput.players = std::move(prefix.players);

                    BallActionInput impactInput = pendingMovingFootAction->action;
                    impactInput.ball = {
                        worldInput.ball.center, worldInput.ballBody.velocity
                    };
                    impactInput.playerVelocity = {
                        worldInput.players[playerIndex].body.velocity.x,
                        worldInput.players[playerIndex].body.velocity.y,
                        worldInput.players[playerIndex].body.velocity.z
                    };
                    reportedAction.contact = earliestFootAction->hit->contact;
                    reportedAction.action = applyBallAction(impactInput);
                    movingFootActionResolved = true;
                    if (reportedAction.action.applied) {
                        releaseRequestedThisStep =
                            reportedAction.action.type == BallActionType::Kick ||
                            reportedAction.action.type == BallActionType::Pass;
                        worldInput.ball.center = reportedAction.action.ball.position;
                        worldInput.ballBody.velocity =
                            reportedAction.action.ball.velocity;
                    }
                    // Re-enter the same scheduler at the exact impact time. The
                    // action is consumed once; WorldStep recomputes all later contacts
                    // from the post-action ball state and current player velocities.
                    continue;
                }

                appendWorldPrefix(next, elapsedInFixedStep);
                if (next.events.size() > 1U) {
                    throw std::runtime_error(
                        "single-event WorldStep query returned more than one contact");
                }
                if (!next.events.empty()) {
                    if (processedWorldContacts >= config.maxContactIterations) {
                        throw std::runtime_error(
                            "match fixed step exceeded its shared world contact budget");
                    }
                    processedWorldContacts += next.events.size();
                }
                elapsedInFixedStep += next.elapsedSeconds;
                worldInput.ball = next.ball;
                worldInput.ballBody = next.ballBody;
                worldInput.players = std::move(next.players);

                if (next.status == WorldStepStatus::Completed) {
                    if (next.remainingSeconds != 0.0) {
                        throw std::runtime_error(
                            "WorldStep completed an inconsistent unified scheduler interval");
                    }
                    elapsedInFixedStep = config.fixedStepSeconds;
                    break;
                }
                if (next.status != WorldStepStatus::ContactIterationLimitReached ||
                    next.events.empty() || next.remainingSeconds <= 0.0) {
                    throw std::runtime_error(
                        "WorldStep returned an invalid continuation for unified event scheduling");
                }
                if (elapsedInFixedStep > config.fixedStepSeconds) {
                    throw std::runtime_error(
                        "unified event scheduler advanced beyond the fixed-step boundary");
                }
            }

            if (!movingFootActionResolved) {
                reportedAction.action.ball = {
                    worldInput.ball.center, worldInput.ballBody.velocity
                };
            }
            result.ballActionEvents.push_back(reportedAction);
            world.status = WorldStepStatus::Completed;
            world.elapsedSeconds = config.fixedStepSeconds;
            world.remainingSeconds = 0.0;
            world.ball = worldInput.ball;
            world.ballBody = worldInput.ballBody;
            world.players = std::move(worldInput.players);
        }

        const double stepStartTime = result.state.timeSeconds;
        result.state.ball.sphere = world.ball;
        result.state.ball.velocity = world.ballBody.velocity;
        for (std::size_t i = 0; i < result.state.players.size(); ++i) {
            auto& player = result.state.players[i];
            player.motion.position = {
                world.players[i].capsule.segmentStart.x,
                world.players[i].capsule.segmentStart.y
            };
            player.motion.velocity = {
                world.players[i].body.velocity.x,
                world.players[i].body.velocity.y
            };
            player.motion.headingRadians = proposedMotion[i].headingRadians;
        }
        for (auto event : world.events) {
            event.timeSeconds += stepStartTime;
            result.contactEvents.push_back(event);
        }
        for (const auto& segment : world.ballTrajectory) {
            for (const auto& goal : config.goals) {
                const auto crossing = detectGoalCrossing(segment, result.state.ball.sphere.radius, goal);
                if (!crossing) continue;
                const double eventTime = stepStartTime + segment.startTimeSeconds +
                    crossing->timeFraction * segment.durationSeconds;
                const bool duplicateBoundaryEvent = std::any_of(
                    result.goalCrossings.begin(), result.goalCrossings.end(),
                    [&](const MatchGoalCrossingEvent& existing) {
                        return existing.crossing.goalId == crossing->goalId &&
                               existing.timeSeconds == eventTime;
                    });
                if (!duplicateBoundaryEvent) {
                    result.goalCrossings.push_back({eventTime, *crossing});
                }
            }
            auto matchSegment = segment;
            matchSegment.startTimeSeconds += stepStartTime;
            result.ballTrajectory.push_back(matchSegment);
        }

        for (const auto& player : result.state.players) {
            controlPlayers.push_back({
                player.id,
                {player.motion.position.x, player.motion.position.y, config.groundHeight},
                {player.motion.velocity.x, player.motion.velocity.y, 0.0}
            });
        }
        // Reuse controlPlayers directly: the non-owning overload avoids copying
        // its 22 entries into a temporary BallPossessionInput every fixed substep.
        // Trap uses velocity retention; keep the explicit possession config mass.
        // Do not derive mass by reciprocating inverseMass: tiny valid inverse masses
        // can overflow even though the Trap response does not use mass.
        const auto possession = updateBallPossession(
            result.state.possession,
            result.state.ball.sphere.center,
            result.state.ball.velocity,
            controlPlayers,
            config.possession,
            result.state.timeSeconds + config.fixedStepSeconds,
            releaseRequestedThisStep);
        result.state.possession = possession.state;
        result.state.ball.velocity = possession.ballVelocity;
        if (possession.event != PossessionEventType::None) {
            result.possessionEvents.push_back(possession);
        }

        const double nextTimeSeconds = result.state.timeSeconds + config.fixedStepSeconds;
        if (!std::isfinite(nextTimeSeconds) || nextTimeSeconds <= result.state.timeSeconds) {
            throw std::overflow_error("match clock cannot advance by one fixed step");
        }
        result.state.timeSeconds = nextTimeSeconds;
        remainingAccumulatorSeconds -= fixedStep;
        if (remainingAccumulatorSeconds < 0.0L) {
            if (remainingAccumulatorSeconds >= -stepTolerance) {
                remainingAccumulatorSeconds = 0.0L;
            } else {
                throw std::overflow_error("match accumulator remainder became negative");
            }
        }
        ++result.substepsExecuted;
    }

    result.state.accumulatedSeconds = static_cast<double>(remainingAccumulatorSeconds);

    // Duplicate (goal, time) events are removed above, so this total key order
    // does not require stable_sort's temporary allocation.
    std::sort(result.goalCrossings.begin(), result.goalCrossings.end(),
        [](const MatchGoalCrossingEvent& lhs, const MatchGoalCrossingEvent& rhs) {
            if (lhs.timeSeconds != rhs.timeSeconds) return lhs.timeSeconds < rhs.timeSeconds;
            return lhs.crossing.goalId < rhs.crossing.goalId;
        });
    return result;
}

}  // namespace footballsim