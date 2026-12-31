#include "FootballSimCore/FootballDecision.h"
#include "FootballSimCore/EntityPredictor.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <set>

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
    const Vec2 closest{start.x + segment.x * t, start.y + segment.y * t};
    return distance(point, closest);
}

bool finiteConfig(const FootballCandidateConfig& c) noexcept {
    return std::isfinite(c.minimumBeliefConfidence) &&
        std::isfinite(c.minimumPassDistance) &&
        std::isfinite(c.maximumPassDistance) &&
        std::isfinite(c.pressTriggerDistance) &&
        std::isfinite(c.recoveryDistance) &&
        std::isfinite(c.supportDistance) &&
        std::isfinite(c.supportLateralOffset) &&
        std::isfinite(c.coverThreatDistance) &&
        std::isfinite(c.passLaneHalfWidth) &&
        std::isfinite(c.estimatedPassSpeed);
}

void validate(const FootballDecisionContext& context,
              const FootballCandidateConfig& config) {
    if (context.actor.entityId == 0U || context.actor.teamId > 1U ||
        !context.actor.position.isFinite() || !context.ballPosition.isFinite() ||
        !context.ownGoalPosition.isFinite() || !context.attackDirection.isFinite() ||
        !std::isfinite(context.decisionTimeSeconds) || context.decisionTimeSeconds < 0.0 ||
        !finiteConfig(config) || config.minimumBeliefConfidence < 0.0 ||
        config.minimumBeliefConfidence > 1.0 || config.minimumPassDistance < 0.0 ||
        config.maximumPassDistance <= config.minimumPassDistance ||
        config.pressTriggerDistance <= 0.0 || config.recoveryDistance < 0.0 ||
        config.supportDistance <= 0.0 || config.supportLateralOffset < 0.0 ||
        config.coverThreatDistance <= 0.0 || config.passLaneHalfWidth <= 0.0 ||
        config.estimatedPassSpeed <= 0.0) {
        throw std::invalid_argument("invalid football candidate context or configuration");
    }
    const double directionLength = context.attackDirection.length();
    if (!std::isfinite(directionLength) || std::abs(directionLength - 1.0) > 1e-6) {
        throw std::invalid_argument("attack direction must be a finite unit vector");
    }
}

}  // namespace

