#include "FootballSimCore/ContactManifold.h"

#include <cmath>
#include <iostream>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

bool close(double a, double b, double tolerance = 1e-9) {
    return std::abs(a - b) <= tolerance;
}

NormalManifoldConstraint constraint(std::uint64_t id, Vec3 normal,
                                    Vec3 targetVelocity = {},
                                    double targetInverseMass = 0.0) {
    return {ManifoldTargetKind::PlayerCapsule, id, 0U,
            ContactGeometry{normal, {}, 0.0},
            CollisionBodyState{targetVelocity, targetInverseMass}};
}

void testOrthogonalImpactContactsConverge() {
    const CollisionBodyState ball{{-3.0, -4.0, 2.0}, 1.0};
    const std::vector<NormalManifoldConstraint> contacts{
        constraint(2U, {0.0, 1.0, 0.0}),
        constraint(1U, {1.0, 0.0, 0.0})};
    const auto result = solveNormalImpactManifold(ball, contacts, 0.0, 16U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "orthogonal impact manifold converges");
    expect(close(result.ballVelocity.x, 0.0) && close(result.ballVelocity.y, 0.0) &&
               close(result.ballVelocity.z, 2.0),
           "orthogonal constraints remove only inward normal velocity");
    expect(result.accumulatedNormalImpulses.size() == 2U,
           "manifold reports one accumulated impulse per input constraint");
}

void testImpactRestitutionIsAppliedOnce() {
    const CollisionBodyState ball{{-5.0, 0.0, 0.0}, 1.0};
    const std::vector<NormalManifoldConstraint> contacts{
        constraint(7U, {1.0, 0.0, 0.0})};
    const auto result = solveNormalImpactManifold(ball, contacts, 0.5, 8U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "single-contact restitution solve converges");
    expect(close(result.ballVelocity.x, 2.5),
           "impact restitution target is based on pre-solve incoming velocity");
}

void testDynamicTargetReceivesOppositeImpulse() {
    const CollisionBodyState ball{{-2.0, 0.0, 0.0}, 1.0};
    const std::vector<NormalManifoldConstraint> contacts{
        constraint(3U, {1.0, 0.0, 0.0}, {}, 1.0)};
    const auto result = solveNormalImpactManifold(ball, contacts, 0.0, 8U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "dynamic target impact converges");
    expect(close(result.ballVelocity.x, -1.0) &&
               close(result.targetVelocities.front().x, -1.0),
           "equal-mass target receives equal and opposite velocity change");
}

void testMultipleFeaturesShareOneDynamicTargetState() {
    const CollisionBodyState ball{{-2.0, -4.0, 0.0}, 1.0};
    auto xContact = constraint(42U, {1.0, 0.0, 0.0}, {}, 1.0);
    auto yContact = constraint(42U, {0.0, 1.0, 0.0}, {}, 1.0);
    xContact.featureId = 1U;
    yContact.featureId = 2U;
    const auto result = solveNormalImpactManifold(
        ball, {xContact, yContact}, 0.0, 16U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "multiple features on one dynamic target converge");
    expect(result.targetVelocities.size() == 2U &&
               close(result.targetVelocities[0].x, -1.0) &&
               close(result.targetVelocities[0].y, -2.0) &&
               close(result.targetVelocities[1].x, -1.0) &&
               close(result.targetVelocities[1].y, -2.0),
           "all features expose the same accumulated target-body velocity");
    expect(close(result.ballVelocity.x, -1.0) &&
               close(result.ballVelocity.y, -2.0),
           "shared target state couples impulses across its contact features");
}

void testSharedTargetSolutionIsPermutationInvariant() {
    const CollisionBodyState ball{{-2.0, -4.0, 0.0}, 1.0};
    auto xContact = constraint(42U, {1.0, 0.0, 0.0}, {}, 1.0);
    auto yContact = constraint(42U, {0.0, 1.0, 0.0}, {}, 1.0);
    xContact.featureId = 1U;
    yContact.featureId = 2U;

    const auto forward = solveNormalImpactManifold(
        ball, {xContact, yContact}, 0.0, 16U, 1e-10);
    const auto reversed = solveNormalImpactManifold(
        ball, {yContact, xContact}, 0.0, 16U, 1e-10);
    expect(forward.status == ManifoldSolveStatus::Converged &&
               reversed.status == ManifoldSolveStatus::Converged,
           "permuted features on one shared target both converge");
    expect(close(forward.ballVelocity.x, reversed.ballVelocity.x) &&
               close(forward.ballVelocity.y, reversed.ballVelocity.y) &&
               close(forward.ballVelocity.z, reversed.ballVelocity.z),
           "shared-target solution is invariant to input feature order");
    expect(forward.targetVelocities.size() == 2U &&
               reversed.targetVelocities.size() == 2U &&
               close(forward.targetVelocities[0].x, reversed.targetVelocities[1].x) &&
               close(forward.targetVelocities[0].y, reversed.targetVelocities[1].y) &&
               close(forward.targetVelocities[1].x, reversed.targetVelocities[0].x) &&
               close(forward.targetVelocities[1].y, reversed.targetVelocities[0].y),
           "target velocities remain aligned with each input feature after permutation");
}

void testSolverDoesNotConvergeWithActiveConstraintOverspeed() {
    const CollisionBodyState ball{{4.99899712, 0.02972545, 0.0}, 1.0};
    auto first = constraint(91U, {-0.3170370370725296, -0.9484131573972766, 0.0}, {}, 1.0);
    auto second = constraint(91U, {-0.0893436977420391, -0.9960008552575541, 0.0}, {}, 1.0);
    auto third = constraint(91U, {-0.7057771366192552, -0.7084339301766432, 0.0}, {}, 1.0);
    first.featureId = 1U;
    second.featureId = 2U;
    third.featureId = 3U;

    const auto result = solveNormalImpactManifold(
        ball, {first, second, third}, 0.0, 1U, 1e-9);
    expect(result.status == ManifoldSolveStatus::IterationLimit,
           "active constraints above restitution target prevent false convergence");
    expect(result.maxConstraintResidual > 1e-3,
           "residual includes active-impulse equality violation");
}

void testSameTargetRejectsInconsistentInitialBodyState() {
    auto first = constraint(77U, {1.0, 0.0, 0.0}, {}, 1.0);
    auto second = constraint(77U, {0.0, 1.0, 0.0}, {0.0, 1.0, 0.0}, 1.0);
    first.featureId = 1U;
    second.featureId = 2U;
    const auto result = solveNormalImpactManifold(
        {{-1.0, -1.0, 0.0}, 1.0}, {first, second}, 0.0, 8U, 1e-10);
    expect(result.status == ManifoldSolveStatus::InvalidInput,
           "same target identity with conflicting initial states is rejected");
}

void testInputPermutationDoesNotChangeSolution() {
    const CollisionBodyState ball{{-3.0, -4.0, 0.0}, 1.0};
    const auto a = constraint(10U, {1.0, 0.0, 0.0});
    const auto b = constraint(20U, {0.0, 1.0, 0.0});
    const auto first = solveNormalImpactManifold(ball, {a, b}, 0.0, 16U, 1e-10);
    const auto second = solveNormalImpactManifold(ball, {b, a}, 0.0, 16U, 1e-10);
    expect(first.status == ManifoldSolveStatus::Converged &&
               second.status == ManifoldSolveStatus::Converged,
           "permuted manifolds both converge");
    expect(close(first.ballVelocity.x, second.ballVelocity.x) &&
               close(first.ballVelocity.y, second.ballVelocity.y) &&
               close(first.ballVelocity.z, second.ballVelocity.z),
           "stable target ordering makes solution independent of input order");
}

