#include "FootballSimCore/Interval.h"
#include "FootballSimCore/IntervalPolynomial.h"
#include "FootballSimCore/IntervalRootIsolation.h"

#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>

using footballsim::numeric::Interval;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void testPointAndBounds() {
    const auto point = Interval::point(2.0);
    expect(point.isValid() && point.isPoint() && point.contains(2.0),
           "finite point interval preserves exact input");
    expect(!Interval::point(std::numeric_limits<double>::infinity()).isValid(),
           "non-finite point is invalid");
    expect(!Interval::bounds(2.0, 1.0).isValid(),
           "reversed interval bounds are invalid");
}

void testAdditionAndSubtractionEncloseExactValues() {
    const auto a = Interval::bounds(0.1, 0.2);
    const auto b = Interval::bounds(0.3, 0.4);
    const auto sum = a + b;
    const auto difference = a - b;
    expect(sum.isValid() && sum.lower() <= 0.4 && sum.upper() >= 0.6,
           "addition encloses endpoint sums");
    expect(difference.isValid() && difference.lower() <= -0.3 &&
               difference.upper() >= -0.1,
           "subtraction encloses endpoint differences");
}

void testMultiplicationAcrossSigns() {
    const auto product = Interval::bounds(-2.0, 3.0) * Interval::bounds(-4.0, 5.0);
    expect(product.isValid() && product.lower() <= -12.0 &&
               product.upper() >= 15.0,
           "multiplication encloses all sign combinations");
    const auto zeroProduct = Interval::point(0.0) * Interval::bounds(-9.0, 7.0);
    expect(zeroProduct.isValid() && zeroProduct.contains(0.0),
           "zero multiplication remains a valid enclosure");
}

void testDivisionAndZeroDenominator() {
    const auto quotient = Interval::bounds(2.0, 4.0) / Interval::bounds(2.0, 4.0);
    expect(quotient.isValid() && quotient.lower() <= 0.5 &&
               quotient.upper() >= 2.0,
           "division encloses quotient extrema");
    expect(!(Interval::point(1.0) / Interval::bounds(-1.0, 1.0)).isValid(),
           "division by an interval containing zero is invalid");
}

void testSquareRootDomainAndEnclosure() {
    const auto root = sqrt(Interval::bounds(2.0, 9.0));
    expect(root.isValid() && root.lower() <= std::sqrt(2.0) &&
               root.upper() >= 3.0,
           "square root encloses endpoint roots");
    expect(!sqrt(Interval::bounds(-1.0, 4.0)).isValid(),
           "square root rejects an interval extending below zero");
}

void testInvalidityPropagates() {
    const auto invalid = Interval::invalid();
    expect(!(invalid + Interval::point(1.0)).isValid(),
           "invalid addition propagates invalidity");
    expect(!(invalid * Interval::point(1.0)).isValid(),
           "invalid multiplication propagates invalidity");
    expect(!(invalid - Interval::point(1.0)).isValid(),
           "invalid subtraction propagates invalidity");
}

void testOverflowFailsClosed() {
    const double maximum = std::numeric_limits<double>::max();
    expect(!(Interval::point(maximum) + Interval::point(maximum)).isValid(),
           "addition overflow is invalid, not an unbounded finite result");
    expect(!(Interval::point(maximum) * Interval::point(maximum)).isValid(),
           "multiplication overflow is invalid");
    expect(!(Interval::point(1.0) / Interval::point(
               std::numeric_limits<double>::denorm_min())).isValid(),
           "division overflow is invalid");
}

void testMidpointAndZeroContainment() {
    const auto interval = Interval::bounds(-2.0, 4.0);
    expect(interval.containsZero(), "zero containment is detected");
    expect(interval.midpoint() == 1.0, "midpoint is computed without endpoint addition overflow");
    expect(!Interval::bounds(1.0, 2.0).containsZero(),
           "strictly positive interval excludes zero");
}

