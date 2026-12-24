#include "FootballSimCore/ExactDyadic.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string_view>

using footballsim::numerics::BigInt;
using footballsim::numerics::ExactDyadic;
using footballsim::numerics::NumericalError;
using footballsim::numerics::ResourceLimits;
using footballsim::numerics::addExact;
using footballsim::numerics::subtractExact;
using footballsim::numerics::multiplyExact;
using footballsim::numerics::fusedMultiplyAddExact;
using footballsim::numerics::normalize;
using footballsim::numerics::normalizeExact;

namespace {
BigInt scaleByPowerOfTwo(BigInt value, const std::size_t shift) {
    for (std::size_t bit = 0U; bit < shift; ++bit) {
        value += value;
    }
    return value;
}

int failures = 0;
void expect(const bool condition, const std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
}  // namespace

int main() {
    const ResourceLimits tinyLimits{4U, 64U};
    const ResourceLimits narrowLimits{64U, 3U, 3U};
    const auto normalized = normalize({-40, -7, false});
    expect(normalized.significand == -5, "normalization removes trailing binary zeros");
    expect(normalized.exponent2 == -4, "normalization transfers zeros into exponent");
    const ResourceLimits normalizationLimits{16U, 8U, 8U};
    const auto boundedPositive = normalizeExact({40, -7, false}, normalizationLimits);
    expect(boundedPositive.hasValue() && boundedPositive.value.significand == 5 &&
               boundedPositive.value.exponent2 == -4,
           "bounded normalization canonicalizes positive significand");
    const auto boundedNegative = normalizeExact({-40, -7, false}, normalizationLimits);
    expect(boundedNegative.hasValue() && boundedNegative.value.significand == -5 &&
               boundedNegative.value.exponent2 == -4,
           "bounded normalization canonicalizes negative significand");
    const auto boundedNegativeZero = normalizeExact({0, 999999, true}, normalizationLimits);
    expect(boundedNegativeZero.hasValue() && boundedNegativeZero.value.significand == 0 &&
               boundedNegativeZero.value.exponent2 == 0 && boundedNegativeZero.value.negativeZero,
           "bounded normalization canonicalizes zero and preserves its sign");
    const auto boundedPositiveZero = normalizeExact({0, -999999, false}, normalizationLimits);
    expect(boundedPositiveZero.hasValue() && !boundedPositiveZero.value.negativeZero,
           "bounded normalization accepts zero regardless of irrelevant exponent");
    const auto normalizationSignificandLimit = normalizeExact({256, 0, false}, normalizationLimits);
    expect(normalizationSignificandLimit.error == NumericalError::ResourceLimitExceeded,
           "bounded normalization rejects significand exceeding configured bit cap");
    const auto normalizationExponentLimit = normalizeExact({1, 256, false}, normalizationLimits);
    expect(normalizationExponentLimit.error == NumericalError::ResourceLimitExceeded,
           "bounded normalization rejects exponent exceeding configured bit cap");
    const ResourceLimits normalizationGrowthLimit{16U, 8U, 7U};
    const auto normalizationExponentGrowth = normalizeExact({8, 127, false}, normalizationGrowthLimit);
    expect(normalizationExponentGrowth.error == NumericalError::ResourceLimitExceeded,
           "bounded normalization checks exponent growth caused by removed trailing zeros");
    const auto normalizationExactBoundary = normalizeExact({8, 120, false}, normalizationGrowthLimit);
    expect(normalizationExactBoundary.hasValue() && normalizationExactBoundary.value.significand == 1 &&
               normalizationExactBoundary.value.exponent2 == 123,
           "bounded normalization accepts canonical exponent exactly at configured bit cap");

    const auto sum = addExact({3, -1, false}, {1, -1, false});
    expect(sum.hasValue(), "exact addition succeeds");
    expect(sum.value.significand == 1 && sum.value.exponent2 == 1, "exact addition canonical result");

    const auto cancellation = addExact({7, 0, false}, {-7, 0, false});
    expect(cancellation.hasValue() && cancellation.value.significand == 0, "exact cancellation gives zero");
    expect(!cancellation.value.negativeZero, "exact cancellation canonical sign is positive");

    const auto zeroSum = addExact({0, 0, true}, {0, 0, true});
    expect(zeroSum.hasValue() && zeroSum.value.negativeZero, "negative zero plus negative zero retains sign");

    const auto difference = subtractExact({5, -1, false}, {1, -1, false});
    expect(difference.hasValue(), "exact subtraction succeeds");
    expect(difference.value.significand == 1 && difference.value.exponent2 == 1,
           "exact subtraction canonical result");

    const auto negativeDifference = subtractExact({1, -1, false}, {5, -1, false});
    expect(negativeDifference.hasValue(), "negative exact subtraction succeeds");
    expect(negativeDifference.value.significand == -1 && negativeDifference.value.exponent2 == 1,
           "negative exact subtraction canonical result");

    const auto positiveZeroDifference = subtractExact({0, 0, false}, {0, 0, false});
    expect(positiveZeroDifference.hasValue() && !positiveZeroDifference.value.negativeZero,
           "positive zero minus positive zero gives positive exact zero");
    const auto negativeZeroDifference = subtractExact({0, 0, true}, {0, 0, false});
    expect(negativeZeroDifference.hasValue() && negativeZeroDifference.value.negativeZero,
           "negative zero minus positive zero gives negative exact zero");

    const auto limitedDifference = subtractExact({1, 100, false}, {1, 0, false}, tinyLimits);
    expect(limitedDifference.error == NumericalError::ResourceLimitExceeded,
           "exact subtraction preserves addition resource limits");

    const auto product = multiplyExact({-3, 4, false}, {5, -2, false});
    expect(product.hasValue(), "exact multiplication succeeds");
    expect(product.value.significand == -15 && product.value.exponent2 == 2, "exact multiplication value");

    const auto zeroProduct = multiplyExact({0, 0, true}, {2, 0, false});
    expect(zeroProduct.hasValue() && zeroProduct.value.negativeZero, "zero multiplication uses sign XOR");
    const auto zeroProductOversizedSignificand = multiplyExact(
        {0, 0, false}, {8, 0, false}, narrowLimits);
    expect(zeroProductOversizedSignificand.error == NumericalError::ResourceLimitExceeded,
           "zero product still enforces the nonzero operand significand cap");
    const auto zeroProductOversizedExponent = multiplyExact(
        {0, 0, false}, {1, BigInt(8), false}, narrowLimits);
    expect(zeroProductOversizedExponent.error == NumericalError::ResourceLimitExceeded,
           "zero product still enforces the nonzero operand exponent cap");

    const auto fused = fusedMultiplyAddExact({3, 0, false}, {5, 0, false}, {-14, 0, false});
    expect(fused.hasValue(), "exact fused multiply-add succeeds");
    expect(fused.value.significand == 1 && fused.value.exponent2 == 0,
           "exact fused multiply-add preserves cancellation result");

    const auto fusedExponentAlignment = fusedMultiplyAddExact(
        {3, 2, false}, {5, -1, false}, {-31, 0, false});
    expect(fusedExponentAlignment.hasValue(), "FMA aligns distinct dyadic exponents exactly");
    expect(fusedExponentAlignment.value.significand == -1 && fusedExponentAlignment.value.exponent2 == 0,
           "FMA exponent alignment produces exact negative unit");

    const auto fusedExactZero = fusedMultiplyAddExact({3, 0, false}, {5, 0, false}, {-15, 0, false});
    expect(fusedExactZero.hasValue() && fusedExactZero.value.significand == 0,
           "FMA exact cancellation produces zero");

    const auto fusedNegative = fusedMultiplyAddExact({-3, 1, false}, {5, 0, false}, {1, 0, false});
    expect(fusedNegative.hasValue(), "negative exact fused multiply-add succeeds");
    expect(fusedNegative.value.significand == -29 && fusedNegative.value.exponent2 == 0,
           "negative exact fused multiply-add result");

    const auto fusedZero = fusedMultiplyAddExact({0, 0, true}, {2, 0, false}, {3, 0, false});
    expect(fusedZero.hasValue() && fusedZero.value.significand == 3 && fusedZero.value.exponent2 == 0,
           "zero product fused with nonzero addend returns addend");

    const auto fusedNegativeZero = fusedMultiplyAddExact({0, 0, true}, {2, 0, false}, {0, 0, true});
    expect(fusedNegativeZero.hasValue() && fusedNegativeZero.value.significand == 0 &&
               fusedNegativeZero.value.negativeZero,
           "FMA preserves negative zero when both exact zero terms are negative");
    const auto fusedOppositeZeros = fusedMultiplyAddExact({0, 0, true}, {2, 0, false}, {0, 0, false});
    expect(fusedOppositeZeros.hasValue() && fusedOppositeZeros.value.significand == 0 &&
               !fusedOppositeZeros.value.negativeZero,
           "FMA resolves opposite-signed exact zero terms to positive zero");
    const auto fusedPositiveProductZero = fusedMultiplyAddExact({0, 0, false}, {2, 0, false}, {0, 0, true});
    expect(fusedPositiveProductZero.hasValue() && fusedPositiveProductZero.value.significand == 0 &&
               !fusedPositiveProductZero.value.negativeZero,
           "FMA resolves positive product zero plus negative addend zero to positive zero");

    const auto fusedLimited = fusedMultiplyAddExact({7, 0, false}, {3, 0, false}, {1, 0, false}, narrowLimits);
    expect(fusedLimited.error == NumericalError::ResourceLimitExceeded,
           "exact fused multiply-add propagates intermediate resource limits");

    const auto limited = addExact({1, 100, false}, {1, 0, false}, tinyLimits);
    expect(limited.error == NumericalError::ResourceLimitExceeded, "oversized alignment reports resource failure");

    const auto oversizedRightPassthrough = addExact({0, 0, false}, {8, 0, false}, narrowLimits);
    expect(oversizedRightPassthrough.error == NumericalError::ResourceLimitExceeded,
           "zero plus oversized significand respects significand resource limit");
    const auto oversizedLeftPassthrough = addExact({8, 0, false}, {0, 0, false}, narrowLimits);
    expect(oversizedLeftPassthrough.error == NumericalError::ResourceLimitExceeded,
           "oversized significand plus zero respects significand resource limit");

    const auto boundaryProduct = multiplyExact({2, 0, false}, {2, 0, false}, narrowLimits);
    expect(boundaryProduct.hasValue(), "product fitting the exact bit limit is accepted");
    expect(boundaryProduct.value.significand == 1 && boundaryProduct.value.exponent2 == 2,
           "boundary product is normalized without changing its value");

    const auto widthLimited = multiplyExact({7, 0, false}, {3, 0, false}, narrowLimits);
    expect(widthLimited.error == NumericalError::ResourceLimitExceeded, "oversized significand reports resource failure");


    // Adversarial resource-boundary cases: exact limit is accepted, one
    // bit/shift beyond the configured limit is rejected deterministically.
    const ResourceLimits oneBitLimits{0U, 1U};
    const auto oneBitProduct = multiplyExact({1, 0, false}, {1, 0, false}, oneBitLimits);
    expect(oneBitProduct.hasValue() && oneBitProduct.value.significand == 1,
           "resource boundary: one-bit product is accepted");
    const auto twoBitProduct = multiplyExact({3, 0, false}, {1, 0, false}, oneBitLimits);
    expect(twoBitProduct.error == NumericalError::ResourceLimitExceeded,
           "resource boundary: oversized input significand is rejected");
    const auto zeroShiftAddition = addExact({1, 7, false}, {1, 7, false}, oneBitLimits);
    expect(zeroShiftAddition.error == NumericalError::ResourceLimitExceeded,
           "resource boundary: addition rejects result exceeding significand cap");
    const ResourceLimits oneShiftLimits{1U, 3U};
    const auto exactShiftAddition = addExact({1, 0, false}, {1, 1, false}, oneShiftLimits);
    expect(exactShiftAddition.hasValue() && exactShiftAddition.value.significand == 3,
           "resource boundary: exact configured alignment shift is accepted");
    const auto overShiftAddition = addExact({1, 0, false}, {1, 2, false}, oneShiftLimits);
    expect(overShiftAddition.error == NumericalError::ResourceLimitExceeded,
           "resource boundary: alignment one bit beyond cap is rejected");
    const ResourceLimits hugeExponentLimits{64U, 64U};
    const BigInt extremeExponent = scaleByPowerOfTwo(BigInt(1), 256U);
    const auto extremeAlignment = addExact(
        {1, extremeExponent, false}, {1, 0, false}, hugeExponentLimits);
    expect(extremeAlignment.error == NumericalError::ResourceLimitExceeded,
           "resource boundary: enormous exponent gap is rejected before shifting");

    ResourceLimits exponentCap{};
    exponentCap.maxExponentBits = 8U;
    const BigInt oversizedExponent = scaleByPowerOfTwo(BigInt(1), 8U);
    expect(addExact({1, oversizedExponent, false}, {1, 0, false}, exponentCap).error ==
               NumericalError::ResourceLimitExceeded,
           "resource boundary: addition rejects exponent beyond configured bit cap");
    expect(multiplyExact({1, oversizedExponent, false}, {1, 0, false}, exponentCap).error ==
               NumericalError::ResourceLimitExceeded,
           "resource boundary: multiplication rejects oversized input exponent");
    expect(multiplyExact({1, 128, false}, {1, 128, false}, exponentCap).error ==
               NumericalError::ResourceLimitExceeded,
           "resource boundary: multiplication rejects oversized result exponent");

    // Deterministic bounded property corpus. The oracle aligns integer
    // significands independently, then canonicalizes the exact result.
    // Test-only canonicalization deliberately avoids production normalize()/lsb().
    const auto canonicalizeOracle = [](ExactDyadic value) {
        if (value.significand == 0) {
            value.exponent2 = 0;
            return value;
        }
        while ((value.significand % 2) == 0) {
            value.significand /= 2;
            ++value.exponent2;
        }
        value.negativeZero = false;
        return value;
    };
    const auto sameCanonical = [](const auto& actual, const auto& expected) {
        return actual.hasValue() &&
            actual.value.significand == expected.significand &&
            actual.value.exponent2 == expected.exponent2 &&
            (actual.value.significand != 0 || actual.value.negativeZero == expected.negativeZero);
    };
    std::uint64_t propertyState = UINT64_C(0xd1b54a32d192ed03);
    const auto nextProperty = [&propertyState]() {
        propertyState = propertyState * UINT64_C(6364136223846793005) +
            UINT64_C(1442695040888963407);
        return propertyState;
    };
    for (std::size_t i = 0U; i < 5000U; ++i) {
        const auto signedValue = [&nextProperty]() {
            const auto raw = static_cast<std::int64_t>(nextProperty() % 2001U) - 1000;
            return raw;
        };
        const auto exponentValue = [&nextProperty]() {
            return static_cast<std::int64_t>(nextProperty() % 81U) - 40;
        };
        const auto a = signedValue();
        const auto b = signedValue();
        const auto c = signedValue();
        const auto ea = exponentValue();
        const auto eb = exponentValue();
        const auto ec = exponentValue();

        const ExactDyadic lhs{a, ea, false};
        const ExactDyadic rhs{b, eb, false};
        const ExactDyadic addend{c, ec, false};

        const auto commonAB = ea < eb ? ea : eb;
        const ExactDyadic expectedSum = canonicalizeOracle({
            scaleByPowerOfTwo(BigInt(a), static_cast<std::size_t>(ea - commonAB)) +
                scaleByPowerOfTwo(BigInt(b), static_cast<std::size_t>(eb - commonAB)),
            commonAB, false});
        expect(sameCanonical(addExact(lhs, rhs), expectedSum),
               "property corpus: exact addition matches integer oracle");

        const ExactDyadic expectedDifference = canonicalizeOracle({
            scaleByPowerOfTwo(BigInt(a), static_cast<std::size_t>(ea - commonAB)) -
                scaleByPowerOfTwo(BigInt(b), static_cast<std::size_t>(eb - commonAB)),
            commonAB, false});
        expect(sameCanonical(subtractExact(lhs, rhs), expectedDifference),
               "property corpus: exact subtraction matches integer oracle");

        const bool expectedProductNegativeZero = (a == 0 || b == 0) && ((a < 0) != (b < 0));
        const ExactDyadic expectedProduct = canonicalizeOracle({BigInt(a) * BigInt(b), ea + eb, expectedProductNegativeZero});
        expect(sameCanonical(multiplyExact(lhs, rhs), expectedProduct),
               "property corpus: exact multiplication matches integer oracle");

        const auto productExponent = ea + eb;
        const auto commonFma = productExponent < ec ? productExponent : ec;
        const BigInt expectedFmaProduct = scaleByPowerOfTwo(
            BigInt(a) * BigInt(b), static_cast<std::size_t>(productExponent - commonFma));
        const BigInt expectedFmaAddend = scaleByPowerOfTwo(
            BigInt(c), static_cast<std::size_t>(ec - commonFma));
        const ExactDyadic expectedFma = canonicalizeOracle({
            expectedFmaProduct + expectedFmaAddend, commonFma, false});
        expect(sameCanonical(fusedMultiplyAddExact(lhs, rhs, addend), expectedFma),
               "property corpus: exact FMA matches single-rounding integer oracle");
    }

    return failures == 0 ? 0 : 1;
}
