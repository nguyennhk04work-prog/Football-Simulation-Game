#include "FootballSimCore/MatchRuntime.h"

#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-8, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}

MatchState makeState() {
    MatchState state{};
    state.ball = {99U, {{0.0, 0.0, 5.0}, 0.11}, {0.0, 0.0, 0.0}, 1.0};
    for (std::uint64_t i = 0; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {static_cast<double>(i % 11U) * 4.0,
                                  static_cast<double>(i / 11U) * 20.0};
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    return state;
}


MatchState makeScenarioState(std::size_t team0Count, std::size_t team1Count) {
    MatchState state{};
    state.ball = {99U, {{0.0, 0.0, 5.0}, 0.11}, {0.0, 0.0, 0.0}, 1.0};
    std::uint64_t playerId = 1U;
    for (std::size_t team = 0U; team < 2U; ++team) {
        const std::size_t teamCount = team == 0U ? team0Count : team1Count;
        for (std::size_t index = 0U; index < teamCount; ++index) {
            MatchPlayerState player{};
            player.id = playerId++;
            player.teamId = static_cast<std::uint8_t>(team);
            player.motion.position = {static_cast<double>(index), static_cast<double>(team) * 10.0};
            player.movement = {20.0, 8.0, 8.0, 12.0};
            state.players.push_back(player);
        }
    }
    return state;
}

void testRosterValidationRequiresElevenPerTeam() {
    MatchState state = makeState();
    state.players.pop_back();
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "default full-match profile rejects incomplete 22-player roster");
    state = makeState();
    state.players.back().teamId = 0U;
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "default full-match profile rejects unbalanced team roster");

    for (const std::size_t playersPerTeam : {1U, 2U, 5U}) {
        MatchRuntimeConfig config{};
        config.expectedTeamPlayerCounts = {playersPerTeam, playersPerTeam};
        const auto scenario = makeScenarioState(playersPerTeam, playersPerTeam);
        const auto result = advanceMatch(scenario, 1.0 / 60.0, {}, config);
        expect(result.substepsExecuted == 1U,
               "configured small-sided scenario advances one fixed step");
        expect(result.state.players.size() == playersPerTeam * 2U,
               "small-sided scenario preserves its configured roster");
    }


    MatchRuntimeConfig redCardProfile{};
    redCardProfile.expectedTeamPlayerCounts = {10U, 11U};
    const auto unevenScenario = advanceMatch(makeScenarioState(10U, 11U), 1.0 / 60.0, {}, redCardProfile);
    expect(unevenScenario.state.players.size() == 21U,
           "configured uneven 10v11 roster is supported without inventing a dismissal event");

    MatchRuntimeConfig mismatchedProfile{};
    mismatchedProfile.expectedTeamPlayerCounts = {2U, 2U};
    throws([&] {
        (void)advanceMatch(makeScenarioState(1U, 1U), 1.0 / 60.0, {}, mismatchedProfile);
    }, "runtime rejects a roster that does not match its explicit scenario profile");
}

void testFixedStepAndBacklogAreDeterministic() {
    const MatchState initial = makeState();
    MatchRuntimeConfig config{};
    config.maxSubstepsPerAdvance = 2U;
    const auto first = advanceMatch(initial, 3.0 / 60.0, {}, config);
    expect(first.substepsExecuted == 2U, "runtime respects maximum substeps per call");
    near(first.state.timeSeconds, 2.0 / 60.0, "match clock advances by executed fixed steps");
    near(first.state.accumulatedSeconds, 1.0 / 60.0, "unprocessed time remains in accumulator");

    const auto second = advanceMatch(first.state, 0.0, {}, config);
    expect(second.substepsExecuted == 1U, "runtime drains retained backlog on a later call");
    near(second.state.timeSeconds, 3.0 / 60.0, "backlog drain advances match clock exactly");
    near(second.state.accumulatedSeconds, 0.0, "backlog is fully consumed");
}

void testDecimalFixedStepRatiosDoNotDeferACompletedTick() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 3U;
    config.gravityAcceleration = 0.0;
    const auto result = advanceMatch(makeState(), 0.3, {}, config);
    expect(result.substepsExecuted == 3U,
           "0.3 seconds at a 0.1-second fixed step executes all three ticks");
    near(result.state.timeSeconds, 0.3,
         "decimal fixed-step match clock advances by the requested three ticks");
    near(result.state.accumulatedSeconds, 0.0,
         "roundoff-sized negative remainder is normalized to zero");

    config.maxSubstepsPerAdvance = 2U;
    const auto capped = advanceMatch(makeState(), 0.3, {}, config);
    expect(capped.substepsExecuted == 2U,
           "decimal fixed-step workload still respects the per-call substep cap");
    near(capped.state.accumulatedSeconds, 0.1,
         "unexecuted decimal backlog is retained after reaching the substep cap");
    const auto drained = advanceMatch(capped.state, 0.0, {}, config);
    expect(drained.substepsExecuted == 1U,
           "retained decimal backlog drains as one later fixed step");
    near(drained.state.accumulatedSeconds, 0.0,
         "decimal backlog drains without leaving a roundoff-sized residual");
}

