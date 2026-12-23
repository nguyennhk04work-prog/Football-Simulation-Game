#include "FootballSimCore/BallPossession.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace footballsim {
namespace {

void validateConfig(const BallPossessionConfig& config) {
    if (!std::isfinite(config.acquisitionMaxDistance) ||
        config.acquisitionMaxDistance < 0.0 ||
        !std::isfinite(config.acquisitionMaxRelativeSpeed) ||
        config.acquisitionMaxRelativeSpeed < 0.0 ||
        !std::isfinite(config.retentionMaxDistance) ||
        config.retentionMaxDistance < config.acquisitionMaxDistance ||
        !std::isfinite(config.retentionMaxRelativeSpeed) ||
        config.retentionMaxRelativeSpeed < config.acquisitionMaxRelativeSpeed ||
        !std::isfinite(config.minimumContactImpulse) ||
        config.minimumContactImpulse < 0.0) {
        throw std::invalid_argument("ball possession configuration is invalid");
    }
}

void validateInput(const BallPossessionInput& input) {
    if (!std::isfinite(input.deltaSeconds) || input.deltaSeconds < 0.0) {
        throw std::invalid_argument("ball possession delta time must be finite and non-negative");
    }
    const auto& previous = input.previous;
    if (previous.ownerPlayerId.has_value() != previous.ownerTeamId.has_value() ||
        !std::isfinite(previous.timeInPossessionSeconds) ||
        previous.timeInPossessionSeconds < 0.0 ||
        (!previous.ownerPlayerId && previous.timeInPossessionSeconds != 0.0)) {
        throw std::invalid_argument("previous ball possession state is invalid");
    }

    std::vector<std::uint64_t> ids;
    ids.reserve(input.candidates.size());
    for (const auto& candidate : input.candidates) {
        if (!std::isfinite(candidate.distanceToBall) || candidate.distanceToBall < 0.0 ||
            !std::isfinite(candidate.relativeSpeed) || candidate.relativeSpeed < 0.0 ||
            !std::isfinite(candidate.contactImpulse) || candidate.contactImpulse < 0.0) {
            throw std::invalid_argument("ball possession candidate is invalid");
        }
        ids.push_back(candidate.playerId);
    }
    std::sort(ids.begin(), ids.end());
    if (std::adjacent_find(ids.begin(), ids.end()) != ids.end()) {
        throw std::invalid_argument("ball possession candidate player IDs must be unique");
    }
}

[[nodiscard]] bool canRetain(
    const BallPossessionConfig& config,
    const BallPossessionCandidate& candidate
) noexcept {
    return candidate.distanceToBall <= config.retentionMaxDistance &&
           candidate.relativeSpeed <= config.retentionMaxRelativeSpeed;
}

[[nodiscard]] bool canAcquire(
    const BallPossessionConfig& config,
    const BallPossessionCandidate& candidate
) noexcept {
    return candidate.hadPhysicalContact &&
           candidate.distanceToBall <= config.acquisitionMaxDistance &&
           candidate.relativeSpeed <= config.acquisitionMaxRelativeSpeed &&
           candidate.contactImpulse >= config.minimumContactImpulse;
}

[[nodiscard]] bool betterAcquisition(
    const BallPossessionCandidate& lhs,
    const BallPossessionCandidate& rhs
) noexcept {
    if (lhs.relativeSpeed != rhs.relativeSpeed) {
        return lhs.relativeSpeed < rhs.relativeSpeed;
    }
    if (lhs.distanceToBall != rhs.distanceToBall) {
        return lhs.distanceToBall < rhs.distanceToBall;
    }
    return lhs.playerId < rhs.playerId;
}

}  // namespace

BallPossessionResult updateBallPossession(
    const BallPossessionConfig& config,
    const BallPossessionInput& input
) {
    validateConfig(config);
    validateInput(input);

    BallPossessionResult result{};
    result.previousOwnerPlayerId = input.previous.ownerPlayerId;

    if (input.previous.ownerPlayerId) {
        const auto owner = std::find_if(
            input.candidates.begin(), input.candidates.end(),
            [&](const BallPossessionCandidate& candidate) {
                return candidate.playerId == *input.previous.ownerPlayerId;
            }
        );
        if (owner != input.candidates.end() && canRetain(config, *owner)) {
            const double nextTime =
                input.previous.timeInPossessionSeconds + input.deltaSeconds;
            if (!std::isfinite(nextTime)) {
                throw std::overflow_error("ball possession duration overflowed");
            }
            result.state = {
                input.previous.ownerPlayerId,
                input.previous.ownerTeamId,
                nextTime
            };
            result.transition = BallPossessionTransition::Retained;
            result.newOwnerPlayerId = input.previous.ownerPlayerId;
            return result;
        }
    }

    const BallPossessionCandidate* selected = nullptr;
    for (const auto& candidate : input.candidates) {
        if (!canAcquire(config, candidate)) {
            continue;
        }
        if (selected == nullptr || betterAcquisition(candidate, *selected)) {
            selected = &candidate;
        }
    }

    if (selected != nullptr) {
        result.state = {selected->playerId, selected->teamId, 0.0};
        result.newOwnerPlayerId = selected->playerId;
        result.transition = input.previous.ownerPlayerId
            ? BallPossessionTransition::Transferred
            : BallPossessionTransition::Acquired;
        return result;
    }

    if (input.previous.ownerPlayerId) {
        result.transition = BallPossessionTransition::Lost;
    }
    return result;
}

}  // namespace footballsim
