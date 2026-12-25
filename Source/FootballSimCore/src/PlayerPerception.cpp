#include "FootballSimCore/PlayerPerception.h"

#include <algorithm>
#include <cstddef>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

constexpr double twoPi = 6.28318530717958647692;

void validateVector(const Vec2& value, const char* label) {
    if (!value.isFinite()) {
        throw std::invalid_argument(label);
    }
}

[[nodiscard]] double bearingFromHeading(
    const Vec2& relativePosition,
    double headingRadians
) noexcept {
    if (relativePosition.x == 0.0 && relativePosition.y == 0.0) {
        return 0.0;
    }
    return std::remainder(
        std::atan2(relativePosition.y, relativePosition.x) - headingRadians,
        twoPi
    );
}

[[nodiscard]] bool isVisible(
    double distance,
    double bearingRadians,
    const PlayerPerceptionConfig& config
) noexcept {
    return distance <= config.viewDistance &&
        (config.fieldOfViewRadians >= twoPi ||
         std::abs(bearingRadians) <= config.fieldOfViewRadians * 0.5);
}

[[nodiscard]] double checkedDistance(const Vec2& relativePosition) {
    const double distance = relativePosition.length();
    if (!std::isfinite(distance)) {
        throw std::overflow_error("perception distance is not representable");
    }
    return distance;
}

}  // namespace

PlayerPerceptionSnapshot perceivePlayer(
    const PlayerPerceptionConfig& config,
    const PlayerPerceptionInput& input
) {
    if (!std::isfinite(config.viewDistance) || config.viewDistance <= 0.0 ||
        !std::isfinite(config.fieldOfViewRadians) ||
        config.fieldOfViewRadians <= 0.0 ||
        config.fieldOfViewRadians > twoPi) {
        throw std::invalid_argument("player perception configuration is invalid");
    }

    validateVector(input.motion.position, "observer position must be finite");
    validateVector(input.motion.velocity, "observer velocity must be finite");
    if (!std::isfinite(input.motion.headingRadians) ||
        !input.ballPosition.isFinite() || !input.ballVelocity.isFinite()) {
        throw std::invalid_argument("perception observer, ball position, and velocity must be finite");
    }

    for (std::size_t i = 0U; i < input.players.size(); ++i) {
        const auto& player = input.players[i];
        if (player.playerId == input.playerId) {
            throw std::invalid_argument("observer must not appear in perceived player collection");
        }
        validateVector(player.position, "perceived player position must be finite");
        validateVector(player.velocity, "perceived player velocity must be finite");
        if (std::any_of(
                input.players.begin(),
                input.players.begin() + static_cast<std::ptrdiff_t>(i),
                [&](const PlayerPerceptionAgent& previous) {
                    return previous.playerId == player.playerId;
                })) {
            throw std::invalid_argument("perceived player IDs must be unique");
        }
    }

    PlayerPerceptionSnapshot result{};

    const Vec2 ballRelativePosition{
        input.ballPosition.x - input.motion.position.x,
        input.ballPosition.y - input.motion.position.y
    };
    const double ballDistance = checkedDistance(ballRelativePosition);
    const double ballBearing = bearingFromHeading(
        ballRelativePosition, input.motion.headingRadians);
    const Vec2 ballRelativeVelocity{
        input.ballVelocity.x - input.motion.velocity.x,
        input.ballVelocity.y - input.motion.velocity.y
    };
    validateVector(ballRelativeVelocity, "ball relative velocity must be finite");
    if (isVisible(ballDistance, ballBearing, config)) {
        result.ball = PerceivedBall{
            ballDistance,
            ballBearing,
            ballRelativePosition,
            ballRelativeVelocity
        };
    }

    result.visiblePlayers.reserve(input.players.size());
    for (const auto& player : input.players) {
        const Vec2 relativePosition{
            player.position.x - input.motion.position.x,
            player.position.y - input.motion.position.y
        };
        const double distance = checkedDistance(relativePosition);
        const double bearing = bearingFromHeading(
            relativePosition, input.motion.headingRadians);
        if (!isVisible(distance, bearing, config)) {
            continue;
        }

        const Vec2 relativeVelocity{
            player.velocity.x - input.motion.velocity.x,
            player.velocity.y - input.motion.velocity.y
        };
        validateVector(relativeVelocity, "relative player velocity must be finite");
        result.visiblePlayers.push_back({
            player.playerId,
            player.teamId,
            distance,
            bearing,
            relativePosition,
            relativeVelocity
        });
    }

    std::sort(
        result.visiblePlayers.begin(),
        result.visiblePlayers.end(),
        [](const PerceivedPlayer& left, const PerceivedPlayer& right) {
            if (left.distance != right.distance) {
                return left.distance < right.distance;
            }
            return left.playerId < right.playerId;
        }
    );

    for (const auto& player : result.visiblePlayers) {
        if (player.teamId == input.teamId) {
            if (!result.nearestTeammate) {
                result.nearestTeammate = player;
            }
        } else if (!result.nearestOpponent) {
            result.nearestOpponent = player;
        }
        if (result.nearestTeammate && result.nearestOpponent) {
            break;
        }
    }

    return result;
}

}  // namespace footballsim
