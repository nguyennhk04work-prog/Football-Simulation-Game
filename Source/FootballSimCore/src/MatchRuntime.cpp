#include "FootballSimCore/MatchRuntime.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <map>
#include <set>
#include <stdexcept>
#include <string>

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
        !std::isfinite(config.dribbling.forwardOffset) || config.dribbling.forwardOffset < 0.0 ||
        !std::isfinite(config.dribbling.lateralOffset) ||
        !std::isfinite(config.dribbling.touchIntervalSeconds) || config.dribbling.touchIntervalSeconds <= 0.0 ||
        !std::isfinite(config.dribbling.maxControlDistance) || config.dribbling.maxControlDistance <= 0.0 ||
        !std::isfinite(config.dribbling.maxCarrySpeed) || config.dribbling.maxCarrySpeed <= 0.0 ||
        !std::isfinite(config.possession.acquisitionRadius) || config.possession.acquisitionRadius <= 0.0 ||
        !std::isfinite(config.possession.retentionRadius) ||
        config.possession.retentionRadius < config.possession.acquisitionRadius ||
        !std::isfinite(config.possession.maxRelativeSpeed) || config.possession.maxRelativeSpeed < 0.0 ||
        !std::isfinite(config.possession.firstTouchVelocityRetention) ||
        config.possession.firstTouchVelocityRetention < 0.0 ||
        config.possession.firstTouchVelocityRetention > 1.0 ||
        !std::isfinite(config.possession.ballMass) || config.possession.ballMass <= 0.0 ||
        !std::isfinite(config.minimumInterceptionSpeed) || config.minimumInterceptionSpeed < 0.0 ||
        !std::isfinite(config.halfDurationSeconds) || config.halfDurationSeconds <= 0.0 ||
        !std::isfinite(config.fullTimeSeconds) || config.fullTimeSeconds <= config.halfDurationSeconds ||
        !std::isfinite(config.pitchHalfLength) || config.pitchHalfLength <= 5.0 ||
        !std::isfinite(config.pitchHalfWidth) || config.pitchHalfWidth <= 5.0 ||
        !std::isfinite(config.automaticYellowCardRelativeSpeed) ||
        config.automaticYellowCardRelativeSpeed <= 0.0 ||
        !std::isfinite(config.advantageMinimumForwardSpeed) || config.advantageMinimumForwardSpeed < 0.0 ||
        (config.attackDirection[0] != -1 && config.attackDirection[0] != 1) ||
        (config.attackDirection[1] != -1 && config.attackDirection[1] != 1) ||
        config.attackDirection[0] == config.attackDirection[1]) {
        throw std::invalid_argument("match runtime configuration is invalid");
    }
    const auto& tackle = config.tackling;
    if (!std::isfinite(tackle.standingReach) || tackle.standingReach <= 0.0 ||
        !std::isfinite(tackle.slidingReach) || tackle.slidingReach < tackle.standingReach ||
        !std::isfinite(tackle.maxFacingAngleRadians) || tackle.maxFacingAngleRadians <= 0.0 ||
        tackle.maxFacingAngleRadians > 1.5707963267948966 ||
        !std::isfinite(tackle.maxOwnerBallDistance) || tackle.maxOwnerBallDistance <= 0.0 ||
        !std::isfinite(tackle.foulRelativeSpeed) || tackle.foulRelativeSpeed <= 0.0 ||
        !std::isfinite(tackle.minSkillAdvantage) ||
        !std::isfinite(tackle.approachBonusScale) || tackle.approachBonusScale < 0.0 ||
        !std::isfinite(tackle.ballImpulseSpeed) || tackle.ballImpulseSpeed <= 0.0) {
        throw std::invalid_argument("tackling configuration is invalid");
    }
    for (const auto& goal : config.goals) {
        if (goal.defendingTeamId > 1U || !std::isfinite(goal.planeX) ||
            (goal.crossingDirection != -1 && goal.crossingDirection != 1) ||
            !std::isfinite(goal.halfWidth) || goal.halfWidth <= 0.0 ||
            !std::isfinite(goal.crossbarHeight) || goal.crossbarHeight <= config.groundHeight ||
            (goal.goalkeeperId != 0U &&
             (!std::isfinite(goal.goalkeeper.standingReach) || goal.goalkeeper.standingReach <= 0.0 ||
              !std::isfinite(goal.goalkeeper.diveReach) || goal.goalkeeper.diveReach < goal.goalkeeper.standingReach ||
              !std::isfinite(goal.goalkeeper.catchRadius) || goal.goalkeeper.catchRadius <= 0.0 ||
              !std::isfinite(goal.goalkeeper.maxCatchSpeed) || goal.goalkeeper.maxCatchSpeed <= 0.0 ||
              !std::isfinite(goal.goalkeeper.reactionTimeSeconds) || goal.goalkeeper.reactionTimeSeconds < 0.0 ||
              !std::isfinite(goal.goalkeeper.parrySpeed) || goal.goalkeeper.parrySpeed <= 0.0))) {
            throw std::invalid_argument("goal mouth configuration is invalid");
        }
    }
}

