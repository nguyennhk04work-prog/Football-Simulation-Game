#include "FootballSimCore/Binary64.h"

#include <array>
#include <iostream>
#include <string_view>
#include <cstdint>

using footballsim::numerics::Binary64Class;
using footballsim::numerics::decodeBinary64;
using footballsim::numerics::encodeBinary64Raw;

namespace {
int failures = 0;
void expect(const bool condition, const std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

std::uint64_t nextPattern(std::uint64_t& state) {
    state += UINT64_C(0x9e3779b97f4a7c15);
    std::uint64_t value = state;
    value = (value ^ (value >> 30U)) * UINT64_C(0xbf58476d1ce4e5b9);
    value = (value ^ (value >> 27U)) * UINT64_C(0x94d049bb133111eb);
    return value ^ (value >> 31U);
}
}  // namespace

int main() {
    constexpr std::array<std::uint64_t, 16> patterns{
        UINT64_C(0x0000000000000000), UINT64_C(0x8000000000000000),
        UINT64_C(0x0000000000000001), UINT64_C(0x000fffffffffffff),
        UINT64_C(0x0010000000000000), UINT64_C(0x3ff0000000000000),
        UINT64_C(0xbff0000000000000), UINT64_C(0x7fefffffffffffff),
        UINT64_C(0xffefffffffffffff), UINT64_C(0x7ff0000000000000),
        UINT64_C(0xfff0000000000000), UINT64_C(0x7ff8000000000001),
        UINT64_C(0xfff8000000000001), UINT64_C(0x7ff0000000000001),
        UINT64_C(0xfff0000000000001), UINT64_C(0x7fffffffffffffff),
    };

    for (const std::uint64_t bits : patterns) {
        const auto decoded = decodeBinary64(bits);
        expect(encodeBinary64Raw(decoded) == bits, "raw pattern round-trips");
        expect(decoded.rawBits == bits, "raw bits are retained");
    }

    std::uint64_t randomState = UINT64_C(0x4d595df4d0f33173);
    for (std::uint32_t i = 0U; i < 1000000U; ++i) {
        const std::uint64_t bits = nextPattern(randomState);
        const auto decoded = decodeBinary64(bits);
        expect(encodeBinary64Raw(decoded) == bits, "random raw pattern round-trips");
    }

    const auto positiveZero = decodeBinary64(UINT64_C(0x0000000000000000));
    const auto negativeZero = decodeBinary64(UINT64_C(0x8000000000000000));
    expect(positiveZero.isZero() && !positiveZero.negative, "positive zero sign is retained");
    expect(negativeZero.isZero() && negativeZero.negative, "negative zero sign is retained");

    const auto smallestSubnormal = decodeBinary64(UINT64_C(1));
    expect(smallestSubnormal.classification == Binary64Class::Finite, "subnormal is finite");
    expect(smallestSubnormal.significand == 1U, "smallest subnormal significand");
    expect(smallestSubnormal.exponent2 == -1074, "smallest subnormal exponent");

    const auto smallestNormal = decodeBinary64(UINT64_C(0x0010000000000000));
    expect(smallestNormal.significand == (UINT64_C(1) << 52U), "smallest normal significand");
    expect(smallestNormal.exponent2 == -1074, "smallest normal exponent");

    const auto one = decodeBinary64(UINT64_C(0x3ff0000000000000));
    expect(one.significand == (UINT64_C(1) << 52U), "one significand");
    expect(one.exponent2 == -52, "one exponent");

    const auto infinity = decodeBinary64(UINT64_C(0xfff0000000000000));
    expect(infinity.classification == Binary64Class::Infinity && infinity.negative, "negative infinity classification");

    const auto quietNaN = decodeBinary64(UINT64_C(0x7ff8000000000042));
    expect(quietNaN.classification == Binary64Class::NaN, "quiet NaN classification");
    expect(!quietNaN.nanSignaling, "quiet NaN metadata");
    expect(quietNaN.nanFractionBits == UINT64_C(0x8000000000042), "quiet NaN payload");

    const auto signalingNaN = decodeBinary64(UINT64_C(0xfff0000000000042));
    expect(signalingNaN.classification == Binary64Class::NaN, "signaling NaN classification");
    expect(signalingNaN.nanSignaling && signalingNaN.negative, "signaling NaN metadata");

    return failures == 0 ? 0 : 1;
}