void testObliqueManifoldReplayIsBitwiseDeterministic() {
    const CollisionBodyState ball{{-3.0, -4.0, -2.0}, 1.0};
    const auto a = constraint(11U, {1.0, 0.0, 0.0});
    const auto b = constraint(22U, {0.5, 0.8660254037844386, 0.0});
    const auto c = constraint(33U, {0.0, 0.0, 1.0});

    const auto first = solveNormalImpactManifold(ball, {a, b, c}, 0.0, 128U, 1e-10);
    const auto replay = solveNormalImpactManifold(ball, {a, b, c}, 0.0, 128U, 1e-10);
    const auto permuted = solveNormalImpactManifold(ball, {c, a, b}, 0.0, 128U, 1e-10);

    expect(first.status == ManifoldSolveStatus::Converged &&
               replay.status == ManifoldSolveStatus::Converged &&
               permuted.status == ManifoldSolveStatus::Converged,
           "oblique manifold converges on repeated and permuted runs");
    expect(first.iterations == replay.iterations &&
               first.maxConstraintResidual == replay.maxConstraintResidual &&
               first.ballVelocity.x == replay.ballVelocity.x &&
               first.ballVelocity.y == replay.ballVelocity.y &&
               first.ballVelocity.z == replay.ballVelocity.z &&
               first.accumulatedNormalImpulses == replay.accumulatedNormalImpulses,
           "identical manifold replay is bitwise deterministic");
    expect(first.iterations == permuted.iterations &&
               first.maxConstraintResidual == permuted.maxConstraintResidual &&
               first.ballVelocity.x == permuted.ballVelocity.x &&
               first.ballVelocity.y == permuted.ballVelocity.y &&
               first.ballVelocity.z == permuted.ballVelocity.z,
           "stable contact identity ordering makes oblique solve permutation deterministic");
    expect(first.accumulatedNormalImpulses.size() == 3U &&
               permuted.accumulatedNormalImpulses.size() == 3U &&
               first.accumulatedNormalImpulses[0] == permuted.accumulatedNormalImpulses[1] &&
               first.accumulatedNormalImpulses[1] == permuted.accumulatedNormalImpulses[2] &&
               first.accumulatedNormalImpulses[2] == permuted.accumulatedNormalImpulses[0],
           "permuted replay keeps impulses aligned with original contact identities");
}

void testSupportAccelerationCancelsInwardGravity() {
    const std::vector<ContactGeometry> contacts{
        {{0.0, 0.0, 1.0}, {}, 0.0}};
    const auto result = solveStaticSupportAcceleration(
        {0.0, 0.0, -9.81}, contacts, 8U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "single static support acceleration converges");
    expect(close(result.acceleration.z, 0.0),
           "static support cancels inward acceleration");
}

void testSupportAccelerationHandlesMultipleNormals() {
    const std::vector<ContactGeometry> contacts{
        {{1.0, 0.0, 0.0}, {}, 0.0},
        {{0.0, 1.0, 0.0}, {}, 0.0}};
    const auto result = solveStaticSupportAcceleration(
        {-4.0, -7.0, -3.0}, contacts, 8U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "multi-normal support acceleration converges");
    expect(close(result.acceleration.x, 0.0) &&
               close(result.acceleration.y, 0.0) &&
               close(result.acceleration.z, -3.0),
           "support manifold projects only constrained acceleration components");
}

void testSeparatingAccelerationIsUnchanged() {
    const std::vector<ContactGeometry> contacts{
        {{0.0, 0.0, 1.0}, {}, 0.0}};
    const auto result = solveStaticSupportAcceleration(
        {0.0, 0.0, 3.0}, contacts, 8U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged &&
               close(result.acceleration.z, 3.0),
           "outward acceleration is not damped by support solver");
}


void testSharedEventTimeSelectionIsDeterministic() {
    const auto first = selectSharedContactEventTime(numeric::Interval::bounds(0.2, 0.4));
    const auto second = selectSharedContactEventTime(numeric::Interval::bounds(0.2, 0.4));
    expect(first.status == SharedEventTimeStatus::Selected &&
               close(first.timeFraction, 0.3) &&
               first.timeFraction == second.timeFraction,
           "shared event time selects a deterministic common-intersection midpoint");

    const auto singleton = selectSharedContactEventTime(
        numeric::Interval::bounds(0.25, 0.25));
    expect(singleton.status == SharedEventTimeStatus::Selected &&
               close(singleton.timeFraction, 0.25),
           "singleton common intersection selects its only time");
}

void testSharedEventTimeRejectsInvalidIntersection() {
    const auto outside = selectSharedContactEventTime(
        numeric::Interval::bounds(-0.1, 0.2));
    const auto invalid = selectSharedContactEventTime(numeric::Interval::invalid());
    expect(outside.status == SharedEventTimeStatus::InvalidInput &&
               invalid.status == SharedEventTimeStatus::InvalidInput,
           "invalid or out-of-range common intersection is rejected");
}


CertifiedContactGeometryTolerances sharedGeometryTolerances() {
    return {1e-5, 1e-5, 1e-5, 1e-8};
}

SharedGeometryCandidate sharedGeometryCandidate(
    std::uint64_t id, double x, numeric::Interval time) {
    return {ManifoldTargetKind::PlayerCapsule, id, 0U,
            CapsuleCollider{{x, -2.0, 0.0}, {x, 2.0, 0.0}, 0.5},
            {}, time};
}

void testSharedGeometryManifoldCertifiesAllContactsAtOneTime() {
    const std::vector<SharedGeometryCandidate> candidates{
        sharedGeometryCandidate(2U, 0.0, numeric::Interval::bounds(0.2, 0.4)),
        sharedGeometryCandidate(1U, 0.0, numeric::Interval::bounds(0.3, 0.5))};
    const auto result = certifySharedContactGeometryManifold(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, candidates, 0.5,
        sharedGeometryTolerances());

    expect(result.status == SharedGeometryManifoldStatus::Certified &&
               result.contacts.size() == 2U,
           "all contacts in common TOI cluster certify atomically");
    expect(close(result.sharedTimeFraction, 0.35) &&
               result.contacts[0].geometry.eventTimeFraction.lower() == 0.35 &&
               result.contacts[0].geometry.eventTimeFraction.upper() == 0.35 &&
               result.contacts[1].geometry.eventTimeFraction.lower() == 0.35 &&
               result.contacts[1].geometry.eventTimeFraction.upper() == 0.35,
           "every geometry enclosure uses the exact same selected event time");
    expect(result.contacts[0].targetId == 1U && result.contacts[1].targetId == 2U,
           "certified contacts are returned in stable identity order");
}

void testSharedGeometryManifoldRejectsWholeClusterOnOneBadContact() {
    const std::vector<SharedGeometryCandidate> candidates{
        sharedGeometryCandidate(1U, 0.0, numeric::Interval::bounds(0.2, 0.4)),
        sharedGeometryCandidate(2U, 0.01, numeric::Interval::bounds(0.3, 0.5))};
    const auto result = certifySharedContactGeometryManifold(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, candidates, 0.5,
        sharedGeometryTolerances());

    expect(result.status == SharedGeometryManifoldStatus::Uncertain &&
               result.contacts.empty(),
           "one residual failure rejects the entire manifold without partial contacts");
}

