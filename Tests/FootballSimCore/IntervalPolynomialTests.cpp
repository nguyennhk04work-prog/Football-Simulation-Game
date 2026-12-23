#include "FootballSimCore/IntervalPolynomial.h"

#include <cfenv>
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

void testHornerEnclosesPolynomialAcrossInterval() {
    const IntervalPolynomial p{{
        {1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto value = evaluatePolynomialInterval(p, {1.0L, 2.0L});
    expect(value && value->contains(6.0L) && value->contains(17.0L),
           "Horner interval encloses polynomial values at both domain endpoints");
}

void testDerivativeEnclosesAnalyticDerivative() {
    const IntervalPolynomial p{{
        {1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto derivative = derivativePolynomialInterval(p);
    expect(derivative.has_value(), "derivative coefficients are constructed");
    if (derivative) {
        const auto value = evaluatePolynomialInterval(*derivative, {1.0L, 2.0L});
        expect(value && value->contains(8.0L) && value->contains(14.0L),
               "derivative interval encloses 2 + 6x on the requested domain");
    }
}

void testDegreeReductionAndConstantPolynomial() {
    const IntervalPolynomial p{{
        {7.0L, 7.0L}, {0.0L, 0.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto value = evaluatePolynomialInterval(p, {-100.0L, 100.0L});
    expect(value && value->contains(7.0L),
           "constant polynomial remains valid over a broad domain");
}

void testOverflowReturnsUncertain() {
    const long double huge = std::numeric_limits<long double>::max();
    const IntervalPolynomial p{{
        {huge, huge}, {huge, huge}, {huge, huge},
        {huge, huge}, {huge, huge}
    }};
    const auto value = evaluatePolynomialInterval(p, {2.0L, 2.0L});
    expect(!value, "polynomial interval overflow is not converted into a finite enclosure");
}

void testUnsupportedRoundingModeReturnsUncertain() {
    const IntervalPolynomial p{{
        {1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const int previous = std::fegetround();
    if (std::fesetround(FE_DOWNWARD) == 0) {
        expect(!evaluatePolynomialInterval(p, {1.0L, 2.0L}),
               "polynomial evaluation fails closed under unsupported rounding mode");
        (void)std::fesetround(previous);
    } else {
        expect(false, "test platform can switch floating-point rounding mode");
    }
}

}  // namespace

int main() {
    testHornerEnclosesPolynomialAcrossInterval();
    testDerivativeEnclosesAnalyticDerivative();
    testDegreeReductionAndConstantPolynomial();
    testOverflowReturnsUncertain();
    testUnsupportedRoundingModeReturnsUncertain();
    if (failures != 0) {
        std::cerr << failures << " interval polynomial test(s) failed\n";
        return 1;
    }
    std::cout << "All interval polynomial tests passed\n";
    return 0;
}