void testPlayerCommandAdvancesMotion() {
    MatchState state = makeState();
    const auto originalX = state.players.front().motion.position.x;
    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players.front().id, {{10.0, 0.0}, 0.0, 0.0}}});
    expect(result.substepsExecuted == 1U, "one fixed substep executes");
    expect(result.state.players.front().motion.position.x > originalX,
           "player command drives deterministic player motion");
    expect(state.players.front().motion.position.x == originalX,
           "advanceMatch does not mutate caller-owned state");
}

void testRuntimeReportsGoalCrossingFromAuthoritativeTrajectory() {
    MatchState state = makeState();
    state.ball.sphere.center = {49.0, 0.0, 1.0};
    state.ball.velocity = {120.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.goals.push_back({10U, 1U, 50.0, 1, 3.66, 0.0, 2.44});
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.goalCrossings.size() == 1U,
           "runtime reports one goal crossing from its authoritative WorldStep trajectory");
    if (!result.goalCrossings.empty()) {
        expect(result.goalCrossings.front().crossing.goalId == 10U &&
               result.goalCrossings.front().crossing.defendingTeamId == 1U,
               "runtime goal crossing preserves configured goal identity and defending team");
        near(result.goalCrossings.front().timeSeconds, 1.11 / 120.0,
             "runtime goal crossing is timestamped within the fixed step");
    }
    expect(!result.ballTrajectory.empty(),
           "match advance exposes the trajectory used for goal detection");
    if (!result.ballTrajectory.empty()) {
        near(result.ballTrajectory.front().startTimeSeconds, 0.0,
             "first match trajectory segment uses match-relative time");
    }
}

void testGoalCrossingsUseDeterministicTimeAndGoalIdOrder() {
    MatchState state = makeState();
    state.ball.sphere.center = {49.0, 0.0, 1.0};
    state.ball.velocity = {120.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.goals.push_back({20U, 1U, 50.0, 1, 3.66, 0.0, 2.44});
    config.goals.push_back({10U, 1U, 50.0, 1, 3.66, 0.0, 2.44});
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.goalCrossings.size() == 2U,
           "runtime reports both configured goal crossings");
    if (result.goalCrossings.size() == 2U) {
        expect(result.goalCrossings[0].crossing.goalId == 10U &&
               result.goalCrossings[1].crossing.goalId == 20U,
               "equal-time goal crossings are ordered by goal identifier");
        near(result.goalCrossings[0].timeSeconds, result.goalCrossings[1].timeSeconds,
             "same-plane goals cross at the same match time");
    }
}

void testSharedBallSurfaceConfigOverridesWorldStepCoefficients() {
    MatchState state = makeState();
    state.ball.sphere.center = {100.0, 100.0, 0.12};
    state.ball.velocity = {1.0, 0.0, -1.0};
    MatchRuntimeConfig config{};
    config.gravityAcceleration = 0.0;
    config.ballSurface = BallSurfaceConfig{0.0, 1.0, 0.0, 1.0};
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    near(result.state.ball.velocity.z, 0.0,
         "shared surface restitution is applied by authoritative WorldStep");
    near(result.state.ball.velocity.x, 0.0,
         "shared surface dynamic friction is applied by authoritative WorldStep");
}

void testInvalidSharedBallSurfaceConfigIsRejected() {
    MatchRuntimeConfig config{};
    config.ballSurface = BallSurfaceConfig{1.1, 1.0, 0.0, 0.0};
    throws([&] { (void)advanceMatch(makeState(), 1.0 / 60.0, {}, config); },
           "shared surface restitution outside [0, 1] is rejected");
}

void testBallGravityAndClockAdvanceTogether() {
    MatchState state = makeState();
    const auto result = advanceMatch(state, 1.0 / 60.0, {});
    near(result.state.timeSeconds, 1.0 / 60.0, "match clock advances one fixed step");
    expect(result.state.ball.sphere.center.z < state.ball.sphere.center.z,
           "ball integrates gravity during match fixed step");
    expect(result.state.ball.velocity.z < 0.0,
           "ball velocity receives gravity during match fixed step");
}



void testRestingBallRemainsSupportedAcrossConsecutiveFixedSteps() {
    MatchState state = makeState();
    state.ball.sphere.center = {100.0, 100.0, state.ball.sphere.radius};
    state.ball.velocity = {1.0, 0.0, 0.0};
    const auto result = advanceMatch(state, 2.0 / 60.0, {});    expect(result.substepsExecuted == 2U,           "runtime executes consecutive steps while ball rests on the pitch");
    near(result.state.ball.sphere.center.z, state.ball.sphere.radius,
         "ground support prevents gravity from pushing a resting ball into the plane");
    near(result.state.timeSeconds, 2.0 / 60.0,
         "match clock continues while the ball remains ground-supported");
}

