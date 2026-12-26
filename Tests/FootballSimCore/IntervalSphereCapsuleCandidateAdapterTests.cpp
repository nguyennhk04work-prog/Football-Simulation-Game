#include "FootballSimCore/IntervalSphereCapsuleCandidateAdapter.h"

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
IntervalVector3 point(long double x, long double y, long double z) {
    return {{x, x}, {y, y}, {z, z}};
}
IntervalAuthoritativeBodyState movingSphere(long double x, long double y,
                                             long double vx) {
    return {{point(x, y, 0.0L), point(vx, 0.0L, 0.0L)},
            point(0.0L, 0.0L, 0.0L), {1.0L, 1.0L}, {0.25L, 0.25L}};
}
IntervalCapsuleState capsule(long double startY, long double endY) {
    return {point(0.0L, startY, 0.0L),
            point(0.0L, endY, 0.0L), {0.25L, 0.25L}};
}
RootIsolationConfig config() {
    RootIsolationConfig value{};
    value.maximumBracketWidth = 1.0e-8L;
    value.allowIntervalCoefficientProbe = true;
    return value;
}

void testCertifiedBodyHitBecomesPhysicalCandidate() {
    const auto result = queryIntervalSphereCapsuleColliderCandidate(
        1, 20, movingSphere(2.0L, 0.0L, -2.0L),
        capsule(-1.0L, 1.0L), point(0.0L, 0.0L, 0.0L),
        {1.0L, 1.0L}, config());
    expect(result.query.status == IntervalColliderQueryStatus::Hit,
           "certified capsule body impact becomes Hit");
    if (result.query.status != IntervalColliderQueryStatus::Hit) return;
    expect(result.query.candidate.ballId == 1 &&
           result.query.candidate.otherBodyId == 20 &&
           result.query.candidate.target == IntervalWorldContactTarget::Player,
           "candidate retains ball and collider identity");
    expect(result.query.candidate.timeSeconds.lower <= 0.75L &&
           result.query.candidate.timeSeconds.upper >= 0.75L,
           "candidate stores physical-time bracket, not normalized time");
    expect(result.impact.has_value() &&
           result.impact->contact.normal.x.contains(1.0L),
           "Hit carries the matching impact contact enclosure");
}

void testCertifiedNoRootBecomesNoHit() {
    const auto result = queryIntervalSphereCapsuleColliderCandidate(
        1, 20, movingSphere(2.0L, 0.0L, 0.0L),
        capsule(-1.0L, 1.0L), point(0.0L, 0.0L, 0.0L),
        {1.0L, 1.0L}, config());
    expect(result.query.status == IntervalColliderQueryStatus::NoHit,
           "certified no-root over the full horizon becomes NoHit");
    expect(!result.impact.has_value(),
           "NoHit does not fabricate an impact enclosure");
}

void testInitialTangencyRemainsUncertain() {
    const auto result = queryIntervalSphereCapsuleColliderCandidate(
        1, 20, movingSphere(0.5L, 0.0L, -1.0L),
        capsule(-1.0L, 1.0L), point(0.0L, 0.0L, 0.0L),
        {1.0L, 1.0L}, config());
    expect(result.query.status == IntervalColliderQueryStatus::Uncertain,
           "initial tangency is not converted to Hit or NoHit");
}

void testExactColliderAggregationUsesAdapterResults() {
    const auto first = queryIntervalSphereCapsuleColliderCandidate(
        1, 20, movingSphere(2.0L, 0.0L, -2.0L),
        capsule(-1.0L, 1.0L), point(0.0L, 0.0L, 0.0L),
        {1.0L, 1.0L}, config());
    const auto second = queryIntervalSphereCapsuleColliderCandidate(
        1, 30, movingSphere(2.0L, 0.0L, 0.0L),
        capsule(-1.0L, 1.0L), point(0.0L, 0.0L, 0.0L),
        {1.0L, 1.0L}, config());
    const std::vector<IntervalColliderQueryResult> queries{
        first.query, second.query};
    const auto aggregate = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{20, 30}, 1,
        {1.0L, 1.0L}, 0, 8);
    expect(aggregate.status == IntervalCandidateAggregationStatus::Complete,
           "real capsule query results aggregate to a selected event");
    expect(aggregate.schedule.selected.has_value() &&
           aggregate.schedule.selected->otherBodyId == 20,
           "adapter-selected physical time reaches the common event scheduler");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testCertifiedBodyHitBecomesPhysicalCandidate();
    testCertifiedNoRootBecomesNoHit();
    testInitialTangencyRemainsUncertain();
    testExactColliderAggregationUsesAdapterResults();
    if (failures != 0) return 1;
    std::cout << "All interval sphere-capsule candidate adapter tests passed\n";
    return 0;
}
