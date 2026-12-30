#pragma once

#include "FootballSimCore/DifficultyProfile.h"
#include "FootballSimCore/PerceptionMemory.h"

namespace footballsim {

// A bounded future estimate derived only from the observer's current belief.
// Confidence is carried through unchanged; this layer invents no certainty.
struct EntityPrediction {
    std::uint64_t entityId{};
    std::uint8_t teamId{};
    Vec2 position{};
    double horizonSeconds{};
    double beliefAgeSeconds{};
    double sourceConfidence{};
    bool sourceCurrentlyObserved{};
};

class EntityPredictor final {
public:
    explicit EntityPredictor(const DifficultyProfile& profile) noexcept;

    // requestedHorizonSeconds is a caller request, not an entitlement:
    // the profile caps it. No hidden state or unseen observation is consulted.
    [[nodiscard]] EntityPrediction predict(
        const EntityBelief& belief,
        double requestedHorizonSeconds
    ) const;

    // Time-aware overload exposes belief age to downstream decision scoring.
    // It never upgrades confidence or treats stale beliefs as currently observed.
    [[nodiscard]] EntityPrediction predict(
        const EntityBelief& belief,
        double nowSeconds,
        double requestedHorizonSeconds
    ) const;

private:
    const double maxHorizonSeconds_;
};

}  // namespace footballsim
