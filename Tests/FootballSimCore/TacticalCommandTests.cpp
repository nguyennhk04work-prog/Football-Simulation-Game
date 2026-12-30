#include "FootballSimCore/TacticalCommand.h"

#include <algorithm>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

TacticalCommandRequest request(
    const std::uint64_t id,
    const std::uint64_t sequence,
    const std::uint8_t team,
    const TacticalCommandType command,
    const TacticalCommandIssuer issuer,
    const std::uint64_t issued,
    const std::uint64_t expires) {
    return {id, sequence, team, command, issuer, issued, expires};
}

const TacticalCommandResolution* active(
    const TacticalCommandResolutionResult& result,
    const std::uint8_t team,
    const TacticalCommandChannel channel) {
    const auto teamIndex = static_cast<std::size_t>(team);
    const auto channelIndex = static_cast<std::size_t>(channel);
    return result.hasActive[teamIndex][channelIndex]
        ? &result.active[teamIndex][channelIndex] : nullptr;
}

void differentChannelsCanCoexistForTheSameTeam() {
    const auto result = resolveTacticalCommands({
        request(1U, 1U, 0U, TacticalCommandType::PressNow,
                TacticalCommandIssuer::HumanManager, 10U, 20U),
        request(2U, 2U, 0U, TacticalCommandType::OverloadLeft,
                TacticalCommandIssuer::HumanManager, 10U, 20U),
        request(3U, 3U, 0U, TacticalCommandType::RetainPossession,
                TacticalCommandIssuer::ManagerAutomation, 10U, 18U)
    }, 12U);
    expect(active(result, 0U, TacticalCommandChannel::DefensivePressure) != nullptr,
           "press command occupies defensive pressure channel");
    expect(active(result, 0U, TacticalCommandChannel::AttackingWidth) != nullptr,
           "overload command coexists in attacking width channel");
    expect(active(result, 0U, TacticalCommandChannel::PossessionTempo) != nullptr,
           "possession command coexists in possession tempo channel");
    expect(result.validation.size() == 3U,
           "every request receives an explicit validation disposition");
}

void humanManagerCommandOutranksManagerAutomationInSameChannel() {
    const auto result = resolveTacticalCommands({
        request(10U, 99U, 0U, TacticalCommandType::HoldShape,
                TacticalCommandIssuer::ManagerAutomation, 1U, 50U),
        request(11U, 1U, 0U, TacticalCommandType::PushForward,
                TacticalCommandIssuer::HumanManager, 2U, 30U)
    }, 5U);
    const auto* chosen = active(result, 0U, TacticalCommandChannel::TeamShape);
    expect(chosen != nullptr, "one team-shape command is resolved");
    expect(chosen != nullptr && chosen->command == TacticalCommandType::PushForward,
           "manual human-manager intent outranks automated manager intent");
    expect(chosen != nullptr && chosen->requestId == 11U,
           "resolved command retains the selected request identity");
}

void sameIssuerUsesSequenceThenStableRequestIdTieBreak() {
    const auto first = request(20U, 4U, 1U, TacticalCommandType::OverloadLeft,
        TacticalCommandIssuer::HumanManager, 1U, 30U);
    const auto second = request(21U, 5U, 1U, TacticalCommandType::OverloadRight,
        TacticalCommandIssuer::HumanManager, 1U, 30U);
    const auto third = request(19U, 5U, 1U, TacticalCommandType::OverloadLeft,
        TacticalCommandIssuer::HumanManager, 1U, 30U);
    const auto forward = resolveTacticalCommands({first, second, third}, 6U);
    const auto reverse = resolveTacticalCommands({third, second, first}, 6U);
    const auto* selectedForward = active(forward, 1U, TacticalCommandChannel::AttackingWidth);
    const auto* selectedReverse = active(reverse, 1U, TacticalCommandChannel::AttackingWidth);
    expect(selectedForward != nullptr && selectedReverse != nullptr,
           "attacking-width command is selected regardless of request order");
    expect(selectedForward != nullptr && selectedReverse != nullptr &&
           selectedForward->requestId == selectedReverse->requestId,
           "resolution is independent of input-vector ordering");
    expect(selectedForward != nullptr && selectedForward->requestId == 19U,
           "equal sequence uses the stable lowest-request-ID tie-break");
}