void validateState(const MatchState& state) {
    if (!std::isfinite(state.timeSeconds) || state.timeSeconds < 0.0 ||
        !std::isfinite(state.accumulatedSeconds) || state.accumulatedSeconds < 0.0) {
        throw std::invalid_argument("match clock state is invalid");
    }
    if (state.players.size() != 22U) {
        throw std::invalid_argument("match runtime requires exactly 22 players");
    }
    if (state.ball.id == 0U || !state.ball.sphere.center.isFinite() ||
        !std::isfinite(state.ball.sphere.radius) || state.ball.sphere.radius <= 0.0 ||
        !state.ball.velocity.isFinite() || !std::isfinite(state.ball.inverseMass) ||
        state.ball.inverseMass <= 0.0) {
        throw std::invalid_argument("match ball state is invalid");
    }

    std::set<std::uint64_t> ids;
    std::size_t teamCounts[2]{};
    for (const auto& player : state.players) {
        if (player.id == 0U || player.id == state.ball.id || !ids.insert(player.id).second ||
            player.teamId > 1U) {
            throw std::invalid_argument("match player identity or team assignment is invalid");
        }
        ++teamCounts[player.teamId];
        if (!player.motion.position.isFinite() || !player.motion.velocity.isFinite() ||
            !std::isfinite(player.motion.headingRadians) ||
            !std::isfinite(player.capsuleRadius) || player.capsuleRadius <= 0.0 ||
            !std::isfinite(player.capsuleHeight) ||
            player.capsuleHeight < 2.0 * player.capsuleRadius ||
            !std::isfinite(player.inverseMass) || player.inverseMass < 0.0 ||
            player.yellowCards > 2U || (player.sentOff && player.yellowCards < 2U)) {
            throw std::invalid_argument("match player physical state is invalid");
        }
        (void)PlayerMotionSimulator(player.movement);
    }
    if (!std::isfinite(state.dribbling.secondsSinceLastTouch) || state.dribbling.secondsSinceLastTouch < 0.0 ||
        (state.dribbling.playerId &&
         (!ids.contains(*state.dribbling.playerId) || state.possession.playerId != state.dribbling.playerId))) {
        throw std::invalid_argument("dribbling owner or timer is invalid");
    }
    if (state.lastTouchPlayerId && !ids.contains(*state.lastTouchPlayerId)) {
        throw std::invalid_argument("last-touch player is not in the match roster");
    }
    if ((state.firstHalfKickoffTeamId && *state.firstHalfKickoffTeamId > 1U) ||
        (state.pendingRestart && (state.pendingRestart->awardedTeamId > 1U || !state.pendingRestart->position.isFinite() || !std::isfinite(state.pendingRestart->timeSeconds) || state.pendingRestart->timeSeconds < 0.0))) {
        throw std::invalid_argument("pending restart state is invalid");
    }
    if (state.possession.playerId && !ids.contains(*state.possession.playerId)) {
        throw std::invalid_argument("possession owner is not in the match roster");
    }
    if (teamCounts[0] != 11U || teamCounts[1] != 11U) {
        throw std::invalid_argument("match runtime requires 11 players on each of two teams");
    }
}

}  // namespace

