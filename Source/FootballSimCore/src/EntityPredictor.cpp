#include "FootballSimCore/EntityPredictor.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {

EntityPredictor::EntityPredictor(const DifficultyProfile& profile) noexcept
    : maxHorizonSeconds_(profile.policy().predictionHorizonSeconds) {}

EntityPrediction EntityPredictor::predict(
    const EntityBelief& belief,
    const double requestedHorizonSeconds
) const {
    return predict(belief, belief.lastObservedAtSeconds, requestedHorizonSeconds);
}

EntityPrediction EntityPredictor::predict(
    const EntityBelief& belief,
    const double nowSeconds,
    const double requestedHorizonSeconds
) const {
    if (!belief.lastObservedPosition.isFinite() ||
        !belief.estimatedPosition.isFinite() ||
        !belief.estimatedVelocity.isFinite() ||
        !std::isfinite(belief.lastObservedAtSeconds) ||
        !std::isfinite(belief.confidence) ||
        belief.confidence < 0.0 || belief.confidence > 1.0 ||
        !std::isfinite(nowSeconds) || nowSeconds < belief.lastObservedAtSeconds ||
        (belief.currentlyObserved && nowSeconds != belief.lastObservedAtSeconds) ||
        !std::isfinite(requestedHorizonSeconds) ||
        requestedHorizonSeconds < 0.0) {
        throw std::invalid_argument("invalid entity belief or prediction horizon");
    }

    const double horizon = std::min(requestedHorizonSeconds, maxHorizonSeconds_);
    const Vec2 predictedPosition{
        belief.estimatedPosition.x + belief.estimatedVelocity.x * horizon,
        belief.estimatedPosition.y + belief.estimatedVelocity.y * horizon
    };
    if (!predictedPosition.isFinite()) {
        throw std::overflow_error("entity prediction produced a non-finite position");
    }

    return {
        belief.entityId,
        belief.teamId,
        predictedPosition,
        horizon,
        nowSeconds - belief.lastObservedAtSeconds,
        belief.confidence,
        belief.currentlyObserved
    };
}

}  // namespace footballsim
