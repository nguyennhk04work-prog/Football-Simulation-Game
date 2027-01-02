#include "FootballSimCore/PresentationSnapshot.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

MatchState makeState() {
    MatchState state{};
    state.timeSeconds = 1.0;
    state.ball = {99U, {{2.0, 3.0, 0.11}, 0.11}, {1.0, 0.0, 0.0}, 1.0};
    state.possession.playerId = 1U;
    for (std::uint64_t offset = 0U; offset < 22U; ++offset) {
        const std::uint64_t id = 22U - offset;
        MatchPlayerState player{};
        player.id = id;
        player.teamId = static_cast<std::uint8_t>(id <= 11U ? 0U : 1U);
        player.motion.position = {static_cast<double>(id), static_cast<double>(id) * 0.5};
        player.motion.velocity = {1.0, -1.0};
        player.motion.headingRadians = id == 1U ? 3.1 : 0.25;
        state.players.push_back(player);
    }
    return state;
}

bool sameSnapshot(const MatchPresentationSnapshot& lhs,
                   const MatchPresentationSnapshot& rhs) {
    if (lhs.timeSeconds != rhs.timeSeconds ||
        lhs.ball.ballId != rhs.ball.ballId ||
        lhs.ball.position.x != rhs.ball.position.x ||
        lhs.ball.position.y != rhs.ball.position.y ||
        lhs.ball.position.z != rhs.ball.position.z ||
        lhs.ball.velocity.x != rhs.ball.velocity.x ||
        lhs.ball.velocity.y != rhs.ball.velocity.y ||
        lhs.ball.velocity.z != rhs.ball.velocity.z ||
        lhs.ball.radius != rhs.ball.radius ||
        lhs.possessionPlayerId != rhs.possessionPlayerId ||
        lhs.players.size() != rhs.players.size()) {
        return false;
    }
    for (std::size_t index = 0U; index < lhs.players.size(); ++index) {
        const auto& a = lhs.players[index];
        const auto& b = rhs.players[index];
        if (a.playerId != b.playerId || a.teamId != b.teamId ||
            a.position.x != b.position.x || a.position.y != b.position.y ||
            a.velocity.x != b.velocity.x || a.velocity.y != b.velocity.y ||
            a.headingRadians != b.headingRadians) {
            return false;
        }
    }
    return true;
}

