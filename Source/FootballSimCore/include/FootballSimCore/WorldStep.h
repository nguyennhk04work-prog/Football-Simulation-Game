#pragma once

#include "FootballSimCore/BallPlayerContact.h"

#include <cstddef>
#include <cstdint>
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
};

struct WorldContactEvent {
    double timeSeconds{};
    std::uint64_t ballId{};
    std::uint64_t playerId{};
    ContactGeometry contact{};
    double normalImpulse{};
    double frictionImpulse{};
};

enum class WorldStepStatus {
    Completed,
    ContactIterationLimitReached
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

// Deterministic V1 coordinator for one ball sphere and translating player capsules.
// All bodies move linearly at their current velocity between impacts; no forces,
// rotation, positional correction, or 2D-player-to-3D-rig mapping is implied.
[[nodiscard]] WorldStepResult stepWorld(const WorldStepInput& input);

}  // namespace footballsim
