#pragma once

#include "FootballSimCore/BallMotion.h"
#include "FootballSimCore/IntervalArithmetic.h"

#include <cstddef>
#include <optional>

namespace footballsim::detail {

struct IntervalVector3 {
    NumericInterval x{};
    NumericInterval y{};
    NumericInterval z{};

    [[nodiscard]] bool isValid() const noexcept {
        return x.isValid() && y.isValid() && z.isValid();
    }
};

struct IntervalKinematicState {
    IntervalVector3 position{};
    IntervalVector3 velocity{};
};

[[nodiscard]] inline std::optional<IntervalVector3> pointIntervalVector(
    const Vec3& value) noexcept {
    if (!value.isFinite()) return std::nullopt;
    const auto x = makeInterval(static_cast<long double>(value.x),
                                static_cast<long double>(value.x));
    const auto y = makeInterval(static_cast<long double>(value.y),
                                static_cast<long double>(value.y));
    const auto z = makeInterval(static_cast<long double>(value.z),
                                static_cast<long double>(value.z));
    if (!x || !y || !z) return std::nullopt;
    return IntervalVector3{*x, *y, *z};
}

// Encloses a translating point (for example, either capsule endpoint)
// over every time in the supplied physical-time interval.
[[nodiscard]] inline std::optional<IntervalVector3> propagateLinearPosition(
    const IntervalVector3& initialPosition,
    const IntervalVector3& velocity,
    const NumericInterval& time) noexcept {
    if (!intervalEnvironmentSupported() || !initialPosition.isValid() ||
        !velocity.isValid() || !time.isValid() || time.lower < 0.0L) {
        return std::nullopt;
    }
    const NumericInterval* positions[] = {
        &initialPosition.x, &initialPosition.y, &initialPosition.z
    };
    const NumericInterval* velocities[] = {
        &velocity.x, &velocity.y, &velocity.z
    };
    IntervalVector3 result{};
    NumericInterval* outputs[] = {&result.x, &result.y, &result.z};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto displacement = intervalMultiply(*velocities[i], time);
        const auto translated = displacement
            ? intervalAdd(*positions[i], *displacement) : std::nullopt;
        if (!translated) return std::nullopt;
        *outputs[i] = *translated;
    }
    return result;
}

struct IntervalContactGeometry {
    IntervalVector3 normal{};
    IntervalVector3 capsuleAxisPoint{};
    IntervalVector3 capsuleSurfacePoint{};
};