void testRuntimeAcquiresPossessionAndEmitsFirstTouchEvent() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.5, 0.0, 0.5};
    state.ball.velocity = {2.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.possession.firstTouchVelocityRetention = 0.0;
    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.state.possession.playerId == state.players.front().id,
           "runtime assigns nearby player as ball owner");
    expect(result.possessionEvents.size() == 1U,
           "runtime emits one possession transition event");
    expect(result.possessionEvents.front().event == PossessionEventType::Acquired,
           "runtime reports possession acquisition");
    near(result.state.ball.velocity.x, 0.0,         "first touch adjusts ball velocity to the receiving player");
}

void testAccumulatorRejectsUnrepresentableElapsedTimeAndStepDrain() {
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 0.1;
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;

    MatchState state = makeState();
    state.accumulatedSeconds = 1.0e16;
    throws([&] { (void)advanceMatch(state, 0.1, {}, config); },
           "runtime rejects elapsed time that would be rounded away by the accumulator");
    throws([&] { (void)advanceMatch(state, 0.0, {}, config); },
           "runtime rejects a fixed-step drain that cannot change the stored accumulator");
}

void testMaxContactIterationCountCannotOverflowTrajectoryReserve() {
    MatchRuntimeConfig config{};
    config.maxContactIterations = std::numeric_limits<std::size_t>::max();
    throws([&] { (void)advanceMatch(makeState(), 0.0, {}, config); },
           "runtime rejects a contact iteration count that would overflow trajectory reserve sizing");
}

void testClockRejectsFixedStepThatCannotAdvanceRepresentableTime() {
    MatchState state = makeState();
    state.timeSeconds = 1.0e16;
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "runtime rejects a fixed step that rounds away and cannot advance the match clock");
}

void testTinyPositiveBallInverseMassDoesNotOverflowPossessionSetup() {
    MatchState state = makeState();
    state.ball.inverseMass = std::numeric_limits<double>::denorm_min();
    const auto result = advanceMatch(state, 1.0 / 60.0, {});
    expect(result.substepsExecuted == 1U,
           "runtime accepts finite positive subnormal inverse mass without reciprocal overflow");
    expect(result.state.ball.velocity.isFinite(),
           "subnormal inverse mass leaves finite ball velocity");
}

void testRuntimeRejectsPossessionOwnerOutsideRoster() {    MatchState state = makeState();    state.possession.playerId = 999U;
    throws([&] { (void)advanceMatch(state, 0.0, {}); },
           "runtime rejects possession owner outside roster");
}

void testCommandValidation() {
    const MatchState state = makeState();
    throws([&] {
        (void)advanceMatch(state, 1.0 / 60.0,
            {{1U, {}}, {1U, {}}});
    }, "runtime rejects duplicate player commands");
    throws([&] {
        (void)advanceMatch(state, 1.0 / 60.0, {{1000U, {}}});
    }, "runtime rejects commands for unknown players");
    throws([&] {
        (void)advanceMatch(state, -0.1, {});
    }, "runtime rejects negative elapsed time");
    throws([&] {
        (void)advanceMatch(state, 0.0,
            {{1U, {{std::numeric_limits<double>::quiet_NaN(), 0.0}, {}, 0.0}}});
    }, "runtime validates commands even when no fixed substep is ready");}
void testConfiguredCarryAnchorFollowsPlayerTranslation() {
    MatchState state = makeScenarioState(1U, 1U);
    state.players[0].movement = {1.0, 2.0, 8.0, 1.0};
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.6, 0.0, 0.11};

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    config.ballCarryAnchor = BallCarryAnchorConfig{{0.6, 0.0}};

    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {{1.0, 0.0}, 0.0, 0.0}}}, config);
    const auto& owner = result.state.players[0];
    near(result.state.ball.sphere.center.x - owner.motion.position.x, 0.6,
         "carry anchor preserves its configured forward offset while the player moves");
    near(result.state.ball.sphere.center.y - owner.motion.position.y, 0.0,
         "carry anchor preserves its configured lateral offset");
    near(result.state.ball.velocity.x, owner.motion.velocity.x,         "ball inherits owner translation velocity through the anchor");
    near(result.state.ball.sphere.center.z, config.groundHeight + result.state.ball.sphere.radius,
         "carry anchor keeps ball center on the configured ground plane");
}

void testConfiguredCarryAnchorRotatesWithPlayerHeading() {
    MatchState state = makeScenarioState(1U, 1U);
    state.players[0].movement = {0.0, 1.0, 6.2831853071795864769, 1.0};
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.6, 0.0, 0.11};

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    config.ballCarryAnchor = BallCarryAnchorConfig{{0.6, 0.0}};

    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {{}, 1.5707963267948966192, 0.0}}}, config);
    const double expectedHeading = 6.2831853071795864769 / 60.0;
    const double relativeX = result.state.ball.sphere.center.x -        result.state.players[0].motion.position.x;
    const double relativeY = result.state.ball.sphere.center.y -
        result.state.players[0].motion.position.y;
    near(relativeX, 0.6 * std::cos(expectedHeading),
         "carry anchor rotates its local forward offset with player heading");
    near(relativeY, 0.6 * std::sin(expectedHeading),
         "carry anchor rotation produces the expected lateral offset");
}

