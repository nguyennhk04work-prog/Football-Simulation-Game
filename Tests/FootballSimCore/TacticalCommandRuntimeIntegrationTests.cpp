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
        std::cerr << "FAIL: " << message << '\n';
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

FootballActionCandidate defensiveCandidate(
    const FootballIntentType intent, const std::uint64_t targetId,
    const Vec2 target, const double score) {
    return {intent, targetId, target, 1.0, score, 0.1, 0.0};
}

TacticalCommandResolution resolutionFor(
    const TacticalCommandType command, const std::uint64_t expiresAtTick) {
    return {
        0U,
        tacticalCommandChannel(command),
        command,
        TacticalCommandIssuer::HumanManager,
        10U,
        5U,
        4U,
        expiresAtTick
    };
}

void defensiveShapeCommandsExecuteOnlyTheirSelectedLegalCandidate(
    const TacticalCommandType command,
    const FootballIntentType expectedIntent,
    const Vec2 expectedTarget) {
    MatchState initial = makeMatch();
    const auto selected = selectTacticalDecisionCandidate(
        resolutionFor(command, 20U), decisionContext(initial.players.front()), 5U,
        {
            defensiveCandidate(FootballIntentType::Support, 30U, {3.0, 0.0}, 0.4),
            defensiveCandidate(expectedIntent, 31U, expectedTarget, 0.8)
        });
    expect(selected.status == TacticalDecisionStatus::Applied &&
           selected.candidate.has_value() &&
           selected.candidate->intent == expectedIntent,
           "defensive tactical command selects its matching existing candidate");
    if (!selected.candidate) return;

    const MovementConfig movement{20.0, 8.0, 8.0, 12.0, false, 0.0};
    const FootballCommandAdapterContext adapterContext{
        initial.players.front().id,
        initial.players.front().motion.position,
        initial.players.front().motion.headingRadians,
        movement,
        {0.5, 2.0},
        false
    };
    const auto commandPayload = translateFootballCandidate(*selected.candidate, adapterContext);
    expect(commandPayload.playerId == initial.players.front().id &&
           !commandPayload.ballAction.has_value(),
           "defensive candidate translates to movement for the same actor only");

    MatchRuntimeConfig runtimeConfig{};
    runtimeConfig.gravityAcceleration = 0.0;
    const auto advanced = advanceMatch(initial, 1.0 / 60.0, {commandPayload}, runtimeConfig);
    expect(advanced.substepsExecuted == 1U,
           "defensive tactical movement executes through one authoritative fixed step");
    expect(advanced.state.players.front().motion.position.x > initial.players.front().motion.position.x,
           "selected defensive actor moves toward the existing candidate target");
    expect(advanced.state.players[1].motion.position.x == initial.players[1].motion.position.x &&
           advanced.state.players[1].motion.position.y == initial.players[1].motion.position.y,
           "defensive command does not synthesize movement for another teammate");
    expect(advanced.ballActionEvents.empty(),
           "defensive movement does not synthesize a ball action");
}

void holdShapeExecutesExistingCoverCandidate() {
    defensiveShapeCommandsExecuteOnlyTheirSelectedLegalCandidate(
        TacticalCommandType::HoldShape, FootballIntentType::Cover, {4.0, 1.0});
}

void timeManagementExecutesExistingRecoverCandidate() {
    defensiveShapeCommandsExecuteOnlyTheirSelectedLegalCandidate(
        TacticalCommandType::TimeManagement, FootballIntentType::Recover, {4.0, -1.0});
}

