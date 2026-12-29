#pragma once

#include "FootballSimCore/Binary64.h"
#include "FootballSimCore/ExactDyadic.h"

#include <cstddef>
#include <cstdint>
#include <stdexcept>

namespace footballsim::numerics {

enum class RoundingMode : std::uint8_t {
    NearestTiesToEven,
    TowardZero,
    TowardPositive,
    TowardNegative,
};

enum class IEEEStatus : std::uint8_t {
    None = 0U,
    Inexact = 1U,
    Underflow = 2U,
    Overflow = 4U,
};

struct Binary64Encoding {
    std::uint64_t bits{};
    IEEEStatus status{IEEEStatus::None};
};

[[nodiscard]] constexpr bool hasStatus(const IEEEStatus value, const IEEEStatus flag) noexcept {
    return (static_cast<std::uint8_t>(value) & static_cast<std::uint8_t>(flag)) != 0U;
}

namespace detail {

struct RoundedInteger {
    BigInt value{};
    bool inexact{};
};

[[nodiscard]] inline RoundedInteger roundRight(
    const BigInt& magnitude,
    const std::size_t shift,
    const bool negative,
    const RoundingMode mode) {
    if (shift == 0U) {
        return {magnitude, false};
    }
    const BigInt quotient = magnitude >> shift;
    const BigInt remainder = magnitude - (quotient << shift);
    if (remainder == 0) {
        return {quotient, false};
    }

    bool increment = false;
    switch (mode) {
        case RoundingMode::NearestTiesToEven: {
            const BigInt halfway = BigInt(1) << (shift - 1U);
            increment = remainder > halfway || (remainder == halfway && (quotient & 1) != 0);
            break;
        }
        case RoundingMode::TowardZero:
            break;
        case RoundingMode::TowardPositive:
            increment = !negative;
            break;
        case RoundingMode::TowardNegative:
            increment = negative;
            break;
    }
    return {quotient + (increment ? 1 : 0), true};
}

[[nodiscard]] inline bool shouldOverflowToInfinity(const bool negative, const RoundingMode mode) {
    switch (mode) {
        case RoundingMode::NearestTiesToEven:
            return true;
        case RoundingMode::TowardZero:
            return false;
        case RoundingMode::TowardPositive:
            return !negative;
        case RoundingMode::TowardNegative:
            return negative;
    }
    return false;
}

[[nodiscard]] inline std::uint64_t overflowBits(const bool negative, const RoundingMode mode) {
    constexpr std::uint64_t infinity = UINT64_C(0x7ff0000000000000);
    constexpr std::uint64_t maxFinite = UINT64_C(0x7fefffffffffffff);
    const std::uint64_t magnitude = shouldOverflowToInfinity(negative, mode) ? infinity : maxFinite;
    return magnitude | (negative ? UINT64_C(0x8000000000000000) : 0U);
}

}  // namespace detail

// Rounds an exact finite dyadic directly to IEEE-754 binary64 using integer arithmetic.
// Tininess is detected after rounding; Underflow is raised only when tiny and inexact.
[[nodiscard]] inline NumericalResult<Binary64Encoding> encodeBinary64(
    const ExactDyadic& input,
    const RoundingMode mode = RoundingMode::NearestTiesToEven,
    const ResourceLimits& limits = {}) {
    try {
        switch (mode) {
            case RoundingMode::NearestTiesToEven:
            case RoundingMode::TowardZero:
            case RoundingMode::TowardPositive:
            case RoundingMode::TowardNegative:
                break;
            default:
                return {{}, NumericalError::InvalidArgument};
        }
        constexpr std::uint64_t signMask = UINT64_C(0x8000000000000000);
        constexpr std::uint64_t fractionMask = UINT64_C(0x000fffffffffffff);
        constexpr std::uint64_t hiddenBit = UINT64_C(1) << 52U;
        const bool negative = input.significand < 0 ||
            (input.significand == 0 && input.negativeZero);
        const std::uint64_t sign = negative ? signMask : 0U;

        if (input.significand == 0) {
            return {{sign, IEEEStatus::None}, NumericalError::None};
        }
        if (!exponentWithinLimit(input.exponent2, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }

        const BigInt magnitude = input.significand < 0 ? -input.significand : input.significand;
        const std::size_t bitLength = significandBitLength(magnitude);
        if (bitLength > limits.maxSignificandBits) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }
        const BigInt unbiasedExponent = input.exponent2 + bitLength - 1U;
        if (!exponentWithinLimit(unbiasedExponent, limits)) {
            return {{}, NumericalError::ResourceLimitExceeded};
        }

        if (unbiasedExponent > 1023) {
            return {{detail::overflowBits(negative, mode),
                     static_cast<IEEEStatus>(static_cast<std::uint8_t>(IEEEStatus::Overflow) |
                                             static_cast<std::uint8_t>(IEEEStatus::Inexact))},
                    NumericalError::None};
        }

        BigInt rounded;
        bool inexact = false;
        BigInt encodedExponent = 0;
        if (unbiasedExponent >= -1022) {
            const std::size_t shift = bitLength > 53U ? bitLength - 53U : 0U;
            if (shift > limits.maxMaterializedShiftBits) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            if (shift == 0U) {
                const std::size_t leftShift = 53U - bitLength;
                if (leftShift > limits.maxMaterializedShiftBits) {
                    return {{}, NumericalError::ResourceLimitExceeded};
                }
                rounded = magnitude << leftShift;
            } else {
                const auto result = detail::roundRight(magnitude, shift, negative, mode);
                rounded = result.value;
                inexact = result.inexact;
            }
            encodedExponent = unbiasedExponent;
            if (rounded == (BigInt(1) << 53U)) {
                rounded >>= 1U;
                ++encodedExponent;
                if (!exponentWithinLimit(encodedExponent, limits)) {
                    return {{}, NumericalError::ResourceLimitExceeded};
                }
            }
            if (encodedExponent > 1023) {
                return {{detail::overflowBits(negative, mode),
                         static_cast<IEEEStatus>(static_cast<std::uint8_t>(IEEEStatus::Overflow) |
                                                 static_cast<std::uint8_t>(IEEEStatus::Inexact))},
                        NumericalError::None};
            }
            const std::uint64_t significand = rounded.convert_to<std::uint64_t>();
            const BigInt biasedExponentValue = encodedExponent + 1023;
            const std::uint64_t biasedExponent = biasedExponentValue.convert_to<std::uint64_t>();
            const std::uint64_t exponentField = biasedExponent << 52U;
            const std::uint64_t fraction = significand & fractionMask;
            const auto status = inexact ? IEEEStatus::Inexact : IEEEStatus::None;
            return {{sign | exponentField | fraction, status}, NumericalError::None};
        }

        // Subnormal quantum is exactly 2^-1074.
        const BigInt scale = input.exponent2 + 1074;
        if (scale >= 0) {
            if (scale > 52) {
                // This can only occur at the normal/subnormal boundary; use normal path.
                return encodeBinary64(input, mode, limits);
            }
            const std::size_t leftShift = scale.convert_to<std::size_t>();
            if (leftShift > limits.maxMaterializedShiftBits) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            rounded = magnitude << leftShift;
        } else {
            const BigInt rightShift = -scale;
            if (rightShift > limits.maxMaterializedShiftBits) {
                return {{}, NumericalError::ResourceLimitExceeded};
            }
            const auto result = detail::roundRight(
                magnitude, rightShift.convert_to<std::size_t>(), negative, mode);
            rounded = result.value;
            inexact = result.inexact;
        }

        if (rounded >= hiddenBit) {
            const auto status = inexact ? IEEEStatus::Inexact : IEEEStatus::None;
            return {{sign | (UINT64_C(1) << 52U) | (rounded.convert_to<std::uint64_t>() - hiddenBit),
                     status}, NumericalError::None};
        }

        std::uint8_t statusBits = inexact ? static_cast<std::uint8_t>(IEEEStatus::Inexact) : 0U;
        if (inexact && rounded < hiddenBit) {
            statusBits |= static_cast<std::uint8_t>(IEEEStatus::Underflow);
        }
        return {{sign | rounded.convert_to<std::uint64_t>(), static_cast<IEEEStatus>(statusBits)},
                NumericalError::None};
    } catch (const std::length_error&) {
        return {{}, NumericalError::ResourceLimitExceeded};
    } catch (const std::bad_alloc&) {
        return {{}, NumericalError::AllocationFailure};
    }
}

}  // namespace footballsim::numerics
