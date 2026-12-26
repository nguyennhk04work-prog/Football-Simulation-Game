#include "FootballSimCore/IntervalContactEventScheduler.h"

#include <iostream>
#include <string_view>

using namespace footballsim::detail;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

IntervalContactEventCandidate candidate(long double lower, long double upper,
                                        std::uint64_t id) {
    return {{lower, upper}, 1U, id, IntervalWorldContactTarget::Player};
}

void testSelectsStrictlyEarliestCandidate() {
    const std::vector<IntervalContactEventCandidate> candidates{
        candidate(0.40L, 0.45L, 20U),
        candidate(0.10L, 0.20L, 10U),
        candidate(0.60L, 0.70L, 30U)};
    const auto result = selectEarliestIntervalContactEvent(
        candidates, {1.0L, 1.0L}, 0U, 8U, true);
    expect(result.status == IntervalContactScheduleStatus::Selected &&
           result.selected && result.selected->otherBodyId == 10U,
           "selects the bracket strictly before every competitor");
}

void testOverlappingEarliestBracketsRemainUncertain() {
    const std::vector<IntervalContactEventCandidate> candidates{
        candidate(0.10L, 0.25L, 10U),
        candidate(0.20L, 0.30L, 20U),
        candidate(0.60L, 0.70L, 30U)};
    const auto result = selectEarliestIntervalContactEvent(
        candidates, {1.0L, 1.0L}, 0U, 8U, true);
    expect(result.status == IntervalContactScheduleStatus::Uncertain &&
           !result.selected,
           "overlapping earliest TOI brackets are not tie-broken");
}

void testEmptyCandidateSetRequiresCompletenessProof() {
    const std::vector<IntervalContactEventCandidate> none{};
    const auto incomplete = selectEarliestIntervalContactEvent(
        none, {1.0L, 1.0L}, 0U, 8U, false);
    const auto complete = selectEarliestIntervalContactEvent(
        none, {1.0L, 1.0L}, 0U, 8U, true);
    expect(incomplete.status == IntervalContactScheduleStatus::Uncertain,
           "empty incomplete set cannot prove no event");
    expect(complete.status == IntervalContactScheduleStatus::NoEvent,
           "empty complete set proves no event in this segment");
}

void testCandidateMustFitGuaranteedRemainingHorizon() {
    const std::vector<IntervalContactEventCandidate> candidates{
        candidate(0.40L, 0.60L, 10U)};
    const auto result = selectEarliestIntervalContactEvent(
        candidates, {0.50L, 0.75L}, 0U, 8U, true);
    expect(result.status == IntervalContactScheduleStatus::Uncertain,
           "candidate beyond guaranteed horizon remains uncertain");
}

void testIterationBudgetAndInvalidCandidateFailClosed() {
    const std::vector<IntervalContactEventCandidate> one{
        candidate(0.10L, 0.20L, 10U)};
    const auto exhausted = selectEarliestIntervalContactEvent(
        one, {1.0L, 1.0L}, 4U, 4U, true);
    expect(exhausted.status ==
           IntervalContactScheduleStatus::ContactIterationLimitReached,
           "contact iteration budget is enforced");

    const std::vector<IntervalContactEventCandidate> invalid{
        candidate(-0.10L, 0.20L, 10U)};
    const auto rejected = selectEarliestIntervalContactEvent(
        invalid, {1.0L, 1.0L}, 0U, 4U, true);
    expect(rejected.status == IntervalContactScheduleStatus::InvalidInput,
           "negative event time is rejected");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\n";
        return 1;
    }
    testSelectsStrictlyEarliestCandidate();
    testOverlappingEarliestBracketsRemainUncertain();
    testEmptyCandidateSetRequiresCompletenessProof();
    testCandidateMustFitGuaranteedRemainingHorizon();
    testIterationBudgetAndInvalidCandidateFailClosed();
    if (failures != 0) return 1;
    std::cout << "All interval contact event scheduler tests passed\n";
    return 0;
}