void testSuccessfulKickOverridesCarryAnchorAndReleasesOwner() {
    MatchState state = makeScenarioState(1U, 1U);
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.6, 0.0, 0.11};

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {2.0, 0.0, 0.0};
    action.action.ballMass = 1.0;
    action.foot = {{0.6, 0.0, 0.11}, {0.6, 0.0, 0.11}, 0.2};

    MatchRuntimeConfig config{};    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    config.possession.reacquisitionCooldownSeconds = 0.5;
    config.ballCarryAnchor = BallCarryAnchorConfig{{0.6, 0.0}};

    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {}, action}}, config);
    expect(result.ballActionEvents.size() == 1U &&
           result.ballActionEvents.front().action.applied,
           "foot-contact kick applies while carry anchor is enabled");
    expect(!result.state.possession.playerId,
           "successful kick releases possession instead of reattaching the carry anchor");
    expect(result.state.possession.recentlyReleasedPlayerId == state.players[0].id,
           "successful kick records the releasing owner");
    expect(result.state.ball.velocity.x > 0.0,
           "kick impulse overrides the kinematic carry velocity");
}

void testCarryAnchorRejectsCapsuleOverlapAndRetentionEscape() {
    MatchState state = makeScenarioState(1U, 1U);
    state.possession.playerId = state.players[0].id;
    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.ballCarryAnchor = BallCarryAnchorConfig{{0.2, 0.0}};
    throws([&] { (void)advanceMatch(state, 0.0, {}, config); },
           "carry anchor inside owner capsule clearance is rejected");

    config.ballCarryAnchor = BallCarryAnchorConfig{{2.0, 0.0}};
    throws([&] { (void)advanceMatch(state, 0.0, {}, config); },
           "carry anchor outside possession retention radius is rejected");
}

void testMovingFootProxySweepsAndSplitsTheAuthoritativeFixedStep() {
    MatchState state = makeScenarioState(1U, 1U);
    state.players[0].movement = {0.0, 0.0, 8.0, 0.0};
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.6, 0.22, 0.11};
    state.ball.velocity = {};

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {2.0, 0.0, 0.0};
    action.action.ballMass = 1.0;

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    config.possession.reacquisitionCooldownSeconds = 0.5;
    config.ballFootProxy = BallFootProxyConfig{{0.6, 0.0}, 0.11, 0.0, 0.1};

    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {{}, 1.5707963267948966192, 0.0}, action}}, config);
    expect(result.ballActionEvents.size() == 1U &&
           result.ballActionEvents.front().contact.has_value() &&
           result.ballActionEvents.front().action.applied,
           "moving player-local foot proxy applies a kick only after swept contact");
    expect(!result.state.possession.playerId,
           "successful moving-foot kick releases possession");
    expect(result.state.ball.velocity.x > 1.9,
           "moving-foot kick impulse is applied at the verified impact state");
    expect(result.ballTrajectory.size() >= 2U,
           "fixed step is split into pre-impact and post-impact WorldStep trajectories");
    if (result.ballTrajectory.size() >= 2U) {
        near(result.ballTrajectory.front().startTimeSeconds, 0.0,
             "pre-impact trajectory retains the fixed-step origin");
        expect(result.ballTrajectory.back().startTimeSeconds > 0.0,
               "post-impact trajectory starts at the swept contact time");
    }
    MatchState bouncedState = makeScenarioState(1U, 1U);
    bouncedState.players[0].motion.velocity = {-20.0, 0.0};    bouncedState.players[0].movement = {0.0, 20.0, 0.0, 0.0};
    bouncedState.players[1].motion.position = {0.0, 2.0};
    bouncedState.players[1].inverseMass = 0.0;
    bouncedState.possession.playerId = bouncedState.players[0].id;
    bouncedState.ball.sphere.center = {-0.41, 2.0, 0.9};
    bouncedState.ball.velocity = {10.0, 0.0, 0.0};
    MatchRuntimeConfig bouncedConfig{};
    bouncedConfig.expectedTeamPlayerCounts = {1U, 1U};
    bouncedConfig.maxSubstepsPerAdvance = 1U;
    bouncedConfig.restitution = 1.0;
    bouncedConfig.frictionCoefficient = 0.0;
    bouncedConfig.possession.reacquisitionCooldownSeconds = 0.5;
    bouncedConfig.ballFootProxy =
        BallFootProxyConfig{{-0.15, 2.0}, 0.9, 0.0, 0.1};
    const auto bounced = advanceMatch(bouncedState, 1.0 / 60.0,
        {{bouncedState.players[0].id, {}, action}}, bouncedConfig);
    const auto blockerContact = std::find_if(
        bounced.contactEvents.begin(), bounced.contactEvents.end(),
        [&](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player &&
                   event.playerId == bouncedState.players[1].id;
        });
    expect(blockerContact != bounced.contactEvents.end(),
           "moving-foot scenario contains an authoritative WorldStep opponent collision");
    expect(bounced.ballActionEvents.size() == 1U &&
           bounced.ballActionEvents.front().contact &&
           bounced.ballActionEvents.front().action.applied,
           "moving foot proxy can contact the ball on a post-collision trajectory segment");
    expect(bounced.ballTrajectory.size() >= 2U,
           "post-collision foot contact preserves pre-impact and post-action segments");
    if (blockerContact != bounced.contactEvents.end() &&
        bounced.ballTrajectory.size() >= 2U) {
        expect(bounced.ballTrajectory[1].startTimeSeconds >
                   blockerContact->timeSeconds,
               "piecewise foot sweep applies after the opponent collision timestamp");
    }

    MatchState missState = makeScenarioState(1U, 1U);
    missState.players[0].movement = {0.0, 0.0, 8.0, 0.0};
    missState.possession.playerId = missState.players[0].id;
    missState.ball.sphere.center = {0.6, 0.4, 0.11};
    missState.ball.velocity = {};    const auto miss = advanceMatch(missState, 1.0 / 60.0,
        {{missState.players[0].id, {{}, 1.5707963267948966192, 0.0}, action}}, config);
    expect(miss.ballActionEvents.size() == 1U &&
           !miss.ballActionEvents.front().contact &&
           !miss.ballActionEvents.front().action.applied,
           "moving-foot sweep does not apply an action when the proxy misses");
    near(miss.state.ball.velocity.length(), 0.0,
         "missed moving-foot action leaves ball velocity unchanged");
    expect(miss.state.possession.playerId == missState.players[0].id,
           "missed moving-foot action preserves possession");
}

