#include "FootballSimCore/FootballCommandAdapter.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace footballsim {
namespace {

[[nodiscard]] bool finiteCandidate(const FootballActionCandidate& candidate) noexcept {
    return candidate.targetPosition.isFinite() &&
        std::isfinite(candidate.sourceConfidence) &&
        candidate.sourceConfidence >= 0.0 && candidate.sourceConfidence <= 1.0 &&
        std::isfinite(candidate.score) && candidate.score >= 0.0 && candidate.score <= 1.0 &&
        std::isfinite(candidate.interceptionRisk) &&
        candidate.interceptionRisk >= 0.0 && candidate.interceptionRisk <= 1.0 &&
        std::isfinite(candidate.targetBeliefAgeSeconds) &&
        candidate.targetBeliefAgeSeconds >= 0.0;
}

void validateContext(const FootballCommandAdapterContext& context) {
    const auto& movement = context.movement;
    if (context.playerId == 0U || !context.actorPosition.isFinite() ||
        !std::isfinite(context.actorHeadingRadians) ||
        !std::isfinite(context.adapter.arrivalRadius) ||
        !std::isfinite(context.adapter.brakingRadius) ||
        context.adapter.arrivalRadius <= 0.0 ||
        context.adapter.brakingRadius <= context.adapter.arrivalRadius ||
        !std::isfinite(movement.maxAcceleration) || movement.maxAcceleration < 0.0 ||
        !std::isfinite(movement.maxSpeed) || movement.maxSpeed < 0.0 ||
        !std::isfinite(movement.maxTurnRateRadiansPerSecond) ||
        movement.maxTurnRateRadiansPerSecond < 0.0 ||
        !std::isfinite(movement.maxBrakingDeceleration) ||
        movement.maxBrakingDeceleration < 0.0 ||
        !std::isfinite(movement.naturalDeceleration) ||
        movement.naturalDeceleration < 0.0) {
        throw std::invalid_argument("football command adapter context is invalid");
    }
}

[[nodiscard]] bool isMovementIntent(FootballIntentType intent) noexcept {
    switch (intent) {
    case FootballIntentType::Support:
    case FootballIntentType::Carry:
    case FootballIntentType::Press:
    case FootballIntentType::Cover:
    case FootballIntentType::Recover:
        return true;
    case FootballIntentType::Pass:
    case FootballIntentType::Carry:
    case FootballIntentType::Shoot:
        return false;
    }
    return false;
}

}  // namespace

MatchPlayerCommand translateFootballCandidate(
    const FootballActionCandidate& candidate,
    const FootballCommandAdapterContext& context,
    std::optional<BallFootActionInput> passAction
) {
    validateContext(context);
    if (!finiteCandidate(candidate)) {
        throw std::invalid_argument("football action candidate is invalid");
    }

    MatchPlayerCommand command{};
    command.playerId = context.playerId;
    const double dx = candidate.targetPosition.x - context.actorPosition.x;
    const double dy = candidate.targetPosition.y - context.actorPosition.y;
    const double distance = std::hypot(dx, dy);
    if (!std::isfinite(distance)) {
        throw std::invalid_argument("football candidate target distance is invalid");
    }

    if (candidate.intent == FootballIntentType::Pass) {
        if (!context.hasPossession) {
            throw std::invalid_argument("pass command requires confirmed actor possession");
        }
        if (candidate.targetEntityId == 0U) {
            throw std::invalid_argument("pass candidate requires a target entity");
        }
        if (!passAction || passAction->action.type != BallActionType::Pass) {
            throw std::invalid_argument("pass candidate requires a caller-supplied Pass foot-action payload");
        }
        if (distance > 0.0 && context.movement.maxTurnRateRadiansPerSecond > 0.0) {
            command.movement.desiredHeadingRadians = std::atan2(dy, dx);
        }
        command.ballAction = std::move(passAction);
        return command;
    }

    if (candidate.intent == FootballIntentType::Shoot) {
        if (!context.hasPossession) {
            throw std::invalid_argument("shoot command requires confirmed actor possession");
        }
        if (!passAction || passAction->action.type != BallActionType::Kick) {
            throw std::invalid_argument("shoot candidate requires a caller-supplied Kick foot-action payload");
        }
        if (distance > 0.0 && context.movement.maxTurnRateRadiansPerSecond > 0.0) {
            command.movement.desiredHeadingRadians = std::atan2(dy, dx);
        }
        command.ballAction = std::move(passAction);
        return command;
    }

    if (!isMovementIntent(candidate.intent) || passAction) {
        throw std::invalid_argument("movement candidate cannot carry a ball-action payload");
    }
    if (candidate.intent == FootballIntentType::Carry && !context.hasPossession) {
        throw std::invalid_argument("carry command requires confirmed actor possession");
    }
    if (context.movement.maxAcceleration <= 0.0 || context.movement.maxSpeed <= 0.0 ||
        context.movement.maxBrakingDeceleration <= 0.0) {
        throw std::invalid_argument("movement intent requires positive acceleration, speed and braking limits");
    }

    if (distance > 0.0 && context.movement.maxTurnRateRadiansPerSecond > 0.0) {
        command.movement.desiredHeadingRadians = std::atan2(dy, dx);
    }

    double braking = 0.0;
    if (distance <= context.adapter.arrivalRadius) {
        braking = 1.0;
    } else if (distance < context.adapter.brakingRadius) {
        braking = (context.adapter.brakingRadius - distance) /
            (context.adapter.brakingRadius - context.adapter.arrivalRadius);
    }

    const double accelerationMagnitude = context.movement.maxAcceleration * (1.0 - braking);
    Vec2 worldAcceleration{};
    if (distance > context.adapter.arrivalRadius && distance > 0.0) {
        worldAcceleration = {
            dx / distance * accelerationMagnitude,
            dy / distance * accelerationMagnitude
        };
    }

    if (context.movement.accelerationUsesHeading) {
        const double cosine = std::cos(context.actorHeadingRadians);
        const double sine = std::sin(context.actorHeadingRadians);
        command.movement.requestedAcceleration = {
            worldAcceleration.x * cosine + worldAcceleration.y * sine,
            -worldAcceleration.x * sine + worldAcceleration.y * cosine
        };
    } else {
        command.movement.requestedAcceleration = worldAcceleration;
    }
    command.movement.brakingIntensity = braking;
    return command;
}

}  // namespace footballsim
