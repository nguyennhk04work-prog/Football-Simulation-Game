#include "FootballSimCore/PresentationSnapshot.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>
#include <unordered_set>

namespace footballsim {
namespace {

constexpr double kTwoPi = 6.283185307179586476925286766559;

bool finite(const Vec3& value) noexcept {
    return std::isfinite(value.x) && std::isfinite(value.y) &&
        std::isfinite(value.z);
}

void validateSnapshot(const MatchPresentationSnapshot& snapshot) {
    if (!std::isfinite(snapshot.timeSeconds) || snapshot.timeSeconds < 0.0 ||
        (snapshot.players.empty() || snapshot.players.size() > 22U) || snapshot.ball.ballId == 0U ||
        !finite(snapshot.ball.position) || !finite(snapshot.ball.velocity) ||
        !std::isfinite(snapshot.ball.radius) || snapshot.ball.radius <= 0.0) {
        throw std::invalid_argument("presentation snapshot contains invalid match or ball state");
    }

    std::array<std::size_t, 2U> teamCounts{};
    std::uint64_t previousId = 0U;
    bool ownerFound = !snapshot.possessionPlayerId.has_value();
    for (const auto& player : snapshot.players) {
        if (player.playerId == 0U || player.playerId <= previousId ||
            player.playerId == snapshot.ball.ballId || player.teamId > 1U ||
            !player.position.isFinite() ||
            !player.velocity.isFinite() || !std::isfinite(player.headingRadians)) {
            throw std::invalid_argument(
                "presentation players must be finite, unique and sorted by ID");
        }
        previousId = player.playerId;
        ++teamCounts[player.teamId];
        if (snapshot.possessionPlayerId == player.playerId) ownerFound = true;
    }
    if (teamCounts[0] == 0U || teamCounts[0] > 11U ||
        teamCounts[1] == 0U || teamCounts[1] > 11U || !ownerFound) {
        throw std::invalid_argument(
            "presentation snapshot requires 1-11 players per team and a valid possession owner");
    }
}

double interpolate(double from, double to, double alpha) noexcept {
    return from + (to - from) * alpha;
}

double interpolateHeading(double from, double to, double alpha) noexcept {
    const double delta = std::remainder(to - from, kTwoPi);
    return std::remainder(from + delta * alpha, kTwoPi);
}

Vec3 interpolate(const Vec3& from, const Vec3& to, double alpha) noexcept {
    return {
        interpolate(from.x, to.x, alpha),
        interpolate(from.y, to.y, alpha),
        interpolate(from.z, to.z, alpha)
    };
}

}  // namespace

MatchPresentationSnapshot makePresentationSnapshot(const MatchState& state) {
    MatchPresentationSnapshot snapshot{};
    snapshot.timeSeconds = state.timeSeconds;
    snapshot.ball = {
        state.ball.id,
        state.ball.sphere.center,
        state.ball.velocity,
        state.ball.sphere.radius
    };
    snapshot.possessionPlayerId = state.possession.playerId;
    snapshot.players.reserve(state.players.size());
    for (const auto& player : state.players) {
        snapshot.players.push_back({
            player.id,
            player.teamId,
            player.motion.position,
            player.motion.velocity,
            player.motion.headingRadians
        });
    }
    std::sort(snapshot.players.begin(), snapshot.players.end(),
        [](const auto& lhs, const auto& rhs) {
            return lhs.playerId < rhs.playerId;
        });
    validateSnapshot(snapshot);
    return snapshot;
}

MatchPresentationSnapshot interpolatePresentationSnapshots(
    const MatchPresentationSnapshot& previousSnapshot,
    const MatchPresentationSnapshot& currentSnapshot,
    const double alpha) {
    validateSnapshot(previousSnapshot);
    validateSnapshot(currentSnapshot);
    if (!std::isfinite(alpha) || alpha < 0.0 || alpha > 1.0) {
        throw std::invalid_argument("presentation interpolation alpha must be in [0,1]");
    }
    if (currentSnapshot.timeSeconds <= previousSnapshot.timeSeconds ||
        currentSnapshot.ball.ballId != previousSnapshot.ball.ballId) {
        throw std::invalid_argument("presentation snapshots must advance the same match timeline");
    }

    MatchPresentationSnapshot result{};
    result.timeSeconds = interpolate(
        previousSnapshot.timeSeconds, currentSnapshot.timeSeconds, alpha);
    result.ball = {
        currentSnapshot.ball.ballId,
        interpolate(previousSnapshot.ball.position, currentSnapshot.ball.position, alpha),
        interpolate(previousSnapshot.ball.velocity, currentSnapshot.ball.velocity, alpha),
        interpolate(previousSnapshot.ball.radius, currentSnapshot.ball.radius, alpha)
    };
    result.possessionPlayerId = currentSnapshot.possessionPlayerId;
    result.players.reserve(previousSnapshot.players.size());

    for (std::size_t index = 0; index < previousSnapshot.players.size(); ++index) {
        const auto& previous = previousSnapshot.players[index];
        const auto& current = currentSnapshot.players[index];
        if (previous.playerId != current.playerId || previous.teamId != current.teamId) {
            throw std::invalid_argument("presentation snapshots must contain the same player roster");
        }
        result.players.push_back({
            previous.playerId,
            previous.teamId,
            {
                interpolate(previous.position.x, current.position.x, alpha),
                interpolate(previous.position.y, current.position.y, alpha)
            },
            {
                interpolate(previous.velocity.x, current.velocity.x, alpha),
                interpolate(previous.velocity.y, current.velocity.y, alpha)
            },
            interpolateHeading(previous.headingRadians, current.headingRadians, alpha)
        });
    }
    validateSnapshot(result);
    return result;
}

}  // namespace footballsim