std::vector<FootballActionCandidate> generateFootballActionCandidates(
    const DifficultyProfile& profile,
    const FootballDecisionContext& context,
    const std::vector<EntityBelief>& beliefs,
    const FootballCandidateConfig& config
) {
    validate(context, config);
    const EntityPredictor predictor(profile);
    const auto& policy = profile.policy();
    const double decisionQuality = policy.decisionQuality;
    const double tacticalQuality = policy.tacticalQuality;
    std::vector<FootballActionCandidate> candidates;
    candidates.reserve(std::min<std::size_t>(
        static_cast<std::size_t>(policy.maxDecisionCandidates), beliefs.size() + 3U));

    std::set<std::uint64_t> observedEntityIds;
    for (const auto& belief : beliefs) {
        if (belief.entityId == 0U || belief.teamId > 1U ||
            belief.entityId == context.actor.entityId ||
            !observedEntityIds.insert(belief.entityId).second ||
            !belief.lastObservedPosition.isFinite() ||
            !belief.estimatedPosition.isFinite() || !belief.estimatedVelocity.isFinite() ||
            !std::isfinite(belief.lastObservedAtSeconds) ||
            belief.lastObservedAtSeconds > context.decisionTimeSeconds ||
            (belief.currentlyObserved &&
             belief.lastObservedAtSeconds != context.decisionTimeSeconds) ||
            !std::isfinite(belief.confidence) || belief.confidence < 0.0 ||
            belief.confidence > 1.0) {
            throw std::invalid_argument("invalid entity identity or belief in football decision context");
        }
    }

    const double actorBallDistance = distance(context.actor.position, context.ballPosition);
    const Vec2 perpendicular{-context.attackDirection.y, context.attackDirection.x};

    // A support point is a reachable tactical target, not a movement command.
    const double lateralSign =
        dot({context.actor.position.x - context.ballPosition.x,
         context.actor.position.y - context.ballPosition.y}, perpendicular) < 0.0 ? -1.0 : 1.0;
    const Vec2 supportPoint{
        context.ballPosition.x + context.attackDirection.x * config.supportDistance +
            perpendicular.x * config.supportLateralOffset * lateralSign,
        context.ballPosition.y + context.attackDirection.y * config.supportDistance +
            perpendicular.y * config.supportLateralOffset * lateralSign
    };
    candidates.push_back({
        FootballIntentType::Support, 0U, supportPoint, 1.0,
        std::clamp(0.45 + 0.30 * tacticalQuality +
            0.10 * decisionQuality - actorBallDistance /
            (config.supportDistance * 20.0), 0.0, 1.0)
    });

    const EntityBelief* nearestThreat = nullptr;
    double nearestThreatDistance = config.pressTriggerDistance;
    for (const auto& belief : beliefs) {
        if (belief.entityId == context.actor.entityId ||
            !belief.estimatedPosition.isFinite() ||
            !std::isfinite(belief.confidence) || belief.confidence < 0.0 ||
            belief.confidence > 1.0 ||
            belief.confidence < config.minimumBeliefConfidence) {
            continue;
        }
        if (belief.teamId == context.actor.teamId) {
            if (!context.hasPossession) continue;
            const double passDistance = distance(context.actor.position, belief.estimatedPosition);
            if (passDistance < config.minimumPassDistance ||
                passDistance > config.maximumPassDistance) {
                continue;
            }
            const double ballToTargetDistance = distance(
                context.ballPosition, belief.estimatedPosition);
            const double passTravelTimeSeconds =
                ballToTargetDistance / config.estimatedPassSpeed;
            const auto futureTarget = predictor.predict(
                belief, context.decisionTimeSeconds, passTravelTimeSeconds);
            const Vec2 passVector{
                futureTarget.position.x - context.ballPosition.x,
                futureTarget.position.y - context.ballPosition.y
            };
            const double futureTargetDistance = distance(
                context.ballPosition, futureTarget.position);
            const double progress = std::clamp(dot(passVector, context.attackDirection) /
                std::max(futureTargetDistance, 1e-9), -1.0, 1.0);
            double interceptionRisk = 0.0;
            for (const auto& opponent : beliefs) {
                if (opponent.teamId == context.actor.teamId ||
                    opponent.entityId == context.actor.entityId ||
                    opponent.confidence < config.minimumBeliefConfidence) {
                    continue;
                }
                const auto futureOpponent = predictor.predict(
                    opponent, context.decisionTimeSeconds, passTravelTimeSeconds);
                const double laneDistance = distanceToSegment(
                    futureOpponent.position, context.ballPosition,
                    futureTarget.position);
                const double proximity = std::clamp(
                    (config.passLaneHalfWidth - laneDistance) /
                        config.passLaneHalfWidth, 0.0, 1.0);
                interceptionRisk = std::max(
                    interceptionRisk, proximity * opponent.confidence);
            }
            const double riskPenalty = interceptionRisk *
                (0.15 + 0.25 * decisionQuality);
            const double score = std::clamp(
                0.35 + 0.25 * (progress + 1.0) * 0.5 +
                0.20 * belief.confidence + 0.10 * decisionQuality +
                0.10 * tacticalQuality - riskPenalty, 0.0, 1.0);
            candidates.push_back({FootballIntentType::Pass, belief.entityId,
                                  futureTarget.position, belief.confidence,
                                  score, interceptionRisk,
                                  context.decisionTimeSeconds - belief.lastObservedAtSeconds});
            continue;
        }

        const double threatDistance = distance(context.ballPosition, belief.estimatedPosition);
        if (threatDistance < nearestThreatDistance) {
            nearestThreatDistance = threatDistance;
            nearestThreat = &belief;
        }
    }

    if (nearestThreat != nullptr) {
        const double actorToThreat = distance(
            context.actor.position, nearestThreat->estimatedPosition);
        const double pressScore = std::clamp(
            0.40 + 0.25 * nearestThreat->confidence +
            0.20 * tacticalQuality + 0.15 * decisionQuality -
            actorToThreat / (config.pressTriggerDistance * 8.0), 0.0, 1.0);
        candidates.push_back({FootballIntentType::Press, nearestThreat->entityId,
                              nearestThreat->estimatedPosition,
                              nearestThreat->confidence, pressScore, 0.0,
                              context.decisionTimeSeconds - nearestThreat->lastObservedAtSeconds});

        const double threatToGoal = distance(
            nearestThreat->estimatedPosition, context.ownGoalPosition);
        if (threatToGoal <= config.coverThreatDistance) {
            const Vec2 coverPoint{
                (nearestThreat->estimatedPosition.x + context.ownGoalPosition.x) * 0.5,
                (nearestThreat->estimatedPosition.y + context.ownGoalPosition.y) * 0.5
            };
            const double coverScore = std::clamp(
                0.45 + 0.25 * tacticalQuality + 0.15 * decisionQuality +
                0.15 * nearestThreat->confidence, 0.0, 1.0);
            candidates.push_back({FootballIntentType::Cover, nearestThreat->entityId,
                                  coverPoint, nearestThreat->confidence, coverScore, 0.0,
                                  context.decisionTimeSeconds - nearestThreat->lastObservedAtSeconds});
        }
    }

    if (actorBallDistance >= config.recoveryDistance) {
        const double recoveryScore = std::clamp(
            0.50 + 0.25 * tacticalQuality + 0.15 * decisionQuality, 0.0, 1.0);
        candidates.push_back({FootballIntentType::Recover, 0U,
                              context.ballPosition, 1.0, recoveryScore});
    }

    std::sort(candidates.begin(), candidates.end(), [](const auto& lhs, const auto& rhs) {
        if (lhs.score != rhs.score) return lhs.score > rhs.score;
        if (lhs.intent != rhs.intent) return lhs.intent < rhs.intent;
        return lhs.targetEntityId < rhs.targetEntityId;
    });
    if (candidates.size() > policy.maxDecisionCandidates) {
        candidates.resize(policy.maxDecisionCandidates);
    }
    return candidates;
}

}  // namespace footballsim