// Computes conservative contact geometry only when the entire input enclosure
// stays in one capsule feature region and the separation length is proven > 0.
// An unresolved cap/body transition or zero-length normal fails closed.
[[nodiscard]] inline std::optional<IntervalContactGeometry>
encloseSphereCapsuleContactGeometry(
    const IntervalVector3& sphereCenter,
    const IntervalVector3& capsuleStart,
    const IntervalVector3& capsuleEnd,
    const NumericInterval& capsuleRadius,
    bool endpointsProvenCoincident = false) noexcept {
    if (!intervalEnvironmentSupported() || !sphereCenter.isValid() ||
        !capsuleStart.isValid() || !capsuleEnd.isValid() ||
        !capsuleRadius.isValid() || capsuleRadius.lower <= 0.0L) {
        return std::nullopt;
    }
    const NumericInterval* center[] = {
        &sphereCenter.x, &sphereCenter.y, &sphereCenter.z
    };
    const NumericInterval* start[] = {
        &capsuleStart.x, &capsuleStart.y, &capsuleStart.z
    };
    const NumericInterval* end[] = {
        &capsuleEnd.x, &capsuleEnd.y, &capsuleEnd.z
    };
    IntervalVector3 axis{}, relative{};
    NumericInterval* axisOut[] = {&axis.x, &axis.y, &axis.z};
    NumericInterval* relativeOut[] = {&relative.x, &relative.y, &relative.z};
    // Equal non-point intervals do not prove coincident endpoints: the
    // interval box permits independent endpoint values. Treat the segment as
    // degenerate only when all six endpoint coordinates are exact point values.
    const bool exactPointEnclosures =
        start[0]->lower == start[0]->upper &&
        start[1]->lower == start[1]->upper &&
        start[2]->lower == start[2]->upper &&
        end[0]->lower == end[0]->upper &&
        end[1]->lower == end[1]->upper &&
        end[2]->lower == end[2]->upper &&
        start[0]->lower == end[0]->lower &&
        start[1]->lower == end[1]->lower &&
        start[2]->lower == end[2]->lower;
    // A caller may provide an independent proof that both endpoints share
    // the same underlying trajectory (for example, an exactly degenerate
    // input capsule translated by one common velocity). Equal non-point
    // interval boxes alone are never sufficient for this opt-in.
    const bool pointCapsule = exactPointEnclosures || endpointsProvenCoincident;
    std::optional<NumericInterval> segmentSquared = makeInterval(0.0L, 0.0L);
    for (std::size_t i = 0; i < 3; ++i) {
        const auto d = pointCapsule
            ? makeInterval(0.0L, 0.0L)
            : intervalSubtract(*end[i], *start[i]);
        const bool sameExactCoordinate =
            center[i]->lower == center[i]->upper &&
            start[i]->lower == start[i]->upper &&
            center[i]->lower == start[i]->lower;
        const auto r = sameExactCoordinate
            ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
            : intervalSubtract(*center[i], *start[i]);
        if (!d || !r) return std::nullopt;
        *axisOut[i] = *d;
        *relativeOut[i] = *r;
        const auto componentSquared = intervalMultiply(*d, *d);
        segmentSquared = componentSquared && segmentSquared
            ? intervalAdd(*segmentSquared, *componentSquared) : std::nullopt;
        if (!segmentSquared) return std::nullopt;
    }

    NumericInterval projection{0.0L, 0.0L};
    if (!pointCapsule && segmentSquared->upper > 0.0L) {
        if (segmentSquared->lower <= 0.0L) return std::nullopt;
        std::optional<NumericInterval> numerator = makeInterval(0.0L, 0.0L);
        const NumericInterval* rel[] = {&relative.x, &relative.y, &relative.z};
        const NumericInterval* seg[] = {&axis.x, &axis.y, &axis.z};
        for (std::size_t i = 0; i < 3; ++i) {
            const auto product = intervalMultiply(*rel[i], *seg[i]);
            numerator = product && numerator
                ? intervalAdd(*numerator, *product) : std::nullopt;
            if (!numerator) return std::nullopt;
        }
        const auto raw = intervalDivide(*numerator, *segmentSquared);
        if (!raw) return std::nullopt;
        if (raw->upper <= 0.0L) projection = {0.0L, 0.0L};
        else if (raw->lower >= 1.0L) projection = {1.0L, 1.0L};
        else if (raw->lower >= 0.0L && raw->upper <= 1.0L)
            projection = *raw;
        else return std::nullopt;
    }

    // Preserve exact geometry for point-valued axis-aligned capsules. If the
    // complete projected center lies strictly inside the segment, its residual
    // along the segment axis is mathematically zero; the two perpendicular
    // residuals are exactly center-start. This avoids manufacturing a tiny
    // nonzero interval from subtracting two correlated interval expressions.
    std::size_t axisAlignedAxis = 3U;
    bool pointEndpoints = true;
    int differingAxes = 0;
    for (std::size_t i = 0; i < 3; ++i) {
        pointEndpoints = pointEndpoints &&
            start[i]->lower == start[i]->upper &&
            end[i]->lower == end[i]->upper;
        if (start[i]->lower != end[i]->lower) {
            axisAlignedAxis = i;
            ++differingAxes;
        }
    }
    if (!pointEndpoints || differingAxes != 1) axisAlignedAxis = 3U;
    const bool axisAlignedBodyProjection = axisAlignedAxis < 3U &&
        projection.lower > 0.0L && projection.upper < 1.0L;

    IntervalContactGeometry result{};
    const NumericInterval* rel[] = {&relative.x, &relative.y, &relative.z};
    const NumericInterval* seg[] = {&axis.x, &axis.y, &axis.z};
    NumericInterval* normal[] = {&result.normal.x, &result.normal.y, &result.normal.z};
    NumericInterval* axisPoint[] = {
        &result.capsuleAxisPoint.x, &result.capsuleAxisPoint.y,
        &result.capsuleAxisPoint.z};
    NumericInterval* surface[] = {
        &result.capsuleSurfacePoint.x, &result.capsuleSurfacePoint.y,
        &result.capsuleSurfacePoint.z};
    std::optional<NumericInterval> distanceSquared = makeInterval(0.0L, 0.0L);
    IntervalVector3 residual{};
    NumericInterval* residualOut[] = {&residual.x, &residual.y, &residual.z};
    for (std::size_t i = 0; i < 3; ++i) {
        const auto along = intervalMultiply(*seg[i], projection);
        auto axisCoordinate = along
            ? intervalAdd(*start[i], *along) : std::nullopt;
        auto separation = along
            ? intervalSubtract(*rel[i], *along) : std::nullopt;
        if (axisAlignedBodyProjection) {
            if (i == axisAlignedAxis) {
                axisCoordinate = *center[i];
                separation = NumericInterval{0.0L, 0.0L};
            } else {
                axisCoordinate = *start[i];
                separation = *rel[i];
            }
        }
        const bool exactZeroSeparation = separation &&
            separation->lower == 0.0L && separation->upper == 0.0L;
        const auto squared = exactZeroSeparation
            ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
            : (separation
                ? intervalMultiply(*separation, *separation) : std::nullopt);
        if (squared && distanceSquared) {
            const bool exactZeroSum = distanceSquared->lower == 0.0L &&
                                      distanceSquared->upper == 0.0L;
            if (exactZeroSeparation) {
                // Adding a proven zero component does not change the sum.
            } else if (exactZeroSum) {
                distanceSquared = *squared;
            } else {
                distanceSquared = intervalAdd(*distanceSquared, *squared);
            }
        } else {
            distanceSquared = std::nullopt;
        }
        if (!axisCoordinate || !separation || !distanceSquared) return std::nullopt;
        *axisPoint[i] = *axisCoordinate;
        *residualOut[i] = *separation;
    }
    const auto distance = intervalSqrt(*distanceSquared);
    if (!distance || distance->lower <= 0.0L) return std::nullopt;
    const NumericInterval* residuals[] = {
        &residual.x, &residual.y, &residual.z};
    int soleResidualAxis = -1;
    int soleResidualSign = 0;
    bool axisAlignedResidual = true;
    for (std::size_t i = 0; i < 3; ++i) {
        if (residuals[i]->lower == 0.0L && residuals[i]->upper == 0.0L)
            continue;
        if (residuals[i]->lower > 0.0L || residuals[i]->upper < 0.0L) {
            if (soleResidualAxis != -1) {
                axisAlignedResidual = false;
                break;
            }
            soleResidualAxis = static_cast<int>(i);
            soleResidualSign = residuals[i]->lower > 0.0L ? 1 : -1;
        } else {
            axisAlignedResidual = false;
            break;
        }
    }
    axisAlignedResidual = axisAlignedResidual && soleResidualAxis >= 0;
    for (std::size_t i = 0; i < 3; ++i) {
        const auto unit = axisAlignedResidual
            ? std::optional<NumericInterval>{i == static_cast<std::size_t>(soleResidualAxis)
                ? NumericInterval{static_cast<long double>(soleResidualSign),
                                  static_cast<long double>(soleResidualSign)}
                : NumericInterval{0.0L, 0.0L}}
            : intervalDivide(*residuals[i], *distance);
        const auto offset = unit
            ? intervalMultiply(*unit, capsuleRadius) : std::nullopt;
        const auto point = offset
            ? intervalAdd(*axisPoint[i], *offset) : std::nullopt;
        if (!unit || !point) return std::nullopt;
        // A normalized vector component is mathematically in [-1, 1].
        // Intersecting with that invariant tightens dependency-inflated bounds
        // without excluding any valid contact normal.
        const NumericInterval boundedUnit{
            std::max(-1.0L, unit->lower), std::min(1.0L, unit->upper)};
        if (!boundedUnit.isValid()) return std::nullopt;
        *normal[i] = boundedUnit;
        *surface[i] = *point;
    }
    return result;
}

