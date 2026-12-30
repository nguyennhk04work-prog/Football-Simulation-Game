#pragma once

#include <cstdint>
#include <string>

namespace footballsim {

enum class DifficultyLevel : std::uint8_t {
    Level1 = 1,
    Level2,
    Level3,
    Level4,
    Level5,
    Level6,
    Level7,
    Level8
};

struct DifficultyPolicyParameters {
    double perceptionQuality{};
    double predictionQuality{};
    double decisionQuality{};
    double tacticalQuality{};
    double coordinationQuality{};
    double adaptationQuality{};
    double executionConsistency{};
    double riskManagementQuality{};

    double scanIntervalSeconds{};
    double predictionHorizonSeconds{};
    std::uint32_t maxDecisionCandidates{};
    std::uint32_t coordinationSignalBudget{};
    std::uint32_t adaptationEvidenceWindow{};
};

struct DifficultyProfileDefinition {
    std::string profileId{};
    std::uint32_t schemaVersion{};
    std::uint32_t revision{};
    DifficultyLevel level{DifficultyLevel::Level1};
    DifficultyPolicyParameters policy{};
};

// Immutable match/replay-pinnable policy snapshot; revisions are replaced, never mutated.
class DifficultyProfile final {
public:
    [[nodiscard]] static DifficultyProfile create(DifficultyProfileDefinition definition);

    [[nodiscard]] const std::string& profileId() const noexcept;
    [[nodiscard]] std::uint32_t schemaVersion() const noexcept;
    [[nodiscard]] std::uint32_t revision() const noexcept;
    [[nodiscard]] DifficultyLevel level() const noexcept;
    [[nodiscard]] const DifficultyPolicyParameters& policy() const noexcept;

private:
    explicit DifficultyProfile(DifficultyProfileDefinition definition);

    const std::string profileId_;
    const std::uint32_t schemaVersion_;
    const std::uint32_t revision_;
    const DifficultyLevel level_;
    const DifficultyPolicyParameters policy_;
};

// Deterministic cadence gate. It schedules when perception may run; the sensor
// still enforces range, field-of-view and occlusion on every scan.
class PerceptionScanScheduler final {
public:
    explicit PerceptionScanScheduler(const DifficultyProfile& profile) noexcept;
    [[nodiscard]] bool shouldScan(double nowSeconds);

private:
    const double intervalSeconds_;
    double nextScanAtSeconds_{};
    double lastCallSeconds_{};
    bool initialized_{};
};

}  // namespace footballsim
