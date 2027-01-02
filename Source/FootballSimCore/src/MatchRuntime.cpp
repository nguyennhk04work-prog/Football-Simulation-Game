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
    result.state.accumulatedSeconds += elapsedSeconds;
    if (!std::isfinite(result.state.accumulatedSeconds)) {
        throw std::overflow_error("match time accumulator overflowed");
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
    while (result.state.accumulatedSeconds >= config.fixedStepSeconds &&
           result.substepsExecuted < config.maxSubstepsPerAdvance) {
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

        stepWorld(worldInput, world);
        if (world.status != WorldStepStatus::Completed ||
            world.remainingSeconds != 0.0) {
            throw std::runtime_error("match fixed step exceeded its world contact budget");
        }

        if (pendingMovingFootAction && config.ballFootProxy) {
            const std::size_t playerIndex = pendingMovingFootPlayerIndex;
            const auto& owner = result.state.players[playerIndex];
            const CapsuleCollider proxyStart = computeBallFootProxy(
                owner.motion, *config.ballFootProxy, config.groundHeight);
            PlayerMotionState proxyEndMotion = proposedMotion[playerIndex];
            // WorldStep translates player capsules using the proposed velocity.
            // Match that authoritative path while using the proposed heading for
            // the end of the yaw-driven local-offset sweep.
            proxyEndMotion.position = {
                owner.motion.position.x +
                    proposedMotion[playerIndex].velocity.x * config.fixedStepSeconds,
                owner.motion.position.y +
                    proposedMotion[playerIndex].velocity.y * config.fixedStepSeconds
            };
            const CapsuleCollider proxyEnd = computeBallFootProxy(
                proxyEndMotion, *config.ballFootProxy, config.groundHeight);
            const Vec3 proxyDisplacement{
                proxyEnd.segmentStart.x - proxyStart.segmentStart.x,
                proxyEnd.segmentStart.y - proxyStart.segmentStart.y,
                proxyEnd.segmentStart.z - proxyStart.segmentStart.z
            };
            const Vec3 proxyVelocity{
                proxyDisplacement.x / config.fixedStepSeconds,
                proxyDisplacement.y / config.fixedStepSeconds,
                proxyDisplacement.z / config.fixedStepSeconds
            };
            if (!proxyVelocity.isFinite()) {
                throw std::overflow_error("moving foot proxy velocity overflowed");
            }

            std::optional<double> earliestFootTime;
            std::optional<SweptBallFootActionResult> earliestFootAction;
            for (const auto& segment : world.ballTrajectory) {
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
                    proposedMotion[playerIndex].velocity.x,
                    proposedMotion[playerIndex].velocity.y, 0.0
                };
                sweptInput.startPosition = segment.start.position;
                sweptInput.endPosition = segment.end.position;
                sweptInput.foot = translateCapsule(proxyStart, segmentFootOffset);
                sweptInput.ballRadius = result.state.ball.sphere.radius;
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
                const double impactTime = segment.startTimeSeconds +
                    candidate.hit->timeFraction * segment.durationSeconds;
                if (!earliestFootTime || impactTime < *earliestFootTime) {
                    earliestFootTime = impactTime;
                    earliestFootAction = std::move(candidate);
                }
            }

            BallFootActionResult reportedAction{};
            reportedAction.action.type = pendingMovingFootAction->action.type;
            reportedAction.action.ball = {world.ball.center, world.ballBody.velocity};
            if (earliestFootTime && earliestFootAction) {
                // WorldStep may have changed this player's velocity before the
                // candidate contact. The current proxy sweep is linear over the
                // fixed step, so conservatively defer if that happened earlier.
                const bool ownerPathChangedBeforeImpact = std::any_of(
                    world.events.begin(), world.events.end(),
                    [&](const WorldContactEvent& event) {
                        return event.target == WorldContactTarget::Player &&
                               event.playerId == owner.id &&
                               event.timeSeconds < *earliestFootTime;
                    });
                if (!ownerPathChangedBeforeImpact) {
                    const double impactTime = *earliestFootTime;
                    WorldStepResult prefix{};
                    if (impactTime > 0.0) {
                        WorldStepInput prefixInput = worldInput;
                        prefixInput.durationSeconds = impactTime;
                        stepWorld(prefixInput, prefix);
                        if (prefix.status != WorldStepStatus::Completed ||
                            prefix.remainingSeconds != 0.0) {
                            throw std::runtime_error(
                                "moving foot action prefix exceeded its world contact budget");
                        }
                    } else {
                        prefix.status = WorldStepStatus::Completed;
                        prefix.elapsedSeconds = 0.0;
                        prefix.remainingSeconds = 0.0;
                        prefix.ball = worldInput.ball;
                        prefix.ballBody = worldInput.ballBody;
                        prefix.players = worldInput.players;
                    }

                    BallFootActionResult action{};
                    action.contact = earliestFootAction->hit->contact;
                    BallActionInput impactInput = pendingMovingFootAction->action;
                    impactInput.ball = {prefix.ball.center, prefix.ballBody.velocity};
                    impactInput.playerVelocity = {
                        prefix.players[playerIndex].body.velocity.x,
                        prefix.players[playerIndex].body.velocity.y,
                        prefix.players[playerIndex].body.velocity.z
                    };
                    action.action = applyBallAction(impactInput);
                    reportedAction = action;
                    if (action.action.applied) {
                        releaseRequestedThisStep =
                            action.action.type == BallActionType::Kick ||
                            action.action.type == BallActionType::Pass;
                        if (impactTime < config.fixedStepSeconds) {
                            WorldStepInput suffixInput = worldInput;
                            suffixInput.durationSeconds =
                                config.fixedStepSeconds - impactTime;
                            suffixInput.ball = prefix.ball;
                            suffixInput.ballBody = prefix.ballBody;
                            suffixInput.ballBody.velocity = action.action.ball.velocity;
                            suffixInput.players = prefix.players;
                            WorldStepResult suffix{};
                            stepWorld(suffixInput, suffix);
                            if (suffix.status != WorldStepStatus::Completed ||
                                suffix.remainingSeconds != 0.0) {
                                throw std::runtime_error(
                                    "moving foot action suffix exceeded its world contact budget");
                            }
                            for (auto event : suffix.events) {
                                event.timeSeconds += impactTime;
                                prefix.events.push_back(event);
                            }
                            for (auto segment : suffix.ballTrajectory) {
                                segment.startTimeSeconds += impactTime;
                                prefix.ballTrajectory.push_back(segment);
                            }
                            prefix.ball = suffix.ball;
                            prefix.ballBody = suffix.ballBody;
                            prefix.players = std::move(suffix.players);
                            prefix.elapsedSeconds += suffix.elapsedSeconds;
                            prefix.remainingSeconds = suffix.remainingSeconds;
                            prefix.status = suffix.status;
                        }
                        world = std::move(prefix);
                    }
                }
            }
            result.ballActionEvents.push_back(reportedAction);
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
        result.state.accumulatedSeconds -= config.fixedStepSeconds;
        ++result.substepsExecuted;
    }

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