// Conservative magnitude bounds for the physical-time uncertainty around a
// TOI midpoint. The inputs are interval enclosures, and halfWidth must be
// non-negative. Returned bounds are non-negative and outward-rounded.
struct PhysicalToiErrorBounds {
    NumericInterval positionMagnitude{};
    NumericInterval velocityMagnitude{};
};

[[nodiscard]] inline std::optional<NumericInterval> intervalSquaredMagnitude(
    const IntervalVector3& value) noexcept {
    if (!intervalEnvironmentSupported() || !value.isValid()) return std::nullopt;
    const NumericInterval* components[] = {&value.x, &value.y, &value.z};
    std::optional<NumericInterval> sum = makeInterval(0.0L, 0.0L);
    for (const auto* component : components) {
        const long double lower = component->containsZero()
            ? 0.0L
            : std::min(component->lower * component->lower,
                       component->upper * component->upper);
        const long double upper = std::max(component->lower * component->lower,
                                           component->upper * component->upper);
        if (!std::isfinite(lower) || !std::isfinite(upper)) return std::nullopt;
        const auto squared = makeInterval(
            std::max(0.0L, roundDown(lower)), roundUp(upper));
        sum = squared && sum ? intervalAdd(*sum, *squared) : std::nullopt;
        if (!sum) return std::nullopt;
    }
    // Outward addition may move the lower endpoint slightly below zero.
    return makeInterval(std::max(0.0L, sum->lower), sum->upper);
}

