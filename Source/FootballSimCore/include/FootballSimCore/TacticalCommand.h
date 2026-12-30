#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace footballsim {

enum class TacticalCommandChannel : std::uint8_t {
    DefensivePressure = 0U,
    TeamShape,
    AttackingWidth,
    PossessionTempo,
    GameManagement,
    Count
};

enum class TacticalCommandType : std::uint8_t {
    PressNow = 0U,
    HoldShape,
    PushForward,
    OverloadLeft,
    OverloadRight,
    RetainPossession,
    TimeManagement
};

enum class TacticalCommandIssuer : std::uint8_t {
    ManagerAutomation = 0U,
    HumanManager = 1U
};

struct TacticalCommandRequest {
    std::uint64_t requestId{};
    std::uint64_t sequence{};
    std::uint8_t teamId{};
    TacticalCommandType command{TacticalCommandType::HoldShape};
    TacticalCommandIssuer issuer{TacticalCommandIssuer::ManagerAutomation};
    std::uint64_t issuedAtTick{};
    // Exclusive end tick. The request is active while issuedAtTick <= tick < expiresAtTick.
    std::uint64_t expiresAtTick{};
};

enum class TacticalCommandRequestStatus : std::uint8_t {
    Accepted,
    InvalidIdentity,
    DuplicateRequestId,
    InvalidTeam,
    InvalidCommand,
    InvalidIssuer,
    NotYetActive,
    Expired,
    InvalidTickWindow
};

struct TacticalCommandValidation {
    std::uint64_t requestId{};
    TacticalCommandRequestStatus status{TacticalCommandRequestStatus::Accepted};
};

struct TacticalCommandResolution {
    std::uint8_t teamId{};
    TacticalCommandChannel channel{TacticalCommandChannel::TeamShape};
    TacticalCommandType command{TacticalCommandType::HoldShape};
    TacticalCommandIssuer issuer{TacticalCommandIssuer::ManagerAutomation};
    std::uint64_t requestId{};
    std::uint64_t sequence{};
    std::uint64_t issuedAtTick{};
    std::uint64_t expiresAtTick{};
};

struct TacticalCommandResolutionResult {
    // At most one active command per team and semantic channel. Different
    // channels may coexist; this is intent arbitration, not player execution.
    std::array<
        std::array<TacticalCommandResolution,
                  static_cast<std::size_t>(TacticalCommandChannel::Count)>,
        2U> active{};
    std::array<
        std::array<bool,
                  static_cast<std::size_t>(TacticalCommandChannel::Count)>,
        2U> hasActive{};
    std::vector<TacticalCommandValidation> validation{};
};

// Pure deterministic resolver. The caller retains request history and calls
// this at the intended decision/tick boundary. It does not mutate MatchRuntime,
// formation, roster assignments or player commands.
[[nodiscard]] TacticalCommandChannel tacticalCommandChannel(
    TacticalCommandType command
);

[[nodiscard]] TacticalCommandResolutionResult resolveTacticalCommands(
    const std::vector<TacticalCommandRequest>& requests,
    std::uint64_t currentTick
);

}  // namespace footballsim
