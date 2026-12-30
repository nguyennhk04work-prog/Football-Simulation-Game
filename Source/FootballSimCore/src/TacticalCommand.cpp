#include "FootballSimCore/TacticalCommand.h"

#include <algorithm>
#include <map>

namespace footballsim {
namespace {

constexpr std::size_t channelCount =
    static_cast<std::size_t>(TacticalCommandChannel::Count);

bool validCommand(const TacticalCommandType command) noexcept {
    switch (command) {
    case TacticalCommandType::PressNow:
    case TacticalCommandType::HoldShape:
    case TacticalCommandType::PushForward:
    case TacticalCommandType::OverloadLeft:
    case TacticalCommandType::OverloadRight:
    case TacticalCommandType::RetainPossession:
    case TacticalCommandType::TimeManagement:
        return true;
    }
    return false;
}

bool validIssuer(const TacticalCommandIssuer issuer) noexcept {
    return issuer == TacticalCommandIssuer::ManagerAutomation ||
        issuer == TacticalCommandIssuer::HumanManager;
}

unsigned int issuerPriority(const TacticalCommandIssuer issuer) noexcept {
    return issuer == TacticalCommandIssuer::HumanManager ? 2U : 1U;
}

bool outranks(
    const TacticalCommandRequest& candidate,
    const TacticalCommandRequest& incumbent) noexcept {
    const auto candidatePriority = issuerPriority(candidate.issuer);
    const auto incumbentPriority = issuerPriority(incumbent.issuer);
    if (candidatePriority != incumbentPriority) {
        return candidatePriority > incumbentPriority;
    }
    if (candidate.sequence != incumbent.sequence) {
        return candidate.sequence > incumbent.sequence;
    }
    // Stable final tie-break independent of input-vector order.
    return candidate.requestId < incumbent.requestId;
}

}  // namespace

TacticalCommandChannel tacticalCommandChannel(
    const TacticalCommandType command) {
    switch (command) {
    case TacticalCommandType::PressNow:
        return TacticalCommandChannel::DefensivePressure;
    case TacticalCommandType::HoldShape:
    case TacticalCommandType::PushForward:
        return TacticalCommandChannel::TeamShape;
    case TacticalCommandType::OverloadLeft:
    case TacticalCommandType::OverloadRight:
        return TacticalCommandChannel::AttackingWidth;
    case TacticalCommandType::RetainPossession:
        return TacticalCommandChannel::PossessionTempo;
    case TacticalCommandType::TimeManagement:
        return TacticalCommandChannel::GameManagement;
    }
    return TacticalCommandChannel::Count;
}

TacticalCommandResolutionResult resolveTacticalCommands(
    const std::vector<TacticalCommandRequest>& requests,
    const std::uint64_t currentTick) {
    TacticalCommandResolutionResult result{};
    std::map<std::uint64_t, std::size_t> requestIdCounts;
    for (const auto& request : requests) {
        if (request.requestId != 0U) ++requestIdCounts[request.requestId];
    }

    std::array<std::array<TacticalCommandRequest, channelCount>, 2U> selected{};
    std::array<std::array<bool, channelCount>, 2U> hasSelected{};

    result.validation.reserve(requests.size());
    for (const auto& request : requests) {
        TacticalCommandRequestStatus status = TacticalCommandRequestStatus::Accepted;
        if (request.requestId == 0U || request.sequence == 0U) {
            status = TacticalCommandRequestStatus::InvalidIdentity;
        } else if (requestIdCounts[request.requestId] > 1U) {
            status = TacticalCommandRequestStatus::DuplicateRequestId;
        } else if (request.teamId > 1U) {
            status = TacticalCommandRequestStatus::InvalidTeam;
        } else if (!validCommand(request.command)) {
            status = TacticalCommandRequestStatus::InvalidCommand;
        } else if (!validIssuer(request.issuer)) {
            status = TacticalCommandRequestStatus::InvalidIssuer;
        } else if (request.expiresAtTick <= request.issuedAtTick) {
            status = TacticalCommandRequestStatus::InvalidTickWindow;
        } else if (request.issuedAtTick > currentTick) {
            status = TacticalCommandRequestStatus::NotYetActive;
        } else if (request.expiresAtTick <= currentTick) {
            status = TacticalCommandRequestStatus::Expired;
        }

        result.validation.push_back({request.requestId, status});
        if (status != TacticalCommandRequestStatus::Accepted) continue;

        const auto channel = tacticalCommandChannel(request.command);
        const auto channelIndex = static_cast<std::size_t>(channel);
        const auto teamIndex = static_cast<std::size_t>(request.teamId);
        if (!hasSelected[teamIndex][channelIndex] ||
            outranks(request, selected[teamIndex][channelIndex])) {
            selected[teamIndex][channelIndex] = request;
            hasSelected[teamIndex][channelIndex] = true;
        }
    }

    for (std::size_t team = 0U; team < 2U; ++team) {
        for (std::size_t channel = 0U; channel < channelCount; ++channel) {
            if (!hasSelected[team][channel]) continue;
            const auto& request = selected[team][channel];
            result.active[team][channel] = {
                request.teamId,
                static_cast<TacticalCommandChannel>(channel),
                request.command,
                request.issuer,
                request.requestId,
                request.sequence,
                request.issuedAtTick,
                request.expiresAtTick
            };
            result.hasActive[team][channel] = true;
        }
    }
    return result;
}

}  // namespace footballsim