[[nodiscard]] inline std::optional<NumericInterval> intervalVectorNorm(
    const IntervalVector3& value) noexcept {
    const auto squared = intervalSquaredMagnitude(value);
    return squared ? intervalSqrt(*squared) : std::nullopt;
}

[[nodiscard]] inline std::optional<PhysicalToiErrorBounds>
enclosePhysicalToiErrorBounds(
    const IntervalVector3& velocityAtMidpoint,
    const IntervalVector3& acceleration,
    const NumericInterval& halfWidth) noexcept {
    if (!intervalEnvironmentSupported() || !velocityAtMidpoint.isValid() ||
        !acceleration.isValid() || !halfWidth.isValid() ||
        halfWidth.lower < 0.0L) {
        return std::nullopt;
    }
    const auto speed = intervalVectorNorm(velocityAtMidpoint);
    const auto accelerationMagnitude = intervalVectorNorm(acceleration);
    const auto halfSquared = intervalMultiply(halfWidth, halfWidth);
    const auto half = makeInterval(0.5L, 0.5L);
    const auto halfTimeSquared = halfSquared && half
        ? intervalMultiply(*half, *halfSquared) : std::nullopt;
    const auto linearPosition = speed
        ? intervalMultiply(*speed, halfWidth) : std::nullopt;
    const auto quadraticPosition = accelerationMagnitude && halfTimeSquared
        ? intervalMultiply(*accelerationMagnitude, *halfTimeSquared)
        : std::nullopt;
    const auto position = linearPosition && quadraticPosition
        ? intervalAdd(*linearPosition, *quadraticPosition) : std::nullopt;
    const auto velocity = accelerationMagnitude
        ? intervalMultiply(*accelerationMagnitude, halfWidth) : std::nullopt;
    if (!position || !velocity) return std::nullopt;
    return PhysicalToiErrorBounds{
        NumericInterval{0.0L, position->upper},
        NumericInterval{0.0L, velocity->upper}
    };
}


struct IntervalPlaneContactGeometry {
    IntervalVector3 normal{};
    IntervalVector3 planePoint{};
};

