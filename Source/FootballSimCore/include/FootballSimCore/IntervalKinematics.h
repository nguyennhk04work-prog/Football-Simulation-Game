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
        const auto velocityTime = intervalMultiply(*velocities[i], time);
        const auto accelerationTimeSquared =
            intervalMultiply(*accelerations[i], *halfTimeSquared);
        const auto positionWithVelocity = velocityTime
            ? intervalAdd(*positions[i], *velocityTime) : std::nullopt;
        const auto position = positionWithVelocity && accelerationTimeSquared
            ? intervalAdd(*positionWithVelocity, *accelerationTimeSquared)
            : std::nullopt;
        const auto accelerationTime = intervalMultiply(*accelerations[i], time);
        const auto velocity = accelerationTime
            ? intervalAdd(*velocities[i], *accelerationTime) : std::nullopt;
        if (!position || !velocity) return std::nullopt;
        *outputPositions[i] = *position;
        *outputVelocities[i] = *velocity;
    }

    return result;
}

}  // namespace footballsim::detail
