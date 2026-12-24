#pragma once

#include <boost/multiprecision/cpp_int.hpp>

#include <cstddef>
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

template <typename T>
struct NumericalResult {
    T value{};
    NumericalError error{NumericalError::None};

    [[nodiscard]] bool hasValue() const noexcept {
        return error == NumericalError::None;
    }
};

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

[[nodiscard]] inline std::size_t significandBitLength(const BigInt& value) {
    if (value == 0) {
        return 0U;
    }
    const BigInt magnitude = value < 0 ? -value : value;
    return static_cast<std::size_t>(boost::multiprecision::msb(magnitude)) + 1U;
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
            auto value = normalize(rhs);
            if (!exponentWithinLimit(value.exponent2, limits)) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            return {std::move(value), NumericalError::None};
        }
        if (rhs.significand == 0) {
            if (significandBitLength(lhs.significand) > limits.maxSignificandBits ||
                !exponentWithinLimit(lhs.exponent2, limits)) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            auto value = normalize(lhs);
            if (!exponentWithinLimit(value.exponent2, limits)) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            return {std::move(value), NumericalError::None};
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
        auto value = normalize({std::move(sum), commonExponent, false});
        if (!exponentWithinLimit(value.exponent2, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        return {std::move(value), NumericalError::None};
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
        auto value = normalize({std::move(product), std::move(resultExponent), false});
        if (!exponentWithinLimit(value.exponent2, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        return {std::move(value), NumericalError::None};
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