void testSharedGeometryManifoldRejectsMissingCommonTime() {
    const std::vector<SharedGeometryCandidate> candidates{
        sharedGeometryCandidate(1U, 0.0, numeric::Interval::bounds(0.0, 0.6)),
        sharedGeometryCandidate(2U, 0.0, numeric::Interval::bounds(0.4, 1.0)),
        sharedGeometryCandidate(3U, 0.0, numeric::Interval::bounds(0.8, 1.0))};
    const auto result = certifySharedContactGeometryManifold(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, candidates, 1.0,
        sharedGeometryTolerances());

    expect(result.status == SharedGeometryManifoldStatus::Uncertain &&
               result.contacts.empty(),
           "pairwise-overlapping candidate intervals without a common intersection are rejected");
}

void testSharedGeometryManifoldRejectsInvalidGeometryInput() {
    auto bad = sharedGeometryCandidate(
        1U, 0.0, numeric::Interval::bounds(0.2, 0.4));
    bad.capsuleAtStart.radius = -1.0;
    const auto result = certifySharedContactGeometryManifold(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, {bad}, 0.5,
        sharedGeometryTolerances());
    expect(result.status == SharedGeometryManifoldStatus::InvalidInput &&
               result.contacts.empty(),
           "invalid candidate geometry fails closed");
}

void testSharedGeometryManifoldRejectsUnsupportedTargetKind() {
    auto unsupported = sharedGeometryCandidate(
        1U, 0.0, numeric::Interval::bounds(0.2, 0.4));
    unsupported.targetKind = ManifoldTargetKind::StaticPlane;
    const auto result = certifySharedContactGeometryManifold(
        {-1.0, 0.0, 0.0}, {}, {}, 1.0, 0.5, {unsupported}, 0.5,
        sharedGeometryTolerances());
    expect(result.status == SharedGeometryManifoldStatus::InvalidInput &&
               result.contacts.empty(),
           "capsule-only geometry coordinator rejects unsupported target kinds");
}

void testEarliestTOIClusterRequiresCommonIntersection() {
    const std::vector<ContactTimeCandidate> candidates{
        {ManifoldTargetKind::PlayerCapsule, 2U, 0U, numeric::Interval::bounds(0.2, 0.2000000002)},
        {ManifoldTargetKind::StaticPlane, 0U, 0U, numeric::Interval::bounds(0.2000000001, 0.2000000003)}};
    const auto result = clusterEarliestContactTimes(candidates, 1e-9);
    expect(result.status == TimeClusterStatus::Clustered &&
               result.candidateIndices.size() == 2U,
           "overlapping TOI brackets with common intersection form one manifold");
    expect(result.commonIntersection.contains(0.20000000015),
           "cluster preserves common TOI intersection");
}

void testPairwiseOverlapWithoutCommonIntersectionFailsClosed() {
    const std::vector<ContactTimeCandidate> candidates{
        {ManifoldTargetKind::PlayerCapsule, 1U, 0U, numeric::Interval::bounds(0.0, 0.6)},
        {ManifoldTargetKind::PlayerCapsule, 2U, 0U, numeric::Interval::bounds(0.4, 1.0)},
        {ManifoldTargetKind::PlayerCapsule, 3U, 0U, numeric::Interval::bounds(0.8, 1.0)}};
    const auto result = clusterEarliestContactTimes(candidates, 1.0);
    expect(result.status == TimeClusterStatus::Uncertain &&
               result.candidateIndices.empty(),
           "pairwise-overlapping brackets without a common intersection are uncertain");
}

void testTOIHullWidthLimitFailsClosed() {
    const std::vector<ContactTimeCandidate> candidates{
        {ManifoldTargetKind::PlayerCapsule, 1U, 0U, numeric::Interval::bounds(0.1, 0.5)},
        {ManifoldTargetKind::PlayerCapsule, 2U, 0U, numeric::Interval::bounds(0.4, 0.8)}};
    const auto result = clusterEarliestContactTimes(candidates, 0.5);
    expect(result.status == TimeClusterStatus::Uncertain,
           "common intersection does not override excessive temporal hull width");
}

void testSeparatedLaterTOIIsNotAddedToEarliestCluster() {
    const std::vector<ContactTimeCandidate> candidates{
        {ManifoldTargetKind::PlayerCapsule, 9U, 0U, numeric::Interval::bounds(0.1, 0.1000000002)},
        {ManifoldTargetKind::PlayerCapsule, 2U, 0U, numeric::Interval::bounds(0.3, 0.3000000002)}};
    const auto result = clusterEarliestContactTimes(candidates, 1e-9);
    expect(result.status == TimeClusterStatus::Clustered &&
               result.candidateIndices.size() == 1U &&
               candidates[result.candidateIndices.front()].targetId == 9U,
           "later disjoint TOI remains outside earliest contact manifold");
}

void testDuplicateStableContactIdentityIsRejected() {
    const CollisionBodyState ball{{-2.0, -1.0, 0.0}, 1.0};
    const auto duplicateA = constraint(5U, {1.0, 0.0, 0.0});
    const auto duplicateB = constraint(5U, {0.0, 1.0, 0.0});
    const auto solve = solveNormalImpactManifold(
        ball, {duplicateA, duplicateB}, 0.0, 8U, 1e-10);
    expect(solve.status == ManifoldSolveStatus::InvalidInput,
           "duplicate stable contact identities are rejected by the PGS solver");

    const std::vector<ContactTimeCandidate> duplicateCandidates{
        {ManifoldTargetKind::PlayerCapsule, 5U, 0U,
         numeric::Interval::bounds(0.2, 0.2000000001)},
        {ManifoldTargetKind::PlayerCapsule, 5U, 0U,
         numeric::Interval::bounds(0.2, 0.2000000001)}};
    const auto cluster = clusterEarliestContactTimes(duplicateCandidates, 1e-8);
    expect(cluster.status == TimeClusterStatus::InvalidInput &&
               cluster.candidateIndices.empty(),
           "duplicate stable candidate identities are rejected by TOI clustering");
}

void testInvalidTargetKindIsRejectedAtSolverBoundaries() {
    auto invalidConstraint = constraint(12U, {1.0, 0.0, 0.0});
    invalidConstraint.targetKind = static_cast<ManifoldTargetKind>(255U);
    const auto solve = solveNormalImpactManifold(
        {{-1.0, 0.0, 0.0}, 1.0}, {invalidConstraint}, 0.0, 8U, 1e-10);
    expect(solve.status == ManifoldSolveStatus::InvalidInput,
           "PGS rejects target kinds outside the declared enum");

    const std::vector<ContactTimeCandidate> invalidCandidates{
        {static_cast<ManifoldTargetKind>(255U), 12U, 0U,
         numeric::Interval::bounds(0.2, 0.2000000001)}};
    const auto cluster = clusterEarliestContactTimes(invalidCandidates, 1e-8);
    expect(cluster.status == TimeClusterStatus::InvalidInput &&
               cluster.candidateIndices.empty(),
           "TOI clustering rejects target kinds outside the declared enum");
}

void testInvalidAndZeroBudgetInputsFailClosed() {
    const auto invalid = solveStaticSupportAcceleration(
        {0.0, 0.0, -1.0}, {{{0.0, 0.0, 2.0}, {}, 0.0}}, 8U, 1e-10);
    expect(invalid.status == ManifoldSolveStatus::InvalidInput,
           "non-unit contact normal is rejected");
    const auto noBudget = solveStaticSupportAcceleration(
        {0.0, 0.0, -1.0}, {{{0.0, 0.0, 1.0}, {}, 0.0}}, 0U, 1e-10);
    expect(noBudget.status == ManifoldSolveStatus::InvalidInput,
           "zero solver budget is rejected");
}