void testPolynomialIntervalEvaluationEnclosesSamples() {
    const std::array<double, 3> coefficients{-2.0, 0.0, 1.0};
    const auto range = footballsim::numeric::evaluatePolynomial(
        coefficients, Interval::bounds(1.0, 2.0));
    expect(range.isValid() && range.contains(-1.0) && range.contains(2.0),
           "Horner interval evaluation encloses polynomial values over the domain");

    const auto derivative = footballsim::numeric::derivativeCoefficients(coefficients);
    expect(derivative[0] == 0.0 && derivative[1] == 2.0,
           "polynomial derivative coefficients preserve ascending power order");
}

void testPolynomialEvaluationPropagatesInvalidIntervals() {
    const std::array<double, 2> coefficients{1.0, 2.0};
    const auto range = footballsim::numeric::evaluatePolynomial(
        coefficients, Interval::invalid());
    expect(!range.isValid(), "polynomial evaluation propagates invalid domain");
}


void testRootIsolationFindsSimpleFirstRootBracket() {
    const std::array<Interval, 3> coefficients{
        Interval::point(0.14), Interval::point(-0.9), Interval::point(1.0)};
    const auto result = footballsim::numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0, 1e-9);
    expect(result.status == footballsim::numeric::RootIsolationStatus::RootBracket,
           "simple polynomial root is isolated as a bracket");
    if (result.status == footballsim::numeric::RootIsolationStatus::RootBracket) {
        expect(result.timeBracket.contains(0.2) &&
                   result.timeBracket.upper() - result.timeBracket.lower() <= 1e-9,
               "first root bracket contains the earliest root within tolerance");
    }
}

void testRootIsolationProvesPolynomialMiss() {
    const std::array<Interval, 3> coefficients{
        Interval::point(2.0), Interval::point(0.0), Interval::point(1.0)};
    const auto result = footballsim::numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0, 1e-9);
    expect(result.status == footballsim::numeric::RootIsolationStatus::NoRoot,
           "strictly positive polynomial is proven root-free");
}

void testRootIsolationReturnsUncertainForTangency() {
    const std::array<Interval, 3> coefficients{
        Interval::point(0.25), Interval::point(-1.0), Interval::point(1.0)};
    const auto result = footballsim::numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0, 1e-8, 64U);
    expect(result.status == footballsim::numeric::RootIsolationStatus::Uncertain,
           "tangential double root is never silently reported as a miss");
}

void testRootIsolationReturnsUncertainForInvalidCoefficients() {
    const std::array<Interval, 2> coefficients{
        Interval::invalid(), Interval::point(1.0)};
    const auto result = footballsim::numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0);
    expect(result.status == footballsim::numeric::RootIsolationStatus::Uncertain,
           "invalid polynomial coefficients fail closed");
}


void testUnsupportedRoundingModeFailsClosed() {
    const int original = std::fegetround();
    if (std::fesetround(FE_DOWNWARD) == 0) {
        const auto sum = Interval::point(1.0) + Interval::point(2.0);
        expect(!sum.isValid(),
               "non-nearest floating-point rounding mode fails closed");
        (void)std::fesetround(original);
    } else {
        expect(false, "test environment supports changing floating-point rounding mode");
    }
    expect(Interval::environmentSupported(),
           "test restores supported round-to-nearest environment");
}


void testRootIsolationProvesCloseNearMissWithoutFalseHit() {
    const std::array<Interval, 3> coefficients{
        Interval::point(0.25000001), Interval::point(-1.0), Interval::point(1.0)};
    const auto result = footballsim::numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0, 1e-8, 80U);
    expect(result.status == footballsim::numeric::RootIsolationStatus::NoRoot,
           "near-tangent positive polynomial is proven root-free after subdivision");
}

void testRootIsolationFindsEarliestOfCloselySpacedRoots() {
    const std::array<Interval, 3> coefficients{
        Interval::point(0.202545), Interval::point(-0.9001), Interval::point(1.0)};
    const auto result = footballsim::numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0, 1e-8, 80U);
    expect(result.status == footballsim::numeric::RootIsolationStatus::RootBracket,
           "closely spaced simple roots still yield a certified earliest bracket");
    if (result.status == footballsim::numeric::RootIsolationStatus::RootBracket) {
        expect(result.timeBracket.contains(0.45) &&
                   result.timeBracket.upper() < 0.4501,
               "first bracket isolates the earlier of two nearby roots");
    }
}