void smallSidedProfilesProduceInterpolatableAuthoritativeSnapshots() {
    MatchState state{};
    state.timeSeconds = 2.0;
    state.ball = {99U, {{1.0, 2.0, 0.11}, 0.11}, {0.5, 0.0, 0.0}, 1.0};
    state.possession.playerId = 1U;

    MatchPlayerState away{};
    away.id = 2U;
    away.teamId = 1U;
    away.motion.position = {2.0, 0.0};
    away.motion.velocity = {-1.0, 0.0};
    state.players.push_back(away);

    MatchPlayerState home{};
    home.id = 1U;
    home.teamId = 0U;
    home.motion.position = {0.0, 0.0};
    home.motion.velocity = {1.0, 0.0};
    state.players.push_back(home);

    const auto first = makePresentationSnapshot(state);
    expect(first.players.size() == 2U &&
           first.players[0].playerId == 1U &&
           first.players[1].playerId == 2U,
           "1v1 runtime state produces a stable ID-sorted presentation snapshot");

    auto nextState = state;
    nextState.timeSeconds += 1.0 / 60.0;
    nextState.players[0].motion.position.x -= 0.25;
    nextState.players[1].motion.position.x += 0.25;
    const auto second = makePresentationSnapshot(nextState);
    const auto middle = interpolatePresentationSnapshots(first, second, 0.5);
    expect(middle.players.size() == 2U &&
           std::abs(middle.players[0].position.x - 0.125) < 1e-12,
           "small-sided snapshots interpolate continuous player poses");

    auto invalidTeams = state;
    invalidTeams.players[1].teamId = 0U;
    bool rejected = false;
    try {
        (void)makePresentationSnapshot(invalidTeams);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    expect(rejected, "presentation snapshot still requires both teams to be represented");
}

void snapshotCopiesAndSortsWithoutMutatingSimulationState() {
    const auto state = makeState();
    const auto snapshot = makePresentationSnapshot(state);
    expect(snapshot.players.size() == 22U, "snapshot contains the full 22-player roster");
    expect(snapshot.players.front().playerId == 1U &&
           snapshot.players.back().playerId == 22U,
           "presentation roster is sorted by stable player ID");
    expect(state.players.front().id == 22U,
           "snapshot creation does not reorder authoritative MatchState");
    expect(state.players.front().motion.position.x == 22.0 &&
           state.players.back().id == 1U &&
           state.players.back().motion.position.x == 1.0,
           "snapshot creation leaves authoritative player identities and poses unchanged");
    expect(state.timeSeconds == 1.0 && state.ball.velocity.x == 1.0 &&
           state.possession.playerId == 1U,
           "snapshot creation leaves authoritative clock, ball and possession unchanged");
    expect(snapshot.ball.ballId == state.ball.id &&
           snapshot.ball.position.x == state.ball.sphere.center.x,
           "ball presentation state is copied from the authoritative match");
}

void interpolationUsesShortestHeadingArcAndCurrentDiscretePossession() {
    const auto previousState = makeState();
    auto currentState = previousState;
    currentState.timeSeconds = 1.0 + 1.0 / 60.0;
    currentState.possession.playerId = 2U;
    currentState.ball.sphere.center.x += 2.0;
    currentState.ball.velocity.x = 3.0;
    for (auto& player : currentState.players) {
        player.motion.position.x += 4.0;
        player.motion.velocity.x = 5.0;
        if (player.id == 1U) player.motion.headingRadians = -3.1;
    }

    auto previous = makePresentationSnapshot(previousState);
    auto current = makePresentationSnapshot(currentState);
    const auto previousBefore = previous;
    const auto currentBefore = current;
    auto middle = interpolatePresentationSnapshots(previous, current, 0.5);
    expect(sameSnapshot(previous, previousBefore) && sameSnapshot(current, currentBefore),
           "interpolation does not mutate either source presentation snapshot");
    expect(std::abs(middle.players.front().position.x - 3.0) < 1e-12,
           "player position is linearly interpolated");
    expect(std::abs(middle.ball.position.x - 3.0) < 1e-12,
           "ball position is linearly interpolated");
    expect(std::abs(std::abs(middle.players.front().headingRadians) - 3.14159265358979323846) < 0.05,
           "heading crosses the wrap boundary on the shortest arc");
    expect(middle.possessionPlayerId == 2U,
           "discrete possession is taken from the newer snapshot");

    middle.players.front().position.x += 500.0;
    middle.ball.position.y += 500.0;
    expect(sameSnapshot(previous, previousBefore) && sameSnapshot(current, currentBefore),
           "mutating the returned presentation value cannot write back to source snapshots");
}

void interpolationEndpointsAndInvalidInputsAreExplicit() {
    const auto first = makePresentationSnapshot(makeState());
    auto nextState = makeState();
    nextState.timeSeconds += 1.0 / 60.0;
    for (auto& player : nextState.players) {
        if (player.id == 1U) player.motion.position.x += 1.0;
    }
    const auto second = makePresentationSnapshot(nextState);

    const auto atStart = interpolatePresentationSnapshots(first, second, 0.0);
    const auto atEnd = interpolatePresentationSnapshots(first, second, 1.0);
    expect(atStart.players[0].position.x == first.players[0].position.x,
           "alpha zero returns previous continuous pose");
    expect(atEnd.players[0].position.x == second.players[0].position.x,
           "alpha one returns current continuous pose");

    bool rejectedAlpha = false;
    try {
        (void)interpolatePresentationSnapshots(first, second, 1.01);
    } catch (const std::invalid_argument&) {
        rejectedAlpha = true;
    }
    expect(rejectedAlpha, "out-of-range interpolation alpha is rejected");

    auto sameTime = second;
    sameTime.timeSeconds = first.timeSeconds;
    bool rejectedTime = false;
    try {
        (void)interpolatePresentationSnapshots(first, sameTime, 0.5);
    } catch (const std::invalid_argument&) {
        rejectedTime = true;
    }
    expect(rejectedTime, "non-advancing presentation timeline is rejected");
}

void invalidRostersAndNonFiniteStateAreRejected() {
    auto invalidRoster = makeState();
    invalidRoster.players[0].id = invalidRoster.players[1].id;
    bool rejectedRoster = false;
    try {
        (void)makePresentationSnapshot(invalidRoster);
    } catch (const std::invalid_argument&) {
        rejectedRoster = true;
    }
    expect(rejectedRoster, "duplicate player IDs are rejected");

    auto invalidBall = makeState();
    invalidBall.ball.sphere.center.x = std::numeric_limits<double>::infinity();
    bool rejectedBall = false;
    try {
        (void)makePresentationSnapshot(invalidBall);
    } catch (const std::invalid_argument&) {
        rejectedBall = true;
    }
    expect(rejectedBall, "non-finite ball presentation state is rejected");

    auto invalidPlayer = makeState();
    invalidPlayer.players.front().motion.position.y =
        std::numeric_limits<double>::quiet_NaN();
    bool rejectedPlayer = false;
    try {
        (void)makePresentationSnapshot(invalidPlayer);
    } catch (const std::invalid_argument&) {
        rejectedPlayer = true;
    }
    expect(rejectedPlayer, "non-finite player presentation transform is rejected");

    auto duplicateBallIdentity = makeState();
    duplicateBallIdentity.ball.id = 1U;
    bool rejectedBallIdentity = false;
    try {
        (void)makePresentationSnapshot(duplicateBallIdentity);
    } catch (const std::invalid_argument&) {
        rejectedBallIdentity = true;
    }
    expect(rejectedBallIdentity, "ball identity cannot collide with a player identity");

    auto invalidOwner = makeState();
    invalidOwner.possession.playerId = 999U;
    bool rejectedOwner = false;
    try {
        (void)makePresentationSnapshot(invalidOwner);
    } catch (const std::invalid_argument&) {
        rejectedOwner = true;
    }
    expect(rejectedOwner, "possession owner outside the roster is rejected");
}
}  // namespace

int main() {
    smallSidedProfilesProduceInterpolatableAuthoritativeSnapshots();
    snapshotCopiesAndSortsWithoutMutatingSimulationState();
    interpolationUsesShortestHeadingArcAndCurrentDiscretePossession();
    interpolationEndpointsAndInvalidInputsAreExplicit();
    invalidRostersAndNonFiniteStateAreRejected();
    if (failures != 0) {
        std::cerr << failures << " presentation snapshot assertion(s) failed\n";
        return 1;
    }
    std::cout << "Presentation snapshot tests: all tests passed\n";
}
