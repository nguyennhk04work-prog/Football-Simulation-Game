#include "FootballSimCore/TeamCoordination.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>

namespace footballsim {
namespace {

bool supportedRole(FootballIntentType intent, TeamCoordinationRole& role) noexcept {
    switch (intent) {
    case FootballIntentType::Press:
        role = TeamCoordinationRole::PressTarget;
        return true;
    case FootballIntentType::Cover:
        role = TeamCoordinationRole::CoverThreat;
        return true;
    case FootballIntentType::Support:
        role = TeamCoordinationRole::OfferSupport;
        return true;
    case FootballIntentType::Recover:
        role = TeamCoordinationRole::RecoverShape;
        return true;
    case FootballIntentType::Pass:
    case FootballIntentType::Carry:
    case FootballIntentType::Shoot:
        return false;
    }
    return false;
}

bool validIntent(FootballIntentType intent) noexcept {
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

bool requiresEntityTarget(FootballIntentType intent) noexcept {
    return intent == FootballIntentType::Press ||
        intent == FootballIntentType::Cover;
}

bool valid(const TeamCandidateInput& input) noexcept {
    const auto& candidate = input.candidate;
    return input.teamId <= 1U &&
        input.sourceEntityId != 0U &&
        validIntent(candidate.intent) &&
        (!requiresEntityTarget(candidate.intent) ||
         (candidate.targetEntityId != 0U &&
          candidate.targetEntityId != input.sourceEntityId)) &&
        candidate.targetPosition.isFinite() &&
        std::isfinite(candidate.sourceConfidence) &&
        candidate.sourceConfidence >= 0.0 && candidate.sourceConfidence <= 1.0 &&
        std::isfinite(candidate.score) && candidate.score >= 0.0 && candidate.score <= 1.0 &&
        std::isfinite(candidate.interceptionRisk) &&
        candidate.interceptionRisk >= 0.0 && candidate.interceptionRisk <= 1.0 &&
        std::isfinite(candidate.targetBeliefAgeSeconds) &&
        candidate.targetBeliefAgeSeconds >= 0.0;
}

}  // namespace

std::vector<TeamCoordinationSignal> planTeamCoordinationSignals(
    const DifficultyProfile& profile,
    const std::vector<TeamCandidateInput>& inputs
) {
    const auto budget = profile.policy().coordinationSignalBudget;
    std::vector<TeamCoordinationSignal> signals;

    // Input validity is independent of whether this profile emits signals.
    // A disabled budget must not turn malformed/unknown candidates into a
    // silently accepted no-op.
    for (const auto& input : inputs) {
        if (!valid(input)) {
            throw std::invalid_argument("invalid team candidate input");
        }
    }
    if (budget == 0U || inputs.empty()) return signals;
    signals.reserve(std::min<std::size_t>(budget, inputs.size()));

    using Key = std::tuple<std::uint8_t, TeamCoordinationRole, std::uint64_t>;
    std::map<Key, TeamCoordinationSignal> assignments;
    for (const auto& input : inputs) {
        TeamCoordinationRole role{};
        if (!supportedRole(input.candidate.intent, role)) continue;

        const bool threatRole = role == TeamCoordinationRole::PressTarget ||
            role == TeamCoordinationRole::CoverThreat;
        const std::uint64_t keyEntity = threatRole
            ? input.candidate.targetEntityId : input.sourceEntityId;
        if (threatRole && keyEntity == 0U) {
            throw std::invalid_argument("press/cover coordination requires a target entity");
        }
        const Key key{input.teamId, role, keyEntity};
        const TeamCoordinationSignal proposed{
            input.teamId,
            input.sourceEntityId,
            input.candidate.targetEntityId,
            role,
            input.candidate.targetPosition,
            input.candidate.score
        };
        const auto found = assignments.find(key);
        if (found == assignments.end()) {
            assignments.emplace(key, proposed);
        } else if (proposed.priority > found->second.priority ||
                   (proposed.priority == found->second.priority &&
                    proposed.sourceEntityId < found->second.sourceEntityId)) {
            found->second = proposed;
        }
    }

    signals.reserve(assignments.size());
    for (const auto& [key, signal] : assignments) {
        (void)key;
        signals.push_back(signal);
    }
    std::sort(signals.begin(), signals.end(), [](const auto& lhs, const auto& rhs) {
        if (lhs.priority != rhs.priority) return lhs.priority > rhs.priority;
        if (lhs.teamId != rhs.teamId) return lhs.teamId < rhs.teamId;
        if (lhs.role != rhs.role) return lhs.role < rhs.role;
        if (lhs.targetEntityId != rhs.targetEntityId)
            return lhs.targetEntityId < rhs.targetEntityId;
        return lhs.sourceEntityId < rhs.sourceEntityId;
    });

    // A player cannot execute two distinct team-role assignments in the same
    // decision frame (for example, press one opponent and cover another).
    // Resolve source conflicts by globally sorted priority with stable tie-breaks.
    std::set<std::pair<std::uint8_t, std::uint64_t>> assignedSources;
    std::vector<TeamCoordinationSignal> selected;
    selected.reserve(std::min<std::size_t>(budget, signals.size()));
    for (const auto& signal : signals) {
        if (!assignedSources.emplace(signal.teamId, signal.sourceEntityId).second) {
            continue;
        }
        selected.push_back(signal);
        if (selected.size() == budget) break;
    }
    return selected;
}

}  // namespace footballsim