void testCoupledSupportAppliesEqualAndOppositeAcceleration() {
    CoupledSupportConstraint contact{
        ManifoldTargetKind::PlayerCapsule, 31U, 0U,
        ContactGeometry{{1.0, 0.0, 0.0}, {}, 0.0},
        CollisionBodyState{{}, 1.0}, {}};
    const auto result = solveCoupledSupportAcceleration(
        CollisionBodyState{{}, 1.0}, {-10.0, 0.0, 0.0},
        {contact}, 16U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "single dynamic support constraint converges");
    expect(result.targetAccelerations.size() == 1U &&
               close(result.ballAcceleration.x, -5.0) &&
               close(result.targetAccelerations[0].x, -5.0),
           "support acceleration is coupled across ball and dynamic player");
    expect(result.accumulatedSupportMultipliers.size() == 1U &&
               close(result.accumulatedSupportMultipliers[0], 5.0),
           "coupled support reports its non-negative multiplier");
    const double ballMomentumRate = result.ballAcceleration.x / 1.0;
    const double playerMomentumRate = result.targetAccelerations[0].x / 1.0;
    expect(close(ballMomentumRate + playerMomentumRate, -10.0),
           "internal support contributions cancel while external ball acceleration remains");
    expect(close(result.ballAcceleration.x - result.targetAccelerations[0].x, 0.0),
           "coupled support satisfies unilateral relative-normal acceleration");
}

void testCoupledSupportPreservesExternalTargetAcceleration() {
    CoupledSupportConstraint contact{
        ManifoldTargetKind::PlayerCapsule, 32U, 0U,
        ContactGeometry{{1.0, 0.0, 0.0}, {}, 0.0},
        CollisionBodyState{{}, 2.0}, {0.0, 0.0, 3.0}};
    const auto result = solveCoupledSupportAcceleration(
        CollisionBodyState{{}, 1.0}, {-9.0, 0.0, 0.0},
        {contact}, 16U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "coupled support with external target acceleration converges");
    expect(result.targetAccelerations.size() == 1U &&
               close(result.targetAccelerations[0].z, 3.0),
           "support solve preserves caller-supplied tangential/external target acceleration");
    expect(close(result.ballAcceleration.x - result.targetAccelerations[0].x, 0.0),
           "coupled support cancels inward relative normal acceleration");
}

void testCoupledSupportIsPermutationInvariantAndSharesTargetState() {
    CoupledSupportConstraint x{
        ManifoldTargetKind::PlayerCapsule, 44U, 1U,
        ContactGeometry{{1.0, 0.0, 0.0}, {}, 0.0},
        CollisionBodyState{{}, 1.0}, {}};
    CoupledSupportConstraint y{
        ManifoldTargetKind::PlayerCapsule, 44U, 2U,
        ContactGeometry{{0.0, 1.0, 0.0}, {}, 0.0},
        CollisionBodyState{{}, 1.0}, {}};
    const CollisionBodyState ball{{}, 1.0};
    const Vec3 external{-4.0, -6.0, 0.0};
    const auto forward = solveCoupledSupportAcceleration(ball, external, {x, y}, 32U, 1e-10);
    const auto reverse = solveCoupledSupportAcceleration(ball, external, {y, x}, 32U, 1e-10);
    expect(forward.status == ManifoldSolveStatus::Converged &&
               reverse.status == ManifoldSolveStatus::Converged,
           "multi-feature coupled support converges under either input order");
    expect(forward.targetAccelerations.size() == 2U &&
               reverse.targetAccelerations.size() == 2U &&
               close(forward.ballAcceleration.x, reverse.ballAcceleration.x) &&
               close(forward.ballAcceleration.y, reverse.ballAcceleration.y) &&
               close(forward.targetAccelerations[0].x, reverse.targetAccelerations[1].x) &&
               close(forward.targetAccelerations[0].y, reverse.targetAccelerations[1].y),
           "shared target acceleration is deterministic and aligned with input features");
}

void testCoupledSupportRejectsNoEffectiveMassAndConflictingTargetState() {
    CoupledSupportConstraint immovable{
        ManifoldTargetKind::PlayerCapsule, 51U, 0U,
        ContactGeometry{{1.0, 0.0, 0.0}, {}, 0.0},
        CollisionBodyState{{}, 0.0}, {}};
    const auto noMass = solveCoupledSupportAcceleration(
        CollisionBodyState{{}, 0.0}, {-1.0, 0.0, 0.0},
        {immovable}, 8U, 1e-10);
    expect(noMass.status == ManifoldSolveStatus::NoEffectiveMass,
           "coupled support rejects constraints with zero effective inverse mass");

    auto first = immovable;
    auto second = immovable;
    first.featureId = 1U;
    second.featureId = 2U;
    second.targetExternalAcceleration = {0.0, 1.0, 0.0};
    const auto inconsistent = solveCoupledSupportAcceleration(
        CollisionBodyState{{}, 1.0}, {-1.0, 0.0, 0.0},
        {first, second}, 8U, 1e-10);
    expect(inconsistent.status == ManifoldSolveStatus::InvalidInput,
           "features sharing a target must agree on external acceleration snapshot");
}


void testMultiBodyImpactConservesClosedSystemMomentumAndDissipatesEnergy() {
    const CollisionBodyState ball{{-3.0, -4.0, 2.0}, 0.5}; // mass = 2 kg
    const auto xTarget = constraint(101U, {1.0, 0.0, 0.0}, {}, 1.0); // mass = 1 kg
    const auto yTarget = constraint(202U, {0.0, 1.0, 0.0}, {}, 0.5); // mass = 2 kg
    const std::vector<NormalManifoldConstraint> contacts{xTarget, yTarget};

    const auto result = solveNormalImpactManifold(ball, contacts, 0.0, 16U, 1e-10);
    expect(result.status == ManifoldSolveStatus::Converged,
           "orthogonal two-target dynamic impact manifold converges");
    expect(result.targetVelocities.size() == 2U &&
               result.accumulatedNormalImpulses.size() == 2U,
           "multi-body result returns one velocity and impulse per target contact");
    if (result.targetVelocities.size() != 2U ||
        result.accumulatedNormalImpulses.size() != 2U) return;

    const double beforeMomentumX = 2.0 * ball.velocity.x;
    const double beforeMomentumY = 2.0 * ball.velocity.y;
    const double beforeMomentumZ = 2.0 * ball.velocity.z;
    const double afterMomentumX = 2.0 * result.ballVelocity.x +
                                  1.0 * result.targetVelocities[0].x +
                                  2.0 * result.targetVelocities[1].x;
    const double afterMomentumY = 2.0 * result.ballVelocity.y +
                                  1.0 * result.targetVelocities[0].y +
                                  2.0 * result.targetVelocities[1].y;
    const double afterMomentumZ = 2.0 * result.ballVelocity.z +
                                  1.0 * result.targetVelocities[0].z +
                                  2.0 * result.targetVelocities[1].z;
    expect(close(afterMomentumX, beforeMomentumX),
           "closed ball-plus-two-target system conserves x momentum");
    expect(close(afterMomentumY, beforeMomentumY),
           "closed ball-plus-two-target system conserves y momentum");
    expect(close(afterMomentumZ, beforeMomentumZ),
           "closed ball-plus-two-target system conserves z momentum");

    const double energyBefore =
        0.5 * 2.0 * (ball.velocity.x * ball.velocity.x +
                     ball.velocity.y * ball.velocity.y +
                     ball.velocity.z * ball.velocity.z);
    const double energyAfter =
        0.5 * 2.0 * (result.ballVelocity.x * result.ballVelocity.x +
                     result.ballVelocity.y * result.ballVelocity.y +
                     result.ballVelocity.z * result.ballVelocity.z) +
        0.5 * 1.0 * (result.targetVelocities[0].x * result.targetVelocities[0].x +
                     result.targetVelocities[0].y * result.targetVelocities[0].y +
                     result.targetVelocities[0].z * result.targetVelocities[0].z) +
        0.5 * 2.0 * (result.targetVelocities[1].x * result.targetVelocities[1].x +
                     result.targetVelocities[1].y * result.targetVelocities[1].y +
                     result.targetVelocities[1].z * result.targetVelocities[1].z);
    expect(energyAfter <= energyBefore + 1e-9,
           "zero-restitution closed multi-body impact does not create kinetic energy");
    expect(result.accumulatedNormalImpulses[0] >= 0.0 &&
               result.accumulatedNormalImpulses[1] >= 0.0,
           "unilateral manifold impulses remain non-negative");
}