void retainPossessionRequiresConfirmedPossessionAndLegalPassCandidate() {
    MatchState initial = makeMatch();
    const auto resolution = resolutionFor(TacticalCommandType::RetainPossession, 20U);
    const auto noPossession = selectTacticalDecisionCandidate(
        resolution, decisionContext(initial.players.front()), 5U,
        {defensiveCandidate(FootballIntentType::Pass, 32U, {8.0, 0.0}, 0.9)});
    expect(noPossession.status == TacticalDecisionStatus::NoLegalCandidate &&
           !noPossession.candidate.has_value(),
           "retain-possession cannot select a pass without confirmed possession");

    auto possessingContext = decisionContext(initial.players.front());
    possessingContext.hasPossession = true;
    const auto withPossession = selectTacticalDecisionCandidate(
        resolution, possessingContext, 5U,
        {
            defensiveCandidate(FootballIntentType::Pass, 33U, {8.0, 0.0}, 0.9),
            defensiveCandidate(FootballIntentType::Pass, 34U, {7.0, 1.0}, 0.7)
        });
    expect(withPossession.status == TacticalDecisionStatus::Applied &&
           withPossession.candidate.has_value() &&
           withPossession.candidate->targetEntityId == 33U,
           "retain-possession selects the lowest-risk legal pass candidate");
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


void twoSelectedActorsExecuteWithoutMovingUnselectedTeammates() {
    MatchState initial = makeMatch();
    std::vector<MatchPlayerCommand> commands;
    const MovementConfig movement{20.0, 8.0, 8.0, 12.0, false, 0.0};

    for (std::size_t index = 0U; index < 2U; ++index) {
        const auto& actor = initial.players[index];
        const auto candidate = FootballActionCandidate{
            FootballIntentType::Press,
            23U + index,
            {4.0 + static_cast<double>(index), 1.0},
            1.0, 0.8, 0.1, 0.0
        };
        const auto selected = selectTacticalDecisionCandidate(
            pressResolution(20U), decisionContext(actor), 5U, {candidate});
        expect(selected.status == TacticalDecisionStatus::Applied &&
               selected.candidate.has_value(),
               "each explicitly selected actor receives one legal press candidate");
        if (!selected.candidate) continue;

        const FootballCommandAdapterContext adapterContext{
            actor.id, actor.motion.position, actor.motion.headingRadians,
            movement, {0.5, 2.0}, false
        };
        commands.push_back(translateFootballCandidate(*selected.candidate, adapterContext));
    }

    expect(commands.size() == 2U,
           "only the two explicitly selected actors produce runtime commands");
    MatchRuntimeConfig runtimeConfig{};
    runtimeConfig.gravityAcceleration = 0.0;
    const auto advanced = advanceMatch(initial, 1.0 / 60.0, commands, runtimeConfig);
    expect(advanced.substepsExecuted == 1U,
           "multi-actor command batch executes in one authoritative fixed step");
    for (std::size_t index = 0U; index < 2U; ++index) {
        const double targetX = 4.0 + static_cast<double>(index);
        const double beforeDistance = std::abs(
            initial.players[index].motion.position.x - targetX);
        const double afterDistance = std::abs(
            advanced.state.players[index].motion.position.x - targetX);
        expect(afterDistance < beforeDistance,
               "each selected actor moves closer to its own candidate target");
    }
    for (std::size_t index = 2U; index < initial.players.size(); ++index) {
        expect(advanced.state.players[index].motion.position.x ==
                   initial.players[index].motion.position.x &&
               advanced.state.players[index].motion.position.y ==
                   initial.players[index].motion.position.y,
               "unselected teammate receives no synthesized coordination movement");
    }
    expect(advanced.ballActionEvents.empty(),
           "multi-actor pressing scenario does not invent a ball action");
}

}  // namespace

int main() {
    resolvedPressCandidateExecutesThroughMatchRuntime();
    holdShapeExecutesExistingCoverCandidate();
    timeManagementExecutesExistingRecoverCandidate();
    retainPossessionRequiresConfirmedPossessionAndLegalPassCandidate();
    expiredResolutionCannotReachRuntimeAsACommand();
    twoSelectedActorsExecuteWithoutMovingUnselectedTeammates();
    if (failures != 0) {
        std::cerr << failures << " tactical runtime integration assertion(s) failed\n";
        return 1;
    }
    std::cout << "Tactical runtime integration tests: all tests passed\n";
    return 0;
}
