#include "FootballSimCore/OnBallDecision.h"
#include "FootballSimCore/EntityPredictor.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

double dot(const Vec2 a, const Vec2 b) noexcept {
    return a.x * b.x + a.y * b.y;
}

double distance(const Vec2 a, const Vec2 b) noexcept {
    return std::hypot(a.x - b.x, a.y - b.y);
}

double distanceToSegment(const Vec2 point, const Vec2 start, const Vec2 end) noexcept {
    const Vec2 segment{end.x - start.x, end.y - start.y};
    const double lengthSquared = dot(segment, segment);
    if (lengthSquared <= 1e-18) return distance(point, start);
    const Vec2 offset{point.x - start.x, point.y - start.y};
    const double t = std::clamp(dot(offset, segment) / lengthSquared, 0.0, 1.0);
    return distance(point, {start.x + segment.x * t, start.y + segment.y * t});
}

void validate(const OnBallDecisionContext& context, const OnBallCandidateConfig& config) {
    if (context.actor.entityId == 0U || !context.actor.position.isFinite() ||
        !context.ballPosition.isFinite() || !context.opponentGoalPosition.isFinite() ||
        !context.attackDirection.isFinite() || !std::isfinite(context.decisionTimeSeconds) ||
        context.decisionTimeSeconds < 0.0 ||
        !std::isfinite(config.maximumShotDistance) || config.maximumShotDistance <= 0.0 ||
        !std::isfinite(config.estimatedShotSpeed) || config.estimatedShotSpeed <= 0.0 ||
        !std::isfinite(config.shotLaneHalfWidth) || config.shotLaneHalfWidth <= 0.0 ||
        !std::isfinite(config.carryStepDistance) || config.carryStepDistance <= 0.0 ||
        !std::isfinite(config.carryLateralOffset) || config.carryLateralOffset < 0.0 ||
        !std::isfinite(config.pressureRadius) || config.pressureRadius <= 0.0 ||
        !std::isfinite(config.minimumBeliefConfidence) ||
        config.minimumBeliefConfidence < 0.0 || config.minimumBeliefConfidence > 1.0) {
        throw std::invalid_argument("invalid on-ball decision context or configuration");
    }
    const double directionLength = context.attackDirection.length();
    if (!std::isfinite(directionLength) || std::abs(directionLength - 1.0) > 1e-6) {
        throw std::invalid_argument("on-ball attack direction must be a unit vector");
    }
}

}  // namespace

std::vector<FootballActionCandidate> generateOnBallCandidates(
    const DifficultyProfile& profile,
    const OnBallDecisionContext& context,
    const std::vector<EntityBelief>& beliefs,
    const OnBallCandidateConfig& config
) {
    validate(context, config);
    std::vector<FootballActionCandidate> candidates;
    if (!context.hasPossession) return candidates;

    const auto& policy = profile.policy();
    const EntityPredictor predictor(profile);
    const double goalDistance = distance(context.actor.position, context.opponentGoalPosition);
    const Vec2 perpendicular{-context.attackDirection.y, context.attackDirection.x};

    const EntityBelief* nearestPressure = nullptr;
    double nearestPressureDistance = config.pressureRadius;
    for (const auto& belief : beliefs) {
        if (!belief.lastObservedPosition.isFinite() || !belief.estimatedPosition.isFinite() ||
            !belief.estimatedVelocity.isFinite() ||
            !std::isfinite(belief.lastObservedAtSeconds) ||
            belief.lastObservedAtSeconds > context.decisionTimeSeconds ||
            (belief.currentlyObserved &&
             belief.lastObservedAtSeconds != context.decisionTimeSeconds) ||
            !std::isfinite(belief.confidence) || belief.confidence < 0.0 ||
            belief.confidence > 1.0) {
            throw std::invalid_argument("invalid belief in on-ball decision context");
        }
        if (belief.entityId == context.actor.entityId ||
            belief.teamId == context.actor.teamId ||
            belief.confidence < config.minimumBeliefConfidence) {
            continue;
        }
        const double threatDistance = distance(context.actor.position, belief.estimatedPosition);
        if (threatDistance < nearestPressureDistance) {
            nearestPressureDistance = threatDistance;
            nearestPressure = &belief;
        }
    }

    double lateralSign = 0.0;
    double pressureFactor = 0.0;
    if (nearestPressure != nullptr) {
        const Vec2 awayVector{
            context.actor.position.x - nearestPressure->estimatedPosition.x,
            context.actor.position.y - nearestPressure->estimatedPosition.y
        };
        const double side = dot(awayVector, perpendicular);
        lateralSign = side >= 0.0 ? 1.0 : -1.0;
        pressureFactor = std::clamp(
            (config.pressureRadius - nearestPressureDistance) / config.pressureRadius,
            0.0, 1.0) * nearestPressure->confidence;
    }

    const Vec2 carryTarget{
        context.actor.position.x + context.attackDirection.x * config.carryStepDistance +
            perpendicular.x * config.carryLateralOffset * lateralSign,
        context.actor.position.y + context.attackDirection.y * config.carryStepDistance +
            perpendicular.y * config.carryLateralOffset * lateralSign
    };
    const double carryScore = std::clamp(
        0.50 + 0.20 * policy.tacticalQuality + 0.15 * policy.decisionQuality -
            0.20 * pressureFactor, 0.0, 1.0);
    candidates.push_back({FootballIntentType::Carry, 0U, carryTarget, 1.0,
                          carryScore, pressureFactor, 0.0});

    if (goalDistance > 1e-9 && goalDistance <= config.maximumShotDistance) {
        const double shotTravelTime = goalDistance / config.estimatedShotSpeed;
        double laneRisk = 0.0;
        for (const auto& opponent : beliefs) {
            if (opponent.teamId == context.actor.teamId ||
                opponent.entityId == context.actor.entityId ||
                opponent.confidence < config.minimumBeliefConfidence) {
                continue;
            }
            const auto futureOpponent = predictor.predict(
                opponent, context.decisionTimeSeconds, shotTravelTime);
            const double laneDistance = distanceToSegment(
                futureOpponent.position, context.ballPosition, context.opponentGoalPosition);
            const double proximity = std::clamp(
                (config.shotLaneHalfWidth - laneDistance) / config.shotLaneHalfWidth,
                0.0, 1.0);
            laneRisk = std::max(laneRisk, proximity * opponent.confidence);
        }
        const double rangeQuality = std::clamp(
            1.0 - goalDistance / config.maximumShotDistance, 0.0, 1.0);
        const double shotScore = std::clamp(
            0.25 + 0.30 * rangeQuality + 0.20 * policy.decisionQuality +
                0.15 * policy.tacticalQuality - laneRisk *
                (0.20 + 0.25 * policy.riskManagementQuality), 0.0, 1.0);
        candidates.push_back({FootballIntentType::Shoot, 0U, context.opponentGoalPosition,
                              1.0, shotScore, laneRisk, 0.0});
    }

    std::sort(candidates.begin(), candidates.end(), [](const auto& lhs, const auto& rhs) {
        if (lhs.score != rhs.score) return lhs.score > rhs.score;
        return lhs.intent < rhs.intent;
    });
    if (candidates.size() > policy.maxDecisionCandidates) {
        candidates.resize(policy.maxDecisionCandidates);
    }
    return candidates;
}

}  // namespace footballsim
