#include "FootballSimCore/PlayerDecision.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] bool isFinite(const Vec2& value) noexcept {
    return std::isfinite(value.x) && std::isfinite(value.y);
}

[[nodiscard]] Vec2 add(const Vec2& lhs, const Vec2& rhs) {
    const Vec2 result{lhs.x + rhs.x, lhs.y + rhs.y};
    if (!isFinite(result)) {
        throw std::invalid_argument("player decision target position overflowed");
    }
    return result;
}

void validatePerception(const PlayerPerceptionSnapshot& perception) {
    if (perception.ball) {
        const auto& ball = *perception.ball;
        if (!std::isfinite(ball.distance) || ball.distance < 0.0 ||
            !std::isfinite(ball.bearingRadians) ||
            !isFinite(ball.relativePosition) || !isFinite(ball.relativeVelocity)) {
            throw std::invalid_argument("perceived ball observation is invalid");
        }
    }

    for (const auto& player : perception.visiblePlayers) {
        if (!std::isfinite(player.distance) || player.distance < 0.0 ||
            !std::isfinite(player.bearingRadians) ||
            !isFinite(player.relativePosition) || !isFinite(player.relativeVelocity)) {
            throw std::invalid_argument("perceived player observation is invalid");
        }
    }

    const auto validateNearest = [](const std::optional<PerceivedPlayer>& player) {
        if (player &&
            (!std::isfinite(player->distance) || player->distance < 0.0 ||
             !std::isfinite(player->bearingRadians) ||
             !isFinite(player->relativePosition) ||
             !isFinite(player->relativeVelocity))) {
            throw std::invalid_argument("nearest perceived player observation is invalid");
        }
    };
    validateNearest(perception.nearestTeammate);
    validateNearest(perception.nearestOpponent);
}

}  // namespace

PlayerDecision decidePlayerAction(
    const PlayerDecisionContext& context,
    const PlayerPerceptionSnapshot& perception
) {
    if (!isFinite(context.playerPosition) || !isFinite(context.supportPosition)) {
        throw std::invalid_argument("player decision positions must be finite");
    }
    validatePerception(perception);
    if (perception.nearestTeammate &&
        perception.nearestTeammate->teamId != context.teamId) {
        throw std::invalid_argument("nearest teammate has a different team ID");
    }
    if (perception.nearestOpponent &&
        perception.nearestOpponent->teamId == context.teamId) {
        throw std::invalid_argument("nearest opponent has the observer team ID");
    }

    if (context.possessionTeamId) {
        if (*context.possessionTeamId == context.teamId) {
            return {
                PlayerDecisionAction::Support,
                context.supportPosition,
                std::nullopt
            };
        }

        if (perception.nearestOpponent) {
            const auto& opponent = *perception.nearestOpponent;
            return {
                PlayerDecisionAction::PressOpponent,
                add(context.playerPosition, opponent.relativePosition),
                opponent.playerId
            };
        }

        return {
            PlayerDecisionAction::HoldPosition,
            context.playerPosition,
            std::nullopt
        };
    }

    if (perception.ball) {
        return {
            PlayerDecisionAction::MoveToBall,
            add(context.playerPosition, perception.ball->relativePosition),
            std::nullopt
        };
    }

    return {
        PlayerDecisionAction::HoldPosition,
        context.playerPosition,
        std::nullopt
    };
}

}  // namespace footballsim