void testRootIsolationTreatsBoundaryRootAsUncertain() {
    const std::array<Interval, 2> coefficients{
        Interval::point(0.0), Interval::point(1.0)};
    const auto result = footballsim::numeric::isolateFirstPolynomialRoot(
        coefficients, 0.0, 1.0, 1e-9, 80U);
    expect(result.status == footballsim::numeric::RootIsolationStatus::Uncertain,
           "root exactly on domain boundary is not misclassified as a miss");
}


void testGenericIntervalIsolationFindsContactBracket() {
    const auto result = footballsim::numeric::isolateFirstZero(
        [](const Interval& time) {
            return Interval::point(0.3) - time;
        }, 0.0, 1.0, 1e-8, 80U);
    expect(result.status == footballsim::numeric::RootIsolationStatus::RootBracket,
           "generic continuous contact function returns a bounded sign-change bracket");
    if (result.status == footballsim::numeric::RootIsolationStatus::RootBracket) {
        expect(result.timeBracket.contains(0.3) &&
                   result.timeBracket.upper() - result.timeBracket.lower() <= 1e-8,
               "generic contact bracket encloses the crossing time");
    }
}

void testGenericIntervalIsolationProvesSeparatedMiss() {
    const auto result = footballsim::numeric::isolateFirstZero(
        [](const Interval& time) {
            return time * time + Interval::point(1.0);
        }, 0.0, 1.0, 1e-8, 80U);
    expect(result.status == footballsim::numeric::RootIsolationStatus::NoRoot,
           "generic interval enclosure proves a separated miss");
}

void testGenericIntervalIsolationKeepsTangencyUncertain() {
    const auto result = footballsim::numeric::isolateFirstZero(
        [](const Interval& time) {
            const auto delta = time - Interval::point(0.5);
            return delta * delta;
        }, 0.0, 1.0, 1e-8, 80U);
    expect(result.status == footballsim::numeric::RootIsolationStatus::Uncertain,
           "generic tangential contact is uncertain rather than a miss");
}


void testSquarePreservesNonNegativeLowerBound() {
    const auto crossing = square(Interval::bounds(-2.0, 3.0));
    expect(crossing.isValid() && crossing.lower() == 0.0 &&
               crossing.upper() >= 9.0,
           "square of a zero-crossing interval has a non-negative lower bound");
    const auto positive = square(Interval::bounds(2.0, 3.0));
    expect(positive.isValid() && positive.lower() <= 4.0 &&
               positive.upper() >= 9.0,
           "square encloses positive interval endpoint squares");
}

}  // namespace

int main() {
    testPointAndBounds();
    testAdditionAndSubtractionEncloseExactValues();
    testMultiplicationAcrossSigns();
    testDivisionAndZeroDenominator();
    testSquareRootDomainAndEnclosure();
    testInvalidityPropagates();
    testOverflowFailsClosed();
    testMidpointAndZeroContainment();
    testPolynomialIntervalEvaluationEnclosesSamples();
    testPolynomialEvaluationPropagatesInvalidIntervals();
    testRootIsolationFindsSimpleFirstRootBracket();
    testRootIsolationProvesPolynomialMiss();
    testRootIsolationReturnsUncertainForTangency();
    testRootIsolationReturnsUncertainForInvalidCoefficients();
    testUnsupportedRoundingModeFailsClosed();
    testRootIsolationProvesCloseNearMissWithoutFalseHit();
    testRootIsolationFindsEarliestOfCloselySpacedRoots();
    testRootIsolationTreatsBoundaryRootAsUncertain();
    testGenericIntervalIsolationFindsContactBracket();
    testGenericIntervalIsolationProvesSeparatedMiss();
    testGenericIntervalIsolationKeepsTangencyUncertain();
    testSquarePreservesNonNegativeLowerBound();
    if (failures != 0) {
        std::cerr << failures << " interval assertion(s) failed\n";
        return 1;
    }
    std::cout << "Interval arithmetic: all tests passed\n";
    return 0;
}
