#pragma once

#include <boost/multiprecision/cpp_int.hpp>

#include <cstddef>
#include <cmath>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace footballsim::numerics {

using BigInt = boost::multiprecision::cpp_int;

enum class NumericalError {
    None,
    ResourceLimitExceeded,
    AllocationFailure,
    InvalidArgument,
};

struct ResourceLimits {
    std::size_t maxMaterializedShiftBits{1000000U};
    std::size_t maxSignificandBits{1000000U};
    std::size_t maxExponentBits{4096U};
};

struct ExactDyadic {
    BigInt significand{};
    BigInt exponent2{};
    bool negativeZero{};
};


[[nodiscard]] inline std::size_t exponentBitLength(const BigInt& value) {
    if (value == 0) return 0U;
    const BigInt magnitude = value < 0 ? -value : value;
    return static_cast<std::size_t>(boost::multiprecision::msb(magnitude)) + 1U;
}

[[nodiscard]] inline bool exponentWithinLimit(const BigInt& value, const ResourceLimits& limits) {
    return exponentBitLength(value) <= limits.maxExponentBits;
}

[[nodiscard]] inline std::size_t significandBitLength(const BigInt& value) {
    if (value == 0) {
        return 0U;
    }
    const BigInt magnitude = value < 0 ? -value : value;
    return static_cast<std::size_t>(boost::multiprecision::msb(magnitude)) + 1U;
}

template <typename T>
struct NumericalResult {
    T value{};
    NumericalError error{NumericalError::None};

    [[nodiscard]] bool hasValue() const noexcept {
        return error == NumericalError::None;
    }
};

// Converts a finite binary floating-point value to its exact dyadic form.
// No decimal formatting or floating-point arithmetic approximation is used.
[[nodiscard]] inline NumericalResult<ExactDyadic> fromLongDoubleExact(
    long double value,
    const ResourceLimits& limits = {}) {
    try {
        if (!std::isfinite(value) || std::numeric_limits<long double>::radix != 2) {
            return {{}, NumericalError::InvalidArgument};
        }
        if (value == 0.0L) {
            return {{0, 0, std::signbit(value)}, NumericalError::None};
        }
        constexpr int digits = std::numeric_limits<long double>::digits;
        if (static_cast<std::size_t>(digits) > limits.maxSignificandBits) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }

        int exponent = 0;
        long double fraction = std::frexp(std::fabs(value), &exponent);
        BigInt significand = 0;
        for (int bit = 0; bit < digits; ++bit) {
            fraction *= 2.0L;
            significand <<= 1U;
            if (fraction >= 1.0L) {
                ++significand;
                fraction -= 1.0L;
            }
        }
        if (value < 0.0L) significand = -significand;
        const ExactDyadic exact{
            std::move(significand), BigInt{exponent - digits}, false};
        return normalizeExact(exact, limits);
    } catch (const std::length_error&) {
        return {{}, NumericalError::ResourceLimitExceeded};
    } catch (const std::bad_alloc&) {
        return {{}, NumericalError::AllocationFailure};
    }
}

