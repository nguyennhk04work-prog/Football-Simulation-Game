#pragma once

#include "FootballSimCore/MatchCore.h"
#include "FootballSimCore/WorldStep.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace footballsim {

struct MatchSimulationConfig {
    MatchCoreConfig match{};
    double restitution{};
    double frictionCoefficient{};
    std::size_t maxContactIterations{8U};
    std::uint64_t ballId{};
    CollisionFilter ballFilter{};
    std::optional<PlaneCollider> staticPlane{};
    Vec3 ballAcceleration{};
};

struct MatchSimulationInitialState {
    SphereCollider ball{};
    CollisionBodyState ballBody{};
    std::vector<WorldPlayerBody> players{};
};

struct MatchSimulationTickResult {
    MatchPhase phaseBefore{MatchPhase::Scheduled};
    MatchPhase phaseAfter{MatchPhase::Scheduled};
    WorldStepStatus worldStatus{WorldStepStatus::Completed};
    double requestedSeconds{};
    double simulatedSeconds{};
    double unprocessedSeconds{};
    std::vector<WorldContactEvent> events{};
};

// Owns the match clock and world state, advancing both from the same accepted
// simulation duration. Each tick is capped at the current period boundary.
class MatchSimulation {
public:
    MatchSimulation(MatchSimulationConfig config, MatchSimulationInitialState initialState);

    void kickOff();
    void startSecondHalf();
    [[nodiscard]] MatchSimulationTickResult tick(double deltaSeconds);
    void abandon();

    [[nodiscard]] const MatchState& matchState() const noexcept;
    [[nodiscard]] const SphereCollider& ball() const noexcept;
    [[nodiscard]] const CollisionBodyState& ballBody() const noexcept;
    [[nodiscard]] const std::vector<WorldPlayerBody>& players() const noexcept;

private:
    MatchSimulationConfig config_;
    MatchCore match_;
    SphereCollider ball_{};
    CollisionBodyState ballBody_{};
    std::vector<WorldPlayerBody> players_{};
};

}  // namespace footballsim