void testMovingFootActionPrecedesAndRecomputesLaterWorldCollision() {
    MatchState state = makeScenarioState(1U, 1U);
    state.players[0].movement = {0.0, 0.0, 8.0, 0.0};
    state.players[1].motion.position = {1.1, 0.205};
    state.players[1].inverseMass = 0.0;
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.6, 0.205, 0.9};
    state.ball.velocity = {};

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {100.0, 0.0, 0.0};
    action.action.ballMass = 1.0;

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;
    config.maxContactIterations = 8U;
    config.gravityAcceleration = 0.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.possession.reacquisitionCooldownSeconds = 0.5;
    config.ballFootProxy = BallFootProxyConfig{{0.6, 0.0}, 0.9, 0.0, 0.1};

    const auto result = advanceMatch(
        state, config.fixedStepSeconds,
        {{state.players[0].id, {{}, 1.5707963267948966192, 0.0}, action}},
        config);
    const auto laterOpponentContact = std::find_if(
        result.contactEvents.begin(), result.contactEvents.end(),        [&](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player &&                   event.playerId == state.players[1].id;
        });

    expect(result.ballActionEvents.size() == 1U &&
           result.ballActionEvents.front().contact.has_value() &&
           result.ballActionEvents.front().action.applied,
           "moving-foot kick applies before the later WorldStep opponent collision");
    expect(laterOpponentContact != result.contactEvents.end(),
           "post-kick remainder is resimulated and detects the later opponent collision");
    if (laterOpponentContact != result.contactEvents.end()) {
        expect(laterOpponentContact->timeSeconds > 0.0,
               "later opponent collision retains its original fixed-step timestamp");
    }
    expect(result.state.ball.velocity.x < 0.0,
           "later WorldStep collision responds to the post-kick ball velocity");
    expect(!result.state.possession.playerId &&
           result.state.possession.recentlyReleasedPlayerId == state.players[0].id,
           "kick releases possession once before the later collision is resolved");
}

void testMultipleWorldCollisionsAreResolvedBeforeMovingFootContact() {
    MatchState state = makeScenarioState(1U, 2U);
    state.players[0].motion.position = {-0.6, 0.0};
    state.players[1].motion.position = {0.6, 0.25};
    state.players[2].motion.position = {-0.6, 0.25};
    state.players[1].inverseMass = 0.0;
    state.players[2].inverseMass = 0.0;
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.0, 0.25, 0.9};
    state.ball.velocity = {100.0, 0.0, 0.0};

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {2.0, 0.0, 0.0};
    action.action.ballMass = 1.0;

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 2U};
    config.maxSubstepsPerAdvance = 1U;
    config.maxContactIterations = 8U;
    config.gravityAcceleration = 0.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.possession.retentionRadius = 2.0;
    config.possession.maxRelativeSpeed = 200.0;
    config.ballFootProxy = BallFootProxyConfig{{0.6, 0.0}, 0.9, 0.0, 0.1};

    const auto result = advanceMatch(
        state, config.fixedStepSeconds,
        {{state.players[0].id, {{}, 1.5707963267948966192, 0.0}, action}},
        config);
    const auto firstBlocker = std::find_if(
        result.contactEvents.begin(), result.contactEvents.end(),
        [&](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player &&
                   event.playerId == state.players[1].id;
        });
    const auto secondBlocker = std::find_if(
        result.contactEvents.begin(), result.contactEvents.end(),
        [&](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player &&
                   event.playerId == state.players[2].id;
        });

    expect(firstBlocker != result.contactEvents.end() &&
           secondBlocker != result.contactEvents.end(),
           "scheduler resolves both opposing player collisions before the foot TOI");
    if (firstBlocker != result.contactEvents.end() &&
        secondBlocker != result.contactEvents.end()) {
        expect(firstBlocker->timeSeconds < secondBlocker->timeSeconds,
               "multiple world contacts retain their chronological order");
        expect(result.ballTrajectory.size() >= 3U &&
               result.ballTrajectory.back().startTimeSeconds >
                   secondBlocker->timeSeconds,
               "moving-foot contact is evaluated on the post-second-collision trajectory");
    }
    expect(result.ballActionEvents.size() == 1U &&
           result.ballActionEvents.front().contact.has_value() &&
           result.ballActionEvents.front().action.applied,
           "moving-foot action remains eligible after multiple world collisions");
}

