#include "FootballSimCore/PerceptionMemory.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace footballsim {
namespace {

Vec2 predictPosition(
    const Vec2& position,
    const Vec2& velocity,
    const double elapsedSeconds) {
    const Vec2 predicted{
        position.x + velocity.x * elapsedSeconds,
        position.y + velocity.y * elapsedSeconds
    };
    if (!predicted.isFinite()) {
        throw std::invalid_argument("entity position prediction overflowed");
    }
    return predicted;
}

bool finite(const EntityObservation& observation) noexcept {
    return observation.position.isFinite() &&
        observation.velocity.isFinite() &&
        std::isfinite(observation.observedAtSeconds) &&
        std::isfinite(observation.confidence);
}

}  // namespace

PerceptionMemory::PerceptionMemory(const PerceptionMemoryConfig config)
    : config_(config) {
    if (!std::isfinite(config_.maxMemorySeconds) ||
        config_.maxMemorySeconds <= 0.0 ||
        !std::isfinite(config_.maxPredictionHorizonSeconds) ||
        config_.maxPredictionHorizonSeconds < 0.0 ||
        config_.maxPredictionHorizonSeconds > config_.maxMemorySeconds ||
        !std::isfinite(config_.confidenceDecayPerSecond) ||
        config_.confidenceDecayPerSecond < 0.0) {
        throw std::invalid_argument("invalid perception memory configuration");
    }
}

void PerceptionMemory::update(
    const double nowSeconds,
    const std::vector<EntityObservation>& observations
) {
    if (!std::isfinite(nowSeconds) ||
        (hasUpdated_ && nowSeconds < lastUpdateSeconds_)) {
        throw std::invalid_argument("perception update time must be finite and monotonic");
    }

    orderedObservations_.assign(observations.begin(), observations.end());
    auto& ordered = orderedObservations_;
    for (const auto& observation : ordered) {
        if (observation.entityId == 0U || observation.teamId > 1U || !finite(observation) ||
            observation.confidence < 0.0 || observation.confidence > 1.0 ||
            observation.observedAtSeconds > nowSeconds ||
            nowSeconds - observation.observedAtSeconds > config_.maxMemorySeconds) {
            throw std::invalid_argument("invalid or stale entity observation");
        }
    }
    std::sort(ordered.begin(), ordered.end(), [](const auto& lhs, const auto& rhs) {
        return lhs.entityId < rhs.entityId;
    });
    for (const auto& observation : ordered) {
        const auto previous = std::lower_bound(
            beliefs_.begin(), beliefs_.end(), observation.entityId,
            [](const EntityBelief& belief, const std::uint64_t id) {
                return belief.entityId < id;
            }
        );
        if (previous != beliefs_.end() && previous->entityId == observation.entityId &&
            observation.teamId != previous->teamId) {
            throw std::invalid_argument("entity team identity must remain stable within a match");
        }
        if (previous != beliefs_.end() && previous->entityId == observation.entityId &&
            observation.observedAtSeconds < previous->lastObservedAtSeconds) {
            throw std::invalid_argument("entity observation timestamp must not regress");
        }
    }
    for (std::size_t i = 1; i < ordered.size(); ++i) {
        if (ordered[i - 1U].entityId == ordered[i].entityId) {
            throw std::invalid_argument("duplicate entity observation");
        }
    }

    nextBeliefs_.clear();
    nextBeliefs_.reserve(beliefs_.size() + ordered.size());
    std::size_t oldIndex = 0U;
    std::size_t observationIndex = 0U;

    while (oldIndex < beliefs_.size() || observationIndex < ordered.size()) {
        if (observationIndex < ordered.size() &&
            (oldIndex == beliefs_.size() ||
             ordered[observationIndex].entityId < beliefs_[oldIndex].entityId)) {
            const auto& observation = ordered[observationIndex++];
            const double age = nowSeconds - observation.observedAtSeconds;
            const double predictionTime = std::min(age, config_.maxPredictionHorizonSeconds);
            nextBeliefs_.push_back({
                observation.entityId,
                observation.teamId,
                observation.position,
                predictPosition(observation.position, observation.velocity, predictionTime),
                observation.velocity,
                observation.observedAtSeconds,
                std::max(0.0, observation.confidence -
                    config_.confidenceDecayPerSecond * age),
                age == 0.0
            });
            continue;
        }

        if (oldIndex < beliefs_.size() &&
            (observationIndex == ordered.size() ||
             beliefs_[oldIndex].entityId < ordered[observationIndex].entityId)) {
            const auto& previous = beliefs_[oldIndex++];
            const double age = nowSeconds - previous.lastObservedAtSeconds;
            if (age > config_.maxMemorySeconds) {
                continue;
            }
            const double predictionTime = std::min(age, config_.maxPredictionHorizonSeconds);
            const double confidence = std::max(
                0.0, previous.confidence - config_.confidenceDecayPerSecond *
                    (nowSeconds - lastUpdateSeconds_)
            );
            nextBeliefs_.push_back({
                previous.entityId,
                previous.teamId,
                previous.lastObservedPosition,
                predictPosition(previous.lastObservedPosition, previous.estimatedVelocity, predictionTime),
                previous.estimatedVelocity,
                previous.lastObservedAtSeconds,
                confidence,
                false
            });
            continue;
        }

        const auto& observation = ordered[observationIndex++];
        ++oldIndex;
        const double age = nowSeconds - observation.observedAtSeconds;
        const double predictionTime = std::min(age, config_.maxPredictionHorizonSeconds);
        nextBeliefs_.push_back({
            observation.entityId,
            observation.teamId,
            observation.position,
            predictPosition(observation.position, observation.velocity, predictionTime),
            observation.velocity,
            observation.observedAtSeconds,
            std::max(0.0, observation.confidence -
                config_.confidenceDecayPerSecond * age),
            age == 0.0
        });
    }

    beliefs_.swap(nextBeliefs_);
    lastUpdateSeconds_ = nowSeconds;
    hasUpdated_ = true;
}

const std::vector<EntityBelief>& PerceptionMemory::beliefs() const noexcept {
    return beliefs_;
}

const EntityBelief* PerceptionMemory::find(const std::uint64_t entityId) const noexcept {
    const auto it = std::lower_bound(
        beliefs_.begin(), beliefs_.end(), entityId,
        [](const EntityBelief& belief, const std::uint64_t id) {
            return belief.entityId < id;
        }
    );
    return it != beliefs_.end() && it->entityId == entityId ? &*it : nullptr;
}

}  // namespace footballsim