void testObliqueDynamicMultiTargetManifoldConservesMomentumAndIsPermutationInvariant() {
    const CollisionBodyState ball{{-3.0, -4.0, 1.0}, 1.0};
    const auto firstContact = constraint(301U, {1.0, 0.0, 0.0}, {}, 1.0);
    const auto secondContact = constraint(
        302U, {0.6, 0.8, 0.0}, {}, 0.5);
    const auto forward = solveNormalImpactManifold(
        ball, {firstContact, secondContact}, 0.0, 256U, 1e-10);
    const auto reversed = solveNormalImpactManifold(
        ball, {secondContact, firstContact}, 0.0, 256U, 1e-10);

    expect(forward.status == ManifoldSolveStatus::Converged &&
               reversed.status == ManifoldSolveStatus::Converged,
           "oblique two-target dynamic manifold converges under either input order");
    expect(forward.targetVelocities.size() == 2U &&
               reversed.targetVelocities.size() == 2U,
           "oblique manifold returns both dynamic target velocities");
    if (forward.targetVelocities.size() != 2U ||
        reversed.targetVelocities.size() != 2U) return;

    expect(close(forward.ballVelocity.x, reversed.ballVelocity.x) &&
               close(forward.ballVelocity.y, reversed.ballVelocity.y) &&
               close(forward.ballVelocity.z, reversed.ballVelocity.z),
           "oblique coupled solution is invariant to contact input permutation");
    expect(close(forward.targetVelocities[0].x, reversed.targetVelocities[1].x) &&
               close(forward.targetVelocities[0].y, reversed.targetVelocities[1].y) &&
               close(forward.targetVelocities[1].x, reversed.targetVelocities[0].x) &&
               close(forward.targetVelocities[1].y, reversed.targetVelocities[0].y),
           "oblique target velocities remain associated with stable target identities");

    const double momentumBeforeX = ball.velocity.x + 1.0 * 0.0 + 2.0 * 0.0;
    const double momentumBeforeY = ball.velocity.y + 1.0 * 0.0 + 2.0 * 0.0;
    const double momentumBeforeZ = ball.velocity.z;
    const double momentumAfterX = forward.ballVelocity.x +
        forward.targetVelocities[0].x + 2.0 * forward.targetVelocities[1].x;
    const double momentumAfterY = forward.ballVelocity.y +
        forward.targetVelocities[0].y + 2.0 * forward.targetVelocities[1].y;
    const double momentumAfterZ = forward.ballVelocity.z +
        forward.targetVelocities[0].z + 2.0 * forward.targetVelocities[1].z;
    expect(close(momentumAfterX, momentumBeforeX) &&
               close(momentumAfterY, momentumBeforeY) &&
               close(momentumAfterZ, momentumBeforeZ),
           "oblique closed three-body manifold conserves total momentum");

    const double energyBefore = 0.5 *
        (ball.velocity.x * ball.velocity.x +
         ball.velocity.y * ball.velocity.y +
         ball.velocity.z * ball.velocity.z);
    const double energyAfter = 0.5 *
        (forward.ballVelocity.x * forward.ballVelocity.x +
         forward.ballVelocity.y * forward.ballVelocity.y +
         forward.ballVelocity.z * forward.ballVelocity.z) +
        0.5 * (forward.targetVelocities[0].x * forward.targetVelocities[0].x +
               forward.targetVelocities[0].y * forward.targetVelocities[0].y +
               forward.targetVelocities[0].z * forward.targetVelocities[0].z) +
        (forward.targetVelocities[1].x * forward.targetVelocities[1].x +
         forward.targetVelocities[1].y * forward.targetVelocities[1].y +
         forward.targetVelocities[1].z * forward.targetVelocities[1].z);
    expect(energyAfter <= energyBefore + 1e-9,
           "zero-restitution oblique manifold does not create kinetic energy");
    expect(forward.accumulatedNormalImpulses.size() == 2U &&
               forward.accumulatedNormalImpulses[0] >= 0.0 &&
               forward.accumulatedNormalImpulses[1] >= 0.0,
           "oblique unilateral contact impulses remain non-negative");
}


void testObliqueManifoldStressMatrixPreservesInvariantsAndPermutation() {
    const CollisionBodyState ball{{-3.0, -4.0, 1.0}, 1.0};
    const std::vector<std::size_t> contactCounts{4U, 8U, 16U, 24U};

    for (const std::size_t count : contactCounts) {
        std::vector<NormalManifoldConstraint> contacts;
        contacts.reserve(count);
        for (std::size_t i = 0; i < count; ++i) {
            const double angle = 6.28318530717958647692 *
                static_cast<double>(i) / static_cast<double>(count);
            const double inverseMass =
                0.25 + 0.125 * static_cast<double>(i % 5U);
            contacts.push_back(constraint(
                1000U + static_cast<std::uint64_t>(i),
                {std::cos(angle), std::sin(angle), 0.0}, {}, inverseMass));
        }

        const auto forward = solveNormalImpactManifold(
            ball, contacts, 0.0, 4096U, 1e-9);
        std::vector<NormalManifoldConstraint> reversedContacts(
            contacts.rbegin(), contacts.rend());
        const auto reversed = solveNormalImpactManifold(
            ball, reversedContacts, 0.0, 4096U, 1e-9);

        expect(forward.status == ManifoldSolveStatus::Converged &&
                   reversed.status == ManifoldSolveStatus::Converged,
               "oblique stress matrix converges for forward and reversed contact order");
        if (forward.status != ManifoldSolveStatus::Converged ||
            reversed.status != ManifoldSolveStatus::Converged ||
            forward.targetVelocities.size() != count ||
            reversed.targetVelocities.size() != count ||
            forward.accumulatedNormalImpulses.size() != count ||
            reversed.accumulatedNormalImpulses.size() != count) {
            continue;
        }

        expect(close(forward.ballVelocity.x, reversed.ballVelocity.x) &&
                   close(forward.ballVelocity.y, reversed.ballVelocity.y) &&
                   close(forward.ballVelocity.z, reversed.ballVelocity.z),
               "stress matrix ball result is invariant to contact permutation");

        double momentumX = forward.ballVelocity.x;
        double momentumY = forward.ballVelocity.y;
        double momentumZ = forward.ballVelocity.z;
        double kineticEnergy = 0.5 *
            (forward.ballVelocity.x * forward.ballVelocity.x +
             forward.ballVelocity.y * forward.ballVelocity.y +
             forward.ballVelocity.z * forward.ballVelocity.z);
        for (std::size_t i = 0; i < count; ++i) {
            const std::size_t reverseIndex = count - 1U - i;
            const double inverseMass = contacts[i].targetBody.inverseMass;
            const double targetMass = 1.0 / inverseMass;
            const Vec3& target = forward.targetVelocities[i];
            const Vec3& permutedTarget = reversed.targetVelocities[reverseIndex];
            expect(close(target.x, permutedTarget.x) &&
                       close(target.y, permutedTarget.y) &&
                       close(target.z, permutedTarget.z),
                   "stress matrix target velocity remains aligned with stable identity");
            expect(forward.accumulatedNormalImpulses[i] >= 0.0 &&
                       close(forward.accumulatedNormalImpulses[i],
                             reversed.accumulatedNormalImpulses[reverseIndex]),
                   "stress matrix unilateral impulses remain non-negative and permutation-stable");

            momentumX += targetMass * target.x;
            momentumY += targetMass * target.y;
            momentumZ += targetMass * target.z;
            kineticEnergy += 0.5 * targetMass *
                (target.x * target.x + target.y * target.y + target.z * target.z);
        }

        expect(close(momentumX, ball.velocity.x) &&
                   close(momentumY, ball.velocity.y) &&
                   close(momentumZ, ball.velocity.z),
               "stress matrix conserves closed-system momentum on all axes");
        const double initialEnergy = 0.5 *
            (ball.velocity.x * ball.velocity.x +
             ball.velocity.y * ball.velocity.y +
             ball.velocity.z * ball.velocity.z);
        expect(kineticEnergy <= initialEnergy + 1e-8,
               "stress matrix does not create kinetic energy at zero restitution");
    }
}