MatchAdvanceResult advanceMatch(
    const MatchState& initialState,
    const double elapsedSeconds,
    const std::vector<MatchPlayerCommand>& commands,
    const MatchRuntimeConfig& config) {
    validateConfig(config);
    validateState(initialState);
    if (!std::isfinite(elapsedSeconds) || elapsedSeconds < 0.0) {
        throw std::invalid_argument("elapsedSeconds must be finite and non-negative");
    }

    if (initialState.pendingRestart || initialState.period == MatchPeriod::HalfTime || initialState.period == MatchPeriod::FullTime) {
        MatchAdvanceResult stopped{}; stopped.state = initialState; return stopped;
    }

    std::map<std::uint64_t, MatchPlayerCommand> commandByPlayer;
    for (const auto& command : commands) {
        const auto& movement = command.movement;
        if (!movement.requestedAcceleration.isFinite() ||
            (movement.desiredHeadingRadians &&
             !std::isfinite(*movement.desiredHeadingRadians)) ||
            !std::isfinite(movement.brakingIntensity) ||
            movement.brakingIntensity < 0.0 || movement.brakingIntensity > 1.0) {
            throw std::invalid_argument("player command contains invalid movement input");
        }
        if (command.tackleRequested && (command.tackleTargetPlayerId == 0U ||
            command.tackleTargetPlayerId == command.playerId ||
            !std::isfinite(command.tackleSkill) || command.tackleSkill < 0.0 || command.tackleSkill > 1.0 ||
            !std::isfinite(command.targetControl) || command.targetControl < 0.0 || command.targetControl > 1.0 ||
            (command.tackleType != TackleType::Standing && command.tackleType != TackleType::Sliding))) {
            throw std::invalid_argument("tackle command is invalid");
        }
        if (command.shotRequested && (!command.shotAimPoint.isFinite() ||
            !std::isfinite(command.shotSpeed) || command.shotSpeed <= 0.0 ||
            !std::isfinite(command.shotLoftAngleRadians) || command.shotLoftAngleRadians < 0.0 ||
            command.shotLoftAngleRadians >= 1.5707963267948966 ||
            !std::isfinite(command.shotYawErrorRadians))) {
            throw std::invalid_argument("shot command is invalid");
        }
        if (command.passRequested &&
            (command.receiverId == 0U || command.receiverId == command.playerId ||
             !std::isfinite(command.passSpeed) || command.passSpeed <= 0.0 ||
             !std::isfinite(command.loftAngleRadians) || command.loftAngleRadians < 0.0 ||
             command.loftAngleRadians >= 1.5707963267948966)) {
            throw std::invalid_argument("pass command is invalid");
        }
        if (!commandByPlayer.emplace(command.playerId, command).second) {
            throw std::invalid_argument("duplicate player command");
        }
    }
    for (const auto& [playerId, command] : commandByPlayer) {
        (void)command;
        const bool exists = std::any_of(initialState.players.begin(), initialState.players.end(),
            [playerId](const MatchPlayerState& player) { return player.id == playerId; });
        if (!exists) {
            throw std::invalid_argument("command references an unknown player");
        }
    }

    MatchAdvanceResult result{};
    result.state = initialState;
    result.state.accumulatedSeconds += elapsedSeconds;
    if (!std::isfinite(result.state.accumulatedSeconds)) {
        throw std::overflow_error("match time accumulator overflowed");
    }

    while (result.state.accumulatedSeconds >= config.fixedStepSeconds &&
           result.substepsExecuted < config.maxSubstepsPerAdvance &&
           (result.state.period == MatchPeriod::FirstHalf ||
            result.state.period == MatchPeriod::SecondHalf)) {
        std::vector<PlayerMotionState> proposedMotion;
        proposedMotion.reserve(result.state.players.size());
        std::vector<WorldPlayerBody> worldPlayers;
        worldPlayers.reserve(result.state.players.size());

        for (const auto& player : result.state.players) {
            const auto command = commandByPlayer.find(player.id);
            const MovementInput movement = command == commandByPlayer.end() || player.sentOff
                ? MovementInput{} : command->second.movement;
            const PlayerMotionSimulator simulator(player.movement);
            PlayerMotionState proposed = simulator.step(
                player.motion, movement, config.fixedStepSeconds);
            if (player.sentOff) {
                proposed.velocity = {};
                proposed.position = player.motion.position;
            }
            proposedMotion.push_back(proposed);

            const double radius = player.capsuleRadius;
            worldPlayers.push_back({
                player.id,
                {{player.motion.position.x, player.motion.position.y, config.groundHeight + radius},
                 {player.motion.position.x, player.motion.position.y,
                  config.groundHeight + player.capsuleHeight - radius}, radius},
                {{proposed.velocity.x, proposed.velocity.y, 0.0},
                 player.sentOff ? 0.0 : player.inverseMass},
                {static_cast<std::uint32_t>(1U << player.teamId), 0xFFFFFFFFU}
            });
        }

        WorldStepInput worldInput{};
        worldInput.durationSeconds = config.fixedStepSeconds;
        worldInput.ball = result.state.ball.sphere;
        worldInput.ballBody = {result.state.ball.velocity, result.state.ball.inverseMass};
        worldInput.players = std::move(worldPlayers);
        worldInput.restitution = config.restitution;
        worldInput.frictionCoefficient = config.frictionCoefficient;
        worldInput.maxContactIterations = config.maxContactIterations;
        worldInput.ballId = result.state.ball.id;
        worldInput.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, config.groundHeight};
        worldInput.ballAcceleration = {0.0, 0.0, -config.gravityAcceleration};

        const Vec3 previousBallPosition = result.state.ball.sphere.center;
        const WorldStepResult world = stepWorld(worldInput);
        if (world.status != WorldStepStatus::Completed ||
            world.remainingSeconds != 0.0) {
            throw std::runtime_error("match fixed step failed: status=" +
                std::to_string(static_cast<int>(world.status)) +
                ", matchTime=" + std::to_string(result.state.timeSeconds) +
                ", elapsed=" + std::to_string(world.elapsedSeconds) +
                ", remaining=" + std::to_string(world.remainingSeconds) +
                ", contacts=" + std::to_string(world.events.size()) +
                ", ballZ=" + std::to_string(world.ball.center.z) +
                ", velocityZ=" + std::to_string(world.ballBody.velocity.z));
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

        bool tackleApplied = false;
        bool foulCalled = false;
        if (result.state.possession.playerId) {
            const auto ownerId = *result.state.possession.playerId;
            for (const auto& [tacklerId, tackleCommand] : commandByPlayer) {
                if (!tackleCommand.tackleRequested || tackleCommand.tackleTargetPlayerId != ownerId) continue;
                const auto tackler = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [tacklerId](const MatchPlayerState& player) { return player.id == tacklerId; });
                const auto target = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [ownerId](const MatchPlayerState& player) { return player.id == ownerId; });
                if (tackler == result.state.players.end() || target == result.state.players.end() ||
                    tackler->teamId == target->teamId) {
                    throw std::invalid_argument("tackle must target the opposing possession owner");
                }
                // A dismissed player remains in the roster for identity and
                // match history, but cannot participate in a tackle.
                if (tackler->sentOff) continue;
                auto tackle = attemptBallTackle({
                    tackler->id, target->id, tackler->teamId, target->teamId,
                    tackleCommand.tackleType,
                    {tackler->motion.position.x, tackler->motion.position.y, config.groundHeight},
                    {target->motion.position.x, target->motion.position.y, config.groundHeight},
                    result.state.ball.sphere.center, result.state.ball.velocity,
                    {tackler->motion.velocity.x, tackler->motion.velocity.y, 0.0},
                    {target->motion.velocity.x, target->motion.velocity.y, 0.0},
                    tackler->motion.headingRadians, tackleCommand.tackleSkill,
                    tackleCommand.targetControl, 1.0 / result.state.ball.inverseMass,
                    config.tackling
                });
                result.tacklingEvents.push_back(tackle);
                if (tackle.foul) {
                    auto& offender = *std::find_if(result.state.players.begin(), result.state.players.end(),
                        [tacklerId](const MatchPlayerState& p) { return p.id == tacklerId; });
                    const bool caution = tackleCommand.tackleType == TackleType::Sliding ||
                        tackle.relativeSpeed >= config.automaticYellowCardRelativeSpeed;
                    bool red = false;
                    if (caution && !offender.sentOff) {
                        ++offender.yellowCards;
                        if (offender.yellowCards >= 2U) { offender.sentOff = true; red = true; }
                    }
                    const bool advantagePlayed = config.advantageEnabled &&
                        static_cast<double>(config.attackDirection[target->teamId]) *
                            target->motion.velocity.x >= config.advantageMinimumForwardSpeed;
                    const double foulTime = stepStartTime + config.fixedStepSeconds;
                    if (advantagePlayed) {
                        result.state.possession.playerId = target->id;
                    } else {
                        MatchRestart restart{};
                        restart.type = MatchRestartType::FreeKick;
                        restart.awardedTeamId = target->teamId;
                        restart.position = {target->motion.position.x, target->motion.position.y,
                            config.groundHeight + result.state.ball.sphere.radius};
                        restart.timeSeconds = foulTime;
                        restart.offenderPlayerId = offender.id;
                        result.state.pendingRestart = restart;
                        result.state.ball.sphere.center = restart.position;
                        result.state.ball.velocity = {};
                        result.state.possession.playerId.reset();
                        result.state.dribbling = {};
                        result.restartEvents.push_back({restart, result.state.lastTouchPlayerId});
                    }
                    result.foulEvents.push_back({foulTime, offender.id, target->id,
                        target->teamId, caution, red, advantagePlayed});
                    foulCalled = true;
                    tackleApplied = true;
                    break;
                }
                if (tackle.successful) {
                    result.state.ball.velocity = tackle.ball.velocity;
                    result.state.possession.playerId.reset();
                    result.state.dribbling = {};
                    result.state.lastTouchPlayerId = tackler->id;
                    tackleApplied = true;
                    // Resolve at most one successful tackle against the same
                    // possession owner in a fixed step. Further queued attempts
                    // must not apply duplicate impulses to an already-won ball.
                    break;
                }
            }
        }

        bool passApplied = false;
        if (!foulCalled && !tackleApplied && result.state.possession.playerId) {
            const auto passerCommand = commandByPlayer.find(*result.state.possession.playerId);
            if (passerCommand != commandByPlayer.end() && passerCommand->second.passRequested) {
                const auto passer = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [&result](const MatchPlayerState& player) {
                        return player.id == *result.state.possession.playerId;
                    });
                const auto receiver = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [&passerCommand](const MatchPlayerState& player) {
                        return player.id == passerCommand->second.receiverId;
                    });
                if (passer == result.state.players.end() || receiver == result.state.players.end() ||
                    passer->teamId != receiver->teamId) {
                    throw std::invalid_argument("passer must target a teammate in the match roster");
                }
                // Dismissed players remain in the roster, but neither they nor
                // dismissed teammates may participate in a live pass.
                if (passer->sentOff || receiver->sentOff) {
                    passApplied = true;
                } else {
                const int attackDirection = config.attackDirection[passer->teamId];
                std::vector<double> opponentProgress;
                opponentProgress.reserve(11U);
                for (const auto& defender : result.state.players) {
                    if (defender.teamId != receiver->teamId && !defender.sentOff) {
                        opponentProgress.push_back(
                            static_cast<double>(attackDirection) * defender.motion.position.x);
                    }
                }
                std::sort(opponentProgress.begin(), opponentProgress.end(), std::greater<double>());
                const double receiverProgress =
                    static_cast<double>(attackDirection) * receiver->motion.position.x;
                const double ballProgress =
                    static_cast<double>(attackDirection) * result.state.ball.sphere.center.x;
                const bool offsidePosition = opponentProgress.size() >= 2U &&
                    receiverProgress > 0.0 && receiverProgress > ballProgress + 1e-9 &&
                    receiverProgress > opponentProgress[1] + 1e-9;
                if (offsidePosition) {
                    MatchRestart restart{};
                    restart.type = MatchRestartType::FreeKick;
                    restart.awardedTeamId = static_cast<std::uint8_t>(1U - passer->teamId);
                    restart.position = {receiver->motion.position.x, receiver->motion.position.y,
                        config.groundHeight + result.state.ball.sphere.radius};
                    restart.timeSeconds = stepStartTime + config.fixedStepSeconds;
                    result.state.pendingRestart = restart;
                    result.state.ball.sphere.center = restart.position;
                    result.state.ball.velocity = {};
                    result.state.possession.playerId.reset();
                    result.state.dribbling = {};
                    result.restartEvents.push_back({restart, result.state.lastTouchPlayerId});
                    result.offsideEvents.push_back({restart.timeSeconds, passer->id, receiver->id,
                        restart.awardedTeamId, restart.position});
                    foulCalled = true;
                    passApplied = true;
                } else {
                const auto pass = applyBallPass({
                    passer->id, receiver->id, passerCommand->second.passType,
                    {passer->motion.position.x, passer->motion.position.y, config.groundHeight},
                    {receiver->motion.position.x, receiver->motion.position.y, config.groundHeight},
                    result.state.ball.sphere.center, result.state.ball.velocity,
                    {passer->motion.velocity.x, passer->motion.velocity.y, 0.0},
                    1.0 / result.state.ball.inverseMass, passerCommand->second.passSpeed,
                    passerCommand->second.loftAngleRadians
                });
                result.state.ball.velocity = pass.ball.velocity;
                result.state.possession.playerId.reset();
                result.state.dribbling = {};
                result.state.lastTouchPlayerId = passer->id;
                result.passingEvents.push_back(pass);
                passApplied = true;
                }
                }
            }
        }

        bool shotApplied = false;
        if (!foulCalled && !tackleApplied && !passApplied && result.state.possession.playerId) {
            const auto shooterCommand = commandByPlayer.find(*result.state.possession.playerId);
            if (shooterCommand != commandByPlayer.end() && shooterCommand->second.shotRequested) {
                const auto shooter = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [&result](const MatchPlayerState& player) {
                        return player.id == *result.state.possession.playerId;
                    });
                if (shooter == result.state.players.end()) {
                    throw std::invalid_argument("shot owner is not in the match roster");
                }
                // A sent-off player cannot release the ball with a shot.
                if (!shooter->sentOff) {
                const auto shot = applyBallShot({
                    shooter->id, shooterCommand->second.shotType, shooterCommand->second.shotAimPoint,
                    result.state.ball.sphere.center, result.state.ball.velocity,
                    {shooter->motion.velocity.x, shooter->motion.velocity.y, 0.0},
                    1.0 / result.state.ball.inverseMass, shooterCommand->second.shotSpeed,
                    shooterCommand->second.shotLoftAngleRadians, shooterCommand->second.shotYawErrorRadians
                });
                result.state.ball.velocity = shot.ball.velocity;
                result.state.possession.playerId.reset();
                result.state.dribbling = {};
                result.state.lastTouchPlayerId = shooter->id;
                result.shootingEvents.push_back(shot);
                shotApplied = true;
                }
            }
        }

        for (const auto& goal : config.goals) {
            const double startSide = (previousBallPosition.x - goal.planeX) * goal.crossingDirection;
            const double endSide = (result.state.ball.sphere.center.x - goal.planeX) * goal.crossingDirection;
            if (startSide < 0.0 && endSide >= 0.0) {
                const double denom = result.state.ball.sphere.center.x - previousBallPosition.x;
                if (std::abs(denom) > 1e-12) {
                    const double t = (goal.planeX - previousBallPosition.x) / denom;
                    const Vec3 crossing{
                        goal.planeX,
                        previousBallPosition.y + (result.state.ball.sphere.center.y - previousBallPosition.y) * t,
                        previousBallPosition.z + (result.state.ball.sphere.center.z - previousBallPosition.z) * t
                    };
                    const double usableHalfWidth = goal.halfWidth - result.state.ball.sphere.radius;
                    const double usableHeight = goal.crossbarHeight - result.state.ball.sphere.radius;
                    if (usableHalfWidth > 0.0 && std::abs(crossing.y) <= usableHalfWidth &&
                        crossing.z >= config.groundHeight + result.state.ball.sphere.radius &&
                        crossing.z <= usableHeight) {
                        bool saved = false;
                        if (goal.goalkeeperId != 0U) {
                            const auto keeper = std::find_if(result.state.players.begin(), result.state.players.end(),
                                [&goal](const MatchPlayerState& player) {
                                    return player.id == goal.goalkeeperId && player.teamId == goal.defendingTeamId;
                                });
                            if (keeper == result.state.players.end())
                                throw std::invalid_argument("goalkeeper must belong to defending team");
                            // A dismissed goalkeeper remains in the roster for history,
                            // but cannot make a save or claim the ball.
                            if (!keeper->sentOff) {
                                const auto save = resolveGoalkeeperSave({
                                    keeper->id, keeper->teamId,
                                    {goal.planeX - static_cast<double>(goal.crossingDirection) * 0.5,
                                     keeper->motion.position.y, config.groundHeight + 1.0},
                                    crossing, result.state.ball.velocity, 1.0 / result.state.ball.inverseMass,
                                    goal.crossingDirection, goal.goalkeeper
                                });
                                if (save.action != GoalkeeperAction::Missed) {
                                    saved = true;
                                    result.goalkeeperEvents.push_back({stepStartTime + config.fixedStepSeconds*t,
                                        keeper->id, keeper->teamId, save.action, crossing});
                                    result.state.ball.sphere.center = {
                                        goal.planeX - static_cast<double>(goal.crossingDirection) *
                                            (result.state.ball.sphere.radius + 0.02), crossing.y, crossing.z};
                                    result.state.ball.velocity = save.ballVelocity;
                                    result.state.lastTouchPlayerId = keeper->id;
                                    result.state.dribbling = {};
                                    if (save.action == GoalkeeperAction::Caught)
                                        result.state.possession.playerId = keeper->id;
                                    else result.state.possession.playerId.reset();
                                }
                            }
                        }
                        if (!saved) {
                            result.goalEvents.push_back({stepStartTime + config.fixedStepSeconds*t,
                                static_cast<std::uint8_t>(1U-goal.defendingTeamId),goal.defendingTeamId,crossing});
                            if (goal.defendingTeamId == 0U) ++result.state.score.team1;
                            else ++result.state.score.team0;

                            const double goalTime = stepStartTime + config.fixedStepSeconds * t;
                            const double matchEnd = result.state.period == MatchPeriod::FirstHalf
                                ? config.halfDurationSeconds : config.fullTimeSeconds;
                            if (stepStartTime + config.fixedStepSeconds + 1e-9 < matchEnd) {
                                MatchRestart kickoff{};
                                kickoff.type = MatchRestartType::Kickoff;
                                kickoff.awardedTeamId = goal.defendingTeamId;
                                // Keep a tiny clearance so the current accelerated
                                // plane solver does not receive an exact resting contact.
                                kickoff.position = {0.0, 0.0,
                                    config.groundHeight + result.state.ball.sphere.radius + 0.01};
                                kickoff.timeSeconds = goalTime;
                                result.state.pendingRestart = kickoff;
                                result.state.ball.sphere.center = kickoff.position;
                                result.state.ball.velocity = {};
                                result.state.possession.playerId.reset();
                                result.state.dribbling = {};
                                result.restartEvents.push_back({kickoff, result.state.lastTouchPlayerId});
                            }
                        }
                    }
                }
            }
        }


        const Vec3 currentBallPosition = result.state.ball.sphere.center;
        const bool goalThisStep = !result.goalEvents.empty() &&
            result.goalEvents.back().timeSeconds >= stepStartTime &&
            result.goalEvents.back().timeSeconds <= stepStartTime + config.fixedStepSeconds;
        if (!goalThisStep && !foulCalled) {
            const double hx = config.pitchHalfLength, hy = config.pitchHalfWidth;
            double crossingT = 2.0, boundary = 0.0;
            int axis = 0;
            if (currentBallPosition.y > hy + result.state.ball.sphere.radius && previousBallPosition.y <= hy + result.state.ball.sphere.radius) {
                crossingT = (hy + result.state.ball.sphere.radius-previousBallPosition.y)/(currentBallPosition.y-previousBallPosition.y);
                boundary=hy; axis=2;
            } else if (currentBallPosition.y < -hy - result.state.ball.sphere.radius && previousBallPosition.y >= -hy - result.state.ball.sphere.radius) {
                crossingT = (-hy - result.state.ball.sphere.radius-previousBallPosition.y)/(currentBallPosition.y-previousBallPosition.y);
                boundary=-hy; axis=2;
            }
            if (currentBallPosition.x > hx + result.state.ball.sphere.radius && previousBallPosition.x <= hx + result.state.ball.sphere.radius) {
                const double t=(hx + result.state.ball.sphere.radius-previousBallPosition.x)/(currentBallPosition.x-previousBallPosition.x);
                if(t<crossingT){crossingT=t;boundary=hx;axis=1;}
            } else if (currentBallPosition.x < -hx - result.state.ball.sphere.radius && previousBallPosition.x >= -hx - result.state.ball.sphere.radius) {
                const double t=(-hx - result.state.ball.sphere.radius-previousBallPosition.x)/(currentBallPosition.x-previousBallPosition.x);
                if(t<crossingT){crossingT=t;boundary=-hx;axis=1;}
            }
            if(axis!=0 && crossingT>=0.0 && crossingT<=1.0){
                const Vec3 crossing{
                    previousBallPosition.x+(currentBallPosition.x-previousBallPosition.x)*crossingT,
                    previousBallPosition.y+(currentBallPosition.y-previousBallPosition.y)*crossingT,
                    previousBallPosition.z+(currentBallPosition.z-previousBallPosition.z)*crossingT};
                std::uint8_t lastTeam=0U;
                if(result.state.lastTouchPlayerId){
                    const auto last=std::find_if(result.state.players.begin(),result.state.players.end(),
                        [&result](const MatchPlayerState& p){return p.id==*result.state.lastTouchPlayerId;});
                    if(last!=result.state.players.end()) lastTeam=last->teamId;
                }
                MatchRestart restart{};
                restart.timeSeconds=stepStartTime+config.fixedStepSeconds*crossingT;
                restart.position=crossing;
                if(axis==2){
                    restart.type=MatchRestartType::ThrowIn;
                    restart.awardedTeamId=static_cast<std::uint8_t>(1U-lastTeam);
                    restart.position.y=boundary;
                }else{
                    const std::uint8_t defendingTeam=crossing.x>0.0?1U:0U;
                    if(lastTeam!=defendingTeam){
                        restart.type=MatchRestartType::CornerKick;
                        restart.awardedTeamId=defendingTeam;
                        restart.position.x=boundary;
                        restart.position.y=crossing.y>=0.0?hy:-hy;
                    }else{
                        restart.type=MatchRestartType::GoalKick;
                        restart.awardedTeamId=static_cast<std::uint8_t>(1U-defendingTeam);
                        restart.position.x=crossing.x>0.0?hx-5.5:-hx+5.5;
                        restart.position.y=0.0;
                    }
                }
                restart.position.z=config.groundHeight+result.state.ball.sphere.radius;
                result.state.pendingRestart=restart;
                result.state.ball.sphere.center=restart.position;
                result.state.ball.velocity={};
                result.state.possession.playerId.reset();
                result.state.dribbling={};
                result.restartEvents.push_back({restart,result.state.lastTouchPlayerId});
            }
        }

        std::vector<BallControlPlayer> controlPlayers;
        controlPlayers.reserve(result.state.players.size());
        for (const auto& player : result.state.players) {
            controlPlayers.push_back({
                player.id,
                {player.motion.position.x, player.motion.position.y, config.groundHeight},
                {player.motion.velocity.x, player.motion.velocity.y, 0.0},
                !player.sentOff
            });
        }
        BallPossessionConfig possessionConfig = config.possession;
        possessionConfig.ballMass = 1.0 / result.state.ball.inverseMass;
        if (!foulCalled && !tackleApplied && !passApplied && !shotApplied && !result.state.pendingRestart) {
            const double incomingBallSpeed = result.state.ball.velocity.length();
            const auto possession = updateBallPossession({
                result.state.possession,
                result.state.ball.sphere.center,
                result.state.ball.velocity,
                controlPlayers,
                possessionConfig
            });
            result.state.possession = possession.state;
            if (possession.event == PossessionEventType::Acquired && result.state.lastTouchPlayerId) {
                const auto previousTouch = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [&result](const MatchPlayerState& player) {
                        return player.id == *result.state.lastTouchPlayerId;
                    });
                const auto interceptor = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [&possession](const MatchPlayerState& player) {
                        return possession.currentPlayerId && player.id == *possession.currentPlayerId;
                    });
                if (previousTouch != result.state.players.end() && interceptor != result.state.players.end()) {
                    const auto interception = classifyBallInterception({
                        previousTouch->id, interceptor->id, previousTouch->teamId,
                        interceptor->teamId, incomingBallSpeed, config.minimumInterceptionSpeed
                    });
                    if (interception.intercepted) {
                        result.interceptionEvents.push_back({
                            stepStartTime + config.fixedStepSeconds, interception.previousTouchPlayerId,
                            interception.interceptorId, interception.interceptingTeamId,
                            interception.incomingBallSpeed
                        });
                    }
                }
            }
            if (possession.event == PossessionEventType::Acquired && possession.currentPlayerId) {
                result.state.lastTouchPlayerId = possession.currentPlayerId;
            }
            result.state.ball.velocity = possession.ballVelocity;
            if (possession.event != PossessionEventType::None) {
                result.possessionEvents.push_back(possession);
            }
    
            const MatchPlayerState* carrier = nullptr;
            bool dribbleRequested = false;
            if (result.state.possession.playerId) {
                const auto owner = std::find_if(result.state.players.begin(), result.state.players.end(),
                    [&result](const MatchPlayerState& player) {
                        return player.id == *result.state.possession.playerId;
                    });
                if (owner != result.state.players.end()) {
                    carrier = &*owner;
                    const auto command = commandByPlayer.find(owner->id);
                    dribbleRequested = command != commandByPlayer.end() &&
                        command->second.dribbleRequested;
                }
            }
            const auto dribbling = updateBallDribbling({
                result.state.dribbling,
                dribbleRequested,
                result.state.possession.playerId,
                carrier != nullptr ? carrier->motion.position : Vec2{},
                carrier != nullptr ? carrier->motion.velocity : Vec2{},
                carrier != nullptr ? carrier->motion.headingRadians : 0.0,
                result.state.ball.sphere.center,
                result.state.ball.velocity,
                result.state.ball.sphere.radius,
                config.groundHeight,
                config.fixedStepSeconds,
                config.dribbling
            });
            result.state.dribbling = dribbling.state;
            result.state.ball.sphere.center = dribbling.ballPosition;
            result.state.ball.velocity = dribbling.ballVelocity;
            if (dribbling.event != BallDribbleEventType::None) {
                result.dribblingEvents.push_back(dribbling);
            }
    
    
        } else {
            // A rejected action can suppress possession refresh without changing
            // ownership. Clear ownership here only when play has actually stopped.
            if (result.state.pendingRestart)
                result.state.possession.playerId.reset();
        }

        result.state.timeSeconds += config.fixedStepSeconds;
        if (result.state.period == MatchPeriod::FirstHalf &&
            result.state.timeSeconds >= config.halfDurationSeconds) {
            result.state.period = MatchPeriod::HalfTime;
        } else if (result.state.period == MatchPeriod::SecondHalf &&
                   result.state.timeSeconds >= config.fullTimeSeconds) {
            result.state.period = MatchPeriod::FullTime;
            result.state.outcome = result.state.score.team0 > result.state.score.team1
                ? MatchOutcome::Team0Win : (result.state.score.team1 > result.state.score.team0
                    ? MatchOutcome::Team1Win : MatchOutcome::Draw);
        }
        if (!std::isfinite(result.state.timeSeconds)) {
            throw std::overflow_error("match clock overflowed");
        }
        result.state.accumulatedSeconds -= config.fixedStepSeconds;
        ++result.substepsExecuted;
    }

    return result;
}

