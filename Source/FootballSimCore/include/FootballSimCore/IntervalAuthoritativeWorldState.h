#pragma once

#include "FootballSimCore/Collision.h"
#include "FootballSimCore/IntervalAuthoritativeBodyState.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim::detail {

// Interval counterpart of CapsuleCollider. Endpoints and radius remain
// enclosures; this type intentionally has no conversion to the scalar collider.
struct IntervalCapsuleState {
    IntervalVector3 segmentStart{};
    IntervalVector3 segmentEnd{};
    NumericInterval radius{};

    [[nodiscard]] bool isValid() const noexcept {
        return segmentStart.isValid() && segmentEnd.isValid() &&
               radius.isValid() && radius.lower > 0.0L;
    }
};

struct IntervalAuthoritativePlayerState {
    std::uint64_t id{};
    IntervalCapsuleState capsule{};
    IntervalAuthoritativeBodyState body{};
    CollisionFilter filter{};

    [[nodiscard]] bool isValid() const noexcept {
        return capsule.isValid() && body.isValid();
    }
};

struct IntervalAuthoritativeWorldInput {
    NumericInterval durationSeconds{};
    IntervalAuthoritativeBodyState ball{};
    CollisionFilter ballFilter{};
    std::vector<IntervalAuthoritativePlayerState> players{};
    NumericInterval restitution{};
    NumericInterval frictionCoefficient{};
    std::size_t maxContactIterations{};
    std::uint64_t ballId{};
    std::optional<PlaneCollider> staticPlane{};
};

// Events publish only enclosures. They deliberately have no scalar time,
// ContactGeometry, or nominal impulse fields.
enum class IntervalWorldContactTarget { Player, StaticPlane };

struct IntervalAuthoritativeWorldContactEvent {
    NumericInterval timeSeconds{};
    std::uint64_t ballId{};
    std::uint64_t otherBodyId{};
    IntervalWorldContactTarget target{IntervalWorldContactTarget::Player};
    std::optional<IntervalContactGeometry> capsuleContact{};
    std::optional<IntervalPlaneContactGeometry> planeContact{};
    NumericInterval normalImpulse{};
    NumericInterval frictionImpulse{};
};

enum class IntervalAuthoritativeWorldStatus {
    Ready,
    InvalidInput,
    Uncertain,
    ContactIterationLimitReached
};

struct IntervalAuthoritativeWorldResult {
    IntervalAuthoritativeWorldStatus status{IntervalAuthoritativeWorldStatus::InvalidInput};
    NumericInterval elapsedSeconds{};
    NumericInterval remainingSeconds{};
    IntervalAuthoritativeBodyState ball{};
    std::vector<IntervalAuthoritativePlayerState> players{};
    std::vector<IntervalAuthoritativeWorldContactEvent> events{};
};

// Structural validation only. This is a state/API boundary, not yet a
// stepping implementation. No scalar nominal snapshot can be passed here.
[[nodiscard]] inline bool isValidIntervalAuthoritativeWorldInput(
    const IntervalAuthoritativeWorldInput& input) noexcept {
    if (!intervalEnvironmentSupported() ||
        !input.durationSeconds.isValid() ||
        input.durationSeconds.lower < 0.0L ||
        !input.ball.isValid() ||
        !input.restitution.isValid() ||
        input.restitution.lower < 0.0L || input.restitution.upper > 1.0L ||
        !input.frictionCoefficient.isValid() ||
        input.frictionCoefficient.lower < 0.0L) {
        return false;
    }

    for (const auto& player : input.players) {
        if (!player.isValid()) return false;
    }

    if (input.staticPlane &&
        (!input.staticPlane->normal.isFinite() ||
         !std::isfinite(input.staticPlane->offset) ||
         input.staticPlane->normal.length() <= 0.0)) {
        return false;
    }
    return true;
}

// Creates an unadvanced result without projecting any interval to binary64.
// Invalid input is rejected before any authoritative state is copied forward.
[[nodiscard]] inline std::optional<IntervalAuthoritativeWorldResult>
makeIntervalAuthoritativeWorldState(
    const IntervalAuthoritativeWorldInput& input) {
    if (!isValidIntervalAuthoritativeWorldInput(input)) return std::nullopt;

    const auto zero = makeInterval(0.0L, 0.0L);
    if (!zero) return std::nullopt;

    IntervalAuthoritativeWorldResult result{};
    result.status = IntervalAuthoritativeWorldStatus::Ready;
    result.elapsedSeconds = *zero;
    result.remainingSeconds = input.durationSeconds;
    result.ball = input.ball;
    result.players = input.players;
    return result;
}

}  // namespace footballsim::detail