void testOwnerCollisionRecomputesItsMovingFootPath() {
    MatchState state = makeScenarioState(1U, 1U);    state.players[0].motion.velocity = {20.0, 0.0};
    state.players[0].movement = {0.0, 20.0, 8.0, 0.0};
    state.ball.sphere.center = {0.5, 0.2, 0.9};
    state.ball.velocity = {};
    state.possession.playerId = state.players[0].id;

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {5.0, 0.0, 0.0};
    action.action.ballMass = 1.0;

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.ballFootProxy = BallFootProxyConfig{{0.0, 0.3}, 0.9, 0.0, 0.1};

    const auto result = advanceMatch(        state, config.fixedStepSeconds,
        {{state.players[0].id, {{}, std::nullopt, 0.0}, action}}, config);    const auto ownerContact = std::find_if(
        result.contactEvents.begin(), result.contactEvents.end(),
        [&](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player &&
                   event.playerId == state.players[0].id;
        });

    expect(ownerContact != result.contactEvents.end(),
           "owner body collides with the ball before the stale predicted foot TOI");
    expect(result.ballActionEvents.size() == 1U &&
           !result.ballActionEvents.front().action.applied,
           "owner collision changes the player path and invalidates the stale foot sweep");
    expect(result.state.possession.playerId == state.players[0].id,
           "rejected stale foot candidate does not release owner possession");
}

void testMovingFootSchedulerFailsExplicitlyWhenSharedContactBudgetIsExhausted() {
    MatchState state = makeScenarioState(1U, 2U);
    state.players[0].motion.position = {-0.6, 0.0};
    state.players[1].motion.position = {0.6, 0.25};
    state.players[2].motion.position = {-0.6, 0.25};
    state.players[1].inverseMass = 0.0;
    state.players[2].inverseMass = 0.0;
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.0, 0.25, 0.9};
    state.ball.velocity = {100.0, 0.0, 0.0};

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {2.0, 0.0, 0.0};
    action.action.ballMass = 1.0;

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 2U};
    config.maxSubstepsPerAdvance = 1U;
    config.maxContactIterations = 1U;
    config.gravityAcceleration = 0.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.possession.retentionRadius = 2.0;
    config.possession.maxRelativeSpeed = 200.0;
    config.ballFootProxy = BallFootProxyConfig{{0.6, 0.0}, 0.9, 0.0, 0.1};

    throws([&] {
        (void)advanceMatch(
            state, config.fixedStepSeconds,
            {{state.players[0].id, {{}, 1.5707963267948966192, 0.0}, action}},
            config);
    }, "scheduler fails explicitly when a second world collision exceeds the shared one-contact budget");
}

void testWorldFirstTieRejectsSeparatingZeroTimeFootOverlap() {
    MatchState state = makeScenarioState(1U, 1U);
    state.players[1].motion.position = {0.0, 2.0};
    state.players[1].inverseMass = 0.0;
    state.possession.playerId = state.players[0].id;
    state.possession.recentlyReleasedPlayerId = state.players[1].id;
    state.possession.lastReleaseTimeSeconds = 0.0;
    state.ball.sphere.center = {-2.0, 2.0, 0.9};
    state.ball.velocity = {100.0, 0.0, 0.0};

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {5.0, 0.0, 0.0};
    action.action.ballMass = 1.0;
    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 1U;
    config.gravityAcceleration = 0.0;
    config.restitution = 1.0;
    config.frictionCoefficient = 0.0;
    config.possession.retentionRadius = 3.0;
    config.possession.maxRelativeSpeed = 200.0;
    config.possession.reacquisitionCooldownSeconds = 0.5;
    config.ballFootProxy = BallFootProxyConfig{{0.0, 2.0}, 0.9, 0.6, 0.3};

    const auto noActionReference = advanceMatch(state, 1.0 / 60.0, {}, config);
    const auto result = advanceMatch(
        state, 1.0 / 60.0, {{state.players[0].id, {}, action}}, config);
    const auto opponentContact = std::find_if(
        result.contactEvents.begin(), result.contactEvents.end(),
        [&](const WorldContactEvent& event) {
            return event.target == WorldContactTarget::Player &&
                   event.playerId == state.players[1].id;
        });
    expect(opponentContact != result.contactEvents.end(),
           "exact WorldStep/foot TOI tie resolves the authoritative opponent collision");
    expect(result.ballActionEvents.size() == 1U &&
           !result.ballActionEvents.front().action.applied,
           "world-first tie does not apply a foot action to the separating post-impact overlap");
    expect(result.state.possession.playerId == state.players[0].id,
           "rejected zero-time separating foot overlap preserves possession");
    near(result.state.ball.velocity.x, noActionReference.state.ball.velocity.x,
         "rejected foot contact does not add an impulse beyond authoritative world collision");
    near(result.state.ball.velocity.y, noActionReference.state.ball.velocity.y,
         "rejected foot contact preserves the no-action tangential ball response");
    expect(result.state.possession.recentlyReleasedPlayerId ==
               noActionReference.state.possession.recentlyReleasedPlayerId &&
           result.state.possession.lastReleaseTimeSeconds ==
               noActionReference.state.possession.lastReleaseTimeSeconds,
           "rejected foot contact leaves release and reacquisition cooldown state unchanged");
}

