#include "FootballSimCore/ReplayPlaybackController.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {

ReplayPlaybackController::ReplayPlaybackController(const double durationSeconds) {
    if (!std::isfinite(durationSeconds) || durationSeconds <= 0.0) {
        throw std::invalid_argument("replay duration must be finite and positive");
    }
    state_.durationSeconds = durationSeconds;
}

const ReplayPlaybackSnapshot& ReplayPlaybackController::snapshot() const noexcept {
    return state_;
}

void ReplayPlaybackController::play() noexcept {
    if (state_.positionSeconds < state_.durationSeconds) {
        state_.playing = true;
    }
}

void ReplayPlaybackController::pause() noexcept {
    state_.playing = false;
}

void ReplayPlaybackController::seek(const double positionSeconds) {
    if (!std::isfinite(positionSeconds) ||
        positionSeconds < 0.0 || positionSeconds > state_.durationSeconds) {
        throw std::invalid_argument("replay seek position is outside the timeline");
    }
    state_.positionSeconds = positionSeconds;
    if (positionSeconds >= state_.durationSeconds) {
        state_.playing = false;
    }
}

void ReplayPlaybackController::setPlaybackSpeed(const double speed) {
    if (!std::isfinite(speed) || speed <= 0.0) {
        throw std::invalid_argument("replay playback speed must be finite and positive");
    }
    state_.playbackSpeed = speed;
}

void ReplayPlaybackController::advance(const double elapsedRealSeconds) {
    if (!std::isfinite(elapsedRealSeconds) || elapsedRealSeconds < 0.0) {
        throw std::invalid_argument("replay elapsed time must be finite and non-negative");
    }
    if (!state_.playing || elapsedRealSeconds == 0.0) {
        return;
    }

    const double remaining = state_.durationSeconds - state_.positionSeconds;
    // Compare before multiplying so a very large finite delta cannot overflow.
    if (elapsedRealSeconds >= remaining / state_.playbackSpeed) {
        state_.positionSeconds = state_.durationSeconds;
        state_.playing = false;
        return;
    }
    state_.positionSeconds += elapsedRealSeconds * state_.playbackSpeed;
}

}  // namespace footballsim
