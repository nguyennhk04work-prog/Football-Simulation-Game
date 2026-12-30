#pragma once

#include <cstdint>

namespace footballsim {

// Engine-independent lifecycle gate above MatchRuntime. This object does not
// own or mutate match state, clocks, AI memory, RNG streams, or command queues.
// The host calls beginSimulationTick() immediately before each authoritative
// tick; a pending pause/resume is committed only at that boundary.
enum class MatchSessionMode : std::uint8_t {
    OfflineSinglePlayer,
    OfflineLocalMultiplayer,
    OnlineAuthoritative
};

enum class PauseRequester : std::uint8_t {
    OfflinePlayer,
    LocalPlayerOne,
    LocalPlayerTwo,
    ServerAuthority
};

enum class MatchSessionPauseState : std::uint8_t {
    Running,
    PausePending,
    Paused,
    ResumePending,
    Terminal
};

enum class MatchSessionRequestResult : std::uint8_t {
    Accepted,
    AlreadyPending,
    AlreadyInRequestedState,
    Unauthorized,
    Terminal
};

struct MatchSessionPauseSnapshot {
    MatchSessionMode mode{MatchSessionMode::OfflineSinglePlayer};
    MatchSessionPauseState state{MatchSessionPauseState::Running};
    std::uint64_t revision{};
};

// Single-authority-thread controller. Cross-thread/platform requests must be
// marshalled to the session authority before calling this type.
class MatchSessionPauseController final {
public:
    explicit MatchSessionPauseController(MatchSessionMode mode) noexcept;

    [[nodiscard]] MatchSessionRequestResult requestPause(PauseRequester requester) noexcept;
    [[nodiscard]] MatchSessionRequestResult requestResume(PauseRequester requester) noexcept;

    // Call at the authoritative tick boundary, before starting a new tick.
    // Returns false while paused or terminal. The first call after a pause
    // request commits Paused and returns false; the first call after a resume
    // request commits Running and returns true.
    [[nodiscard]] bool beginSimulationTick() noexcept;

    // Terminal state is irreversible. Finishing/abandoning a match must not
    // accidentally resume simulation through a stale pause request.
    void markTerminal() noexcept;

    [[nodiscard]] MatchSessionPauseSnapshot snapshot() const noexcept;

private:
    [[nodiscard]] bool isAuthorized(PauseRequester requester) const noexcept;

    MatchSessionMode mode_;
    MatchSessionPauseState state_{MatchSessionPauseState::Running};
    std::uint64_t revision_{};
};

}  // namespace footballsim
