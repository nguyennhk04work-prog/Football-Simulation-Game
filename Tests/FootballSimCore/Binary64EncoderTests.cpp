#include "FootballSimCore/Binary64Encoder.h"

#include <cstdint>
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

    const auto half = encodeBinary64({1, -1, false});
    expect(half.hasValue() && half.value.bits == UINT64_C(0x3fe0000000000000),
           "negative unbiased exponent converts to biased exponent safely");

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

    const auto negativeTinyDown = encodeBinary64({-1, -1075, false}, RoundingMode::TowardNegative);
    expect(negativeTinyDown.value.bits == UINT64_C(0x8000000000000001),
           "negative tiny toward negative produces negative minimum subnormal");
    const auto negativeTinyUp = encodeBinary64({-1, -1075, false}, RoundingMode::TowardPositive);
    expect(negativeTinyUp.value.bits == UINT64_C(0x8000000000000000),
           "negative tiny toward positive produces negative zero");

    const auto minimumNormal = encodeBinary64({1, -1022, false});
    expect(minimumNormal.value.bits == UINT64_C(0x0010000000000000), "minimum normal encodes");
    const auto normalBoundaryTie = encodeBinary64({(BigInt(1) << 53U) - 1, -1075, false});
    expect(normalBoundaryTie.value.bits == UINT64_C(0x0010000000000000),
           "subnormal midpoint rounds to minimum normal");
    expect(hasStatus(normalBoundaryTie.value.status, IEEEStatus::Inexact),
           "normal-boundary midpoint is inexact");
    expect(!hasStatus(normalBoundaryTie.value.status, IEEEStatus::Underflow),
           "after-rounding tininess does not flag rounded minimum normal");

    const auto maxFinite = encodeBinary64({(BigInt(1) << 53U) - 1, 971, false});
    expect(maxFinite.value.bits == UINT64_C(0x7fefffffffffffff), "maximum finite encodes");

    const BigInt maxFiniteInteger = ((BigInt(1) << 53U) - 1) << 971U;
    const auto justAboveMaxNearest = encodeBinary64({maxFiniteInteger + 1, 0, false});
    expect(justAboveMaxNearest.value.bits == UINT64_C(0x7fefffffffffffff),
           "nearest rounds just-above-max-finite down when below overflow midpoint");
    expect(hasStatus(justAboveMaxNearest.value.status, IEEEStatus::Inexact),
           "just-above-max-finite is inexact");
    expect(!hasStatus(justAboveMaxNearest.value.status, IEEEStatus::Overflow),
           "nearest below overflow midpoint does not overflow");

    const auto justAboveMaxZero = encodeBinary64({maxFiniteInteger + 1, 0, false},
                                                  RoundingMode::TowardZero);
    expect(justAboveMaxZero.value.bits == UINT64_C(0x7fefffffffffffff),
           "toward zero rounds just-above-max-finite to max finite");
    expect(!hasStatus(justAboveMaxZero.value.status, IEEEStatus::Overflow),
           "toward zero below next exponent boundary does not overflow");

    const auto justAboveMaxPositiveUp = encodeBinary64(
        {maxFiniteInteger + 1, 0, false}, RoundingMode::TowardPositive);
    expect(justAboveMaxPositiveUp.value.bits == UINT64_C(0x7ff0000000000000),
           "positive toward positive above maximum finite rounds to infinity");
    expect(hasStatus(justAboveMaxPositiveUp.value.status, IEEEStatus::Overflow) &&
               hasStatus(justAboveMaxPositiveUp.value.status, IEEEStatus::Inexact),
           "positive outward rounding above maximum finite raises overflow and inexact");

    const auto justAboveMaxNegativeDown = encodeBinary64(
        {-(maxFiniteInteger + 1), 0, false}, RoundingMode::TowardNegative);
    expect(justAboveMaxNegativeDown.value.bits == UINT64_C(0xfff0000000000000),
           "negative toward negative above maximum finite rounds to negative infinity");
    expect(hasStatus(justAboveMaxNegativeDown.value.status, IEEEStatus::Overflow) &&
               hasStatus(justAboveMaxNegativeDown.value.status, IEEEStatus::Inexact),
           "negative outward rounding above maximum finite raises overflow and inexact");

    const auto justAboveMaxNegativeUp = encodeBinary64(
        {-(maxFiniteInteger + 1), 0, false}, RoundingMode::TowardPositive);
    expect(justAboveMaxNegativeUp.value.bits == UINT64_C(0xffefffffffffffff),
           "negative toward positive above maximum finite rounds inward to negative maximum finite");
    expect(!hasStatus(justAboveMaxNegativeUp.value.status, IEEEStatus::Overflow),
           "negative inward rounding below next exponent boundary does not overflow");

    const auto justAboveMaxPositiveDown = encodeBinary64(
        {maxFiniteInteger + 1, 0, false}, RoundingMode::TowardNegative);
    expect(justAboveMaxPositiveDown.value.bits == UINT64_C(0x7fefffffffffffff),
           "positive toward negative above maximum finite rounds inward to maximum finite");
    expect(!hasStatus(justAboveMaxPositiveDown.value.status, IEEEStatus::Overflow),
           "positive inward rounding below next exponent boundary does not overflow");

    const auto overflowMidpoint = encodeBinary64({(BigInt(1) << 54U) - 1, 970, false});
    expect(overflowMidpoint.value.bits == UINT64_C(0x7ff0000000000000),
           "overflow midpoint ties to infinity");
    expect(hasStatus(overflowMidpoint.value.status, IEEEStatus::Overflow),
           "overflow midpoint raises overflow");

    const auto overflowNearest = encodeBinary64({1, 1024, false});
    expect(overflowNearest.value.bits == UINT64_C(0x7ff0000000000000), "nearest overflow becomes infinity");
    expect(hasStatus(overflowNearest.value.status, IEEEStatus::Overflow), "overflow flag set");

    const auto overflowZero = encodeBinary64({1, 1024, false}, RoundingMode::TowardZero);
    expect(overflowZero.value.bits == UINT64_C(0x7fefffffffffffff), "toward zero overflow saturates finite");
    const auto negativeOverflowUp = encodeBinary64({-1, 1024, false}, RoundingMode::TowardPositive);
    expect(negativeOverflowUp.value.bits == UINT64_C(0xffefffffffffffff),
           "negative overflow toward positive saturates negative finite");
    const auto negativeOverflowDown = encodeBinary64({-1, 1024, false}, RoundingMode::TowardNegative);
    expect(negativeOverflowDown.value.bits == UINT64_C(0xfff0000000000000),
           "negative overflow toward negative becomes negative infinity");

    const auto exactSubnormal = encodeBinary64({4, -1075, false});
    expect(exactSubnormal.value.bits == UINT64_C(2), "exact subnormal quantization");
    expect(!hasStatus(exactSubnormal.value.status, IEEEStatus::Underflow), "exact subnormal does not underflow");


    // Deterministic raw-bit round-trip: decode every sampled finite value to an
    // exact dyadic and encode it again without host floating-point arithmetic.
    std::uint64_t state = UINT64_C(0x9e3779b97f4a7c15);
    std::size_t roundTripCount = 0U;
    for (std::size_t i = 0U; i < 100000U; ++i) {
        state ^= state >> 12U;
        state ^= state << 25U;
        state ^= state >> 27U;
        const std::uint64_t raw = state * UINT64_C(0x2545f4914f6cdd1d);
        const auto decoded = decodeBinary64(raw);
        if (decoded.classification != Binary64Class::Finite) {
            continue;
        }
        BigInt significand = decoded.significand;
        if (decoded.negative) {
            significand = -significand;
        }
        const ExactDyadic exact{significand, decoded.exponent2,
                                decoded.significand == 0U && decoded.negative};
        const auto encoded = encodeBinary64(exact);
        expect(encoded.hasValue(), "sampled finite raw pattern encodes");
        if (encoded.hasValue()) {
            expect(encoded.value.bits == raw, "sampled finite raw pattern round-trips exactly");
        }
        ++roundTripCount;
    }
    expect(roundTripCount > 99000U, "round-trip corpus covers broad finite binary64 space");

    ResourceLimits normalShiftLimit{};
    normalShiftLimit.maxMaterializedShiftBits = 51U;
    const auto normalLeftShiftLimited = encodeBinary64(
        {1, 0, false}, RoundingMode::NearestTiesToEven, normalShiftLimit);
    expect(normalLeftShiftLimited.error == NumericalError::ResourceLimitExceeded,
           "normal-path left shift obeys materialized shift limit");

    ResourceLimits subnormalShiftLimit{};
    subnormalShiftLimit.maxMaterializedShiftBits = 0U;
    const auto subnormalLeftShiftLimited = encodeBinary64(
        {1, -1073, false}, RoundingMode::NearestTiesToEven, subnormalShiftLimit);
    expect(subnormalLeftShiftLimited.error == NumericalError::ResourceLimitExceeded,
           "subnormal-path left shift obeys materialized shift limit");

    ResourceLimits tightLimits{};
    tightLimits.maxSignificandBits = 2U;
    const auto resourceLimited = encodeBinary64({8, 0, false}, RoundingMode::NearestTiesToEven, tightLimits);
    expect(resourceLimited.error == NumericalError::ResourceLimitExceeded,
           "encoder rejects significands beyond configured resource limit");

    const auto invalidMode = encodeBinary64(
        {1, 0, false}, static_cast<RoundingMode>(UINT8_C(255)));
    expect(invalidMode.error == NumericalError::InvalidArgument,
           "encoder rejects invalid rounding-mode enum values");

    ResourceLimits exponentLimit{};
    exponentLimit.maxExponentBits = 10U;
    const auto oversizedExponent = encodeBinary64(
        {1, BigInt(1) << 10U, false}, RoundingMode::NearestTiesToEven, exponentLimit);
    expect(oversizedExponent.error == NumericalError::ResourceLimitExceeded,
           "encoder rejects exponent beyond configured resource cap");
    const auto zeroIgnoresExponent = encodeBinary64(
        {0, BigInt(1) << 10000U, true}, RoundingMode::NearestTiesToEven, exponentLimit);
    expect(zeroIgnoresExponent.hasValue() &&
               zeroIgnoresExponent.value.bits == UINT64_C(0x8000000000000000),
           "zero encoding ignores noncanonical exponent and preserves negative zero");

    ResourceLimits intermediateExponentLimit{};
    intermediateExponentLimit.maxExponentBits = 3U;
    const auto oversizedUnbiasedExponent = encodeBinary64(
        {2, 7, false}, RoundingMode::NearestTiesToEven, intermediateExponentLimit);
    expect(oversizedUnbiasedExponent.error == NumericalError::ResourceLimitExceeded,
           "encoder rejects unbiased exponent growth beyond configured exponent cap");
    const auto roundedExponentGrowth = encodeBinary64(
        {(BigInt(1) << 54U) - 1, 970, false},
        RoundingMode::NearestTiesToEven, intermediateExponentLimit);
    expect(roundedExponentGrowth.error == NumericalError::ResourceLimitExceeded,
           "encoder rejects exponent growth caused by rounding carry");

    return failures == 0 ? 0 : 1;
}
