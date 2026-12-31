#include "FootballSimCore/FootballCommandAdapter.h"
#include "FootballSimCore/MatchRuntime.h"
#include "FootballSimCore/TacticalDecisionAdapter.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\\n';
    }
}

MatchState makeMatch() {
    MatchState state{};
    state.ball = {99U, {{500.0, 500.0, 5.0}, 0.11}, {}, 1.0};
    state.players.reserve(22U);
    for (std::uint64_t index = 0U; index < 22U; ++index) {
        MatchPlayerState player{};
        player.id = index + 1U;
        player.teamId = static_cast<std::uint8_t>(index / 11U);
        player.motion.position = {
            index == 0U ? 0.0 : static_cast<double>(index) * 8.0,
            static_cast<double>(player.teamId) * 20.0
        };
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}

TacticalCommandResolution pressResolution(std::uint64_t expiresAtTick) {
    return {
        0U,
        tacticalCommandChannel(TacticalCommandType::PressNow),
        TacticalCommandType::PressNow,
        TacticalCommandIssuer::HumanManager,
        10U,
        4U,
        5U,
        expiresAtTick
    };
}

FootballDecisionContext decisionContext(const MatchPlayerState& actor) {
    return {
        {actor.id, actor.teamId, actor.motion.position},
        {10.0, 0.0},
        {0.0, 0.0},
        {1.0, 0.0},
        1.0,
        false
    };
}

FootballActionCandidate pressCandidate() {
    return {
        FootballIntentType::Press,
        23U,
        {4.0, 0.0},
        1.0,
        0.65,
        0.1,
        0.0
    };
}

void resolvedPressCandidateExecutesThroughMatchRuntime() {
    MatchState initial = makeMatch();
    const auto originalOtherPlayer = initial.players[1].motion.position;
    const auto originalBall = initial.ball.sphere.center;

    const auto selected = selectTacticalDecisionCandidate(
        pressResolution(20U), decisionContext(initial.players.front()), 5U,
        {pressCandidate()});
    expect(selected.status == TacticalDecisionStatus::Applied &&
           selected.candidate.has_value(),
           "valid PressNow selects an existing legal Press candidate");
    if (!selected.candidate) return;

    const MovementConfig movement{20.0, 8.0, 8.0, 12.0, false, 0.0};
    const FootballCommandAdapterContext commandContext{
        initial.players.front().id,
        initial.players.front().motion.position,
        initial.players.front().motion.headingRadians,
        movement,
        {0.5, 2.0},
        false
    };
    const auto command = translateFootballCandidate(*selected.candidate, commandContext);
    expect(command.playerId == initial.players.front().id,
           "candidate translation preserves the selected actor identity");
    expect(!command.ballAction.has_value(),
           "Press remains a movement-only command without a fabricated ball action");

    MatchRuntimeConfig runtimeConfig{};
    runtimeConfig.gravityAcceleration = 0.0;
    const auto advanced = advanceMatch(initial, 1.0 / 60.0, {command}, runtimeConfig);
    expect(advanced.substepsExecuted == 1U,
           "the authoritative MatchRuntime executes one fixed step");
    expect(advanced.state.players.front().motion.position.x > initial.players.front().motion.position.x,
           "the selected actor moves toward the candidate target");
    expect(advanced.state.players[1].motion.position.x == originalOtherPlayer.x &&
           advanced.state.players[1].motion.position.y == originalOtherPlayer.y,
           "uncommanded teammate receives no fabricated tactical movement");
    expect(advanced.state.ball.sphere.center.x == originalBall.x &&
           advanced.state.ball.sphere.center.y == originalBall.y &&
           advanced.state.ball.sphere.center.z == originalBall.z,
           "movement-only tactical execution leaves the remote ball unchanged");
    expect(advanced.ballActionEvents.empty(),
           "movement-only tactical execution emits no ball-action event");
}

void expiredResolutionCannotReachRuntimeAsACommand() {
    MatchState initial = makeMatch();
    const auto selected = selectTacticalDecisionCandidate(
        pressResolution(5U), decisionContext(initial.players.front()), 5U,
        {pressCandidate()});
    expect(selected.status == TacticalDecisionStatus::InvalidCommandResolution &&
           !selected.candidate.has_value(),
           "expired tactical resolution is rejected before command translation");
}

}  // namespace

int main() {
    resolvedPressCandidateExecutesThroughMatchRuntime();
    expiredResolutionCannotReachRuntimeAsACommand();
    if (failures != 0) {
        std::cerr << failures << " tactical runtime integration assertion(s) failed\\n";
        return 1;
    }
    std::cout << "Tactical runtime integration tests: all tests passed\\n";
    return 0;
}