// Encloses the unit plane normal and orthogonal projection of every center
// represented by centerBounds onto dot(planeNormal, x) = planeOffset.
// A non-positive norm or unsupported interval operation fails closed.
[[nodiscard]] inline std::optional<IntervalPlaneContactGeometry>
encloseSpherePlaneContactGeometry(
    const IntervalVector3& centerBounds,
    const Vec3& planeNormal,
    double planeOffset) noexcept {
    if (!intervalEnvironmentSupported() || !centerBounds.isValid() ||
        !planeNormal.isFinite() || !std::isfinite(planeOffset)) return std::nullopt;
    const auto n = pointIntervalVector(planeNormal);
    const auto offset = makeInterval(static_cast<long double>(planeOffset),
                                     static_cast<long double>(planeOffset));
    if (!n || !offset) return std::nullopt;
    const auto nx2 = intervalMultiply(n->x, n->x);
    const auto ny2 = intervalMultiply(n->y, n->y);
    const auto nz2 = intervalMultiply(n->z, n->z);
    const auto xy = nx2 && ny2 ? intervalAdd(*nx2, *ny2) : std::nullopt;
    const auto norm2 = xy && nz2 ? intervalAdd(*xy, *nz2) : std::nullopt;
    const auto norm = norm2 ? intervalSqrt(*norm2) : std::nullopt;
    if (!norm || norm->lower <= 0.0L) return std::nullopt;
    const auto unitX = intervalDivide(n->x, *norm);
    const auto unitY = intervalDivide(n->y, *norm);
    const auto unitZ = intervalDivide(n->z, *norm);
    if (!unitX || !unitY || !unitZ) return std::nullopt;
    IntervalPlaneContactGeometry result{};
    result.normal = {*unitX, *unitY, *unitZ};
    const auto x = intervalMultiply(n->x, centerBounds.x);
    const auto y = intervalMultiply(n->y, centerBounds.y);
    const auto z = intervalMultiply(n->z, centerBounds.z);
    const auto xyDot = x && y ? intervalAdd(*x, *y) : std::nullopt;
    const auto dot = xyDot && z ? intervalAdd(*xyDot, *z) : std::nullopt;
    const auto signedNumerator = dot ? intervalSubtract(*dot, *offset) : std::nullopt;
    const auto scale = signedNumerator && norm2
        ? intervalDivide(*signedNumerator, *norm2) : std::nullopt;
    const auto dx = scale ? intervalMultiply(n->x, *scale) : std::nullopt;
    const auto dy = scale ? intervalMultiply(n->y, *scale) : std::nullopt;
    const auto dz = scale ? intervalMultiply(n->z, *scale) : std::nullopt;
    const auto px = dx ? intervalSubtract(centerBounds.x, *dx) : std::nullopt;
    const auto py = dy ? intervalSubtract(centerBounds.y, *dy) : std::nullopt;
    const auto pz = dz ? intervalSubtract(centerBounds.z, *dz) : std::nullopt;
    if (!px || !py || !pz) return std::nullopt;
    result.planePoint = {*px, *py, *pz};
    return result;
}

// Forward declaration: impact-state enclosure uses the propagation primitive below.
[[nodiscard]] inline std::optional<IntervalKinematicState>
propagateConstantAcceleration(
    const IntervalVector3& initialPosition,
    const IntervalVector3& initialVelocity,
    const IntervalVector3& acceleration,
    const NumericInterval& time) noexcept;

// Converts a certified normalized TOI bracket into physical time and encloses
// the complete impact position/velocity state. Fractions are relative to the
// current step duration. This helper does not choose a representative TOI.
[[nodiscard]] inline std::optional<IntervalKinematicState>
encloseImpactStateFromToiBracket(
    const Vec3& initialPosition,
    const Vec3& initialVelocity,
    const Vec3& acceleration,
    double durationSeconds,
    long double toiLowerFraction,
    long double toiUpperFraction) noexcept {
    if (!initialPosition.isFinite() || !initialVelocity.isFinite() ||
        !acceleration.isFinite() || !std::isfinite(durationSeconds) ||
        durationSeconds < 0.0 || !std::isfinite(toiLowerFraction) ||
        !std::isfinite(toiUpperFraction) || toiLowerFraction < 0.0L ||
        toiUpperFraction > 1.0L || toiLowerFraction > toiUpperFraction) {
        return std::nullopt;
    }
    const auto position = pointIntervalVector(initialPosition);
    const auto velocity = pointIntervalVector(initialVelocity);
    const auto accel = pointIntervalVector(acceleration);
    const auto duration = makeInterval(static_cast<long double>(durationSeconds),
                                       static_cast<long double>(durationSeconds));
    const auto fraction = makeInterval(toiLowerFraction, toiUpperFraction);
    const auto physicalTime = duration && fraction
        ? intervalMultiply(*duration, *fraction) : std::nullopt;
    if (!position || !velocity || !accel || !physicalTime) return std::nullopt;
    return propagateConstantAcceleration(*position, *velocity, *accel, *physicalTime);
}

