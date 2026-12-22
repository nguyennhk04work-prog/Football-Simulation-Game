#include "FootballSimCore/AnalyticContactOracle.h"
#include "FootballSimCore/CertifiedCollision.h"

#include <cmath>
#include <iostream>
#include <limits>

using namespace footballsim::validation;

namespace {
int failures = 0;
void expect(bool value, const char* message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
void near(double actual, double expected, double tolerance, const char* message) {
    expect(std::abs(actual - expected) <= tolerance, message);
}

void testLinearClosingRoot() {
    const auto result = solveAnalyticOneDimensionalToi(2.0, -4.0, 0.0, 1.0);
    expect(result.status == AnalyticToiStatus::Hit, "linear closing motion finds contact");
    near(result.timeSeconds, 0.5, 1e-14, "linear oracle returns analytic TOI");
    expect(result.estimatedAbsoluteErrorBound >= 0.0,
           "linear oracle reports a non-negative numerical error estimate");
}

void testAcceleratedClosingRoot() {
    const auto result = solveAnalyticOneDimensionalToi(2.0, 0.0, -4.0, 2.0);
    expect(result.status == AnalyticToiStatus::Hit,
           "accelerated closing motion finds contact");
    near(result.timeSeconds, 1.0, 1e-14, "accelerated oracle returns analytic TOI");
}

void testMissAndInvalidInput() {
    const auto miss = solveAnalyticOneDimensionalToi(1.0, 2.0, 1.0, 1.0);
    expect(miss.status == AnalyticToiStatus::NoHit,
           "separating accelerated motion proves no one-dimensional contact");

    const auto invalid = solveAnalyticOneDimensionalToi(
        1.0, 0.0, 0.0, std::numeric_limits<double>::infinity());
    expect(invalid.status == AnalyticToiStatus::InvalidInput,
           "non-finite oracle input is rejected");
}

void testInitialPenetrationAndTouchTransitions() {
    const auto penetration = solveAnalyticOneDimensionalToi(-0.1, 0.0, 0.0, 1.0);
    expect(penetration.status == AnalyticToiStatus::Hit &&
               penetration.timeSeconds == 0.0,
           "initial penetration is reported at zero time");

    const auto inwardTouch = solveAnalyticOneDimensionalToi(0.0, -1.0, 0.0, 1.0);
    expect(inwardTouch.status == AnalyticToiStatus::Hit &&
               inwardTouch.timeSeconds == 0.0,
           "initial inward touch is a zero-time impact");

    const auto outwardThenReturn = solveAnalyticOneDimensionalToi(0.0, 1.0, -2.0, 2.0);
    expect(outwardThenReturn.status == AnalyticToiStatus::Hit,
           "separating initial touch can later return to contact");
    near(outwardThenReturn.timeSeconds, 1.0, 1e-14,
         "oracle skips separating zero root and returns later reimpact");

    const auto outward = solveAnalyticOneDimensionalToi(0.0, 1.0, 0.0, 1.0);
    expect(outward.status == AnalyticToiStatus::NoHit,
           "separating initial touch without return is not an impact");
}


void testAnalyticOracleCrossChecksCertifiedCapsuleCcd() {
    const footballsim::CapsuleCollider capsule{{0.0, -2.0, 0.0}, {0.0, 2.0, 0.0}, 0.5};
    const auto oracle = solveAnalyticOneDimensionalToi(1.0, 0.0, -2.0, 2.0);
    const auto ccd = footballsim::sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
        {-2.0, 0.0, 0.0}, {}, {-2.0, 0.0, 0.0}, 2.0, 0.5,
        capsule, {}, {}, 1e-8);
    expect(oracle.status == AnalyticToiStatus::Hit &&
               ccd.status == footballsim::CcdQueryStatus::Hit && ccd.hit.has_value(),
           "independent analytic oracle and certified capsule CCD both find the 1D impact");
    if (oracle.status == AnalyticToiStatus::Hit && ccd.hit) {
        near(ccd.hit->representativeTimeFraction * 2.0, oracle.timeSeconds, 1e-7,
             "certified CCD TOI agrees with independent analytic oracle");
    }
}

void testGrazingRootAndNearDegenerateUncertainty() {
    const auto grazing = solveAnalyticOneDimensionalToi(1.0, -2.0, 2.0, 2.0);
    expect(grazing.status == AnalyticToiStatus::Hit,
           "exact double root is retained as grazing contact");
    near(grazing.timeSeconds, 1.0, 1e-14, "grazing oracle returns double root");

    const auto uncertain = solveAnalyticOneDimensionalToi(
        1.0, -2.0, 2.0 + 1e-16, 2.0);
    expect(uncertain.status == AnalyticToiStatus::Uncertain ||
               uncertain.status == AnalyticToiStatus::Hit,
           "near-degenerate floating-point case never becomes a false NoHit");
}
}  // namespace

int main() {
    testLinearClosingRoot();
    testAcceleratedClosingRoot();
    testMissAndInvalidInput();
    testInitialPenetrationAndTouchTransitions();
    testGrazingRootAndNearDegenerateUncertainty();
    testAnalyticOracleCrossChecksCertifiedCapsuleCcd();
    if (failures != 0) {
        std::cerr << failures << " analytic oracle assertion(s) failed\n";
        return 1;
    }
    std::cout << "Analytic one-dimensional oracle: all tests passed\n";
    return 0;
}
