#pragma once

#include "FootballSimCore/BallPlayerContact.h"
#include "FootballSimCore/CertifiedContactGeometry.h"
#include "FootballSimCore/Interval.h"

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
    // Caller-supplied translational acceleration; capsule rotation is unsupported.
    Vec3 externalAcceleration{};
};

struct WorldStepManifoldConfig {
    double maxTemporalHullWidth{};
    CertifiedContactGeometryTolerances geometryTolerances{};
    std::size_t maxSolverIterations{};
    double solverResidualTolerance{};
};

struct WorldStepPersistentSupportConfig {
    // Maximum physical duration certified and committed per support segment.
    double maxSupportIntervalSeconds{};
    // Absolute relative normal speed permitted for an initial resting contact.
    double maxRelativeNormalSpeed{};
    CertifiedContactGeometryTolerances geometryTolerances{};
    std::size_t maxSolverIterations{};
    double solverResidualTolerance{};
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
    // Required explicitly to enable accelerated multi-player contact clusters.
    std::optional<WorldStepManifoldConfig> multiContactManifold{};
    // Optional certified persistent support for translating player capsules.
    // Coupled dynamic support applies equal/opposite normal acceleration to ball/players.
    std::optional<WorldStepPersistentSupportConfig> persistentPlayerSupport{};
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
    // Present for accelerated CCD events; bounds the absolute event time.
    std::optional<numeric::Interval> timeSecondsBracket{};
};

enum class WorldStepStatus {
    Completed,
    ContactIterationLimitReached,
    NumericalUncertainty
};

struct WorldStepResult {
    WorldStepStatus status{WorldStepStatus::Completed};
    double elapsedSeconds{};
    double remainingSeconds{};
    SphereCollider ball{};
    CollisionBodyState ballBody{};
    std::vector<WorldPlayerBody> players{};
    std::vector<WorldContactEvent> events{};
};

// Deterministic coordinator for one ball sphere, translating player capsules,
// and an optional static infinite plane. Ball acceleration is constant over the step;
// player capsules translate linearly without rotation. No angular response, positional
// correction, finite pitch bounds, or 2D-player-to-3D-rig mapping is implied.
[[nodiscard]] WorldStepResult stepWorld(const WorldStepInput& input);

}  // namespace footballsim