// Encloses constant-acceleration position and velocity for every physical
// time in [time.lower, time.upper]. Time must be finite and non-negative.
// Any unsupported arithmetic or overflow returns nullopt (fail closed).
[[nodiscard]] inline std::optional<IntervalKinematicState>
propagateConstantAcceleration(
    const IntervalVector3& initialPosition,
    const IntervalVector3& initialVelocity,
    const IntervalVector3& acceleration,
    const NumericInterval& time) noexcept {
    if (!intervalEnvironmentSupported() ||
        !initialPosition.isValid() || !initialVelocity.isValid() ||
        !acceleration.isValid() || !time.isValid() || time.lower < 0.0L) {
        return std::nullopt;
    }

    const auto timeSquared = intervalMultiply(time, time);
    const auto half = makeInterval(0.5L, 0.5L);
    const auto halfTimeSquared = timeSquared && half
        ? intervalMultiply(*half, *timeSquared) : std::nullopt;
    if (!timeSquared || !halfTimeSquared) return std::nullopt;

    const NumericInterval* positions[] = {
        &initialPosition.x, &initialPosition.y, &initialPosition.z
    };
    const NumericInterval* velocities[] = {
        &initialVelocity.x, &initialVelocity.y, &initialVelocity.z
    };
    const NumericInterval* accelerations[] = {
        &acceleration.x, &acceleration.y, &acceleration.z
    };
    NumericInterval* outputPositions[] = {
        nullptr, nullptr, nullptr
    };
    NumericInterval* outputVelocities[] = {
        nullptr, nullptr, nullptr
    };

    IntervalKinematicState result{};
    outputPositions[0] = &result.position.x;
    outputPositions[1] = &result.position.y;
    outputPositions[2] = &result.position.z;
    outputVelocities[0] = &result.velocity.x;
    outputVelocities[1] = &result.velocity.y;
    outputVelocities[2] = &result.velocity.z;

    for (std::size_t i = 0; i < 3; ++i) {
        const bool exactZeroVelocity =
            velocities[i]->lower == 0.0L &&
            velocities[i]->upper == 0.0L;
        const auto velocityTime = exactZeroVelocity
            ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
            : intervalMultiply(*velocities[i], time);
        const bool exactZeroAcceleration =
            accelerations[i]->lower == 0.0L &&
            accelerations[i]->upper == 0.0L;
        const auto accelerationTimeSquared = exactZeroAcceleration
            ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
            : intervalMultiply(*accelerations[i], *halfTimeSquared);
        const auto positionWithVelocity = exactZeroVelocity
            ? std::optional<NumericInterval>{*positions[i]}
            : (velocityTime
                ? intervalAdd(*positions[i], *velocityTime) : std::nullopt);
        const auto position = positionWithVelocity && accelerationTimeSquared
            ? (exactZeroAcceleration
                ? positionWithVelocity
                : intervalAdd(*positionWithVelocity, *accelerationTimeSquared))
            : std::nullopt;
        const auto accelerationTime = exactZeroAcceleration
            ? std::optional<NumericInterval>{NumericInterval{0.0L, 0.0L}}
            : intervalMultiply(*accelerations[i], time);
        const auto velocity = exactZeroAcceleration
            ? std::optional<NumericInterval>{*velocities[i]}
            : (accelerationTime
                ? intervalAdd(*velocities[i], *accelerationTime) : std::nullopt);
        if (!position || !velocity) return std::nullopt;
        *outputPositions[i] = *position;
        *outputVelocities[i] = *velocity;
    }

    return result;
}

}  // namespace footballsim::detail
