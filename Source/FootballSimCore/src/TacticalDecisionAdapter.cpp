#include "FootballSimCore/TacticalDecisionAdapter.h"

#include <algorithm>
#include <cmath>

namespace footballsim {
namespace {

double dot(const Vec2 lhs, const Vec2 rhs) noexcept {
    return lhs.x * rhs.x + lhs.y * rhs.y;
}

bool validIntent(const FootballIntentType intent) noexcept {
    switch (intent) {
    case FootballIntentType::Support:
    case FootballIntentType::Pass:
    case FootballIntentType::Carry:
    case FootballIntentType::Shoot:
    case FootballIntentType::Press:
    case FootballIntentType::Cover:
    case FootballIntentType::Recover:
        return true;
    }
    return false;
}

bool requiresEntityTarget(const FootballIntentType intent) noexcept {
    return intent == FootballIntentType::Pass ||
        intent == FootballIntentType::Press ||
        intent == FootballIntentType::Cover;
}

bool validCandidate(const FootballActionCandidate& candidate) noexcept {
    return validIntent(candidate.intent) &&
        (!requiresEntityTarget(candidate.intent) || candidate.targetEntityId != 0U) &&
        candidate.targetPosition.isFinite() &&
        std::isfinite(candidate.sourceConfidence) &&
        candidate.sourceConfidence >= 0.0 && candidate.sourceConfidence <= 1.0 &&
        std::isfinite(candidate.score) && candidate.score >= 0.0 &&
        candidate.score <= 1.0 &&
        std::isfinite(candidate.interceptionRisk) &&
        candidate.interceptionRisk >= 0.0 && candidate.interceptionRisk <= 1.0 &&
        std::isfinite(candidate.targetBeliefAgeSeconds) &&
        candidate.targetBeliefAgeSeconds >= 0.0;
}

bool validIssuer(const TacticalCommandIssuer issuer) noexcept {
    return issuer == TacticalCommandIssuer::ManagerAutomation ||
        issuer == TacticalCommandIssuer::HumanManager;
}

bool preferredIntent(
    const FootballActionCandidate& candidate,
    const TacticalCommandType command) noexcept {
    switch (command) {
    case TacticalCommandType::PressNow:
        return candidate.intent == FootballIntentType::Press;
    case TacticalCommandType::HoldShape:
    case TacticalCommandType::TimeManagement:
        return candidate.intent == FootballIntentType::Support ||
            candidate.intent == FootballIntentType::Cover ||
            candidate.intent == FootballIntentType::Recover;
    case TacticalCommandType::PushForward:
        return candidate.intent == FootballIntentType::Support ||
            candidate.intent == FootballIntentType::Carry;
    case TacticalCommandType::OverloadLeft:
    case TacticalCommandType::OverloadRight:
        return candidate.intent == FootballIntentType::Support;
    case TacticalCommandType::RetainPossession:
        return candidate.intent == FootballIntentType::Pass;
    }
    return false;
}

}  // namespace

TacticalDecisionSelection selectTacticalDecisionCandidate(
    const TacticalCommandResolution& resolution,
    const FootballDecisionContext& context,
    const std::uint64_t currentTick,
    const std::vector<FootballActionCandidate>& candidates) {
    if (resolution.teamId != context.actor.teamId ||
        resolution.teamId > 1U || context.actor.entityId == 0U ||
        !validIssuer(resolution.issuer) ||
        tacticalCommandChannel(resolution.command) != resolution.channel ||
        resolution.channel == TacticalCommandChannel::Count ||
        resolution.requestId == 0U ||
        resolution.sequence == 0U ||
        resolution.expiresAtTick <= resolution.issuedAtTick ||
        resolution.issuedAtTick > currentTick ||
        resolution.expiresAtTick <= currentTick ||
        !context.actor.position.isFinite() ||
        !context.ballPosition.isFinite() ||
        !context.ownGoalPosition.isFinite() ||
        !context.attackDirection.isFinite() ||
        !std::isfinite(context.decisionTimeSeconds) ||
        context.decisionTimeSeconds < 0.0) {
        return {TacticalDecisionStatus::InvalidCommandResolution, std::nullopt};
    }
    const double attackDirectionLength = context.attackDirection.length();
    if (!std::isfinite(attackDirectionLength) ||
        std::abs(attackDirectionLength - 1.0) > 1e-6) {
        return {TacticalDecisionStatus::InvalidCommandResolution, std::nullopt};
    }

    for (const auto& candidate : candidates) {
        if (!validCandidate(candidate) ||
            (requiresEntityTarget(candidate.intent) &&
             candidate.targetEntityId == context.actor.entityId)) {
            return {TacticalDecisionStatus::InvalidCommandResolution, std::nullopt};
        }
    }

    const auto isPreferred = [&](const FootballActionCandidate& candidate) {
        if (!preferredIntent(candidate, resolution.command)) return false;
        if (resolution.command == TacticalCommandType::OverloadLeft ||
            resolution.command == TacticalCommandType::OverloadRight) {
            const Vec2 perpendicular{
                -context.attackDirection.y, context.attackDirection.x
            };
            const Vec2 offset{
                candidate.targetPosition.x - context.actor.position.x,
                candidate.targetPosition.y - context.actor.position.y
            };
            const double lateral = dot(offset, perpendicular);
            return resolution.command == TacticalCommandType::OverloadLeft
                ? lateral > 1e-9 : lateral < -1e-9;
        }
        return true;
    };

    const FootballActionCandidate* selected = nullptr;
    for (const auto& candidate : candidates) {
        if (!isPreferred(candidate)) continue;
        if (resolution.command == TacticalCommandType::RetainPossession) {
            if (!context.hasPossession) continue;
            if (selected == nullptr ||
                candidate.interceptionRisk < selected->interceptionRisk ||
                (candidate.interceptionRisk == selected->interceptionRisk &&
                 candidate.score > selected->score) ||
                (candidate.interceptionRisk == selected->interceptionRisk &&
                 candidate.score == selected->score &&
                 candidate.targetEntityId < selected->targetEntityId)) {
                selected = &candidate;
            }
            continue;
        }
        if (selected == nullptr || candidate.score > selected->score ||
            (candidate.score == selected->score &&
             candidate.targetEntityId < selected->targetEntityId)) {
            selected = &candidate;
        }
    }

    if (selected == nullptr) {
        return {TacticalDecisionStatus::NoLegalCandidate, std::nullopt};
    }
    return {TacticalDecisionStatus::Applied, *selected};
}

}  // namespace footballsim
