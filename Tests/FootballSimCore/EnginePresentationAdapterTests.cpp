#include "FootballSimCore/EnginePresentationAdapter.h"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) <= 1e-10, message);
}

MatchState makeState() {
    MatchState state{};
    state.timeSeconds = 12.5;
    state.ball = {99U, {{2.0, -3.0, 0.11}, 0.11}, {1.0, -2.0, 0.5}, 1.0};
    state.possession.playerId = 7U;
    for (std::uint64_t i = 0U; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = 22U - i;
        player.teamId = static_cast<std::uint8_t>(player.id <= 11U ? 0U : 1U);
        player.motion.position = {
            static_cast<double>(player.id),
            -static_cast<double>(player.id) * 0.5
        };
        player.motion.velocity = {2.0, -1.0};
        player.motion.headingRadians = 0.25;
        state.players.push_back(player);
    }
    return state;
}

void mapsTickRosterBallAndPossessionIntoEngineUnits() {
    const MatchState state = makeState();
    const PresentationCoordinateConfig coordinates{100.0, {1000.0, -2000.0, 50.0}};
    const auto engine = makeEnginePresentationSnapshot(42U, state, coordinates, -0.25);

    expect(engine.tick == 42U, "fixed-step tick identity is preserved");
    expect(engine.players.size() == 22U, "engine snapshot contains all 22 players");
    expect(engine.players.front().playerId == 1U &&
           engine.players.back().playerId == 22U,
           "engine snapshot preserves canonical player-ID ordering");
    expect(engine.possessionPlayerId == 7U,
           "discrete possession identity is preserved");
    near(engine.timeSeconds, 12.5, "match timeline is preserved");

    const auto& first = engine.players.front();
    expect(first.teamId == 0U, "team identity is preserved");
    near(first.position.x, 1100.0, "player X includes scale and world origin");
    near(first.position.y, -2050.0, "player Y includes scale and world origin");
    near(first.position.z, 25.0, "explicit Core ground height maps to engine Z");
    near(first.velocity.x, 200.0, "player velocity X maps to engine units");
    near(first.velocity.y, -100.0, "player velocity Y maps to engine units");
    near(first.velocity.z, 0.0, "planar player velocity has zero vertical component");
    near(first.headingRadians, 0.25, "heading remains in radians");

    expect(engine.ball.ballId == 99U, "ball identity is preserved");
    near(engine.ball.position.x, 1200.0, "ball X maps through engine origin");
    near(engine.ball.position.y, -2300.0, "ball Y maps through engine origin");
    near(engine.ball.position.z, 61.0, "ball Z maps through engine origin");
    near(engine.ball.velocity.x, 100.0, "ball velocity maps to engine units");
    near(engine.ball.velocity.y, -200.0, "ball velocity maps to engine units");
    near(engine.ball.velocity.z, 50.0, "ball vertical velocity maps to engine units");
    near(engine.ball.radius, 11.0, "ball radius maps to engine units");

    expect(state.players.front().id == 22U && state.ball.sphere.center.x == 2.0,
           "engine snapshot conversion does not mutate Core state");
}

void rejectsInvalidGroundHeightAndMappedOverflow() {
    const auto state = makeState();
    const PresentationCoordinateConfig coordinates{100.0, {}};
    bool rejectedGround = false;
    try {
        (void)makeEnginePresentationSnapshot(
            1U, state, coordinates, std::numeric_limits<double>::infinity());
    } catch (const std::invalid_argument&) {
        rejectedGround = true;
    }
    expect(rejectedGround, "non-finite Core ground height is rejected");

    auto oversizedBall = state;
    oversizedBall.ball.sphere.center = {};
    oversizedBall.ball.sphere.radius = 2.0;
    oversizedBall.ball.velocity = {};
    for (auto& player : oversizedBall.players) {
        player.motion.position = {};
        player.motion.velocity = {};
    }
    const PresentationCoordinateConfig overflow{std::numeric_limits<double>::max(), {}};
    bool rejectedRadius = false;
    try {
        (void)makeEnginePresentationSnapshot(2U, oversizedBall, overflow, 0.0);
    } catch (const std::invalid_argument&) {
        rejectedRadius = true;
    }
    expect(rejectedRadius, "mapped ball radius overflow is rejected");
}

}  // namespace

int main() {
    mapsTickRosterBallAndPossessionIntoEngineUnits();
    rejectsInvalidGroundHeightAndMappedOverflow();
    if (failures != 0) {
        std::cerr << failures << " EnginePresentationAdapter test(s) failed\n";
        return 1;
    }
    std::cout << "All EnginePresentationAdapter tests passed\n";
    return 0;
}
