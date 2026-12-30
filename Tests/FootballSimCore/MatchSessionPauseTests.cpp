#include "FootballSimCore/MatchSessionPause.h"

#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void offlinePauseCommitsAtTickBoundaryAndFreezesFurtherTicks() {
    MatchSessionPauseController session(MatchSessionMode::OfflineSinglePlayer);
    expect(session.beginSimulationTick(), "running session permits an authoritative tick");
    expect(session.requestPause(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::Accepted,
           "offline owner can request pause");
    expect(session.snapshot().state == MatchSessionPauseState::PausePending,
           "pause request is pending until a safe boundary");
    expect(!session.beginSimulationTick(),
           "the first tick-boundary gate after pause request blocks the next tick");
    expect(session.snapshot().state == MatchSessionPauseState::Paused,
           "pause becomes authoritative at the boundary");
    expect(!session.beginSimulationTick(),
           "paused session blocks every subsequent authoritative tick");
}

void resumeIsCommittedAtBoundaryAndDoesNotReplayAQueuedTick() {
    MatchSessionPauseController session(MatchSessionMode::OfflineSinglePlayer);
    (void)session.requestPause(PauseRequester::OfflinePlayer);
    expect(!session.beginSimulationTick(), "pause request is committed before tick execution");
    expect(session.requestResume(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::Accepted,
           "offline owner can request resume");
    expect(session.snapshot().state == MatchSessionPauseState::ResumePending,
           "resume remains pending until the next tick boundary");
    expect(session.beginSimulationTick(),
           "first boundary after resume request permits exactly the next host-started tick");
    expect(session.snapshot().state == MatchSessionPauseState::Running,
           "resume becomes authoritative at the boundary");
}

void duplicateAndOpposingRequestsAreDeterministicAndIdempotent() {
    MatchSessionPauseController session(MatchSessionMode::OfflineSinglePlayer);
    expect(session.requestPause(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::Accepted, "first pause request accepted");
    const auto revision = session.snapshot().revision;
    expect(session.requestPause(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::AlreadyPending,
           "duplicate pause request is idempotent");
    expect(session.snapshot().revision == revision,
           "duplicate pause does not create a new revision");
    expect(session.requestResume(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::Accepted,
           "resume cancels a pause that has not reached its boundary");
    expect(session.snapshot().state == MatchSessionPauseState::Running,
           "cancelled pause leaves session running");
    expect(session.beginSimulationTick(),
           "cancelled pause does not consume or skip an authoritative tick");
}

void localMultiplayerSharesPauseAuthorityBetweenLocalPlayers() {
    MatchSessionPauseController session(MatchSessionMode::OfflineLocalMultiplayer);
    expect(session.requestPause(PauseRequester::LocalPlayerOne) ==
               MatchSessionRequestResult::Accepted,
           "local player one can request shared pause");
    expect(!session.beginSimulationTick(), "shared pause commits at the boundary");
    expect(session.requestResume(PauseRequester::LocalPlayerTwo) ==
               MatchSessionRequestResult::Accepted,
           "local player two can resume the shared session");
    expect(session.beginSimulationTick(), "shared session resumes at the boundary");
    expect(session.requestPause(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::Unauthorized,
           "single-player requester is not valid in local multiplayer");
}

void onlinePauseRequiresAuthoritativeServerAndCannotBeClientUnilaterallyDriven() {
    MatchSessionPauseController session(MatchSessionMode::OnlineAuthoritative);
    expect(session.requestPause(PauseRequester::LocalPlayerOne) ==
               MatchSessionRequestResult::Unauthorized,
           "a client player cannot unilaterally pause authoritative online simulation");
    expect(session.beginSimulationTick(), "unauthorized client request leaves simulation running");
    expect(session.requestPause(PauseRequester::ServerAuthority) ==
               MatchSessionRequestResult::Accepted,
           "server authority may request a policy-approved pause");
    expect(!session.beginSimulationTick(), "server pause commits at the safe boundary");
}

void terminalStateIsIrreversibleAndRejectsRequests() {
    MatchSessionPauseController session(MatchSessionMode::OfflineSinglePlayer);
    session.markTerminal();
    const auto revision = session.snapshot().revision;
    expect(!session.beginSimulationTick(), "terminal session never starts another tick");
    expect(session.requestResume(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::Terminal,
           "terminal session rejects resume");
    expect(session.requestPause(PauseRequester::OfflinePlayer) ==
               MatchSessionRequestResult::Terminal,
           "terminal session rejects pause");
    session.markTerminal();
    expect(session.snapshot().revision == revision,
           "repeated terminal transition is idempotent");
}

void unauthorizedAndInvalidRequestsDoNotMutateSession() {
    MatchSessionPauseController session(MatchSessionMode::OfflineSinglePlayer);
    const auto before = session.snapshot();
    expect(session.requestPause(PauseRequester::ServerAuthority) ==
               MatchSessionRequestResult::Unauthorized,
           "server requester cannot control an offline single-player session");
    expect(session.requestResume(PauseRequester::LocalPlayerOne) ==
               MatchSessionRequestResult::Unauthorized,
           "local multiplayer requester cannot control an offline single-player session");
    const auto after = session.snapshot();
    expect(after.state == before.state && after.revision == before.revision,
           "unauthorized requests leave state and revision unchanged");
}

}  // namespace

int main() {
    offlinePauseCommitsAtTickBoundaryAndFreezesFurtherTicks();
    resumeIsCommittedAtBoundaryAndDoesNotReplayAQueuedTick();
    duplicateAndOpposingRequestsAreDeterministicAndIdempotent();
    localMultiplayerSharesPauseAuthorityBetweenLocalPlayers();
    onlinePauseRequiresAuthoritativeServerAndCannotBeClientUnilaterallyDriven();
    terminalStateIsIrreversibleAndRejectsRequests();
    unauthorizedAndInvalidRequestsDoNotMutateSession();
    if (failures != 0) {
        std::cerr << failures << " MatchSession pause assertion(s) failed\n";
        return 1;
    }
    std::cout << "MatchSession pause lifecycle tests: all tests passed\n";
}