MatchState restartMatch(const MatchState& state, const std::uint64_t restartPlayerId,
                          const MatchRuntimeConfig& config) {
    validateConfig(config);
    if (!state.pendingRestart) throw std::invalid_argument("no pending match restart");
    MatchState restarted=state;
    const auto player=std::find_if(restarted.players.begin(),restarted.players.end(),
        [restartPlayerId](const MatchPlayerState& p){return p.id==restartPlayerId;});
    if(player==restarted.players.end() || player->teamId!=restarted.pendingRestart->awardedTeamId ||
       player->sentOff)
        throw std::invalid_argument("restart player must be an active member of awarded team");
    const MatchRestart& restart = *restarted.pendingRestart;
    if (restart.type == MatchRestartType::Kickoff) {
        if (std::abs(restart.position.x) > 1e-9 ||
            std::abs(restart.position.y) > 1e-9) {
            throw std::invalid_argument("kickoff must be placed at the centre mark");
        }
        constexpr double centreCircleRadius = 9.15;
        for (const auto& opponent : restarted.players) {
            if (opponent.teamId == restart.awardedTeamId || opponent.sentOff) continue;
            const double dx = opponent.motion.position.x - restart.position.x;
            const double dy = opponent.motion.position.y - restart.position.y;
            if (dx * dx + dy * dy < centreCircleRadius * centreCircleRadius) {
                throw std::invalid_argument("opponents must remain outside the centre circle at kickoff");
            }
        }
    } else if (restart.type == MatchRestartType::ThrowIn) {
        constexpr double minimumOpponentDistance = 2.0;
        for (const auto& opponent : restarted.players) {
            if (opponent.teamId == restart.awardedTeamId || opponent.sentOff) continue;
            const double dx = opponent.motion.position.x - restart.position.x;
            const double dy = opponent.motion.position.y - restart.position.y;
            if (dx * dx + dy * dy < minimumOpponentDistance * minimumOpponentDistance) {
                throw std::invalid_argument("opponents must remain at least two metres from a throw-in");
            }
        }
    } else if (restart.type == MatchRestartType::GoalKick) {
        constexpr double goalAreaDepth = 5.5;
        constexpr double goalAreaHalfWidth = 5.5;
        constexpr double penaltyAreaDepth = 16.5;
        constexpr double penaltyAreaHalfWidth = 20.16;
        const double goalEnd = restart.position.x >= 0.0
            ? config.pitchHalfLength : -config.pitchHalfLength;
        const double distanceFromGoalLine = std::abs(goalEnd - restart.position.x);
        if (distanceFromGoalLine > goalAreaDepth + 1e-9 ||
            std::abs(restart.position.y) > goalAreaHalfWidth + 1e-9 ||
            std::abs(restart.position.z -
                (config.groundHeight + restarted.ball.sphere.radius)) > 1e-6) {
            throw std::invalid_argument("goal kick must be placed inside the goal area on the ground");
        }
        for (const auto& opponent : restarted.players) {
            if (opponent.teamId == restart.awardedTeamId || opponent.sentOff) continue;
            const bool insidePenaltyArea =
                std::abs(goalEnd - opponent.motion.position.x) < penaltyAreaDepth &&
                std::abs(opponent.motion.position.y) < penaltyAreaHalfWidth;
            if (insidePenaltyArea) {
                throw std::invalid_argument("opponents must remain outside the penalty area at a goal kick");
            }
        }
    } else if (restart.type == MatchRestartType::FreeKick ||
               restart.type == MatchRestartType::CornerKick) {
        constexpr double minimumOpponentDistance = 9.15;
        for (const auto& opponent : restarted.players) {
            if (opponent.teamId == restart.awardedTeamId || opponent.sentOff) continue;
            const double dx = opponent.motion.position.x - restart.position.x;
            const double dy = opponent.motion.position.y - restart.position.y;
            if (dx * dx + dy * dy < minimumOpponentDistance * minimumOpponentDistance) {
                throw std::invalid_argument(
                    "opponents must remain at least 9.15 metres from a free kick or corner kick");
            }
        }
    }
    restarted.ball.sphere.center=restart.position;
    restarted.ball.velocity={};
    restarted.possession.playerId=player->id;
    restarted.dribbling={};
    restarted.lastTouchPlayerId=player->id;
    restarted.pendingRestart.reset();
    return restarted;
}