void testSharedTargetFeatureStressMatrixPreservesInvariantsAndPermutation() {
    const CollisionBodyState ball{{-3.0, -4.0, 1.0}, 1.0};
    const std::vector<std::size_t> featureCounts{4U, 8U, 16U};

    for (const std::size_t count : featureCounts) {
        std::vector<NormalManifoldConstraint> contacts;
        contacts.reserve(count);
        for (std::size_t i = 0; i < count; ++i) {
            const double angle = 6.28318530717958647692 *
                static_cast<double>(i) / static_cast<double>(count);
            auto contact = constraint(
                700U, {std::cos(angle), std::sin(angle), 0.0}, {}, 0.5);
            contact.featureId = static_cast<std::uint32_t>(i + 1U);
            contacts.push_back(contact);
        }

        const auto forward = solveNormalImpactManifold(
            ball, contacts, 0.0, 8192U, 1e-8);
        std::vector<NormalManifoldConstraint> reversedContacts(
            contacts.rbegin(), contacts.rend());
        const auto reversed = solveNormalImpactManifold(
            ball, reversedContacts, 0.0, 8192U, 1e-8);

        expect(forward.status == ManifoldSolveStatus::Converged &&
                   reversed.status == ManifoldSolveStatus::Converged,
               "shared-target feature stress converges for forward and reversed order");
        if (forward.status != ManifoldSolveStatus::Converged ||
            reversed.status != ManifoldSolveStatus::Converged ||
            forward.targetVelocities.size() != count ||
            reversed.targetVelocities.size() != count ||
            forward.accumulatedNormalImpulses.size() != count ||
            reversed.accumulatedNormalImpulses.size() != count) {
            continue;
        }

        expect(close(forward.ballVelocity.x, reversed.ballVelocity.x) &&
                   close(forward.ballVelocity.y, reversed.ballVelocity.y) &&
                   close(forward.ballVelocity.z, reversed.ballVelocity.z),
               "shared-target feature solution is invariant to input permutation");

        const Vec3& sharedTargetVelocity = forward.targetVelocities.front();
        const double momentumX = forward.ballVelocity.x +
            2.0 * sharedTargetVelocity.x;
        const double momentumY = forward.ballVelocity.y +
            2.0 * sharedTargetVelocity.y;
        const double momentumZ = forward.ballVelocity.z +
            2.0 * sharedTargetVelocity.z;
        const double initialEnergy = 0.5 *
            (ball.velocity.x * ball.velocity.x +
             ball.velocity.y * ball.velocity.y +
             ball.velocity.z * ball.velocity.z);
        const double finalEnergy = 0.5 *
            (forward.ballVelocity.x * forward.ballVelocity.x +
             forward.ballVelocity.y * forward.ballVelocity.y +
             forward.ballVelocity.z * forward.ballVelocity.z) +
            (sharedTargetVelocity.x * sharedTargetVelocity.x +
             sharedTargetVelocity.y * sharedTargetVelocity.y +
             sharedTargetVelocity.z * sharedTargetVelocity.z);

        for (std::size_t i = 0; i < count; ++i) {
            const std::size_t reverseIndex = count - 1U - i;
            const Vec3& target = forward.targetVelocities[i];
            const Vec3& permutedTarget = reversed.targetVelocities[reverseIndex];
            expect(close(target.x, sharedTargetVelocity.x) &&
                       close(target.y, sharedTargetVelocity.y) &&
                       close(target.z, sharedTargetVelocity.z),
                   "all features of one target expose the same accumulated body velocity");
            expect(close(target.x, permutedTarget.x) &&
                       close(target.y, permutedTarget.y) &&
                       close(target.z, permutedTarget.z) &&
                       close(forward.accumulatedNormalImpulses[i],
                             reversed.accumulatedNormalImpulses[reverseIndex]) &&
                       forward.accumulatedNormalImpulses[i] >= 0.0,
                   "shared-target feature impulses remain non-negative and identity-stable");
        }

        expect(close(momentumX, ball.velocity.x) &&
                   close(momentumY, ball.velocity.y) &&
                   close(momentumZ, ball.velocity.z),
               "shared-target feature stress conserves closed-system momentum");
        expect(finalEnergy <= initialEnergy + 1e-8,
               "shared-target feature stress does not create kinetic energy at zero restitution");
    }
}


