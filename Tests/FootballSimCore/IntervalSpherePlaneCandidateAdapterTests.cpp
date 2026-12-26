#include "FootballSimCore/IntervalSpherePlaneCandidateAdapter.h"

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
IntervalAuthoritativeBodyState sphere(long double z, long double vz,
                                      long double az) {
    return {{point(0.0L, 0.0L, z), point(0.0L, 0.0L, vz)},
            point(0.0L, 0.0L, az), {1.0L, 1.0L}, {0.5L, 0.5L}};
}
IntervalPlaneState floorPlane() {
    return {point(0.0L, 0.0L, 1.0L), {0.0L, 0.0L}};
}

void testCertifiedPlaneHitBecomesStaticPlaneCandidate() {
    const auto result = queryIntervalSpherePlaneColliderCandidate(
        1, 90, sphere(2.0L, 0.0L, -8.0L), floorPlane(), {1.0L, 1.0L});
    expect(result.query.status == IntervalColliderQueryStatus::Hit,
           "certified plane impact becomes Hit");
    if (result.query.status != IntervalColliderQueryStatus::Hit) return;
    expect(result.query.candidate.ballId == 1 &&
           result.query.candidate.otherBodyId == 90 &&
           result.query.candidate.target == IntervalWorldContactTarget::StaticPlane,
           "candidate preserves ball, plane identity and static-plane target");
    const long double expected = 0.61237243569579452455L;
    expect(result.query.candidate.timeSeconds.lower <= expected &&
           result.query.candidate.timeSeconds.upper >= expected,
           "physical-time enclosure contains analytic plane impact time");
    expect(result.impact.has_value() && result.contact.has_value(),
           "Hit carries impact state and plane contact geometry");
    if (result.contact) {
        expect(result.contact->normalFromPlaneToSphere.z.contains(1.0L),
               "plane contact normal encloses the upward unit normal");
        expect(result.contact->point.z.contains(0.0L),
               "plane contact point encloses the plane surface");
    }
}

void testCertifiedPlaneNoHitMapsToNoHit() {
    const auto result = queryIntervalSpherePlaneColliderCandidate(
        1, 90, sphere(2.0L, 1.0L, 0.0L), floorPlane(), {1.0L, 1.0L});
    expect(result.query.status == IntervalColliderQueryStatus::NoHit,
           "certified root-free plane query maps to NoHit");
    expect(!result.impact && !result.contact,
           "NoHit does not fabricate impact data");
}

void testInitialPlaneOverlapRemainsUncertain() {
    const auto result = queryIntervalSpherePlaneColliderCandidate(
        1, 90, sphere(0.25L, 0.0L, 0.0L), floorPlane(), {1.0L, 1.0L});
    expect(result.query.status == IntervalColliderQueryStatus::Uncertain,
           "interval plane query does not guess initial overlap response");
}

void testInvalidIdentityIsRejected() {
    const auto result = queryIntervalSpherePlaneColliderCandidate(
        90, 90, sphere(2.0L, 0.0L, -8.0L), floorPlane(), {1.0L, 1.0L});
    expect(result.query.status == IntervalColliderQueryStatus::InvalidInput,
           "ball and static plane IDs must be distinct");
}

void testStaticPlaneCandidateReachesCommonScheduler() {
    const auto hit = queryIntervalSpherePlaneColliderCandidate(
        1, 90, sphere(2.0L, 0.0L, -8.0L), floorPlane(), {1.0L, 1.0L});
    const auto miss = queryIntervalSpherePlaneColliderCandidate(
        1, 91, sphere(2.0L, 1.0L, 0.0L), floorPlane(), {1.0L, 1.0L});
    const std::vector<IntervalColliderQueryResult> queries{hit.query, miss.query};
    const auto aggregate = aggregateIntervalColliderCandidates(
        queries, std::vector<std::uint64_t>{90, 91}, 1,
        {1.0L, 1.0L}, 0, 8);
    expect(aggregate.status == IntervalCandidateAggregationStatus::Complete,
           "plane adapter outcomes form a complete candidate set");
    expect(aggregate.schedule.selected.has_value() &&
           aggregate.schedule.selected->target == IntervalWorldContactTarget::StaticPlane &&
           aggregate.schedule.selected->otherBodyId == 90,
           "static-plane candidate passes through common strict scheduler");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testCertifiedPlaneHitBecomesStaticPlaneCandidate();
    testCertifiedPlaneNoHitMapsToNoHit();
    testInitialPlaneOverlapRemainsUncertain();
    testInvalidIdentityIsRejected();
    testStaticPlaneCandidateReachesCommonScheduler();
    if (failures != 0) return 1;
    std::cout << "All interval sphere-plane candidate adapter tests passed\n";
    return 0;
}