MatchState initializeMatch(const MatchState& state, const std::uint8_t firstHalfKickoffTeamId,
                            const MatchRuntimeConfig& config) {
    validateConfig(config);
    validateState(state);
    if (firstHalfKickoffTeamId > 1U || state.period != MatchPeriod::FirstHalf ||
        state.timeSeconds != 0.0 || state.accumulatedSeconds != 0.0 ||
        state.pendingRestart || state.firstHalfKickoffTeamId) {
        throw std::invalid_argument("match initialization requires a fresh first-half state and a valid kickoff team");
    }
    MatchState initialized = state;
    initialized.firstHalfKickoffTeamId = firstHalfKickoffTeamId;
    MatchRestart kickoff{};
    kickoff.type = MatchRestartType::Kickoff;
    kickoff.awardedTeamId = firstHalfKickoffTeamId;
    kickoff.position = {0.0, 0.0, config.groundHeight + initialized.ball.sphere.radius + 0.01};
    initialized.pendingRestart = kickoff;
    initialized.ball.sphere.center = kickoff.position;
    initialized.ball.velocity = {};
    initialized.possession.playerId.reset();
    initialized.dribbling = {};
    return initialized;
}

MatchState resumeSecondHalf(const MatchState& state, const MatchRuntimeConfig& config) {
    validateConfig(config);
    if (state.period != MatchPeriod::HalfTime)
        throw std::invalid_argument("second half can only resume at half-time");
    if (!state.firstHalfKickoffTeamId || *state.firstHalfKickoffTeamId > 1U)
        throw std::invalid_argument("second half requires recorded first-half kickoff ownership");
    if (state.pendingRestart)
        throw std::invalid_argument("cannot resume second half while another restart is pending");
    MatchState resumed = state;
    resumed.period = MatchPeriod::SecondHalf;
    // Any unprocessed first-half wall-clock backlog must not leak into the
    // second half after the halftime break.
    resumed.accumulatedSeconds = 0.0;
    MatchRestart kickoff{};
    kickoff.type = MatchRestartType::Kickoff;
    kickoff.awardedTeamId = static_cast<std::uint8_t>(1U - *state.firstHalfKickoffTeamId);
    kickoff.position = {0.0, 0.0, config.groundHeight + state.ball.sphere.radius + 0.01};
    kickoff.timeSeconds = state.timeSeconds;
    resumed.pendingRestart = kickoff;
    resumed.ball.sphere.center = kickoff.position;
    resumed.ball.velocity = {};
    resumed.possession.playerId.reset();
    resumed.dribbling = {};
    return resumed;
}

}  // namespace footballsim
