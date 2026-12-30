#include "FootballSimCore/DifficultyProfile.h"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace footballsim {
namespace {

[[nodiscard]] bool validLevel(const DifficultyLevel level) noexcept {
    const auto value = static_cast<std::uint8_t>(level);
    return value >= 1U && value <= 8U;
}

void validateUnitInterval(const double value, const char* name) {
    if (!std::isfinite(value) || value < 0.0 || value > 1.0) {
        throw std::invalid_argument(name);
    }
}

void validatePolicy(const DifficultyPolicyParameters& policy) {
    validateUnitInterval(policy.perceptionQuality, "perceptionQuality must be in [0, 1]");
    validateUnitInterval(policy.predictionQuality, "predictionQuality must be in [0, 1]");
    validateUnitInterval(policy.decisionQuality, "decisionQuality must be in [0, 1]");
    validateUnitInterval(policy.tacticalQuality, "tacticalQuality must be in [0, 1]");
    validateUnitInterval(policy.coordinationQuality, "coordinationQuality must be in [0, 1]");
    validateUnitInterval(policy.adaptationQuality, "adaptationQuality must be in [0, 1]");
    validateUnitInterval(policy.executionConsistency, "executionConsistency must be in [0, 1]");
    validateUnitInterval(policy.riskManagementQuality, "riskManagementQuality must be in [0, 1]");

    if (!std::isfinite(policy.scanIntervalSeconds) || policy.scanIntervalSeconds <= 0.0) {
        throw std::invalid_argument("scanIntervalSeconds must be finite and positive");
    }
    if (!std::isfinite(policy.predictionHorizonSeconds) ||
        policy.predictionHorizonSeconds < 0.0) {
        throw std::invalid_argument("predictionHorizonSeconds must be finite and non-negative");
    }
    if (policy.maxDecisionCandidates == 0U) {
        throw std::invalid_argument("maxDecisionCandidates must be positive");
    }
}

}  // namespace

DifficultyProfile DifficultyProfile::create(DifficultyProfileDefinition definition) {
    if (definition.profileId.empty()) {
        throw std::invalid_argument("difficulty profile ID must not be empty");
    }
    if (definition.schemaVersion != 1U) {
        throw std::invalid_argument("unsupported difficulty profile schema version");
    }
    if (definition.revision == 0U) {
        throw std::invalid_argument("difficulty profile revision must be positive");
    }
    if (!validLevel(definition.level)) {
        throw std::invalid_argument("difficulty level must be in [1, 8]");
    }
    validatePolicy(definition.policy);
    return DifficultyProfile(std::move(definition));
}

DifficultyProfile::DifficultyProfile(DifficultyProfileDefinition definition)
    : profileId_(std::move(definition.profileId)),
      schemaVersion_(definition.schemaVersion),
      revision_(definition.revision),
      level_(definition.level),
      policy_(definition.policy) {}

const std::string& DifficultyProfile::profileId() const noexcept {
    return profileId_;
}

std::uint32_t DifficultyProfile::schemaVersion() const noexcept {
    return schemaVersion_;
}

std::uint32_t DifficultyProfile::revision() const noexcept {
    return revision_;
}

DifficultyLevel DifficultyProfile::level() const noexcept {
    return level_;
}

const DifficultyPolicyParameters& DifficultyProfile::policy() const noexcept {
    return policy_;
}

PerceptionScanScheduler::PerceptionScanScheduler(const DifficultyProfile& profile) noexcept
    : intervalSeconds_(profile.policy().scanIntervalSeconds) {}

bool PerceptionScanScheduler::shouldScan(const double nowSeconds) {
    if (!std::isfinite(nowSeconds) || nowSeconds < 0.0 ||
        (initialized_ && nowSeconds < lastCallSeconds_)) {
        throw std::invalid_argument(
            "perception scan time must be finite, non-negative and monotonic"
        );
    }

    if (!initialized_) {
        const double nextScanAt = nowSeconds + intervalSeconds_;
        if (!std::isfinite(nextScanAt)) {
            throw std::invalid_argument("perception scan schedule exceeds finite time range");
        }
        initialized_ = true;
        lastCallSeconds_ = nowSeconds;
        nextScanAtSeconds_ = nextScanAt;
        return true;
    }

    if (nowSeconds < nextScanAtSeconds_) {
        lastCallSeconds_ = nowSeconds;
        return false;
    }

    const double nextScanAt = nowSeconds + intervalSeconds_;
    if (!std::isfinite(nextScanAt)) {
        throw std::invalid_argument("perception scan schedule exceeds finite time range");
    }
    lastCallSeconds_ = nowSeconds;
    nextScanAtSeconds_ = nextScanAt;
    return true;
}

}  // namespace footballsim
