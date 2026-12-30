#pragma once

#include "FootballSimCore/PlayerMotion.h"

#include <cstdint>
#include <vector>

namespace footballsim {

// A single entity observation produced by an upstream visibility/occlusion system.
// This type intentionally contains no hidden ground-truth state.
struct EntityObservation {
    std::uint64_t entityId{};
    std::uint8_t teamId{};
    Vec2 position{};
    Vec2 velocity{};
    double observedAtSeconds{};
    double confidence{1.0};
};

struct EntityBelief {
    std::uint64_t entityId{};
    std::uint8_t teamId{};
    Vec2 lastObservedPosition{};
    Vec2 estimatedPosition{};
    Vec2 estimatedVelocity{};
    double lastObservedAtSeconds{};
    double confidence{};
    bool currentlyObserved{};
};

struct PerceptionMemoryConfig {
    // Beliefs older than this are discarded; no extrapolation beyond the horizon.
    double maxMemorySeconds{2.0};
    double maxPredictionHorizonSeconds{0.5};
    // Confidence reduction per second without a fresh observation.
    double confidenceDecayPerSecond{0.5};
};

// Maintains a deterministic, observer-limited memory of entities.
// The caller supplies only observations that were legitimately perceived.
class PerceptionMemory {
public:
    explicit PerceptionMemory(PerceptionMemoryConfig config = {});

    // Replaces current observations, updates remembered estimates and removes
    // expired beliefs. Duplicate IDs and non-monotonic time are rejected.
    void update(
        double nowSeconds,
        const std::vector<EntityObservation>& observations
    );

    [[nodiscard]] const std::vector<EntityBelief>& beliefs() const noexcept;
    [[nodiscard]] const EntityBelief* find(std::uint64_t entityId) const noexcept;

private:
    PerceptionMemoryConfig config_;
    std::vector<EntityBelief> beliefs_;
    std::vector<EntityObservation> orderedObservations_;
    std::vector<EntityBelief> nextBeliefs_;
    double lastUpdateSeconds_{};
    bool hasUpdated_{};
};

}  // namespace footballsim
