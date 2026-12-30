#include "FootballSimCore/BallPossession.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] double distanceSquared(const Vec3& a, const Vec3& b) {
    const double x = a.x - b.x;
    const double y = a.y - b.y;
    const double z = a.z - b.z;
    return x * x + y * y + z * z;
}

}  // namespace

namespace {

struct BallPossessionView {
    const BallPossessionState& state;
    const Vec3& ballPosition;
    const Vec3& ballVelocity;
    const std::vector<BallControlPlayer>& players;
    const BallPossessionConfig& config;
    double simulationTimeSeconds;
    bool releaseRequested;
};

BallPossessionResult updateBallPossessionView(const BallPossessionView& input) {
    const auto& config = input.config;
    if (!input.ballPosition.isFinite() || !input.ballVelocity.isFinite() ||
        !std::isfinite(config.acquisitionRadius) || config.acquisitionRadius <= 0.0 ||
        !std::isfinite(config.retentionRadius) ||
        config.retentionRadius < config.acquisitionRadius ||
        !std::isfinite(config.maxRelativeSpeed) || config.maxRelativeSpeed < 0.0 ||
        !std::isfinite(config.firstTouchVelocityRetention) ||
        config.firstTouchVelocityRetention < 0.0 ||
        config.firstTouchVelocityRetention > 1.0 ||
        !std::isfinite(config.ballMass) || config.ballMass <= 0.0 ||
        !std::isfinite(config.reacquisitionCooldownSeconds) ||
        config.reacquisitionCooldownSeconds < 0.0 ||
        !std::isfinite(input.simulationTimeSeconds) || input.simulationTimeSeconds < 0.0) {
        throw std::invalid_argument("ball possession input or configuration is invalid");
    }

    for (std::size_t i = 0; i < input.players.size(); ++i) {
        const auto& player = input.players[i];
        if (player.id == 0U || !player.position.isFinite() ||
            !player.velocity.isFinite()) {
            throw std::invalid_argument("ball control player data is invalid");
        }
        for (std::size_t previous = 0; previous < i; ++previous) {
            if (input.players[previous].id == player.id) {
                throw std::invalid_argument("ball control player data is invalid");
            }
        }
    }

    if (input.state.lastReleaseTimeSeconds.has_value() !=
            input.state.recentlyReleasedPlayerId.has_value() ||
        (input.state.lastReleaseTimeSeconds &&
         (!std::isfinite(*input.state.lastReleaseTimeSeconds) ||
          *input.state.lastReleaseTimeSeconds < 0.0 ||
          *input.state.lastReleaseTimeSeconds > input.simulationTimeSeconds))) {
        throw std::invalid_argument("possession release history is invalid");
    }

    BallPossessionResult result{};
    result.state = input.state;
    result.ballVelocity = input.ballVelocity;
    result.previousPlayerId = input.state.playerId;
    result.currentPlayerId = input.state.playerId;

    if (input.state.playerId) {
        const auto owner = std::find_if(input.players.begin(), input.players.end(),
            [&input](const BallControlPlayer& player) {
                return player.id == *input.state.playerId;
            });
        if (owner == input.players.end()) {
            throw std::invalid_argument("possession owner is not present in the player set");
        }
        if (!input.releaseRequested && distanceSquared(owner->position, input.ballPosition) <=
            config.retentionRadius * config.retentionRadius) {
            return result;
        }
        result.state.playerId.reset();
        result.currentPlayerId.reset();
        result.state.recentlyReleasedPlayerId = *input.state.playerId;
        result.state.lastReleaseTimeSeconds = input.simulationTimeSeconds;
        result.event = PossessionEventType::Released;
    }

    const BallControlPlayer* nearest = nullptr;
    double nearestDistanceSquared = config.acquisitionRadius * config.acquisitionRadius;
    for (const auto& player : input.players) {
        const bool cooldownActive = result.state.recentlyReleasedPlayerId == player.id &&
            result.state.lastReleaseTimeSeconds &&
            input.simulationTimeSeconds - *result.state.lastReleaseTimeSeconds <
                config.reacquisitionCooldownSeconds;
        if (cooldownActive) {
            continue;
        }
        const double distance = distanceSquared(player.position, input.ballPosition);
        if (distance > nearestDistanceSquared) {
            continue;
        }
        const double relativeSpeedSquared = distanceSquared(
            player.velocity, input.ballVelocity);
        if (relativeSpeedSquared > config.maxRelativeSpeed * config.maxRelativeSpeed) {
            continue;
        }
        if (nearest == nullptr || distance < nearestDistanceSquared ||
            (distance == nearestDistanceSquared && player.id < nearest->id)) {
            nearest = &player;
            nearestDistanceSquared = distance;
        }
    }

    if (nearest != nullptr) {
        const BallActionResult firstTouch = applyBallAction({
            BallActionType::Trap,
            {input.ballPosition, input.ballVelocity},
            nearest->velocity,
            {},
            config.ballMass,
            config.firstTouchVelocityRetention
        });
        result.state.playerId = nearest->id;
        result.currentPlayerId = nearest->id;
        result.ballVelocity = firstTouch.ball.velocity;
        result.event = PossessionEventType::Acquired;
    }

    return result;
}

}  // namespace

BallPossessionResult updateBallPossession(const BallPossessionInput& input) {
    return updateBallPossession(
        input.state, input.ballPosition, input.ballVelocity, input.players,
        input.config, input.simulationTimeSeconds, input.releaseRequested);
}

BallPossessionResult updateBallPossession(
    const BallPossessionState& state,
    const Vec3& ballPosition,
    const Vec3& ballVelocity,
    const std::vector<BallControlPlayer>& players,
    const BallPossessionConfig& config,
    double simulationTimeSeconds,
    bool releaseRequested) {
    return updateBallPossessionView({
        state, ballPosition, ballVelocity, players, config,
        simulationTimeSeconds, releaseRequested});
}

}  // namespace footballsim
