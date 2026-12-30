#include "FootballSimCore/MatchSessionPause.h"

namespace footballsim {

MatchSessionPauseController::MatchSessionPauseController(
    const MatchSessionMode mode) noexcept
    : mode_(mode) {}

bool MatchSessionPauseController::isAuthorized(
    const PauseRequester requester) const noexcept {
    switch (mode_) {
    case MatchSessionMode::OfflineSinglePlayer:
        return requester == PauseRequester::OfflinePlayer;
    case MatchSessionMode::OfflineLocalMultiplayer:
        return requester == PauseRequester::LocalPlayerOne ||
            requester == PauseRequester::LocalPlayerTwo;
    case MatchSessionMode::OnlineAuthoritative:
        return requester == PauseRequester::ServerAuthority;
    }
    return false;
}

MatchSessionRequestResult MatchSessionPauseController::requestPause(
    const PauseRequester requester) noexcept {
    if (state_ == MatchSessionPauseState::Terminal) {
        return MatchSessionRequestResult::Terminal;
    }
    if (!isAuthorized(requester)) return MatchSessionRequestResult::Unauthorized;

    switch (state_) {
    case MatchSessionPauseState::Running:
        state_ = MatchSessionPauseState::PausePending;
        ++revision_;
        return MatchSessionRequestResult::Accepted;
    case MatchSessionPauseState::PausePending:
        return MatchSessionRequestResult::AlreadyPending;
    case MatchSessionPauseState::Paused:
        return MatchSessionRequestResult::AlreadyInRequestedState;
    case MatchSessionPauseState::ResumePending:
        state_ = MatchSessionPauseState::Paused;
        ++revision_;
        return MatchSessionRequestResult::Accepted;
    case MatchSessionPauseState::Terminal:
        return MatchSessionRequestResult::Terminal;
    }
    return MatchSessionRequestResult::Terminal;
}

MatchSessionRequestResult MatchSessionPauseController::requestResume(
    const PauseRequester requester) noexcept {
    if (state_ == MatchSessionPauseState::Terminal) {
        return MatchSessionRequestResult::Terminal;
    }
    if (!isAuthorized(requester)) return MatchSessionRequestResult::Unauthorized;

    switch (state_) {
    case MatchSessionPauseState::Running:
        return MatchSessionRequestResult::AlreadyInRequestedState;
    case MatchSessionPauseState::PausePending:
        state_ = MatchSessionPauseState::Running;
        ++revision_;
        return MatchSessionRequestResult::Accepted;
    case MatchSessionPauseState::Paused:
        state_ = MatchSessionPauseState::ResumePending;
        ++revision_;
        return MatchSessionRequestResult::Accepted;
    case MatchSessionPauseState::ResumePending:
        return MatchSessionRequestResult::AlreadyPending;
    case MatchSessionPauseState::Terminal:
        return MatchSessionRequestResult::Terminal;
    }
    return MatchSessionRequestResult::Terminal;
}

bool MatchSessionPauseController::beginSimulationTick() noexcept {
    switch (state_) {
    case MatchSessionPauseState::Running:
        return true;
    case MatchSessionPauseState::PausePending:
        state_ = MatchSessionPauseState::Paused;
        ++revision_;
        return false;
    case MatchSessionPauseState::Paused:
        return false;
    case MatchSessionPauseState::ResumePending:
        state_ = MatchSessionPauseState::Running;
        ++revision_;
        return true;
    case MatchSessionPauseState::Terminal:
        return false;
    }
    return false;
}

void MatchSessionPauseController::markTerminal() noexcept {
    if (state_ != MatchSessionPauseState::Terminal) {
        state_ = MatchSessionPauseState::Terminal;
        ++revision_;
    }
}

MatchSessionPauseSnapshot MatchSessionPauseController::snapshot() const noexcept {
    return {mode_, state_, revision_};
}

}  // namespace footballsim
