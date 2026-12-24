#include "FootballSimCore/ExactDyadic.h"

#include <iostream>
#include <string_view>

using footballsim::numerics::NumericalError;
using footballsim::numerics::ResourceLimits;
using footballsim::numerics::addExact;
using footballsim::numerics::subtractExact;
using footballsim::numerics::multiplyExact;
using footballsim::numerics::fusedMultiplyAddExact;
using footballsim::numerics::normalize;

namespace {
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
    const ResourceLimits narrowLimits{64U, 3U};
    const auto normalized = normalize({-40, -7, false});
    expect(normalized.significand == -5, "normalization removes trailing binary zeros");
    expect(normalized.exponent2 == -4, "normalization transfers zeros into exponent");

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

    return failures == 0 ? 0 : 1;
}
