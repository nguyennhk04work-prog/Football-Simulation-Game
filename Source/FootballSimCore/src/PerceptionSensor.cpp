#include "FootballSimCore/PerceptionSensor.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

constexpr double twoPi = 6.28318530717958647692;

[[nodiscard]] bool finite(double value) noexcept {
    return std::isfinite(value);
}

[[nodiscard]] double dot(Vec2 a, Vec2 b) noexcept {
    return a.x * b.x + a.y * b.y;
}

[[nodiscard]] bool segmentIntersectsCircle(
    Vec2 start, Vec2 end, const PerceptionOccluder& occluder
) noexcept {
    const Vec2 segment{end.x - start.x, end.y - start.y};
    const double lengthSquared = dot(segment, segment);
    if (lengthSquared == 0.0) {
        const Vec2 delta{occluder.center.x - start.x, occluder.center.y - start.y};
        return dot(delta, delta) <= occluder.radius * occluder.radius;
    }
    const Vec2 offset{occluder.center.x - start.x, occluder.center.y - start.y};
    const double t = std::clamp(dot(offset, segment) / lengthSquared, 0.0, 1.0);
    const Vec2 closest{start.x + segment.x * t, start.y + segment.y * t};
    const Vec2 delta{occluder.center.x - closest.x, occluder.center.y - closest.y};
    return dot(delta, delta) <= occluder.radius * occluder.radius;
}

[[nodiscard]] bool isOccluded(
    Vec2 observer, Vec2 target, const std::vector<PerceptionOccluder>& occluders
) noexcept {
    for (const auto& occluder : occluders) {
        if (segmentIntersectsCircle(observer, target, occluder)) {
            const Vec2 toOccluder{occluder.center.x - observer.x, occluder.center.y - observer.y};
            const Vec2 toTarget{target.x - observer.x, target.y - observer.y};
            if (dot(toOccluder, toTarget) > 0.0 &&
                dot(toOccluder, toOccluder) < dot(toTarget, toTarget)) {
                return true;
            }
        }
    }
    return false;
}

}  // namespace

PerceptionSensor::PerceptionSensor(PerceptionSensorConfig config)
    : config_(config) {
    if (!finite(config_.maxRange) || config_.maxRange <= 0.0) {
        throw std::invalid_argument("maxRange must be finite and positive");
    }
    if (!finite(config_.fieldOfViewRadians) ||
        config_.fieldOfViewRadians <= 0.0 ||
        config_.fieldOfViewRadians > twoPi) {
        throw std::invalid_argument("fieldOfViewRadians must be within (0, 2*pi]");
    }
}

std::vector<EntityObservation> PerceptionSensor::observe(
    const PerceptionObserver& observer,
    const std::vector<PerceptionTarget>& targets,
    const std::vector<PerceptionOccluder>& occluders,
    double observedAtSeconds
) const {
    if (!observer.position.isFinite() || !finite(observer.headingRadians) ||
        !finite(observedAtSeconds) || observedAtSeconds < 0.0) {
        throw std::invalid_argument("observer and observation time must be finite and valid");
    }

    const Vec2 forward{std::cos(observer.headingRadians), std::sin(observer.headingRadians)};
    const double halfFov = config_.fieldOfViewRadians * 0.5;
    const double minimumForwardDot = std::cos(halfFov);
    const double rangeSquared = config_.maxRange * config_.maxRange;

    for (const auto& occluder : occluders) {
        if (!occluder.center.isFinite() || !finite(occluder.radius) || occluder.radius < 0.0) {
            throw std::invalid_argument("occluder geometry must be finite with non-negative radius");
        }
    }

    std::vector<EntityObservation> observations;
    observations.reserve(targets.size());
    for (const auto& target : targets) {
        if (target.entityId == observer.entityId) {
            continue;
        }
        if (!target.position.isFinite() || !target.velocity.isFinite() ||
            !finite(target.radius) || target.radius < 0.0) {
            throw std::invalid_argument("target geometry and velocity must be finite and valid");
        }

        const Vec2 offset{target.position.x - observer.position.x,
                          target.position.y - observer.position.y};
        const double distanceSquared = dot(offset, offset);
        if (distanceSquared > rangeSquared) {
            continue;
        }
        if (distanceSquared > 0.0 && config_.fieldOfViewRadians < twoPi) {
            const double inverseDistance = 1.0 / std::sqrt(distanceSquared);
            const double forwardDot = dot(forward, offset) * inverseDistance;
            if (forwardDot < minimumForwardDot) {
                continue;
            }
        }
        if (isOccluded(observer.position, target.position, occluders)) {
            continue;
        }

        observations.push_back({
            target.entityId, target.teamId, target.position, target.velocity,
            observedAtSeconds, 1.0
        });
    }

    std::sort(observations.begin(), observations.end(),
              [](const EntityObservation& lhs, const EntityObservation& rhs) {
                  return lhs.entityId < rhs.entityId;
              });
    return observations;
}

}  // namespace footballsim
