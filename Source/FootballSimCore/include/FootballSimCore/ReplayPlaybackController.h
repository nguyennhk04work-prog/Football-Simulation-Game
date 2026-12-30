#pragma once

namespace footballsim {

// Presentation-only replay transport. It is deliberately independent of
// MatchSession and live-match pause authority; it never advances MatchRuntime.
struct ReplayPlaybackSnapshot {
    double durationSeconds{};
    double positionSeconds{};
    double playbackSpeed{1.0};
    bool playing{};
};

class ReplayPlaybackController {
public:
    explicit ReplayPlaybackController(double durationSeconds);

    [[nodiscard]] const ReplayPlaybackSnapshot& snapshot() const noexcept;

    void play() noexcept;
    void pause() noexcept;
    void seek(double positionSeconds);
    void setPlaybackSpeed(double speed);
    void advance(double elapsedRealSeconds);

private:
    ReplayPlaybackSnapshot state_{};
};

}  // namespace footballsim