// Resource-bounded canonicalization for callers that need an explicit
// failure contract. The input is observed by reference so the API does not
// copy an arbitrarily large integer before checking its configured bounds.
[[nodiscard]] inline NumericalResult<ExactDyadic> normalizeExact(
    const ExactDyadic& input,
    const ResourceLimits& limits = {}) {
    try {
        if (input.significand == 0) {
            return {{0, 0, input.negativeZero}, NumericalError::None};
        }
        if (significandBitLength(input.significand) > limits.maxSignificandBits ||
            !exponentWithinLimit(input.exponent2, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }

        const BigInt magnitude = input.significand < 0 ? -input.significand : input.significand;
        const std::size_t trailingZeros = boost::multiprecision::lsb(magnitude);
        BigInt normalizedExponent = input.exponent2;
        if (trailingZeros != 0U) {
            normalizedExponent += trailingZeros;
        }
        if (!exponentWithinLimit(normalizedExponent, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }

        ExactDyadic value = input;
        if (trailingZeros != 0U) {
            value.significand >>= trailingZeros;
        }
        value.exponent2 = std::move(normalizedExponent);
        value.negativeZero = false;
        return {std::move(value), NumericalError::None};
    } catch (const std::length_error&) {
        return {{}, NumericalError::ResourceLimitExceeded};
    } catch (const std::bad_alloc&) {
        return {{}, NumericalError::AllocationFailure};
    }
}

// Compatibility convenience for trusted, already-bounded internal/test data.
// New public callers handling untrusted sizes should use normalizeExact().
[[nodiscard]] inline ExactDyadic normalize(ExactDyadic value) {
    if (value.significand == 0) {
        value.exponent2 = 0;
        return value;
    }
    const BigInt magnitude = value.significand < 0 ? -value.significand : value.significand;
    const std::size_t trailingZeros = boost::multiprecision::lsb(magnitude);
    if (trailingZeros != 0U) {
        value.significand >>= trailingZeros;
        value.exponent2 += trailingZeros;
    }
    value.negativeZero = false;
    return value;
}



[[nodiscard]] inline NumericalResult<ExactDyadic> addExact(
    const ExactDyadic& lhs,
    const ExactDyadic& rhs,
    const ResourceLimits& limits = {}) {
    try {
        if (lhs.significand == 0 && rhs.significand == 0) {
            return {{0, 0, lhs.negativeZero && rhs.negativeZero}, NumericalError::None};
        }
        if (lhs.significand == 0) {
            if (significandBitLength(rhs.significand) > limits.maxSignificandBits ||
                !exponentWithinLimit(rhs.exponent2, limits)) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            auto normalized = normalizeExact(rhs, limits);
            return normalized;
        }
        if (rhs.significand == 0) {
            if (significandBitLength(lhs.significand) > limits.maxSignificandBits ||
                !exponentWithinLimit(lhs.exponent2, limits)) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            auto normalized = normalizeExact(lhs, limits);
            return normalized;
        }

        if (!exponentWithinLimit(lhs.exponent2, limits) ||
            !exponentWithinLimit(rhs.exponent2, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        const BigInt commonExponent = lhs.exponent2 < rhs.exponent2 ? lhs.exponent2 : rhs.exponent2;
        const BigInt lhsShift = lhs.exponent2 - commonExponent;
        const BigInt rhsShift = rhs.exponent2 - commonExponent;
        const BigInt shiftLimit = limits.maxMaterializedShiftBits;
        if (lhsShift > shiftLimit || rhsShift > shiftLimit) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }

        const auto lhsShiftCount = lhsShift.convert_to<std::size_t>();
        const auto rhsShiftCount = rhsShift.convert_to<std::size_t>();
        if (!exponentWithinLimit(lhs.exponent2, limits) ||
            !exponentWithinLimit(rhs.exponent2, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        const std::size_t lhsBits = significandBitLength(lhs.significand);
        const std::size_t rhsBits = significandBitLength(rhs.significand);
        if (lhsShiftCount > limits.maxSignificandBits ||
            lhsBits > limits.maxSignificandBits - lhsShiftCount ||
            rhsShiftCount > limits.maxSignificandBits ||
            rhsBits > limits.maxSignificandBits - rhsShiftCount) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        BigInt sum = (lhs.significand << lhsShiftCount) + (rhs.significand << rhsShiftCount);
        if (significandBitLength(sum) > limits.maxSignificandBits) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        const ExactDyadic unnormalized{std::move(sum), commonExponent, false};
        return normalizeExact(unnormalized, limits);
    } catch (const std::length_error&) {
        return {{}, NumericalError::ResourceLimitExceeded};
    } catch (const std::bad_alloc&) {
        return {{}, NumericalError::AllocationFailure};
    }
}

// Computes exact subtraction by negating the right operand and reusing
// the resource-bounded addition implementation. Signed-zero subtraction
// follows the corresponding exact sign-XOR/addition rules.
[[nodiscard]] inline NumericalResult<ExactDyadic> subtractExact(
    const ExactDyadic& lhs,
    const ExactDyadic& rhs,
    const ResourceLimits& limits = {}) {
    try {
        ExactDyadic negatedRhs = rhs;
        if (negatedRhs.significand != 0) {
            negatedRhs.significand = -negatedRhs.significand;
            negatedRhs.negativeZero = false;
        } else {
            negatedRhs.negativeZero = !negatedRhs.negativeZero;
        }
        return addExact(lhs, negatedRhs, limits);
    } catch (const std::length_error&) {
        return {{}, NumericalError::ResourceLimitExceeded};
    } catch (const std::bad_alloc&) {
        return {{}, NumericalError::AllocationFailure};
    }
}

[[nodiscard]] inline NumericalResult<ExactDyadic> multiplyExact(
    const ExactDyadic& lhs,
    const ExactDyadic& rhs,
    const ResourceLimits& limits = {}) {
    try {
        const bool lhsNegative = lhs.significand < 0 || (lhs.significand == 0 && lhs.negativeZero);
        const bool rhsNegative = rhs.significand < 0 || (rhs.significand == 0 && rhs.negativeZero);
        const bool negative = lhsNegative != rhsNegative;
        if (lhs.significand == 0 || rhs.significand == 0) {
            // Zero makes its own exponent irrelevant, but the nonzero operand
            // is still subject to the caller's input resource contract.
            const ExactDyadic& nonzeroOperand = lhs.significand == 0 ? rhs : lhs;
            if (nonzeroOperand.significand != 0 &&
                (significandBitLength(nonzeroOperand.significand) > limits.maxSignificandBits ||
                 !exponentWithinLimit(nonzeroOperand.exponent2, limits))) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            return {{0, 0, negative}, NumericalError::None};
        }
        if (!exponentWithinLimit(lhs.exponent2, limits) ||
            !exponentWithinLimit(rhs.exponent2, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        const std::size_t lhsBits = significandBitLength(lhs.significand);
        const std::size_t rhsBits = significandBitLength(rhs.significand);
        if (lhsBits > limits.maxSignificandBits || rhsBits - 1U > limits.maxSignificandBits - lhsBits) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        BigInt product = lhs.significand * rhs.significand;
        if (significandBitLength(product) > limits.maxSignificandBits) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        BigInt resultExponent = lhs.exponent2 + rhs.exponent2;
        if (!exponentWithinLimit(resultExponent, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        const ExactDyadic unnormalized{std::move(product), std::move(resultExponent), false};
        return normalizeExact(unnormalized, limits);
    } catch (const std::length_error&) {
        return {{}, NumericalError::ResourceLimitExceeded};
    } catch (const std::bad_alloc&) {
        return {{}, NumericalError::AllocationFailure};
    }
}

 
// Computes the exact dyadic value lhs * rhs + addend without an
// intermediate floating-point rounding. Resource limits apply to both
// the exact product and the aligned sum; this is not a general IEEE-754
// exceptional-value FMA (operands here are finite ExactDyadic values).
[[nodiscard]] inline NumericalResult<ExactDyadic> fusedMultiplyAddExact(
    const ExactDyadic& lhs,
    const ExactDyadic& rhs,
    const ExactDyadic& addend,
    const ResourceLimits& limits = {}) {
    const auto product = multiplyExact(lhs, rhs, limits);
    if (!product.hasValue()) {
        return {{}, product.error};
    }
    return addExact(product.value, addend, limits);
}

}  // namespace footballsim::numerics
