#include "FootballSimCore/IntervalRootIsolation.h"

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

void testSimpleRootReturnsNarrowBracket() {
    const IntervalPolynomial p{{
        {-0.3L, -0.3L}, {1.0L, 1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(
        p, {0.0L, 1.0L}, {4096U, 80U, 1.0e-8L});
    expect(result.status == RootIsolationStatus::RootBracket,
           "simple sign-changing root is isolated");
    expect(result.lower <= 0.3L && result.upper >= 0.3L,
           "reported bracket contains the known root");
    expect(result.upper - result.lower <= 1.0e-8L,
           "reported root bracket meets requested width");
}

void testExactDyadicPointEvaluation() {
    const IntervalPolynomial p{{
        {-0.5L, -0.5L}, {1.0L, 1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto exactZero = evaluatePolynomialPointExactSign(p, 0.5L);
    const auto negative = evaluatePolynomialPointExactSign(p, 0.25L);
    const auto positive = evaluatePolynomialPointExactSign(p, 0.75L);
    expect(exactZero && *exactZero == 0,
           "exact dyadic Horner evaluation recognizes a mathematical zero");
    expect(negative && *negative < 0 && positive && *positive > 0,
           "exact dyadic Horner evaluation returns rigorous endpoint signs");

    auto uncertainCoefficients = p;
    uncertainCoefficients[0] = {-0.5L, -0.25L};
    expect(!evaluatePolynomialPointExactSign(uncertainCoefficients, 0.5L),
           "non-point coefficient intervals do not receive an exact point sign");
}

void testExactSubdivisionBoundaryRootIsCertified() {
    const IntervalPolynomial p{{
        {-0.5L, -0.5L}, {1.0L, 1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(
        p, {0.0L, 1.0L}, {4096U, 80U, 1.0e-12L});
    expect(result.status == RootIsolationStatus::RootBracket,
           "exact root on a dyadic subdivision boundary is certified");
    expect(result.lower == 0.5L && result.upper == 0.5L,
           "monotonicity proves the exact boundary root is unique in its interval");
}

void testWideIntervalCoefficientRootRemainsUncertain() {
    const IntervalPolynomial p{{
        {-0.6L, -0.4L}, {1.0L, 1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    RootIsolationConfig config{};
    config.maxSubdivisions = 4096U;
    config.maxDepth = 80U;
    config.maximumBracketWidth = 1.0e-8L;
    config.allowIntervalCoefficientProbe = true;
    const auto result = isolateEarliestPolynomialRoot(p, {0.0L, 1.0L}, config);
    expect(result.status == RootIsolationStatus::Uncertain,
           "wide coefficient uncertainty cannot be collapsed into one certified root");
}

void testIntervalNewtonContractsUncertainCoefficientRoot() {
    const IntervalPolynomial p{{
        {0.998999999999801142935070691342L,
         0.999000000001050144163034644196L},
        {-1.99800000000019886583872696928L,
         -1.99799999999894984834773042914L},
        {0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    RootIsolationConfig config{};
    config.maximumBracketWidth = 1.0e-12L;
    config.allowIntervalCoefficientProbe = true;
    const auto result = isolateEarliestPolynomialRoot(p, {0.0L, 1.0L}, config);
    expect(result.status == RootIsolationStatus::RootBracket,
           "interval Newton contracts the Plane 91 coefficient enclosure to a certified bracket");
    expect(result.upper - result.lower <= config.maximumBracketWidth,
           "interval Newton result respects the configured maximum bracket width");
    const auto derivative = derivativePolynomialInterval(p);
    const auto derivativeOnBracket = derivative
        ? evaluatePolynomialInterval(*derivative, {result.lower, result.upper})
        : std::nullopt;
    expect(derivativeOnBracket && !derivativeOnBracket->containsZero(),
           "contracted interval-Newton bracket retains strict monotonicity");
}

void testSignChangeWithoutMonotonicityRemainsUncertain() {
    // Three distinct roots lie in one candidate interval. Opposite endpoint
    // signs prove existence, but cannot identify the earliest root.
    const IntervalPolynomial p{{
        {-0.12495L, -0.12495L}, {0.7499L, 0.7499L},
        {-1.5L, -1.5L}, {1.0L, 1.0L}, {0.0L, 0.0L}
    }};
    RootIsolationConfig config{};
    config.maxSubdivisions = 4096U;
    config.maxDepth = 80U;
    config.maximumBracketWidth = 2.0L;
    const auto result = isolateEarliestPolynomialRoot(p, {0.0L, 1.0L}, config);
    expect(result.status == RootIsolationStatus::Uncertain,
           "endpoint sign change without strict monotonicity cannot certify earliest root");
}

void testPositivePolynomialProvesNoRoot() {
    const IntervalPolynomial p{{
        {1.0L, 1.0L}, {0.0L, 0.0L}, {1.0L, 1.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(p, {0.0L, 1.0L});
    expect(result.status == RootIsolationStatus::NoRoot,
           "strictly positive polynomial is certified root-free");
}

void testTangencyReturnsUncertainNotFalseNoRoot() {
    const IntervalPolynomial p{{
        {0.25L, 0.25L}, {-1.0L, -1.0L}, {1.0L, 1.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(
        p, {0.0L, 1.0L}, {4096U, 40U, 1.0e-12L});
    expect(result.status == RootIsolationStatus::Uncertain,
           "tangent root is not guessed as NoRoot or a certified crossing");
}

void testBudgetExhaustionReturnsUncertain() {
    const IntervalPolynomial p{{
        {-0.25L, -0.25L}, {1.0L, 1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(
        p, {0.0L, 1.0L}, {1U, 80U, 1.0e-12L});
    expect(result.status == RootIsolationStatus::Uncertain,
           "subdivision budget exhaustion is explicit uncertainty");
}

void testCloseRootsSelectEarliestCertifiedBracket() {
    const IntervalPolynomial p{{
        {0.16004L, 0.16004L}, {-0.8001L, -0.8001L}, {1.0L, 1.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(
        p, {0.0L, 1.0L}, {10000U, 80U, 1.0e-6L});
    expect(result.status == RootIsolationStatus::RootBracket,
           "two close roots still produce an earliest certified crossing bracket");
    expect(result.lower <= 0.4L && result.upper >= 0.4L,
           "left-first search selects the earlier of two close roots");
}

void testExactInitialEndpointRootIsReported() {
    const IntervalPolynomial p{{
        {0.0L, 0.0L}, {-1.0L, -1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(p, {0.0L, 1.0L});
    expect(result.status == RootIsolationStatus::RootBracket &&
           result.lower == 0.0L && result.upper == 0.0L,
           "exact normalized-time-zero root is reported as a zero-width bracket");
}

void testInvalidConfigurationIsRejected() {
    const IntervalPolynomial p{{
        {1.0L, 1.0L}, {1.0L, 1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto result = isolateEarliestPolynomialRoot(
        p, {0.0L, 1.0L}, {0U, 80U, 1.0e-12L});
    expect(result.status == RootIsolationStatus::InvalidInput,
           "zero subdivision budget is invalid input");
}

}  // namespace

int main() {
    testSimpleRootReturnsNarrowBracket();
    testExactDyadicPointEvaluation();
    testExactSubdivisionBoundaryRootIsCertified();
    testWideIntervalCoefficientRootRemainsUncertain();
    testIntervalNewtonContractsUncertainCoefficientRoot();
    testSignChangeWithoutMonotonicityRemainsUncertain();
    testPositivePolynomialProvesNoRoot();
    testTangencyReturnsUncertainNotFalseNoRoot();
    testBudgetExhaustionReturnsUncertain();
    testCloseRootsSelectEarliestCertifiedBracket();
    testExactInitialEndpointRootIsReported();
    testInvalidConfigurationIsRejected();
    if (failures != 0) {
        std::cerr << failures << " interval root isolation test(s) failed\n";
        return 1;
    }
    std::cout << "All interval root isolation tests passed\n";
    return 0;
}
