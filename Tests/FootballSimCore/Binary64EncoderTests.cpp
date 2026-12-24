#include "FootballSimCore/Binary64Encoder.h"

#include <iostream>
#include <string_view>

using namespace footballsim::numerics;

namespace {
int failures = 0;
void expect(const bool condition, const std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}
}

int main() {
    const auto one = encodeBinary64({1, 0, false});
    expect(one.hasValue() && one.value.bits == UINT64_C(0x3ff0000000000000), "one encodes exactly");

    const auto negativeZero = encodeBinary64({0, 0, true});
    expect(negativeZero.value.bits == UINT64_C(0x8000000000000000), "negative zero encodes");

    const auto halfUlpTieEven = encodeBinary64({(BigInt(1) << 53U) + 1, -53, false});
    expect(halfUlpTieEven.value.bits == UINT64_C(0x3ff0000000000000), "ties-to-even rounds down to even");

    const auto halfUlpTieUp = encodeBinary64({(BigInt(1) << 53U) + 3, -53, false});
    expect(halfUlpTieUp.value.bits == UINT64_C(0x3ff0000000000002), "ties-to-even rounds up to even");

    const auto towardPositive = encodeBinary64({(BigInt(1) << 53U) + 1, -53, false},
                                                 RoundingMode::TowardPositive);
    expect(towardPositive.value.bits == UINT64_C(0x3ff0000000000001), "positive directed rounding increments");

    const auto towardNegative = encodeBinary64({-((BigInt(1) << 53U) + 1), -53, false},
                                                 RoundingMode::TowardNegative);
    expect(towardNegative.value.bits == UINT64_C(0xbff0000000000001), "negative directed rounding increments magnitude");

    const auto smallestSubnormal = encodeBinary64({1, -1074, false});
    expect(smallestSubnormal.value.bits == UINT64_C(1), "smallest subnormal encodes");

    const auto halfSmallestSubnormal = encodeBinary64({1, -1075, false});
    expect(halfSmallestSubnormal.value.bits == 0U, "half smallest subnormal ties to zero");
    expect(hasStatus(halfSmallestSubnormal.value.status, IEEEStatus::Underflow), "tiny inexact sets underflow");
    expect(hasStatus(halfSmallestSubnormal.value.status, IEEEStatus::Inexact), "tiny inexact sets inexact");

    const auto maxFinite = encodeBinary64({(BigInt(1) << 53U) - 1, 971, false});
    expect(maxFinite.value.bits == UINT64_C(0x7fefffffffffffff), "maximum finite encodes");

    const auto overflowNearest = encodeBinary64({1, 1024, false});
    expect(overflowNearest.value.bits == UINT64_C(0x7ff0000000000000), "nearest overflow becomes infinity");
    expect(hasStatus(overflowNearest.value.status, IEEEStatus::Overflow), "overflow flag set");

    const auto overflowZero = encodeBinary64({1, 1024, false}, RoundingMode::TowardZero);
    expect(overflowZero.value.bits == UINT64_C(0x7fefffffffffffff), "toward zero overflow saturates finite");

    const auto exactSubnormal = encodeBinary64({3, -1075, false});
    expect(exactSubnormal.value.bits == UINT64_C(2), "subnormal exact quantization");
    expect(!hasStatus(exactSubnormal.value.status, IEEEStatus::Underflow), "exact subnormal does not underflow");

    return failures == 0 ? 0 : 1;
}