void testMixedSharedAndDistinctTargetNetworkPreservesInvariantsAndPermutation() {
    const CollisionBodyState ball{{-3.0, -4.0, -2.0}, 1.0};
    auto sharedX = constraint(700U, {1.0, 0.0, 0.0}, {}, 0.5);
    auto sharedY = constraint(700U, {0.0, 1.0, 0.0}, {}, 0.5);
    auto distinctZ = constraint(701U, {0.0, 0.0, 1.0}, {}, 0.25);
    sharedX.featureId = 1U;
    sharedY.featureId = 2U;
    distinctZ.featureId = 1U;
    const std::vector<NormalManifoldConstraint> contacts{
        sharedX, sharedY, distinctZ};

    const auto forward = solveNormalImpactManifold(
        ball, contacts, 0.0, 256U, 1e-9);
    const std::vector<NormalManifoldConstraint> reversedContacts{
        distinctZ, sharedY, sharedX};
    const auto reversed = solveNormalImpactManifold(
        ball, reversedContacts, 0.0, 256U, 1e-9);

    expect(forward.status == ManifoldSolveStatus::Converged &&
               reversed.status == ManifoldSolveStatus::Converged,
           "mixed shared/distinct target network converges in both input orders");
    if (forward.status != ManifoldSolveStatus::Converged ||
        reversed.status != ManifoldSolveStatus::Converged ||
        forward.targetVelocities.size() != 3U ||
        reversed.targetVelocities.size() != 3U ||
        forward.accumulatedNormalImpulses.size() != 3U ||
        reversed.accumulatedNormalImpulses.size() != 3U) {
        return;
    }

    expect(close(forward.ballVelocity.x, reversed.ballVelocity.x) &&
               close(forward.ballVelocity.y, reversed.ballVelocity.y) &&
               close(forward.ballVelocity.z, reversed.ballVelocity.z),
           "mixed target network ball response is permutation invariant");

    const Vec3& sharedTarget = forward.targetVelocities[0];
    const Vec3& distinctTarget = forward.targetVelocities[2];
    expect(close(sharedTarget.x, forward.targetVelocities[1].x) &&
               close(sharedTarget.y, forward.targetVelocities[1].y) &&
               close(sharedTarget.z, forward.targetVelocities[1].z),
           "multiple features of target 700 share one accumulated body velocity");
    for (std::size_t i = 0; i < contacts.size(); ++i) {
        const std::size_t reverseIndex = contacts.size() - 1U - i;
        const Vec3& target = forward.targetVelocities[i];
        const Vec3& permutedTarget = reversed.targetVelocities[reverseIndex];
        expect(close(target.x, permutedTarget.x) &&
                   close(target.y, permutedTarget.y) &&
                   close(target.z, permutedTarget.z) &&
                   close(forward.accumulatedNormalImpulses[i],
                         reversed.accumulatedNormalImpulses[reverseIndex]) &&
                   forward.accumulatedNormalImpulses[i] >= 0.0,
               "mixed network target velocities and impulses remain identity-stable");
    }

    const double momentumX = forward.ballVelocity.x + 2.0 * sharedTarget.x +
        4.0 * distinctTarget.x;
    const double momentumY = forward.ballVelocity.y + 2.0 * sharedTarget.y +
        4.0 * distinctTarget.y;
    const double momentumZ = forward.ballVelocity.z + 2.0 * sharedTarget.z +
        4.0 * distinctTarget.z;
    expect(close(momentumX, ball.velocity.x) &&
               close(momentumY, ball.velocity.y) &&
               close(momentumZ, ball.velocity.z),
           "mixed shared/distinct target network conserves closed-system momentum");

    const double initialEnergy = 0.5 *
        (ball.velocity.x * ball.velocity.x +
         ball.velocity.y * ball.velocity.y +
         ball.velocity.z * ball.velocity.z);
    const double finalEnergy = 0.5 *
        (forward.ballVelocity.x * forward.ballVelocity.x +
         forward.ballVelocity.y * forward.ballVelocity.y +
         forward.ballVelocity.z * forward.ballVelocity.z) +
        (sharedTarget.x * sharedTarget.x + sharedTarget.y * sharedTarget.y +
         sharedTarget.z * sharedTarget.z) +
        2.0 * (distinctTarget.x * distinctTarget.x +
               distinctTarget.y * distinctTarget.y +
               distinctTarget.z * distinctTarget.z);
    expect(finalEnergy <= initialEnergy + 1e-8,
           "mixed target network does not create kinetic energy at zero restitution");
}


void testObliqueMixedSharedTargetNetworkPreservesInvariantsAndPermutation() {
    const CollisionBodyState ball{{-4.0, -3.0, -2.0}, 1.0};
    auto sharedA = constraint(800U, {1.0, 0.0, 0.0}, {}, 0.5);
    auto sharedB = constraint(800U, {0.7071067811865475,
                                     0.7071067811865475, 0.0}, {}, 0.5);
    auto distinctC = constraint(801U, {0.0, 0.7071067811865475,
                                       0.7071067811865475}, {}, 0.25);
    sharedA.featureId = 11U;
    sharedB.featureId = 12U;
    distinctC.featureId = 21U;
    const std::vector<NormalManifoldConstraint> contacts{
        sharedA, sharedB, distinctC};

    const auto forward = solveNormalImpactManifold(
        ball, contacts, 0.0, 4096U, 1e-9);
    const std::vector<NormalManifoldConstraint> reversedContacts{
        distinctC, sharedB, sharedA};
    const auto reversed = solveNormalImpactManifold(
        ball, reversedContacts, 0.0, 4096U, 1e-9);

    expect(forward.status == ManifoldSolveStatus::Converged &&
               reversed.status == ManifoldSolveStatus::Converged,
           "oblique mixed shared/distinct target network converges in both orders");
    if (forward.status != ManifoldSolveStatus::Converged ||
        reversed.status != ManifoldSolveStatus::Converged ||
        forward.targetVelocities.size() != 3U ||
        reversed.targetVelocities.size() != 3U ||
        forward.accumulatedNormalImpulses.size() != 3U ||
        reversed.accumulatedNormalImpulses.size() != 3U) {
        return;
    }

    expect(close(forward.ballVelocity.x, reversed.ballVelocity.x) &&
               close(forward.ballVelocity.y, reversed.ballVelocity.y) &&
               close(forward.ballVelocity.z, reversed.ballVelocity.z),
           "oblique mixed network ball response is permutation invariant");

    const Vec3& sharedTarget = forward.targetVelocities[0];
    const Vec3& distinctTarget = forward.targetVelocities[2];
    expect(close(sharedTarget.x, forward.targetVelocities[1].x) &&
               close(sharedTarget.y, forward.targetVelocities[1].y) &&
               close(sharedTarget.z, forward.targetVelocities[1].z),
           "oblique shared-target features expose one accumulated body velocity");

    for (std::size_t i = 0; i < contacts.size(); ++i) {
        const std::size_t reverseIndex = contacts.size() - 1U - i;
        const Vec3& target = forward.targetVelocities[i];
        const Vec3& permutedTarget = reversed.targetVelocities[reverseIndex];
        expect(close(target.x, permutedTarget.x) &&
                   close(target.y, permutedTarget.y) &&
                   close(target.z, permutedTarget.z) &&
                   close(forward.accumulatedNormalImpulses[i],
                         reversed.accumulatedNormalImpulses[reverseIndex]) &&
                   forward.accumulatedNormalImpulses[i] >= 0.0,
               "oblique mixed network keeps feature outputs identity-stable and impulses non-negative");
    }

    const double momentumX = forward.ballVelocity.x +
        2.0 * sharedTarget.x + 4.0 * distinctTarget.x;
    const double momentumY = forward.ballVelocity.y +
        2.0 * sharedTarget.y + 4.0 * distinctTarget.y;
    const double momentumZ = forward.ballVelocity.z +
        2.0 * sharedTarget.z + 4.0 * distinctTarget.z;
    expect(close(momentumX, ball.velocity.x) &&
               close(momentumY, ball.velocity.y) &&
               close(momentumZ, ball.velocity.z),
           "oblique mixed network conserves closed-system momentum");

    const double initialEnergy = 0.5 *
        (ball.velocity.x * ball.velocity.x +
         ball.velocity.y * ball.velocity.y +
         ball.velocity.z * ball.velocity.z);
    const double finalEnergy = 0.5 *
        (forward.ballVelocity.x * forward.ballVelocity.x +
         forward.ballVelocity.y * forward.ballVelocity.y +
         forward.ballVelocity.z * forward.ballVelocity.z) +
        (sharedTarget.x * sharedTarget.x + sharedTarget.y * sharedTarget.y +
         sharedTarget.z * sharedTarget.z) +
        2.0 * (distinctTarget.x * distinctTarget.x +
               distinctTarget.y * distinctTarget.y +
               distinctTarget.z * distinctTarget.z);
    expect(finalEnergy <= initialEnergy + 1e-8,
           "oblique mixed network does not create kinetic energy at zero restitution");
}


