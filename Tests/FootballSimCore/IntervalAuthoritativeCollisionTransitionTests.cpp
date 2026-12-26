#include "FootballSimCore/IntervalAuthoritativeCollisionTransition.h"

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

IntervalAuthoritativeBodyState body(
    long double vx, NumericInterval inverseMass = {1.0L, 1.0L}) {
    return {
        {{{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
         {{vx, vx}, {0.0L, 0.0L}, {0.0L, 0.0L}}},
        {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        inverseMass,
        {0.25L, 0.25L}
    };
}

void testEqualMassElasticImpactPreservesMomentum() {
    const auto first = body(2.0L);
    const auto second = body(0.0L);
    const auto result = applyIntervalAuthoritativeNormalImpulse(
        first, second,
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "equal-mass approaching bodies receive interval impact transition");
    if (result.status != CertifiedResponseStatus::Applied) return;
    expect(result.first.motion.velocity.x.contains(0.0L),
           "first post-impact velocity encloses analytic zero");
    expect(result.second.motion.velocity.x.contains(2.0L),
           "second post-impact velocity encloses analytic two");
    const auto momentum = intervalAdd(
        result.first.motion.velocity.x, result.second.motion.velocity.x);
    expect(momentum && momentum->contains(2.0L),
           "two-body impact encloses conserved total momentum");
    expect(result.first.inverseMass.lower == first.inverseMass.lower &&
           result.second.inverseMass.upper == second.inverseMass.upper,
           "inverse-mass enclosures remain unchanged");
    expect(result.first.motion.position.x.lower == first.motion.position.x.lower &&
           result.second.motion.position.x.upper == second.motion.position.x.upper,
           "impact transition leaves positions unchanged");
    expect(result.first.acceleration.x.lower == first.acceleration.x.lower &&
           result.second.radius.upper == second.radius.upper,
           "impact transition preserves acceleration and collision radius");
}

void testNonUnitContactNormalIsScaleInvariant() {
    const auto result = applyIntervalAuthoritativeNormalImpulse(
        body(2.0L), body(0.0L),
        {{-2.0L, -2.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "non-unit contact normal receives a certified impact transition");
    if (result.status != CertifiedResponseStatus::Applied) return;
    expect(result.first.motion.velocity.x.contains(0.0L),
           "non-unit normal encloses first analytic post-impact velocity");
    expect(result.second.motion.velocity.x.contains(2.0L),
           "non-unit normal encloses second analytic post-impact velocity");
}

void testInverseMassEnclosurePreservesStaticAndDynamicCases() {
    const auto result = applyIntervalAuthoritativeNormalImpulse(
        body(2.0L, {0.0L, 1.0L}), body(0.0L),
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "nonnegative inverse-mass enclosure with positive pair sum remains valid");
    if (result.status != CertifiedResponseStatus::Applied) return;
    expect(result.first.motion.velocity.x.contains(-2.0L) &&
           result.first.motion.velocity.x.contains(2.0L),
           "first velocity encloses static and dynamic limiting cases");
    expect(result.second.motion.velocity.x.contains(2.0L) &&
           result.second.motion.velocity.x.contains(4.0L),
           "second velocity encloses static and dynamic limiting cases");
}

void testImmovableSecondBodyReceivesNoVelocityChange() {
    const auto first = body(2.0L);
    const auto second = body(0.0L, {0.0L, 0.0L});
    const auto result = applyIntervalAuthoritativeNormalImpulse(
        first, second,
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "dynamic body may impact an exactly immovable body");
    if (result.status != CertifiedResponseStatus::Applied) return;
    expect(result.first.motion.velocity.x.contains(-2.0L),
           "dynamic body velocity encloses elastic reflection");
    expect(result.second.motion.velocity.x.contains(0.0L),
           "immovable body velocity remains enclosed at zero");
}

void testAmbiguousApproachAndInvalidRestitutionFailClosed() {
    auto first = body(0.0L);
    first.motion.velocity.x = {-1.0L, 1.0L};
    const auto ambiguous = applyIntervalAuthoritativeNormalImpulse(
        first, body(0.0L),
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {0.0L, 1.0L});
    expect(ambiguous.status == CertifiedResponseStatus::Uncertain,
           "ambiguous normal-speed sign does not select an impact branch");

    const auto invalid = applyIntervalAuthoritativeNormalImpulse(
        body(2.0L), body(0.0L),
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {-0.1L, 0.5L});
    expect(invalid.status == CertifiedResponseStatus::InvalidInput,
           "restitution outside physical range is rejected");
}

void testSeparatingAndZeroNormalContactsDoNotApplyImpulse() {
    const auto separating = applyIntervalAuthoritativeNormalImpulse(
        body(-2.0L), body(0.0L),
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {0.5L, 0.5L});
    expect(separating.status == CertifiedResponseStatus::NoImpulse,
           "proven separating motion receives no impulse");

    const auto zeroNormal = applyIntervalAuthoritativeNormalImpulse(
        body(2.0L), body(0.0L),
        {{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {0.5L, 0.5L});
    expect(zeroNormal.status == CertifiedResponseStatus::Uncertain,
           "zero normal cannot certify a collision transition");
}

void testIntervalContactTransitionAppliesStaticFrictionBranch() {
    auto first = body(2.0L);
    first.motion.velocity.y = {1.0L, 1.0L};
    const auto result = applyIntervalAuthoritativeContactTransition(
        first, body(0.0L),
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L}, {0.5L, 0.5L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "complete interval contact transition applies normal and static friction response");
    if (result.status != CertifiedResponseStatus::Applied) return;
    expect(result.first.motion.velocity.y.contains(0.5L) &&
           result.second.motion.velocity.y.contains(0.5L),
           "static friction branch encloses analytic tangential post-impact velocities");
}

void testIntervalContactTransitionAppliesDynamicFrictionClamp() {
    auto first = body(2.0L);
    first.motion.velocity.y = {10.0L, 10.0L};
    const auto result = applyIntervalAuthoritativeContactTransition(
        first, body(0.0L),
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L}, {0.1L, 0.1L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "complete interval contact transition applies dynamic Coulomb clamp");
    if (result.status != CertifiedResponseStatus::Applied) return;
    expect(result.first.motion.velocity.y.contains(9.8L) &&
           result.second.motion.velocity.y.contains(0.2L),
           "dynamic friction branch encloses analytic clamped velocities");
}

void testAmbiguousFrictionClampFailsWithoutPartialCommit() {
    auto first = body(2.0L);
    first.motion.velocity.y = {0.9L, 1.1L};
    const auto second = body(0.0L);
    const auto result = applyIntervalAuthoritativeContactTransition(
        first, second,
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L}, {0.25L, 0.25L});
    expect(result.status == CertifiedResponseStatus::Uncertain,
           "overlapping friction clamp enclosures fail closed");
    expect(result.first.motion.velocity.x.lower == first.motion.velocity.x.lower &&
           result.first.motion.velocity.y.upper == first.motion.velocity.y.upper &&
           result.second.motion.velocity.x.lower == second.motion.velocity.x.lower,
           "uncertain friction transition returns original states without partial commit");
}


void testFrictionResponseIsInvariantUnderBodyOrderAndNormalReversal() {
    auto first = body(2.0L);
    first.motion.velocity.y = {3.0L, 3.0L};
    auto second = body(0.0L);
    second.motion.velocity.y = {-1.0L, -1.0L};
    const IntervalVector3 normal{{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    const IntervalVector3 reversedNormal{{1.0L, 1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};

    const auto forward = applyIntervalAuthoritativeContactTransition(
        first, second, normal, {1.0L, 1.0L}, {0.1L, 0.1L});
    const auto reversed = applyIntervalAuthoritativeContactTransition(
        second, first, reversedNormal, {1.0L, 1.0L}, {0.1L, 0.1L});

    expect(forward.status == CertifiedResponseStatus::Applied &&
           reversed.status == CertifiedResponseStatus::Applied,
           "swapping body order and reversing the contact normal preserves certified response");
    if (forward.status != CertifiedResponseStatus::Applied ||
        reversed.status != CertifiedResponseStatus::Applied) return;
    expect(forward.first.motion.velocity.x.lower == reversed.second.motion.velocity.x.lower &&
           forward.first.motion.velocity.x.upper == reversed.second.motion.velocity.x.upper &&
           forward.second.motion.velocity.x.lower == reversed.first.motion.velocity.x.lower &&
           forward.second.motion.velocity.x.upper == reversed.first.motion.velocity.x.upper,
           "normal response is symmetric under body ordering");
    expect(forward.first.motion.velocity.y.lower == reversed.second.motion.velocity.y.lower &&
           forward.first.motion.velocity.y.upper == reversed.second.motion.velocity.y.upper &&
           forward.second.motion.velocity.y.lower == reversed.first.motion.velocity.y.lower &&
           forward.second.motion.velocity.y.upper == reversed.first.motion.velocity.y.upper,
           "friction response is symmetric under body ordering");
}

std::optional<NumericInterval> squaredInterval(const NumericInterval& value) {
    if (!value.isValid()) return std::nullopt;
    const long double lo = value.containsZero()
        ? 0.0L
        : std::min(value.lower * value.lower, value.upper * value.upper);
    const long double hi = std::max(value.lower * value.lower, value.upper * value.upper);
    return makeInterval(std::max(0.0L, roundDown(lo)), roundUp(hi));
}

std::optional<NumericInterval> kineticEnergy(
    const IntervalAuthoritativeBodyState& first,
    const IntervalAuthoritativeBodyState& second) {
    const auto one = makeInterval(1.0L, 1.0L);
    const auto half = makeInterval(0.5L, 0.5L);
    if (!one || !half || first.inverseMass.lower <= 0.0L ||
        second.inverseMass.lower <= 0.0L) return std::nullopt;

    const auto firstMass = intervalDivide(*one, first.inverseMass);
    const auto secondMass = intervalDivide(*one, second.inverseMass);
    if (!firstMass || !secondMass) return std::nullopt;

    const auto bodyEnergy = [&](const IntervalAuthoritativeBodyState& body,
                                const NumericInterval& mass)
        -> std::optional<NumericInterval> {
        const auto vx2 = squaredInterval(body.motion.velocity.x);
        const auto vy2 = squaredInterval(body.motion.velocity.y);
        const auto vz2 = squaredInterval(body.motion.velocity.z);
        const auto xy = vx2 && vy2 ? intervalAdd(*vx2, *vy2) : std::nullopt;
        const auto xyz = xy && vz2 ? intervalAdd(*xy, *vz2) : std::nullopt;
        const auto massSpeed = xyz ? intervalMultiply(mass, *xyz) : std::nullopt;
        return massSpeed ? intervalMultiply(*half, *massSpeed) : std::nullopt;
    };
    const auto firstEnergy = bodyEnergy(first, *firstMass);
    const auto secondEnergy = bodyEnergy(second, *secondMass);
    return firstEnergy && secondEnergy
        ? intervalAdd(*firstEnergy, *secondEnergy) : std::nullopt;
}

void testElasticImpactEnclosesKineticEnergyConservation() {
    const auto first = body(2.0L);
    const auto second = body(0.0L);
    const auto before = kineticEnergy(first, second);
    const auto result = applyIntervalAuthoritativeNormalImpulse(
        first, second,
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L});
    const auto after = result.status == CertifiedResponseStatus::Applied
        ? kineticEnergy(result.first, result.second) : std::nullopt;
    expect(before && after && before->lower <= after->upper &&
           after->lower <= before->upper,
           "elastic impact energy enclosure overlaps the pre-impact energy");
    expect(before && after && before->contains(2.0L) &&
           after->contains(2.0L),
           "elastic impact enclosures contain the analytic total kinetic energy");
}

void testDynamicFrictionDoesNotIncreaseKineticEnergy() {
    auto first = body(2.0L);
    first.motion.velocity.y = {10.0L, 10.0L};
    const auto second = body(0.0L);
    const auto before = kineticEnergy(first, second);
    const auto result = applyIntervalAuthoritativeContactTransition(
        first, second,
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L}, {0.1L, 0.1L});
    const auto after = result.status == CertifiedResponseStatus::Applied
        ? kineticEnergy(result.first, result.second) : std::nullopt;
    expect(before && after && after->upper < before->lower,
           "dynamic friction strictly decreases total kinetic energy for this point fixture");
    expect(before && after && before->contains(52.0L) &&
           after->contains(50.04L),
           "friction energy enclosures contain analytic pre- and post-impact values");
}

void testZeroFrictionLeavesCertifiedNormalResponseUnchanged() {
    auto first = body(2.0L);
    first.motion.velocity.y = {4.0L, 4.0L};
    const auto second = body(0.0L);
    const auto result = applyIntervalAuthoritativeContactTransition(
        first, second,
        {{-1.0L, -1.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}},
        {1.0L, 1.0L}, {0.0L, 0.0L});
    expect(result.status == CertifiedResponseStatus::Applied,
           "zero friction coefficient retains a valid normal response");
    if (result.status != CertifiedResponseStatus::Applied) return;
    expect(result.first.motion.velocity.x.contains(0.0L) &&
           result.second.motion.velocity.x.contains(2.0L),
           "zero-friction transition still applies the normal impulse");
    expect(result.first.motion.velocity.y.contains(4.0L) &&
           result.second.motion.velocity.y.contains(0.0L),
           "zero-friction transition leaves tangential velocities unchanged");
}

}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\\n";
        return 1;
    }
    testEqualMassElasticImpactPreservesMomentum();
    testNonUnitContactNormalIsScaleInvariant();
    testInverseMassEnclosurePreservesStaticAndDynamicCases();
    testImmovableSecondBodyReceivesNoVelocityChange();
    testAmbiguousApproachAndInvalidRestitutionFailClosed();
    testSeparatingAndZeroNormalContactsDoNotApplyImpulse();
    testIntervalContactTransitionAppliesStaticFrictionBranch();
    testIntervalContactTransitionAppliesDynamicFrictionClamp();
    testAmbiguousFrictionClampFailsWithoutPartialCommit();
    testFrictionResponseIsInvariantUnderBodyOrderAndNormalReversal();
    testElasticImpactEnclosesKineticEnergyConservation();
    testDynamicFrictionDoesNotIncreaseKineticEnergy();
    testZeroFrictionLeavesCertifiedNormalResponseUnchanged();
    if (failures != 0) {
        std::cerr << failures << " interval authoritative collision test(s) failed\\n";
        return 1;
    }
    std::cout << "All interval authoritative collision transition tests passed\\n";
    return 0;
}
