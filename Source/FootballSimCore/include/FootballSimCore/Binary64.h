#pragma once

#include <cstdint>

namespace footballsim::numerics {

enum class Binary64Class : std::uint8_t {
    Finite,
    Infinity,
    NaN,
};

// Exact representation of a decoded IEEE-754 binary64 bit pattern.
// For finite nonzero values: value = (-1)^negative * significand * 2^exponent2.
// The significand is at most 53 bits and is not required to be normalized.
struct Binary64Value {
    Binary64Class classification{Binary64Class::Finite};
    bool negative{};
    std::uint64_t significand{};
    std::int32_t exponent2{};
    std::uint64_t nanFractionBits{};
    bool nanSignaling{};
    std::uint64_t rawBits{};

    [[nodiscard]] constexpr bool isZero() const noexcept {
        return classification == Binary64Class::Finite && significand == 0U;
    }
};

// Decodes by integer bit operations only; no host floating-point operation is used.
[[nodiscard]] constexpr Binary64Value decodeBinary64(const std::uint64_t bits) noexcept {
    constexpr std::uint64_t signMask = UINT64_C(0x8000000000000000);
    constexpr std::uint64_t exponentMask = UINT64_C(0x7ff);
    constexpr std::uint64_t fractionMask = UINT64_C(0x000fffffffffffff);
    constexpr std::uint64_t quietBit = UINT64_C(0x0008000000000000);

    const bool negative = (bits & signMask) != 0U;
    const std::uint64_t exponentField = (bits >> 52U) & exponentMask;
    const std::uint64_t fraction = bits & fractionMask;

    Binary64Value result{};
    result.negative = negative;
    result.rawBits = bits;

    if (exponentField == exponentMask) {
        if (fraction == 0U) {
            result.classification = Binary64Class::Infinity;
        } else {
            result.classification = Binary64Class::NaN;
            result.nanFractionBits = fraction;
            result.nanSignaling = (fraction & quietBit) == 0U;
        }
        return result;
    }

    result.classification = Binary64Class::Finite;
    if (exponentField == 0U) {
        result.significand = fraction;
        result.exponent2 = -1074;
    } else {
        result.significand = (UINT64_C(1) << 52U) | fraction;
        result.exponent2 = static_cast<std::int32_t>(exponentField) - 1023 - 52;
    }
    return result;
}

// Representation-only re-encoding. This deliberately preserves every raw bit,
// including NaN payloads and signaling/quiet state; it is not arithmetic propagation.
[[nodiscard]] constexpr std::uint64_t encodeBinary64Raw(const Binary64Value& value) noexcept {
    return value.rawBits;
}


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

}  // namespace footballsim::numerics