void testRestitutionMixedSharedTargetNetworkPreservesInvariantsAndPermutation() {
    const CollisionBodyState ball{{-4.0, -3.0, -2.0}, 1.0};
    auto sharedA = constraint(800U, {1.0, 0.0, 0.0}, {}, 0.5);
    auto sharedB = constraint(800U, {0.7071067811865475,
                                     0.7071067811865475, 0.0}, {}, 0.5);
    auto distinctC = constraint(801U, {0.0, 0.7071067811865475,
                                       0.7071067811865475}, {}, 0.25);
    sharedA.featureId = 11U;
    sharedB.featureId = 12U;
    distinctC.featureId = 21U;
    const std::vector<NormalManifoldConstraint> contacts{
        sharedA, sharedB, distinctC};

    const auto forward = solveNormalImpactManifold(
        ball, contacts, 0.35, 4096U, 1e-9);
    const std::vector<NormalManifoldConstraint> reversedContacts{
        distinctC, sharedB, sharedA};
    const auto reversed = solveNormalImpactManifold(
        ball, reversedContacts, 0.35, 4096U, 1e-9);

    expect(forward.status == ManifoldSolveStatus::Converged &&
               reversed.status == ManifoldSolveStatus::Converged,
           "restitution mixed shared/distinct target network converges in both orders");
    if (forward.status != ManifoldSolveStatus::Converged ||
        reversed.status != ManifoldSolveStatus::Converged ||
        forward.targetVelocities.size() != 3U ||
        reversed.targetVelocities.size() != 3U ||
        forward.accumulatedNormalImpulses.size() != 3U ||
        reversed.accumulatedNormalImpulses.size() != 3U) {
        return;
    }

    expect(close(forward.ballVelocity.x, reversed.ballVelocity.x) &&
               close(forward.ballVelocity.y, reversed.ballVelocity.y) &&
               close(forward.ballVelocity.z, reversed.ballVelocity.z),
           "restitution mixed network ball response is permutation invariant");

    const Vec3& sharedTarget = forward.targetVelocities[0];
    const Vec3& distinctTarget = forward.targetVelocities[2];
    expect(close(sharedTarget.x, forward.targetVelocities[1].x) &&
               close(sharedTarget.y, forward.targetVelocities[1].y) &&
               close(sharedTarget.z, forward.targetVelocities[1].z),
           "oblique shared-target features expose one accumulated body velocity");

    for (std::size_t i = 0; i < contacts.size(); ++i) {
        const std::size_t reverseIndex = contacts.size() - 1U - i;
        const Vec3& target = forward.targetVelocities[i];
        const Vec3& permutedTarget = reversed.targetVelocities[reverseIndex];
        expect(close(target.x, permutedTarget.x) &&
                   close(target.y, permutedTarget.y) &&
                   close(target.z, permutedTarget.z) &&
                   close(forward.accumulatedNormalImpulses[i],
                         reversed.accumulatedNormalImpulses[reverseIndex]) &&
                   forward.accumulatedNormalImpulses[i] >= 0.0,
               "restitution mixed network keeps feature outputs identity-stable and impulses non-negative");

        const Vec3& normal = contacts[i].contact.normal;
        const double initialNormalSpeed =
            ball.velocity.x * normal.x +
            ball.velocity.y * normal.y +
            ball.velocity.z * normal.z;
        const double finalNormalSpeed =
            (forward.ballVelocity.x - target.x) * normal.x +
            (forward.ballVelocity.y - target.y) * normal.y +
            (forward.ballVelocity.z - target.z) * normal.z;
        expect(initialNormalSpeed < 0.0 &&
                   close(finalNormalSpeed, -0.35 * initialNormalSpeed, 1e-8),
               "restitution mixed network satisfies each contact's pre-solve restitution target");
    }

    const double momentumX = forward.ballVelocity.x +
        2.0 * sharedTarget.x + 4.0 * distinctTarget.x;
    const double momentumY = forward.ballVelocity.y +
        2.0 * sharedTarget.y + 4.0 * distinctTarget.y;
    const double momentumZ = forward.ballVelocity.z +
        2.0 * sharedTarget.z + 4.0 * distinctTarget.z;
    expect(close(momentumX, ball.velocity.x) &&
               close(momentumY, ball.velocity.y) &&
               close(momentumZ, ball.velocity.z),
           "restitution mixed network conserves closed-system momentum");

    const double initialEnergy = 0.5 *
        (ball.velocity.x * ball.velocity.x +
         ball.velocity.y * ball.velocity.y +
         ball.velocity.z * ball.velocity.z);
    const double finalEnergy = 0.5 *
        (forward.ballVelocity.x * forward.ballVelocity.x +
         forward.ballVelocity.y * forward.ballVelocity.y +
         forward.ballVelocity.z * forward.ballVelocity.z) +
        (sharedTarget.x * sharedTarget.x + sharedTarget.y * sharedTarget.y +
         sharedTarget.z * sharedTarget.z) +
        2.0 * (distinctTarget.x * distinctTarget.x +
               distinctTarget.y * distinctTarget.y +
               distinctTarget.z * distinctTarget.z);
    expect(finalEnergy <= initialEnergy + 1e-8,
           "restitution mixed network does not create kinetic energy with restitution 0.35");
}
}  // namespace

int main() {
    testOrthogonalImpactContactsConverge();
    testMultiBodyImpactConservesClosedSystemMomentumAndDissipatesEnergy();
    testObliqueDynamicMultiTargetManifoldConservesMomentumAndIsPermutationInvariant();
    testObliqueManifoldStressMatrixPreservesInvariantsAndPermutation();
    testSharedTargetFeatureStressMatrixPreservesInvariantsAndPermutation();
    testMixedSharedAndDistinctTargetNetworkPreservesInvariantsAndPermutation();
    testObliqueMixedSharedTargetNetworkPreservesInvariantsAndPermutation();
    testRestitutionMixedSharedTargetNetworkPreservesInvariantsAndPermutation();
    testImpactRestitutionIsAppliedOnce();
    testDynamicTargetReceivesOppositeImpulse();
    testInputPermutationDoesNotChangeSolution();
    testMultipleFeaturesShareOneDynamicTargetState();
    testSharedTargetSolutionIsPermutationInvariant();
    testSolverDoesNotConvergeWithActiveConstraintOverspeed();
    testSameTargetRejectsInconsistentInitialBodyState();
    testObliqueManifoldReplayIsBitwiseDeterministic();
    testSupportAccelerationCancelsInwardGravity();
    testSupportAccelerationHandlesMultipleNormals();
    testSeparatingAccelerationIsUnchanged();
    testInvalidAndZeroBudgetInputsFailClosed();
    testInvalidTargetKindIsRejectedAtSolverBoundaries();
    testSharedEventTimeSelectionIsDeterministic();
    testSharedEventTimeRejectsInvalidIntersection();
    testSharedGeometryManifoldCertifiesAllContactsAtOneTime();
    testSharedGeometryManifoldRejectsWholeClusterOnOneBadContact();
    testSharedGeometryManifoldRejectsMissingCommonTime();
    testSharedGeometryManifoldRejectsInvalidGeometryInput();
    testSharedGeometryManifoldRejectsUnsupportedTargetKind();
    testEarliestTOIClusterRequiresCommonIntersection();
    testPairwiseOverlapWithoutCommonIntersectionFailsClosed();
    testTOIHullWidthLimitFailsClosed();
    testSeparatedLaterTOIIsNotAddedToEarliestCluster();
    testDuplicateStableContactIdentityIsRejected();
    testCoupledSupportAppliesEqualAndOppositeAcceleration();
    testCoupledSupportPreservesExternalTargetAcceleration();
    testCoupledSupportIsPermutationInvariantAndSharesTargetState();
    testCoupledSupportRejectsNoEffectiveMassAndConflictingTargetState();
    if (failures != 0) return 1;
    std::cout << "Contact manifold: all tests passed\n";
    return 0;
}
