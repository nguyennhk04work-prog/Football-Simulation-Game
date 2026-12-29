#include "FootballSimCore/BallPossession.h"

#include <algorithm>

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;

namespace {

int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}

template <typename F>
void throws(F&& function, std::string_view message) {
    try {
        function();
        expect(false, message);
    } catch (const std::exception&) {
    }
}

BallPossessionConfig makeConfig() {
    return {0.5, 1.0, 1.0, 2.0, 0.1};
}

BallPossessionCandidate candidate(
    std::uint64_t id,
    std::uint32_t team,
    double distance,
    double speed,
    double impulse,
    bool contact
) {
    return {id, team, distance, speed, impulse, contact};
}

void testAcquisitionRequiresCommittedPhysicalContactAndControlThresholds() {
    BallPossessionInput input{};
    input.deltaSeconds = 0.1;
    input.candidates = {candidate(10U, 1U, 0.2, 0.4, 0.2, true)};
    const auto result = updateBallPossession(makeConfig(), input);
    expect(result.transition == BallPossessionTransition::Acquired,
           "valid physical contact acquires possession");
    expect(result.state.ownerPlayerId && *result.state.ownerPlayerId == 10U,
           "acquisition stores stable player ID");
    expect(result.state.ownerTeamId && *result.state.ownerTeamId == 1U,
           "acquisition stores team ID");
    near(result.state.timeInPossessionSeconds, 0.0,
         "new possession starts its duration at zero");
}

void testProximityWithoutPhysicalContactDoesNotAcquire() {
    BallPossessionInput input{};
    input.candidates = {candidate(10U, 1U, 0.1, 0.1, 0.0, false)};
    const auto result = updateBallPossession(makeConfig(), input);
    expect(result.transition == BallPossessionTransition::None,
           "mere proximity cannot acquire possession");
    expect(!result.state.ownerPlayerId, "no owner is created without contact");
}

void testAcquisitionRejectsCandidatesOutsideControlThresholds() {
    BallPossessionInput input{};
    input.candidates = {
        candidate(10U, 1U, 0.6, 0.1, 0.5, true),
        candidate(11U, 1U, 0.2, 1.1, 0.5, true),
        candidate(12U, 1U, 0.2, 0.1, 0.05, true)
    };
    const auto result = updateBallPossession(makeConfig(), input);
    expect(!result.state.ownerPlayerId,
           "distance, relative speed and contact impulse thresholds are enforced");
}

void testExistingOwnerUsesWiderRetentionHysteresis() {
    BallPossessionInput input{};
    input.previous = {10U, 1U, 3.0};
    input.deltaSeconds = 0.25;
    input.candidates = {candidate(10U, 1U, 0.8, 1.5, 0.0, false)};
    const auto result = updateBallPossession(makeConfig(), input);
    expect(result.transition == BallPossessionTransition::Retained,
           "existing owner is retained within wider thresholds without new contact");
    expect(result.state.ownerPlayerId && *result.state.ownerPlayerId == 10U,
           "retention preserves owner");
    near(result.state.timeInPossessionSeconds, 3.25,
         "retention advances possession duration");
}

void testLostOwnerCanTransferToBestContactCandidate() {
    BallPossessionInput input{};
    input.previous = {10U, 1U, 2.0};
    input.candidates = {
        candidate(10U, 1U, 1.2, 2.5, 0.0, false),
        candidate(21U, 2U, 0.3, 0.5, 0.2, true),
        candidate(20U, 2U, 0.2, 0.5, 0.2, true)
    };
    const auto result = updateBallPossession(makeConfig(), input);
    expect(result.transition == BallPossessionTransition::Transferred,
           "new contact candidate receives possession after previous owner loses control");
    expect(result.state.ownerPlayerId && *result.state.ownerPlayerId == 20U,
           "equal relative speed is resolved by distance then stable player ID");
    expect(result.state.ownerTeamId && *result.state.ownerTeamId == 2U,
           "transfer updates team identity");
}

void testLostPossessionWithoutNewCandidateClearsState() {
    BallPossessionInput input{};
    input.previous = {10U, 1U, 2.0};
    input.candidates = {candidate(10U, 1U, 1.5, 3.0, 0.0, false)};
    const auto result = updateBallPossession(makeConfig(), input);
    expect(result.transition == BallPossessionTransition::Lost,
           "owner outside retention thresholds loses possession");
    expect(!result.state.ownerPlayerId && !result.state.ownerTeamId,
           "lost possession clears player and team IDs");
    near(result.state.timeInPossessionSeconds, 0.0,
         "lost possession resets duration");
}

void testAcquisitionSelectionIsIndependentOfCandidateOrder() {
    BallPossessionInput first{};
    first.candidates = {
        candidate(21U, 2U, 0.2, 0.5, 0.2, true),
        candidate(20U, 2U, 0.2, 0.5, 0.2, true)
    };
    auto second = first;
    std::reverse(second.candidates.begin(), second.candidates.end());
    const auto a = updateBallPossession(makeConfig(), first);
    const auto b = updateBallPossession(makeConfig(), second);
    expect(a.state.ownerPlayerId == b.state.ownerPlayerId &&
           a.state.ownerPlayerId && *a.state.ownerPlayerId == 20U,
           "candidate permutation preserves stable acquisition winner");
}

void testInvalidConfigurationAndInputAreRejected() {
    auto config = makeConfig();
    config.retentionMaxDistance = 0.4;
    throws([&] { (void)updateBallPossession(config, {}); },
           "retention thresholds narrower than acquisition are rejected");

    BallPossessionInput input{};
    input.candidates = {candidate(1U, 1U, -0.1, 0.0, 0.0, false)};
    throws([&] { (void)updateBallPossession(makeConfig(), input); },
           "negative candidate distance is rejected");

    input = {};
    input.candidates = {
        candidate(1U, 1U, 0.1, 0.1, 0.1, true),
        candidate(1U, 2U, 0.1, 0.1, 0.1, true)
    };
    throws([&] { (void)updateBallPossession(makeConfig(), input); },
           "duplicate candidate IDs are rejected");
}

void testPossessionDurationOverflowIsRejected() {
    BallPossessionInput input{};
    input.previous = {10U, 1U, std::numeric_limits<double>::max()};
    input.deltaSeconds = std::numeric_limits<double>::max();
    input.candidates = {candidate(10U, 1U, 0.1, 0.1, 0.0, false)};
    throws([&] { (void)updateBallPossession(makeConfig(), input); },
           "possession duration overflow is rejected");
}

}  // namespace

int main() {
    testAcquisitionRequiresCommittedPhysicalContactAndControlThresholds();
    testProximityWithoutPhysicalContactDoesNotAcquire();
    testAcquisitionRejectsCandidatesOutsideControlThresholds();
    testExistingOwnerUsesWiderRetentionHysteresis();
    testLostOwnerCanTransferToBestContactCandidate();
    testLostPossessionWithoutNewCandidateClearsState();
    testAcquisitionSelectionIsIndependentOfCandidateOrder();
    testInvalidConfigurationAndInputAreRejected();
    testPossessionDurationOverflowIsRejected();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Ball possession: all tests passed\n";
    return 0;
}