void expiredFutureAndMalformedRequestsAreRejected() {
    const auto result = resolveTacticalCommands({
        request(1U, 1U, 0U, TacticalCommandType::PressNow,
                TacticalCommandIssuer::HumanManager, 1U, 5U),
        request(2U, 2U, 0U, TacticalCommandType::PressNow,
                TacticalCommandIssuer::HumanManager, 9U, 20U),
        request(3U, 3U, 2U, TacticalCommandType::HoldShape,
                TacticalCommandIssuer::HumanManager, 1U, 20U),
        request(4U, 4U, 0U, TacticalCommandType::HoldShape,
                TacticalCommandIssuer::HumanManager, 5U, 5U),
        request(5U, 0U, 0U, TacticalCommandType::HoldShape,
                TacticalCommandIssuer::HumanManager, 1U, 20U)
    }, 6U);
    const auto hasStatus = [&](const TacticalCommandRequestStatus status) {
        return std::any_of(result.validation.begin(), result.validation.end(),
            [status](const auto& item) { return item.status == status; });
    };
    expect(hasStatus(TacticalCommandRequestStatus::Expired),
           "expired command is rejected");
    expect(hasStatus(TacticalCommandRequestStatus::NotYetActive),
           "future command is not applied early");
    expect(hasStatus(TacticalCommandRequestStatus::InvalidTeam),
           "team outside the two-team match domain is rejected");
    expect(hasStatus(TacticalCommandRequestStatus::InvalidTickWindow),
           "empty or reversed command lifetime is rejected");
    expect(hasStatus(TacticalCommandRequestStatus::InvalidIdentity),
           "zero request sequence is rejected");
}

void duplicateRequestIdsAreRejectedWithoutInputOrderBias() {
    const auto result = resolveTacticalCommands({
        request(7U, 1U, 0U, TacticalCommandType::PressNow,
                TacticalCommandIssuer::HumanManager, 1U, 20U),
        request(7U, 2U, 0U, TacticalCommandType::HoldShape,
                TacticalCommandIssuer::HumanManager, 1U, 20U)
    }, 3U);
    expect(std::all_of(result.validation.begin(), result.validation.end(),
        [](const auto& item) {
            return item.status == TacticalCommandRequestStatus::DuplicateRequestId;
        }), "all duplicated request identities are rejected");
    expect(active(result, 0U, TacticalCommandChannel::DefensivePressure) == nullptr &&
           active(result, 0U, TacticalCommandChannel::TeamShape) == nullptr,
           "duplicate IDs cannot leak into the active command set");
}

void teamsResolveIndependentlyAndUnknownEnumsAreRejected() {
    auto invalid = request(9U, 1U, 0U, TacticalCommandType::HoldShape,
        TacticalCommandIssuer::HumanManager, 1U, 20U);
    invalid.command = static_cast<TacticalCommandType>(255U);
    auto invalidIssuer = request(10U, 2U, 1U, TacticalCommandType::HoldShape,
        TacticalCommandIssuer::HumanManager, 1U, 20U);
    invalidIssuer.issuer = static_cast<TacticalCommandIssuer>(255U);
    const auto result = resolveTacticalCommands({
        request(1U, 1U, 0U, TacticalCommandType::TimeManagement,
                TacticalCommandIssuer::HumanManager, 1U, 20U),
        request(2U, 1U, 1U, TacticalCommandType::TimeManagement,
                TacticalCommandIssuer::HumanManager, 1U, 20U),
        invalid,
        invalidIssuer
    }, 3U);
    expect(active(result, 0U, TacticalCommandChannel::GameManagement) != nullptr,
           "team zero command resolves independently");
    expect(active(result, 1U, TacticalCommandChannel::GameManagement) != nullptr,
           "team one command resolves independently");
    expect(std::any_of(result.validation.begin(), result.validation.end(),
        [](const auto& item) { return item.status == TacticalCommandRequestStatus::InvalidCommand; }),
        "unknown command enum is rejected");
    expect(std::any_of(result.validation.begin(), result.validation.end(),
        [](const auto& item) { return item.status == TacticalCommandRequestStatus::InvalidIssuer; }),
        "unknown issuer enum is rejected");
}

}  // namespace

int main() {
    differentChannelsCanCoexistForTheSameTeam();
    humanManagerCommandOutranksManagerAutomationInSameChannel();
    sameIssuerUsesSequenceThenStableRequestIdTieBreak();
    expiredFutureAndMalformedRequestsAreRejected();
    duplicateRequestIdsAreRejectedWithoutInputOrderBias();
    teamsResolveIndependentlyAndUnknownEnumsAreRejected();
    if (failures != 0) {
        std::cerr << failures << " tactical command arbitration assertion(s) failed\n";
        return 1;
    }
    std::cout << "Tactical command arbitration tests: all tests passed\n";
}
