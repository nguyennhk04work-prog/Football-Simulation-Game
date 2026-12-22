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
}  // namespace

int main() {
    testOrthogonalImpactContactsConverge();
    testImpactRestitutionIsAppliedOnce();
    testDynamicTargetReceivesOppositeImpulse();
    testInputPermutationDoesNotChangeSolution();
    testSupportAccelerationCancelsInwardGravity();
    testSupportAccelerationHandlesMultipleNormals();
    testSeparatingAccelerationIsUnchanged();
    testInvalidAndZeroBudgetInputsFailClosed();
    if (failures != 0) return 1;
    std::cout << "Contact manifold: all tests passed\n";
    return 0;
}
