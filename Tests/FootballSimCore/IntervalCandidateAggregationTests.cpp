#include "FootballSimCore/IntervalCandidateAggregation.h"

#include <iostream>
#include <string_view>
#include <vector>

using namespace footballsim::detail;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
IntervalContactEventCandidate candidate(
    std::uint64_t collider, long double lower, long double upper) {
    return {{lower, upper}, 1, collider, IntervalWorldContactTarget::Player};
}
IntervalColliderQueryResult hit(
    std::uint64_t collider, long double lower, long double upper) {
    return {collider, IntervalColliderQueryStatus::Hit,
            candidate(collider, lower, upper)};
}
IntervalColliderQueryResult noHit(std::uint64_t collider) {
    return {collider, IntervalColliderQueryStatus::NoHit, {}};
}

void testCompleteQueriesSelectStrictlyEarliestCandidate() {
    const std::vector<IntervalColliderQueryResult> queries{
        hit(20, 0.2L, 0.3L), hit(30, 0.5L, 0.6L), noHit(40)
    };
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30, 40}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::Complete,
           "complete collider query set produces a selected event");
    expect(result.schedule.status == IntervalContactScheduleStatus::Selected &&
           result.schedule.selected.has_value() &&
           result.schedule.selected->otherBodyId == 20,
           "strictly earliest certified candidate is selected");
}

void testAllCertifiedNoHitQueriesProveNoEvent() {
    const std::vector<IntervalColliderQueryResult> queries{
        noHit(20), noHit(30), noHit(40)
    };
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30, 40}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::NoEvent,
           "all eligible colliders proving no hit yields NoEvent");
}

void testMissingQueryCannotProveNoEvent() {
    const std::vector<IntervalColliderQueryResult> queries{noHit(20), noHit(30)};
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30, 40}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::InvalidInput,
           "missing eligible collider result rejects completeness");
}

void testUncertainColliderPoisonsEntireCandidateSet() {
    const std::vector<IntervalColliderQueryResult> queries{
        hit(20, 0.2L, 0.3L),
        {30, IntervalColliderQueryStatus::Uncertain, {}}
    };
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::Uncertain,
           "one uncertain collider prevents selecting another candidate");
}

void testUnexpectedColliderCannotSubstituteForEligibleCollider() {
    const std::vector<IntervalColliderQueryResult> queries{
        noHit(20), noHit(99)
    };
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::InvalidInput,
           "unexpected collider cannot substitute for an eligible collider");
}

void testDuplicateColliderIdsAreRejected() {
    const std::vector<IntervalColliderQueryResult> queries{
        noHit(20), noHit(20)
    };
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::InvalidInput,
           "duplicate collider results cannot fake complete coverage");
}

void testCandidateIdentityMustMatchQueriedCollider() {
    const std::vector<IntervalColliderQueryResult> queries{
        {20, IntervalColliderQueryStatus::Hit, candidate(30, 0.2L, 0.3L)}
    };
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::InvalidInput,
           "candidate identity must match its queried collider");
}

void testOverlappingCandidateBracketsRemainUncertain() {
    const std::vector<IntervalColliderQueryResult> queries{
        hit(20, 0.2L, 0.4L), hit(30, 0.3L, 0.5L)
    };
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30}, 1, {1.0L, 1.0L}, 0, 8);
    expect(result.status == IntervalCandidateAggregationStatus::Uncertain,
           "overlapping TOI brackets cannot be tie-broken");
}

void testIterationLimitIsPropagated() {
    const std::vector<IntervalColliderQueryResult> queries{noHit(20)};
    const auto result = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20}, 1, {1.0L, 1.0L}, 8, 8);
    expect(result.status ==
               IntervalCandidateAggregationStatus::ContactIterationLimitReached,
           "contact iteration budget is enforced by the scheduler");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\n";
        return 1;
    }
    testCompleteQueriesSelectStrictlyEarliestCandidate();
    testAllCertifiedNoHitQueriesProveNoEvent();
    testMissingQueryCannotProveNoEvent();
    testUncertainColliderPoisonsEntireCandidateSet();
    testDuplicateColliderIdsAreRejected();
    testUnexpectedColliderCannotSubstituteForEligibleCollider();
    testCandidateIdentityMustMatchQueriedCollider();
    testOverlappingCandidateBracketsRemainUncertain();
    testIterationLimitIsPropagated();
    if (failures != 0) return 1;
    std::cout << "All interval candidate aggregation tests passed\n";
    return 0;
}
