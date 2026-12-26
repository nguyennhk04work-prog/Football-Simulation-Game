#include "FootballSimCore/PlayerInput.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {
void validateConfig(const PlayerInputConfig& c) {
    if (!std::isfinite(c.passSpeed) || c.passSpeed <= 0.0 ||
        !std::isfinite(c.throughPassSpeed) || c.throughPassSpeed <= 0.0 ||
        !std::isfinite(c.passLoftAngleRadians) || c.passLoftAngleRadians < 0.0 ||
        c.passLoftAngleRadians >= 1.5707963267948966 ||
        !std::isfinite(c.throughPassLoftAngleRadians) ||
        c.throughPassLoftAngleRadians < 0.0 ||
        c.throughPassLoftAngleRadians >= 1.5707963267948966 ||
        !std::isfinite(c.shotSpeed) || c.shotSpeed <= 0.0 ||
        !std::isfinite(c.shotLoftAngleRadians) || c.shotLoftAngleRadians < 0.0 ||
        c.shotLoftAngleRadians >= 1.5707963267948966 ||
        !std::isfinite(c.tackleSkill) || c.tackleSkill < 0.0 || c.tackleSkill > 1.0 ||
        !std::isfinite(c.targetControl) || c.targetControl < 0.0 || c.targetControl > 1.0) {
        throw std::invalid_argument("player input configuration is invalid");
    }
}
}

MatchPlayerCommand mapPlayerInput(const MatchPlayerState& player,
                                  const PlayerInputSnapshot& input,
                                  const PlayerInputConfig& config) {
    validateConfig(config);
    if (player.id == 0U || player.sentOff ||
        !std::isfinite(input.moveX) || !std::isfinite(input.moveY) ||
        std::abs(input.moveX) > 1.0 || std::abs(input.moveY) > 1.0 ||
        !std::isfinite(input.braking) || input.braking < 0.0 || input.braking > 1.0) {
        throw std::invalid_argument("player input snapshot or controlled player is invalid");
    }

    MatchPlayerCommand command{};
    command.playerId = player.id;
    const double magnitude = std::hypot(input.moveX, input.moveY);
    const double scale = magnitude > 1.0 ? 1.0 / magnitude : 1.0;
    command.movement.requestedAcceleration = {
        input.moveX * scale * player.movement.maxAcceleration,
        input.moveY * scale * player.movement.maxAcceleration
    };
    if (magnitude > 1e-9) {
        command.movement.desiredHeadingRadians = std::atan2(input.moveY, input.moveX);
    }
    command.movement.brakingIntensity = input.braking;
    command.dribbleRequested = input.dribble;

    if (input.pass) {
        if (!input.passReceiverId || *input.passReceiverId == 0U ||
            *input.passReceiverId == player.id) {
            throw std::invalid_argument("pass input requires a different receiver");
        }
        command.passRequested = true;
        command.receiverId = *input.passReceiverId;
        command.passType = input.throughPass ? PassType::Lofted : PassType::Ground;
        command.passSpeed = input.throughPass ? config.throughPassSpeed : config.passSpeed;
        command.loftAngleRadians = input.throughPass
            ? config.throughPassLoftAngleRadians : config.passLoftAngleRadians;
    }
    if (input.shoot) {
        if (!input.shotAimPoint.isFinite()) {
            throw std::invalid_argument("shot aim point must be finite");
        }
        command.shotRequested = true;
        command.shotAimPoint = input.shotAimPoint;
        command.shotSpeed = config.shotSpeed;
        command.shotLoftAngleRadians = config.shotLoftAngleRadians;
    }
    if (input.tackle) {
        if (!input.tackleTargetPlayerId || *input.tackleTargetPlayerId == 0U ||
            *input.tackleTargetPlayerId == player.id) {
            throw std::invalid_argument("tackle input requires a different target player");
        }
        command.tackleRequested = true;
        command.tackleTargetPlayerId = *input.tackleTargetPlayerId;
        command.tackleType = input.slidingTackle ? TackleType::Sliding : TackleType::Standing;
        command.tackleSkill = config.tackleSkill;
        command.targetControl = config.targetControl;
    }
    return command;
}

std::uint64_t validateControlledPlayer(const MatchState& state,
                                       const std::uint64_t playerId,
                                       const std::uint8_t teamId) {
    if (teamId > 1U || playerId == 0U) {
        throw std::invalid_argument("controlled player identity or team is invalid");
    }
    const auto it = std::find_if(state.players.begin(), state.players.end(),
        [playerId](const MatchPlayerState& player) { return player.id == playerId; });
    if (it == state.players.end() || it->teamId != teamId || it->sentOff) {
        throw std::invalid_argument("controlled player must be an active member of the selected team");
    }
    return playerId;
}

std::uint64_t selectNearestActivePlayer(const MatchState& state,
                                       const std::uint8_t teamId) {
    if (teamId > 1U || !state.ball.sphere.center.isFinite()) {
        throw std::invalid_argument("team or ball state is invalid for assisted switching");
    }
    const MatchPlayerState* selected = nullptr;
    double bestDistanceSquared = 0.0;
    for (const auto& player : state.players) {
        if (player.teamId != teamId || player.sentOff) continue;
        if (!player.motion.position.isFinite()) {
            throw std::invalid_argument("player position is invalid for assisted switching");
        }
        const double dx = player.motion.position.x - state.ball.sphere.center.x;
        const double dy = player.motion.position.y - state.ball.sphere.center.y;
        const double distanceSquared = dx * dx + dy * dy;
        if (selected == nullptr || distanceSquared < bestDistanceSquared ||
            (distanceSquared == bestDistanceSquared && player.id < selected->id)) {
            selected = &player;
            bestDistanceSquared = distanceSquared;
        }
    }
    if (selected == nullptr) {
        throw std::invalid_argument("selected team has no active player");
    }
    return selected->id;
}

}  // namespace footballsim