void testRuntimeKickAppliesOnceAndReleasesPossession() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.5, 0.0, 0.11};
    state.possession.playerId = state.players.front().id;
    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {2.0, 0.0, 0.0};
    action.action.ballMass = 1.0;
    action.foot = {{0.0, 0.0, 0.11}, {0.0, 0.0, 0.11}, 0.5};
    MatchRuntimeConfig config{};
    config.possession.reacquisitionCooldownSeconds = 0.5;
    const auto result = advanceMatch(state, 3.0 / 60.0, {{state.players.front().id, {}, action}}, config);
    expect(result.ballActionEvents.size() == 1U, "one action is consumed once across multiple fixed substeps");
    expect(result.ballActionEvents.front().action.applied, "kick applies on foot contact");
    expect(!result.state.possession.playerId, "successful kick releases possession");
    expect(result.state.possession.recentlyReleasedPlayerId == state.players.front().id, "kick records releasing player for cooldown");
    expect(result.state.ball.velocity.x > 0.0, "kick updates authoritative ball velocity");
}

void testRuntimeMissedPassDoesNotReleasePossession() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.5, 0.0, 0.11};
    state.possession.playerId = state.players.front().id;
    BallFootActionInput action{};
    action.action.type = BallActionType::Pass;
    action.action.strikeImpulse = {3.0, 0.0, 0.0};
    action.action.ballMass = 1.0;
    action.foot = {{5.0, 0.0, 0.11}, {5.0, 0.0, 0.11}, 0.1};
    const auto result = advanceMatch(state, 1.0 / 60.0, {{state.players.front().id, {}, action}});
    expect(result.ballActionEvents.size() == 1U && !result.ballActionEvents.front().action.applied, "missed pass is retained as rejected attempt");
    expect(result.state.possession.playerId == state.players.front().id, "missed pass does not release possession");
}

