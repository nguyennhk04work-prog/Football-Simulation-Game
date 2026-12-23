#pragma once

namespace footballsim {

enum class MatchPhase { Scheduled, FirstHalf, HalfTime, SecondHalf, FullTime, Abandoned };

struct MatchCoreConfig {
    // Explicit simulation-time duration; no competition-specific default is implied.
    double halfDurationSeconds{};
};

struct MatchState {
    MatchPhase phase{MatchPhase::Scheduled};
    double matchClockSeconds{};
    double periodClockSeconds{};
};

struct MatchAdvanceResult {
    MatchPhase phaseBefore{MatchPhase::Scheduled};
    MatchPhase phaseAfter{MatchPhase::Scheduled};
    double advancedSeconds{};
    double unusedSeconds{};
};

// Deterministic match lifecycle and clock. Players, physics, rules, score,
// tactics, persistence and presentation belong to separate systems.
class MatchCore {
public:
    explicit MatchCore(MatchCoreConfig config);
    void kickOff();
    void startSecondHalf();
    [[nodiscard]] MatchAdvanceResult advance(double deltaSeconds);
    void abandon();
    [[nodiscard]] const MatchState& state() const noexcept;
    [[nodiscard]] const MatchCoreConfig& config() const noexcept;
private:
    MatchCoreConfig config_;
    MatchState state_{};
};

}  // namespace footballsim
