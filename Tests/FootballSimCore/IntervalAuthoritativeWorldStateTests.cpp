#include "FootballSimCore/IntervalAuthoritativeWorldState.h"
#include "FootballSimCore/CollisionResponse.h"

#include <iostream>
#include <limits>
#include <string_view>
#include <type_traits>

using namespace footballsim::detail;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

IntervalAuthoritativeBodyState makeBody() {
    return {
        {{{1.0L, 1.0L}, {2.0L, 2.0L}, {3.0L, 3.0L}},
         {{4.0L, 4.0L}, {-2.0L, -2.0L}, {0.5L, 0.5L}}},
        {{0.0L, 0.0L}, {0.0L, 0.0L}, {-9.8L, -9.8L}},
        {1.0L, 1.0L},
        {0.11L, 0.11L}
    };
}

IntervalAuthoritativeWorldInput makeInput() {
    const IntervalVector3 start{{0.0L, 0.0L}, {0.0L, 0.0L}, {0.0L, 0.0L}};
    const IntervalVector3 end{{0.0L, 0.0L}, {0.0L, 0.0L}, {1.0L, 1.0L}};
    IntervalAuthoritativeWorldInput input{};
    input.durationSeconds = {0.0L, 0.016L};
    input.ball = makeBody();
    input.restitution = {0.5L, 0.5L};
    input.frictionCoefficient = {0.2L, 0.2L};
    input.maxContactIterations = 8;
    input.players.push_back({
        42U, {start, end, {0.3L, 0.3L}}, makeBody(), {}
    });
    return input;
}

void testValidWorldStatePreservesAllEnclosures() {
    const auto input = makeInput();
    expect(isValidIntervalAuthoritativeWorldInput(input),
           "finite interval world input is structurally valid");
    const auto state = makeIntervalAuthoritativeWorldState(input);
    expect(state.has_value(), "valid input creates authoritative interval state");
    if (!state) return;

    expect(state->status == IntervalAuthoritativeWorldStatus::Ready,
           "new state is explicitly Ready, not Completed");
    expect(state->elapsedSeconds.lower == 0.0L &&
           state->elapsedSeconds.upper == 0.0L,
           "elapsed time begins at exact zero");
    expect(state->remainingSeconds.lower == input.durationSeconds.lower &&
           state->remainingSeconds.upper == input.durationSeconds.upper,
           "remaining physical-time enclosure is preserved");
    expect(state->ball.motion.position.x.lower == input.ball.motion.position.x.lower &&
           state->ball.motion.position.x.upper == input.ball.motion.position.x.upper,
           "ball position enclosure is copied without scalar projection");
    expect(state->players.size() == 1U &&
           state->players[0].capsule.segmentEnd.z.lower == 1.0L &&
           state->players[0].capsule.segmentEnd.z.upper == 1.0L,
           "player capsule endpoint enclosure is preserved");
}

void testInvalidAndUnboundedIntervalsFailClosed() {
    auto input = makeInput();
    input.ball.motion.velocity.x = {2.0L, 1.0L};
    expect(!isValidIntervalAuthoritativeWorldInput(input),
           "reversed body interval is rejected");
    expect(!makeIntervalAuthoritativeWorldState(input),
           "invalid body interval cannot create authoritative state");

    input = makeInput();
    input.durationSeconds = {0.0L, std::numeric_limits<long double>::infinity()};
    expect(!isValidIntervalAuthoritativeWorldInput(input),
           "unbounded duration is rejected");

    input = makeInput();
    input.players[0].capsule.radius = {0.0L, 0.3L};
    expect(!isValidIntervalAuthoritativeWorldInput(input),
           "capsule radius touching zero is rejected");

    input = makeInput();
    input.restitution = {0.2L, 1.1L};
    expect(!isValidIntervalAuthoritativeWorldInput(input),
           "restitution interval outside physical range is rejected");

    input = makeInput();
    input.frictionCoefficient = {-0.1L, 0.2L};
    expect(!isValidIntervalAuthoritativeWorldInput(input),
           "negative friction coefficient enclosure is rejected");
}

void testNominalScalarProjectionIsNotAnAuthoritativeInput() {
    // Compile-time API contract: the authoritative input accepts interval body
    // states only. It has no overload taking CollisionBodyState or Vec3.
    static_assert(!std::is_convertible_v<footballsim::CollisionBodyState,
                                         IntervalAuthoritativeBodyState>);
    static_assert(!std::is_convertible_v<footballsim::Vec3, IntervalVector3>);
    expect(true, "legacy scalar snapshots have no implicit authoritative conversion");
}
}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) {
        std::cerr << "Unsupported interval environment; refusing uncertified test execution\n";
        return 1;
    }
    testValidWorldStatePreservesAllEnclosures();
    testInvalidAndUnboundedIntervalsFailClosed();
    testNominalScalarProjectionIsNotAnAuthoritativeInput();
    if (failures != 0) {
        std::cerr << failures << " interval authoritative world state test(s) failed\n";
        return 1;
    }
    std::cout << "All interval authoritative world state tests passed\n";
    return 0;
}
