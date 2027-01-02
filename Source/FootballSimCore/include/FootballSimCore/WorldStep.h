#pragma once

#include "FootballSimCore/BallPlayerContact.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct WorldPlayerBody {
    std::uint64_t id{};
    CapsuleCollider capsule{};
    CollisionBodyState body{};
    CollisionFilter filter{};
};

struct WorldStepInput {
    double durationSeconds{};
    SphereCollider ball{};
    CollisionBodyState ballBody{};
    CollisionFilter ballFilter{};
    std::vector<WorldPlayerBody> players{};
    double restitution{};
    double frictionCoefficient{};
    std::size_t maxContactIterations{};
    std::uint64_t ballId{};
    // Optional static infinite plane; coefficients reuse the world restitution/friction.
    std::optional<PlaneCollider> staticPlane{};
    // Constant ball acceleration; sphere/player CCD supports translating capsules.
    Vec3 ballAcceleration{};
    // Stop immediately after the first resolved contact and return its post-impact state.
    // Intended for higher-level schedulers that arbitrate additional event sources.
    bool stopAfterFirstContact{};
};

enum class WorldContactTarget {
    Player,
    StaticPlane
};

struct WorldContactEvent {
    double timeSeconds{};
    std::uint64_t ballId{};
    std::uint64_t playerId{};
    ContactGeometry contact{};
    double normalImpulse{};
    double frictionImpulse{};
    WorldContactTarget target{WorldContactTarget::Player};
};

enum class WorldStepStatus {
    Completed,
    ContactIterationLimitReached,
    UncertainCCD
};

// One uninterrupted free-flight interval between collision responses. Times are
// relative to the enclosing WorldStepInput interval. Acceleration is constant
// over this segment; instantaneous collision impulses split adjacent segments.
struct BallTrajectorySegment {
    double startTimeSeconds{};
    double durationSeconds{};
    BallMotionState start{};
    BallMotionState end{};
    Vec3 acceleration{};
};

struct WorldStepResult {
    WorldStepStatus status{WorldStepStatus::Completed};
    double elapsedSeconds{};
    double remainingSeconds{};
    SphereCollider ball{};
    CollisionBodyState ballBody{};
    std::vector<WorldPlayerBody> players{};
    std::vector<WorldContactEvent> events{};
    std::vector<BallTrajectorySegment> ballTrajectory{};
};

// Deterministic coordinator for one ball sphere, translating player capsules,
// and an optional static infinite plane. Ball acceleration is constant over the step;
// player capsules translate linearly without rotation. No angular response, positional
// correction, finite pitch bounds, or 2D-player-to-3D-rig mapping is implied.
[[nodiscard]] WorldStepResult stepWorld(const WorldStepInput& input);
// Reuses caller-owned result vector capacity across repeated steps.
void stepWorld(const WorldStepInput& input, WorldStepResult& result);

}  // namespace footballsim