void testMovingFootSchedulerIsDeterministicAcrossAdvancePartitioning() {
    MatchState initial = makeScenarioState(1U, 1U);
    initial.players[0].movement = {0.0, 0.0, 8.0, 0.0};
    initial.possession.playerId = initial.players[0].id;
    initial.ball.sphere.center = {0.6, 0.22, 0.11};
    initial.ball.velocity = {};

    BallFootActionInput action{};
    action.action.type = BallActionType::Kick;
    action.action.strikeImpulse = {2.0, 0.0, 0.0};
    action.action.ballMass = 1.0;

    MatchRuntimeConfig config{};
    config.expectedTeamPlayerCounts = {1U, 1U};
    config.maxSubstepsPerAdvance = 2U;
    config.gravityAcceleration = 0.0;
    config.possession.reacquisitionCooldownSeconds = 0.5;
    config.ballFootProxy = BallFootProxyConfig{{0.6, 0.0}, 0.11, 0.0, 0.1};

    const MatchPlayerCommand kickCommand{
        initial.players[0].id, {{}, 1.5707963267948966192, 0.0}, action
    };
    const MatchPlayerCommand moveOnlyCommand{
        initial.players[0].id, {{}, 1.5707963267948966192, 0.0}, std::nullopt
    };
    const double twoSteps = 2.0 * config.fixedStepSeconds;

    const auto combined = advanceMatch(initial, twoSteps, {kickCommand}, config);
    const auto first = advanceMatch(initial, config.fixedStepSeconds, {kickCommand}, config);
    const auto partitioned = advanceMatch(
        first.state, config.fixedStepSeconds, {moveOnlyCommand}, config);

    expect(combined.substepsExecuted == 2U &&
           first.substepsExecuted == 1U &&
           partitioned.substepsExecuted == 1U,
           "combined and partitioned calls execute the same fixed-step count");
    expect(combined.ballActionEvents.size() == 1U &&
           combined.ballActionEvents.front().action.applied &&
           first.ballActionEvents.size() == 1U &&
           first.ballActionEvents.front().action.applied &&
           partitioned.ballActionEvents.empty(),
           "a kick is consumed once at the same first-step boundary under either partition");

    near(combined.state.timeSeconds, partitioned.state.timeSeconds,
         "partitioned scheduler preserves match clock");
    near(combined.state.ball.sphere.center.x, partitioned.state.ball.sphere.center.x,
         "partitioned scheduler preserves final ball X");
    near(combined.state.ball.sphere.center.y, partitioned.state.ball.sphere.center.y,
         "partitioned scheduler preserves final ball Y");
    near(combined.state.ball.sphere.center.z, partitioned.state.ball.sphere.center.z,
         "partitioned scheduler preserves final ball Z");
    near(combined.state.ball.velocity.x, partitioned.state.ball.velocity.x,
         "partitioned scheduler preserves final ball velocity X");
    near(combined.state.ball.velocity.y, partitioned.state.ball.velocity.y,
         "partitioned scheduler preserves final ball velocity Y");
    near(combined.state.players[0].motion.position.x,
         partitioned.state.players[0].motion.position.x,
         "partitioned scheduler preserves owner position X");
    near(combined.state.players[0].motion.position.y,
         partitioned.state.players[0].motion.position.y,
         "partitioned scheduler preserves owner position Y");
    near(combined.state.players[0].motion.headingRadians,
         partitioned.state.players[0].motion.headingRadians,
         "partitioned scheduler preserves owner heading");
    const auto releasedCount = std::count_if(
        combined.possessionEvents.begin(), combined.possessionEvents.end(),
        [](const BallPossessionResult& event) {
            return event.event == PossessionEventType::Released;
        });
    expect(releasedCount == 1U,
           "combined multi-step scheduler emits exactly one release transition");
    expect(combined.state.possession.playerId == partitioned.state.possession.playerId &&
           combined.state.possession.recentlyReleasedPlayerId ==
               partitioned.state.possession.recentlyReleasedPlayerId,
           "partitioned scheduler preserves possession and release identity");
    expect(combined.contactEvents.size() ==
               first.contactEvents.size() + partitioned.contactEvents.size(),
           "partitioned scheduler preserves world-contact event count");
    if (!combined.contactEvents.empty() && !partitioned.contactEvents.empty()) {
        near(combined.contactEvents.back().timeSeconds,
             partitioned.contactEvents.back().timeSeconds,
             "partitioned scheduler preserves final world-contact timestamp");
    }
}

void testRuntimeRejectsCompetingBallActions() {
    const MatchState state = makeState();
    BallFootActionInput action{};
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {{1U, {}, action}, {2U, {}, action}}); },
           "runtime rejects multiple ball action requests in one advance");
}
}

int main() {
    testRosterValidationRequiresElevenPerTeam();
    testFixedStepAndBacklogAreDeterministic();
    testDecimalFixedStepRatiosDoNotDeferACompletedTick();
    testPlayerCommandAdvancesMotion();
    testGoalCrossingsUseDeterministicTimeAndGoalIdOrder();
    testSharedBallSurfaceConfigOverridesWorldStepCoefficients();
    testInvalidSharedBallSurfaceConfigIsRejected();
    testBallGravityAndClockAdvanceTogether();
    testRuntimeReportsGoalCrossingFromAuthoritativeTrajectory();
    testRestingBallRemainsSupportedAcrossConsecutiveFixedSteps();
    testRuntimeAcquiresPossessionAndEmitsFirstTouchEvent();
    testRuntimeRejectsPossessionOwnerOutsideRoster();
    testAccumulatorRejectsUnrepresentableElapsedTimeAndStepDrain();
    testMaxContactIterationCountCannotOverflowTrajectoryReserve();
    testClockRejectsFixedStepThatCannotAdvanceRepresentableTime();
    testTinyPositiveBallInverseMassDoesNotOverflowPossessionSetup();
    testCommandValidation();
    testConfiguredCarryAnchorFollowsPlayerTranslation();
    testConfiguredCarryAnchorRotatesWithPlayerHeading();
    testSuccessfulKickOverridesCarryAnchorAndReleasesOwner();
    testCarryAnchorRejectsCapsuleOverlapAndRetentionEscape();
    testMovingFootProxySweepsAndSplitsTheAuthoritativeFixedStep();
    testMovingFootActionPrecedesAndRecomputesLaterWorldCollision();
    testMultipleWorldCollisionsAreResolvedBeforeMovingFootContact();
    testOwnerCollisionRecomputesItsMovingFootPath();
    testMovingFootSchedulerFailsExplicitlyWhenSharedContactBudgetIsExhausted();
    testWorldFirstTieRejectsSeparatingZeroTimeFootOverlap();
    testRuntimeKickAppliesOnceAndReleasesPossession();
    testRuntimeMissedPassDoesNotReleasePossession();
    testMovingFootSchedulerIsDeterministicAcrossAdvancePartitioning();
    testRuntimeRejectsCompetingBallActions();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "Match runtime: all tests passed\n";
    return 0;
}