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

void testKickoffOwnershipAndSecondHalfTransition() {
    MatchState fresh = makeState();
    MatchRuntimeConfig config{};
    const auto initialized = initializeMatch(fresh, 0U, config);
    expect(initialized.firstHalfKickoffTeamId == 0U,
        "match initialization persists first-half kickoff ownership");
    expect(initialized.pendingRestart &&
        initialized.pendingRestart->type == MatchRestartType::Kickoff &&
        initialized.pendingRestart->awardedTeamId == 0U,
        "match initialization creates first-half kickoff restart");
    expect(!initialized.possession.playerId && !initialized.dribbling.playerId,
        "initial kickoff clears stale ball ownership");
    throws([&] { (void)initializeMatch(fresh, 2U, config); },
        "match initialization rejects unknown kickoff team");
    throws([&] { (void)resumeSecondHalf(makeState()); },
        "second half rejects state without recorded first-half kickoff team");

    MatchState firstHalf = initialized;
    firstHalf.pendingRestart.reset();
    firstHalf.timeSeconds = config.halfDurationSeconds;
    firstHalf.period = MatchPeriod::HalfTime;
    config.groundHeight = 2.0;
    const auto secondHalf = resumeSecondHalf(firstHalf, config);
    expect(secondHalf.period == MatchPeriod::SecondHalf,
        "half-time transitions to second half");
    expect(secondHalf.pendingRestart &&
        secondHalf.pendingRestart->type == MatchRestartType::Kickoff &&
        secondHalf.pendingRestart->awardedTeamId == 1U,
        "second-half kickoff is awarded to the opposite team");
    expect(secondHalf.firstHalfKickoffTeamId == 0U,
        "second-half transition preserves first-half kickoff history");
    near(secondHalf.pendingRestart->position.z, 2.12,
        "second-half kickoff respects configured ground height");
    near(secondHalf.pendingRestart->timeSeconds, config.halfDurationSeconds,
        "second-half kickoff uses the current match clock");
    throws([&] { (void)resumeSecondHalf(secondHalf); },
        "second-half transition cannot execute twice");
}

void testMatchPeriodBoundariesDiscardHalfTimeBacklogAndFreezeFullTime() {
    MatchState state = makeState();
    MatchRuntimeConfig config{};
    config.fixedStepSeconds = 1.0 / 60.0;
    config.maxSubstepsPerAdvance = 8U;
    config.halfDurationSeconds = 0.01;
    config.fullTimeSeconds = 0.04;

    // Keep the kickoff taker outside the ball's collision capsule at the centre mark.
    state.players[0].motion.position.x = -1.0;
    const auto initialized = initializeMatch(state, 0U, config);
    const auto firstHalf = restartMatch(initialized, state.players[0].id, config);
    const auto halfTime = advanceMatch(firstHalf, 3.0 / 60.0, {}, config);
    expect(halfTime.substepsExecuted == 1U,
        "first-half simulation stops immediately at halftime");
    expect(halfTime.state.period == MatchPeriod::HalfTime,
        "configured first-half duration enters halftime");
    expect(halfTime.state.accumulatedSeconds > 0.0,
        "unprocessed frame time is retained when halftime interrupts a catch-up batch");

    const auto paused = advanceMatch(halfTime.state, 1.0, {}, config);
    expect(paused.substepsExecuted == 0U,
        "halftime does not advance simulation");
    near(paused.state.timeSeconds, halfTime.state.timeSeconds,
        "halftime keeps the match clock frozen");

    const auto secondHalf = resumeSecondHalf(paused.state, config);
    MatchState secondHalfPrepared = secondHalf;
    for (std::size_t i = 0U; i < 11U; ++i)
        secondHalfPrepared.players[i].motion.position =
            {-20.0, static_cast<double>(i) * 4.0};
    expect(secondHalf.period == MatchPeriod::SecondHalf,
        "halftime resumes into the second half");
    near(secondHalf.accumulatedSeconds, 0.0,
        "second-half transition discards stale first-half accumulator backlog");
    expect(secondHalf.pendingRestart &&
        secondHalf.pendingRestart->awardedTeamId == 1U,
        "second-half kickoff is awarded to the opposite team");

    const auto kickoff = restartMatch(secondHalfPrepared, state.players[11].id, config);
    const auto fullTime = advanceMatch(kickoff, 2.0 / 60.0, {}, config);
    expect(fullTime.substepsExecuted == 2U,
        "second half advances only its newly supplied fixed steps");
    expect(fullTime.state.period == MatchPeriod::FullTime,
        "configured full-time duration ends the match");
    expect(fullTime.state.outcome == MatchOutcome::Draw,
        "full-time records the correct draw outcome");

    const auto frozen = advanceMatch(fullTime.state, 5.0, {}, config);
    expect(frozen.substepsExecuted == 0U,
        "full-time prevents any further gameplay simulation");
    near(frozen.state.timeSeconds, fullTime.state.timeSeconds,
        "full-time keeps the match clock frozen");
    expect(frozen.state.outcome == MatchOutcome::Draw,
        "full-time outcome remains stable after additional elapsed time");
}

void testFullTimeResolvesEveryMatchOutcome() {
    const auto finishWithScore = [](const std::uint32_t team0,
                                    const std::uint32_t team1) {
        MatchState state = makeState();
        MatchRuntimeConfig config{};
        config.fixedStepSeconds = 1.0 / 60.0;
        config.halfDurationSeconds = 0.01;
        config.fullTimeSeconds = 0.02;
        state.firstHalfKickoffTeamId = 0U;
        state.period = MatchPeriod::HalfTime;
        state.timeSeconds = config.halfDurationSeconds;
        state.score = {team0, team1};
        const auto secondHalf = resumeSecondHalf(state, config);
        MatchState prepared = secondHalf;
        for (std::size_t i = 0U; i < 11U; ++i)
            prepared.players[i].motion.position =
                {-20.0, static_cast<double>(i) * 4.0};
        const auto kickoff = restartMatch(prepared, state.players[11].id, config);
        const auto result = advanceMatch(kickoff, 1.0 / 60.0, {}, config);
        expect(result.state.period == MatchPeriod::FullTime,
            "score scenario reaches full-time");
        return result.state.outcome;
    };

    expect(finishWithScore(2U, 1U) == MatchOutcome::Team0Win,
        "full-time awards Team0Win when team zero leads");
    expect(finishWithScore(1U, 2U) == MatchOutcome::Team1Win,
        "full-time awards Team1Win when team one leads");
    expect(finishWithScore(2U, 2U) == MatchOutcome::Draw,
        "full-time awards Draw when scores are level");
}

void testSecondHalfRejectsPendingRestart() {
    MatchState state = makeState();
    MatchRuntimeConfig config{};
    state.firstHalfKickoffTeamId = 0U;
    state.period = MatchPeriod::HalfTime;
    state.pendingRestart = MatchRestart{
        MatchRestartType::Kickoff, 0U, {0.0, 0.0, 0.12}, 0.0, 0U
    };
    throws([&] { (void)resumeSecondHalf(state, config); },
        "second half cannot resume while an earlier restart remains pending");
}

void testGoalsOnExactPeriodBoundaryAreCountedBeforeTheMatchStops() {
    const auto playBoundaryGoal = [](const MatchPeriod period) {
        MatchState state = makeState();
        for (std::size_t i = 0U; i < 11U; ++i)
            state.players[i].motion.position = {-20.0, static_cast<double>(i) * 4.0};
        state.ball.sphere.center = {9.9, 0.0, 1.0};
        state.ball.velocity = {12.0, 0.0, 0.0};

        MatchRuntimeConfig config{};
        config.gravityAcceleration = 0.0;
        config.fixedStepSeconds = 1.0 / 60.0;
        config.halfDurationSeconds = 0.10;
        config.fullTimeSeconds = 0.20;
        config.goals.push_back({1U, 10.0, 1, 3.66, 2.44});

        state.period = period;
        state.timeSeconds = period == MatchPeriod::FirstHalf
            ? config.halfDurationSeconds - config.fixedStepSeconds
            : config.fullTimeSeconds - config.fixedStepSeconds;
        if (period == MatchPeriod::SecondHalf)
            state.firstHalfKickoffTeamId = 0U;

        return advanceMatch(state, config.fixedStepSeconds, {}, config);
    };

    const auto halftimeGoal = playBoundaryGoal(MatchPeriod::FirstHalf);
    expect(halftimeGoal.goalEvents.size() == 1U,
        "goal crossing on the final first-half step is recorded");
    expect(halftimeGoal.state.score.team0 == 1U,
        "final first-half goal updates the score before halftime");
    expect(halftimeGoal.state.period == MatchPeriod::HalfTime,
        "final first-half goal is followed by halftime");
    expect(!halftimeGoal.state.pendingRestart,
        "final first-half goal does not create a kickoff during halftime");

    const auto fulltimeGoal = playBoundaryGoal(MatchPeriod::SecondHalf);
    expect(fulltimeGoal.goalEvents.size() == 1U,
        "goal crossing on the final second-half step is recorded");
    expect(fulltimeGoal.state.score.team0 == 1U,
        "final second-half goal updates the score before full-time");
    expect(fulltimeGoal.state.period == MatchPeriod::FullTime,
        "final second-half goal is followed by full-time");
    expect(fulltimeGoal.state.outcome == MatchOutcome::Team0Win,
        "full-time outcome includes the goal scored on its final step");
    expect(!fulltimeGoal.state.pendingRestart,
        "final second-half goal does not create a kickoff after full-time");
}

void testRosterValidationRequiresElevenPerTeam() {
    MatchState state = makeState();
    state.players.pop_back();
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "runtime rejects incomplete 22-player roster");
    state = makeState();
    state.players.back().teamId = 0U;
    throws([&] { (void)advanceMatch(state, 1.0 / 60.0, {}); },
           "runtime rejects unbalanced team roster");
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

void testBallGravityAndClockAdvanceTogether() {
    MatchState state = makeState();
    const auto result = advanceMatch(state, 1.0 / 60.0, {});
    near(result.state.timeSeconds, 1.0 / 60.0, "match clock advances one fixed step");
    expect(result.state.ball.sphere.center.z < state.ball.sphere.center.z,
           "ball integrates gravity during match fixed step");
    expect(result.state.ball.velocity.z < 0.0,
           "ball velocity receives gravity during match fixed step");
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
    near(result.state.ball.velocity.x, 0.0,
         "first touch adjusts ball velocity to the receiving player");
}

void testRuntimeRejectsPossessionOwnerOutsideRoster() {
    MatchState state = makeState();
    state.possession.playerId = 999U;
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
    }, "runtime validates commands even when no fixed substep is ready");
}
void testRuntimeTackleWinsPossessionAndAppliesImpulse() {
    MatchState state = makeState();
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.5, 0.0, 0.5};
    state.players[11].motion.position = {0.5, -0.7};
    state.players[11].motion.headingRadians = 1.5707963267948966;
    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[11].id, {}, false, false, 0U, PassType::Ground, 12.0, 0.35,
          false, {}, ShotType::Ground, 24.0, 0.35, 0.0,
          true, state.players[0].id, TackleType::Standing, 0.95, 0.2}});
    expect(result.tacklingEvents.size() == 1U && result.tacklingEvents.front().successful,
           "runtime emits successful tackle");
    expect(!result.state.possession.playerId && !result.state.dribbling.playerId,
           "successful tackle clears old possession and dribbling");
    expect(result.state.ball.velocity.y > 0.0, "successful tackle applies ball impulse");
    expect(result.state.lastTouchPlayerId == state.players[11].id,
           "successful tackler becomes last-touch player");
}
void testSentOffPlayerCannotExecuteTackle() {
    MatchState state = makeState();
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.5, 0.0, 0.5};
    state.players[11].motion.position = {0.5, -0.7};
    state.players[11].motion.headingRadians = 1.5707963267948966;
    state.players[11].yellowCards = 2U;
    state.players[11].sentOff = true;

    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[11].id, {}, false, false, 0U, PassType::Ground, 12.0, 0.35,
          false, {}, ShotType::Ground, 24.0, 0.35, 0.0,
          true, state.players[0].id, TackleType::Standing, 0.95, 0.2}});

    expect(result.tacklingEvents.empty(),
        "sent-off player cannot generate a tackle event");
    expect(result.state.possession.playerId == state.players[0].id,
        "sent-off player's tackle cannot dislodge possession");
}
void testOnlyOneSuccessfulTackleResolvesPerFixedStep() {
    MatchState state = makeState();
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {0.5, 0.0, 0.5};
    state.players[11].motion.position = {0.5, -0.7};
    state.players[11].motion.headingRadians = 1.5707963267948966;
    state.players[12].motion.position = {0.5, -0.7};
    state.players[12].motion.headingRadians = 1.5707963267948966;

    const auto result = advanceMatch(state, 1.0 / 60.0, {
        {state.players[11].id, {}, false, false, 0U, PassType::Ground, 12.0, 0.35,
         false, {}, ShotType::Ground, 24.0, 0.35, 0.0,
         true, state.players[0].id, TackleType::Standing, 0.95, 0.2},
        {state.players[12].id, {}, false, false, 0U, PassType::Ground, 12.0, 0.35,
         false, {}, ShotType::Ground, 24.0, 0.35, 0.0,
         true, state.players[0].id, TackleType::Standing, 0.95, 0.2}
    });

    expect(result.tacklingEvents.size() == 1U,
        "only the first successful tackle is resolved against one owner per fixed step");
    expect(result.state.lastTouchPlayerId == state.players[11].id,
        "stable player-ID order determines the single successful tackler");
}
void testRuntimeClassifiesOpponentInterception() {
    MatchState state = makeState();
    state.lastTouchPlayerId = state.players[0].id;
    state.ball.sphere.center = {0.5, 20.0, 0.5};
    state.ball.velocity = {5.0, 0.0, 0.0};
    const auto result = advanceMatch(state, 1.0 / 60.0, {});
    expect(!result.interceptionEvents.empty(), "runtime emits opponent interception event");
    if (!result.interceptionEvents.empty()) {
        expect(result.interceptionEvents.front().interceptingTeamId == 1U,
               "interception credits acquiring opponent team");
    }
}
void testRuntimeExecutesGroundPassAndClearsOwnership() {
    MatchState state = makeState();
    // Keep the passer outside the ball's collision capsule before the pass command.
    state.players.front().motion.position.x = -1.0;
    state.possession.playerId = state.players.front().id;
    state.dribbling.playerId = state.players.front().id;
    state.ball.sphere.center = {0.0, 0.0, 1.0};
    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players.front().id, {}, false, true, state.players[1].id,
          PassType::Ground, 10.0, 0.35}});
    expect(result.passingEvents.size() == 1U, "runtime emits pass event");
    expect(result.passingEvents.front().receiverId == state.players[1].id,
           "runtime resolves requested teammate");
    expect(!result.state.possession.playerId, "pass releases possession");
    expect(!result.state.dribbling.playerId, "pass ends dribbling state");
    near(result.state.ball.velocity.y, 0.0, "runtime launches pass toward receiver");
}
void testSentOffPlayerCannotPassOrShoot() {
    MatchState state = makeState();
    state.possession.playerId = state.players[0].id;
    state.players[0].yellowCards = 2U;
    state.players[0].sentOff = true;
    // Keep the ball within possession retention range while outside the owner's capsule.
    state.ball.sphere.center = {0.7, 0.0, 0.11};
    MatchRuntimeConfig config{};
    config.gravityAcceleration = 0.0;

    const auto pass = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {}, false, true, state.players[1].id}}, config);
    expect(pass.passingEvents.empty(),
        "sent-off possession owner cannot execute a pass");
    expect(pass.state.possession.playerId == state.players[0].id,
        "ignored pass does not release dismissed player's stale possession");

    const auto shot = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {}, false, false, 0U, PassType::Ground, 12.0, 0.35,
          true, {10.0, 0.0, 0.0}, ShotType::Ground, 24.0, 0.35, 0.0}}, config);
    expect(shot.shootingEvents.empty(),
        "sent-off possession owner cannot execute a shot");
    expect(shot.state.possession.playerId == state.players[0].id,
        "ignored shot does not release dismissed player's stale possession");
}

void testActivePlayerCannotPassToSentOffTeammate() {
    MatchState state = makeState();
    state.possession.playerId = state.players[0].id;
    state.players[1].yellowCards = 2U;
    state.players[1].sentOff = true;
    state.ball.sphere.center = {0.7, 0.0, 0.11};
    MatchRuntimeConfig config{};
    config.gravityAcceleration = 0.0;

    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {}, false, true, state.players[1].id}}, config);
    expect(result.passingEvents.empty(),
        "active player cannot pass to a dismissed teammate");
    expect(result.state.possession.playerId == state.players[0].id,
        "pass to dismissed teammate is ignored without releasing possession");
}

void testSentOffPlayerCannotAcquirePossession() {
    MatchState state = makeState();
    state.players[0].yellowCards = 2U;
    state.players[0].sentOff = true;
    for (std::size_t i = 1U; i < state.players.size(); ++i)
        state.players[i].motion.position = {30.0 + static_cast<double>(i), 25.0};
    state.ball.sphere.center = {0.7, 0.0, 0.11};
    state.ball.velocity = {};
    MatchRuntimeConfig config{};
    config.gravityAcceleration = 0.0;

    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(!result.state.possession.playerId,
        "dismissed player cannot acquire a loose ball");
    expect(std::none_of(result.possessionEvents.begin(), result.possessionEvents.end(),
        [](const auto& event) {
            return event.event == PossessionEventType::Acquired;
        }), "dismissed player does not generate a possession-acquired event");
}

void testRuntimeRejectsOpponentPassTarget() {
    MatchState state = makeState();
    state.possession.playerId = state.players.front().id;
    throws([&] {
        (void)advanceMatch(state, 1.0 / 60.0,
            {{state.players.front().id, {}, false, true, state.players[11].id}});
    }, "runtime rejects pass to opponent");
}
void testRuntimeExecutesShotAndDetectsGoal() {
    MatchState state = makeState();
    // Keep the shooter adjacent to the ball rather than overlapping its collider.
    state.players.front().motion.position.x = -1.0;
    state.possession.playerId = state.players.front().id;
    state.ball.sphere.center = {0.0, 0.0, 1.0};
    state.ball.velocity = {0.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.goals.push_back({1U, 0.10, 1, 3.66, 2.44});
    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players.front().id, {}, false, false, 0U, PassType::Ground, 12.0, 0.35,
          true, {10.0, 0.0, 0.0}, ShotType::Ground, 24.0, 0.35, 0.0}}, config);
    expect(result.shootingEvents.size() == 1U, "runtime emits shot event");
    expect(!result.state.possession.playerId, "shot releases possession");
    expect(!result.state.dribbling.playerId, "shot ends dribbling");
    expect(result.state.ball.velocity.x > 20.0, "shot applies launch velocity");
}
void testRuntimeDetectsGoalCrossingAndRejectsOutsideMouth() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.0, 0.0, 1.0};
    state.ball.velocity = {20.0, 0.0, 0.0};
    MatchRuntimeConfig config{};
    config.gravityAcceleration = 0.0;
    config.goals.push_back({1U, 0.15, 1, 3.66, 2.44});
    auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.goalEvents.size() == 1U, "runtime emits goal for valid crossing");
    expect(result.goalEvents.front().scoringTeamId == 0U, "goal credits attacking team");
    state.ball.sphere.center = {0.0, 5.0, 1.0};
    result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.goalEvents.empty(), "runtime rejects ball crossing outside goal width");
}
void testRuntimeDribbleCommandStartsBallCarry() {
    MatchState state = makeState();
    state.ball.sphere.center = {0.72, 0.0, 0.5};
    state.ball.velocity = {2.0, 0.0, 0.0};
    state.players.front().motion.velocity = {2.0, 0.0};
    state.possession.playerId = state.players.front().id;
    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players.front().id, {}, true}});
    expect(result.state.dribbling.playerId == state.players.front().id,
           "runtime starts dribbling for commanded possession owner");
    expect(result.dribblingEvents.size() == 1U &&
           result.dribblingEvents.front().event == BallDribbleEventType::Started,
           "runtime emits dribble start event");
}
}


void testRuntimeGoalAndMatchFlow() {
    MatchState state=makeState();
    MatchRuntimeConfig cfg{};
    cfg.goals.push_back({1U,10.0,1,3.66,2.44});
    cfg.halfDurationSeconds=1.0/60.0;
    cfg.fullTimeSeconds=2.0/60.0;

    const auto initialized=initializeMatch(state,0U,cfg);
    expect(initialized.pendingRestart &&
        initialized.pendingRestart->awardedTeamId==0U,
        "fresh match begins with the recorded first-half kickoff team");
    MatchState firstHalf=restartMatch(initialized,state.players[0].id,cfg);
    firstHalf.ball.sphere.center={9.9,0.0,1.0};
    firstHalf.ball.velocity={12.0,0.0,0.0};

    const auto first=advanceMatch(firstHalf,2.0/60.0,{},cfg);
    expect(first.substepsExecuted==1U,"simulation stops immediately at half-time");
    expect(first.goalEvents.size()==1U,"goal crossing emits event");
    expect(first.state.score.team0==1U,"goal increments correct score");
    expect(first.state.period==MatchPeriod::HalfTime,"first half enters half-time");
    const auto paused=advanceMatch(first.state,1.0,{},cfg);
    expect(paused.substepsExecuted==0U,"match pauses at half-time");

    auto second=resumeSecondHalf(paused.state,cfg);
    expect(second.pendingRestart &&
        second.pendingRestart->type==MatchRestartType::Kickoff &&
        second.pendingRestart->awardedTeamId==1U,
        "second half creates kickoff for the team that did not start the match");
    for(std::size_t i=0U;i<11U;++i)
        second.players[i].motion.position={-20.0,static_cast<double>(i)*4.0};
    second=restartMatch(second,state.players[11].id,cfg);
    expect(!second.pendingRestart && second.possession.playerId==state.players[11].id,
        "second-half kickoff is executable after legal player placement");

    const auto full=advanceMatch(second,1.0/60.0,{},cfg);
    expect(full.state.period==MatchPeriod::FullTime,"second half reaches full-time");
    expect(full.state.outcome==MatchOutcome::Team0Win,"full-time result selects winner");
}
void testRestartEnforcesOpponentDistances() {
    MatchState kickoff=makeState();
    kickoff.pendingRestart=MatchRestart{MatchRestartType::Kickoff,1U,{0.0,0.0,0.11},0.0,0U};
    throws([&]{(void)restartMatch(kickoff,kickoff.players[11].id);},
        "kickoff rejects opponent inside centre circle");
    for (std::size_t i=0U;i<11U;++i)
        kickoff.players[i].motion.position={-20.0,static_cast<double>(i)*4.0};
    const auto validKickoff=restartMatch(kickoff,kickoff.players[11].id);
    expect(!validKickoff.pendingRestart,"kickoff resumes when opponents are outside centre circle");

    MatchState throwIn=makeState();
    throwIn.pendingRestart=MatchRestart{MatchRestartType::ThrowIn,1U,{0.0,0.0,0.11},0.0,0U};
    throws([&]{(void)restartMatch(throwIn,throwIn.players[11].id);},
        "throw-in rejects opponent closer than two metres");
    for (std::size_t i=0U;i<11U;++i)
        throwIn.players[i].motion.position={-5.0,static_cast<double>(i)*4.0};
    const auto validThrowIn=restartMatch(throwIn,throwIn.players[11].id);
    expect(!validThrowIn.pendingRestart,"throw-in resumes when opponents respect two-metre distance");

    MatchState freeKick=makeState();
    freeKick.pendingRestart=MatchRestart{MatchRestartType::FreeKick,1U,{0.0,0.0,0.11},0.0,0U};
    throws([&]{(void)restartMatch(freeKick,freeKick.players[11].id);},
        "free kick rejects opponent inside 9.15 metres");
    for (std::size_t i=0U;i<11U;++i)
        freeKick.players[i].motion.position={20.0,static_cast<double>(i)*4.0};
    const auto validFreeKick=restartMatch(freeKick,freeKick.players[11].id);
    expect(!validFreeKick.pendingRestart,"free kick resumes when opponents respect 9.15-metre distance");

    MatchState cornerKick=makeState();
    cornerKick.pendingRestart=MatchRestart{MatchRestartType::CornerKick,1U,{0.0,0.0,0.11},0.0,0U};
    throws([&]{(void)restartMatch(cornerKick,cornerKick.players[11].id);},
        "corner kick rejects opponent inside 9.15 metres");
    for (std::size_t i=0U;i<11U;++i)
        cornerKick.players[i].motion.position={20.0,static_cast<double>(i)*4.0};
    const auto validCornerKick=restartMatch(cornerKick,cornerKick.players[11].id);
    expect(!validCornerKick.pendingRestart,"corner kick resumes when opponents respect 9.15-metre distance");
}

void testGoalKickPlacementAndPenaltyAreaRestrictions() {
    MatchState state = makeState();
    state.pendingRestart = MatchRestart{
        MatchRestartType::GoalKick, 0U, {47.0, 0.0, 0.11}, 0.0, 0U
    };
    for (std::size_t i = 11U; i < 22U; ++i) {
        state.players[i].motion.position = {20.0, 25.0 + static_cast<double>(i - 11U)};
    }
    state.players[11].motion.position = {45.0, 0.0};
    throws([&] { (void)restartMatch(state, state.players[0].id); },
        "goal kick rejects opponent inside penalty area");
    state.players[11].motion.position = {30.0, 0.0};
    const auto valid = restartMatch(state, state.players[0].id);
    expect(!valid.pendingRestart && valid.possession.playerId == state.players[0].id,
        "goal kick resumes when opponents are outside penalty area");

    state.pendingRestart = MatchRestart{
        MatchRestartType::GoalKick, 0U, {47.0, 8.0, 0.11}, 0.0, 0U
    };
    throws([&] { (void)restartMatch(state, state.players[0].id); },
        "goal kick rejects ball placement outside goal area");
}

void testMultipleGoalsAndKickoffsInOneMatch() {
    MatchState state=makeState();
    for(std::size_t i=0U;i<11U;++i)
        state.players[i].motion.position={-20.0,static_cast<double>(i)*4.0};
    state.ball.sphere.center={9.9,0.0,1.0};
    state.ball.velocity={12.0,0.0,0.0};

    MatchRuntimeConfig cfg{};
    cfg.gravityAcceleration=0.0;
    cfg.goals.push_back({1U,10.0,1,3.66,2.44});

    const auto firstGoal=advanceMatch(state,1.0/60.0,{},cfg);
    expect(firstGoal.goalEvents.size()==1U,
        "first scoring attack produces a goal");
    expect(firstGoal.state.score.team0==1U,
        "first goal updates the score exactly once");
    expect(firstGoal.state.pendingRestart &&
        firstGoal.state.pendingRestart->type==MatchRestartType::Kickoff,
        "first goal creates a kickoff restart");

    MatchState restarted=restartMatch(firstGoal.state,state.players[11].id);
    expect(!restarted.pendingRestart,
        "conceding team can restart after the first goal");

    restarted.ball.sphere.center={9.9,0.0,1.0};
    restarted.ball.velocity={12.0,0.0,0.0};
    const auto secondGoal=advanceMatch(restarted,1.0/60.0,{},cfg);
    expect(secondGoal.goalEvents.size()==1U,
        "second scoring attack produces another goal");
    expect(secondGoal.state.score.team0==2U,
        "second goal increments rather than replacing the score");
    expect(secondGoal.state.pendingRestart &&
        secondGoal.state.pendingRestart->type==MatchRestartType::Kickoff,
        "second goal also creates a kickoff restart");
    expect(secondGoal.state.score.team1==0U,
        "the non-scoring team score remains unchanged");
}

void testGoalAwardsKickoffAndPlayResumes() {
    MatchState state=makeState();
    state.ball.sphere.center={9.9,0.0,1.0};
    state.ball.velocity={12.0,0.0,0.0};
    // Keep the non-kicking team clear of the centre circle during this restart test.
    for (std::size_t i=0U;i<11U;++i)
        state.players[i].motion.position={-20.0,static_cast<double>(i)*4.0};
    MatchRuntimeConfig cfg{};
    cfg.goals.push_back({1U,10.0,1,3.66,2.44});
    const auto goal=advanceMatch(state,1.0/60.0,{},cfg);
    expect(goal.goalEvents.size()==1U,"ordinary goal emits goal event");
    expect(goal.state.pendingRestart &&
        goal.state.pendingRestart->type==MatchRestartType::Kickoff,
        "ordinary goal creates kickoff restart");
    expect(goal.state.pendingRestart->awardedTeamId==1U,
        "kickoff is awarded to team that conceded");
    const auto restarted=restartMatch(goal.state,state.players[11].id);
    expect(!restarted.pendingRestart &&
        restarted.possession.playerId==state.players[11].id,
        "conceding team can execute kickoff");
    expect(restarted.ball.sphere.center.z>=restarted.ball.sphere.radius+0.009,
        "kickoff ball has enough clearance to avoid repeated ground contacts");
    const auto resumed=advanceMatch(restarted,1.0/60.0,{},cfg);
    expect(resumed.substepsExecuted==1U,
        "simulation resumes after kickoff without resting-plane failure");
}

void testRuntimeGoalkeeperCatchPreventsGoal() {
    MatchState state=makeState();
    state.ball.sphere.center={9.9,0.0,1.0}; state.ball.velocity={12.0,0.0,0.0};
    state.players[11].motion.position={9.5,0.0};
    MatchRuntimeConfig cfg{}; GoalMouthConfig goal{1U,10.0,1,3.66,2.44};
    goal.goalkeeperId=state.players[11].id; goal.goalkeeper.catchRadius=1.0;
    goal.goalkeeper.maxCatchSpeed=20.0; cfg.goals.push_back(goal);
    auto result=advanceMatch(state,1.0/60.0,{},cfg);
    expect(result.goalEvents.empty(),"goalkeeper catch prevents goal");
    expect(result.goalkeeperEvents.size()==1U,"keeper emits save event");
    expect(result.goalkeeperEvents.front().action==GoalkeeperAction::Caught,"keeper catches shot");
    expect(result.state.possession.playerId==goal.goalkeeperId,"catch transfers possession");
}

void testRuntimeGoalkeeperMissAllowsGoal() {
    MatchState state=makeState();
    state.ball.sphere.center={9.9,0.0,1.0};
    state.ball.velocity={12.0,0.0,0.0};
    MatchRuntimeConfig cfg{};
    GoalMouthConfig goal{1U,10.0,1,3.66,2.44};
    goal.goalkeeperId=state.players[11].id;
    cfg.goals.push_back(goal);
    const auto result=advanceMatch(state,1.0/60.0,{},cfg);
    expect(result.goalkeeperEvents.empty(),"out-of-reach goalkeeper emits no save event");
    expect(result.goalEvents.size()==1U,"goalkeeper miss allows goal");
    expect(result.state.score.team0==1U,"goalkeeper miss credits attacking team");
}

void testSentOffGoalkeeperCannotSave() {
    MatchState state = makeState();
    state.ball.sphere.center = {9.9, 0.0, 1.0};
    state.ball.velocity = {12.0, 0.0, 0.0};
    // Keep the keeper within save reach but outside direct capsule contact.
    state.players[11].motion.position = {9.5, 0.5};
    state.players[11].yellowCards = 2U;
    state.players[11].sentOff = true;

    MatchRuntimeConfig config{};
    GoalMouthConfig goal{1U, 10.0, 1, 3.66, 2.44};
    goal.goalkeeperId = state.players[11].id;
    goal.goalkeeper.catchRadius = 1.0;
    goal.goalkeeper.maxCatchSpeed = 20.0;
    config.goals.push_back(goal);

    const auto result = advanceMatch(state, 1.0 / 60.0, {}, config);
    expect(result.goalkeeperEvents.empty(),
        "dismissed goalkeeper cannot emit a save event");
    expect(result.goalEvents.size() == 1U,
        "shot past a dismissed goalkeeper is recorded as a goal");
    expect(result.state.score.team0 == 1U,
        "goal past a dismissed goalkeeper credits the attacking team");
}

void testRuntimeGoalkeeperParryPreventsGoal() {
    MatchState state=makeState();
    state.ball.sphere.center={9.9,0.0,1.0}; state.ball.velocity={12.0,0.0,0.0};
    state.players[11].motion.position={9.5,0.0};
    MatchRuntimeConfig cfg{}; GoalMouthConfig goal{1U,10.0,1,3.66,2.44};
    goal.goalkeeperId=state.players[11].id;
    goal.goalkeeper.maxCatchSpeed=1.0;
    goal.goalkeeper.diveReach=3.0;
    cfg.goals.push_back(goal);
    const auto result=advanceMatch(state,1.0/60.0,{},cfg);
    expect(result.goalEvents.empty(),"goalkeeper parry prevents goal");
    expect(result.goalkeeperEvents.size()==1U,"parrying keeper emits save event");
    if(!result.goalkeeperEvents.empty())
        expect(result.goalkeeperEvents.front().action==GoalkeeperAction::Parried,
            "high-speed shot is parried rather than caught");
    expect(result.state.ball.velocity.x<0.0,"parry redirects ball away from goal");
    expect(!result.state.possession.playerId,"parry does not award possession");
}

void testGoalkeeperCanHandleRepeatedShotsInOneMatch() {
    MatchState state=makeState();
    state.ball.sphere.center={9.9,0.0,1.0};
    state.ball.velocity={12.0,0.0,0.0};
    state.players[11].motion.position={9.5,0.0};

    MatchRuntimeConfig cfg{};
    cfg.gravityAcceleration=0.0;
    GoalMouthConfig goal{1U,10.0,1,3.66,2.44};
    goal.goalkeeperId=state.players[11].id;
    goal.goalkeeper.maxCatchSpeed=1.0;
    goal.goalkeeper.diveReach=3.0;
    cfg.goals.push_back(goal);

    const auto firstShot=advanceMatch(state,1.0/60.0,{},cfg);
    expect(firstShot.goalkeeperEvents.size()==1U &&
        firstShot.goalkeeperEvents.front().action==GoalkeeperAction::Parried,
        "goalkeeper parries the first shot");

    MatchState secondAttempt=firstShot.state;
    secondAttempt.ball.sphere.center={9.9,0.0,1.0};
    secondAttempt.ball.velocity={12.0,0.0,0.0};
    cfg.goals.front().goalkeeper.maxCatchSpeed=20.0;
    const auto secondShot=advanceMatch(secondAttempt,1.0/60.0,{},cfg);

    expect(secondShot.goalkeeperEvents.size()==1U,
        "goalkeeper emits a second save event for a later shot");
    if(!secondShot.goalkeeperEvents.empty())
        expect(secondShot.goalkeeperEvents.front().action==GoalkeeperAction::Caught,
            "goalkeeper can catch a later shot after an earlier parry");
    expect(secondShot.goalEvents.empty(),
        "neither repeated goalkeeper save is recorded as a goal");
    expect(secondShot.state.score.team0==0U,
        "repeated saves leave the score unchanged");
    expect(secondShot.state.possession.playerId==goal.goalkeeperId,
        "second save transfers possession to the goalkeeper");
}

void testParriedReboundCanBeRecoveredByOpponent() {
    MatchState state=makeState();
    state.ball.sphere.center={9.9,0.0,1.0};
    state.ball.velocity={12.0,0.0,0.0};
    state.players[11].motion.position={9.5,1.5};
    MatchRuntimeConfig cfg{};
    cfg.gravityAcceleration=0.0;
    cfg.possession.acquisitionRadius=1.5;
    cfg.possession.retentionRadius=1.8;
    cfg.possession.maxRelativeSpeed=20.0;
    cfg.minimumInterceptionSpeed=0.0;
    GoalMouthConfig goal{1U,10.0,1,3.66,2.44};
    goal.goalkeeperId=state.players[11].id;
    goal.goalkeeper.maxCatchSpeed=1.0;
    cfg.goals.push_back(goal);

    const auto parried=advanceMatch(state,1.0/60.0,{},cfg);
    expect(parried.goalkeeperEvents.size()==1U &&
        parried.goalkeeperEvents.front().action==GoalkeeperAction::Parried,
        "first phase produces goalkeeper parry");
    expect(!parried.state.pendingRestart,"parry keeps the ball live");

    MatchState rebound=parried.state;
    rebound.players[0].motion.position={
        rebound.ball.sphere.center.x,rebound.ball.sphere.center.y};
    const auto recovered=advanceMatch(rebound,1.0/60.0,{},cfg);
    expect(recovered.state.possession.playerId==rebound.players[0].id,
        "nearby opponent recovers the parried rebound");
    expect(recovered.interceptionEvents.size()==1U,
        "rebound recovery is classified as an interception");
}


void testFoulAwardsFreeKickAndSecondYellowSendsOff() {
    MatchState state=makeState();
    state.possession.playerId=state.players[0].id;
    state.ball.sphere.center={0.5,0.0,0.5};
    state.players[11].motion.position={0.5,-0.7};
    state.players[11].motion.headingRadians=1.5707963267948966;
    state.players[11].yellowCards=1U;
    state.players[0].motion.velocity={1.0,0.0};
    MatchRuntimeConfig cfg{};
    cfg.tackling.foulRelativeSpeed=0.1;
    const auto result=advanceMatch(state,1.0/60.0,
        {{state.players[11].id,{},false,false,0U,PassType::Ground,12.0,0.35,
          false,{},ShotType::Ground,24.0,0.35,0.0,
          true,state.players[0].id,TackleType::Sliding,0.95,0.2}},cfg);
    expect(result.foulEvents.size()==1U,"foul emits referee event");
    expect(result.state.pendingRestart && result.state.pendingRestart->type==MatchRestartType::FreeKick,
        "foul awards direct free kick restart");
    expect(result.foulEvents.front().awardedTeamId==0U,"free kick awarded to fouled team");
    expect(result.foulEvents.front().redCard,"second yellow sends player off");
    expect(result.state.players[11].sentOff && result.state.players[11].yellowCards==2U,
        "offender receives second caution and dismissal");
    expect(result.substepsExecuted==1U,"foul terminates current step without advancing stopped play");
}

void testAdvantageAllowsForwardPossessionToContinue() {
    MatchState state=makeState();
    state.possession.playerId=state.players[0].id;
    state.ball.sphere.center={0.5,0.0,0.5};
    state.players[0].motion.velocity={5.0,0.0};
    state.players[11].motion.position={0.5,-0.7};
    state.players[11].motion.headingRadians=1.5707963267948966;
    MatchRuntimeConfig cfg{};
    cfg.tackling.foulRelativeSpeed=0.1;
    const auto result=advanceMatch(state,1.0/60.0,
        {{state.players[11].id,{},false,false,0U,PassType::Ground,12.0,0.35,
          false,{},ShotType::Ground,24.0,0.35,0.0,
          true,state.players[0].id,TackleType::Standing,0.95,0.2}},cfg);
    expect(result.foulEvents.size()==1U && result.foulEvents.front().advantagePlayed,
        "forward-moving fouled team receives advantage");
    expect(!result.state.pendingRestart && result.state.possession.playerId==state.players[0].id,
        "advantage keeps play and possession live");
}

void testBasicOffsideStopsPassAndAwardsFreeKick() {
    MatchState state=makeState();
    state.possession.playerId=state.players[0].id;
    state.ball.sphere.center={10.0,0.0,0.5};
    state.players[0].motion.position={9.5,0.0};
    state.players[1].motion.position={20.0,0.0};
    for (std::size_t i=11U;i<22U;++i)
        state.players[i].motion.position={12.0+static_cast<double>(i-11U)*0.1,5.0};
    const auto result=advanceMatch(state,1.0/60.0,
        {{state.players[0].id,{},false,true,state.players[1].id}});
    expect(result.offsideEvents.size()==1U,"offside pass emits referee event");
    expect(result.passingEvents.empty(),"offside pass is not executed");
    expect(result.state.pendingRestart &&
        result.state.pendingRestart->type==MatchRestartType::FreeKick &&
        result.state.pendingRestart->awardedTeamId==1U,
        "offside awards indirect free kick to defending team");
    expect(result.state.pendingRestart->position.x==state.players[1].motion.position.x,
        "offside restart is placed at offending player position");
}

void testSentOffDefenderDoesNotCountForOffsideLine() {
    MatchState state = makeState();
    state.possession.playerId = state.players[0].id;
    state.ball.sphere.center = {4.0, 0.0, 0.5};
    state.players[0].motion.position = {3.5, 0.0};
    state.players[1].motion.position = {4.5, 0.0};

    // The two deepest active defenders are at x=5 and x=4.
    for (std::size_t i = 11U; i < 21U; ++i) {
        state.players[i].motion.position = {0.0, 5.0 + static_cast<double>(i - 11U)};
    }
    state.players[11].motion.position = {5.0, 5.0};
    state.players[12].motion.position = {4.0, 10.0};

    // A dismissed defender is still retained in the 22-slot match roster,
    // but must not count as an opponent when determining the offside line.
    state.players[21].motion.position = {10.0, 0.0};
    state.players[21].yellowCards = 2U;
    state.players[21].sentOff = true;

    const auto result = advanceMatch(state, 1.0 / 60.0,
        {{state.players[0].id, {}, false, true, state.players[1].id}});
    expect(result.offsideEvents.size() == 1U,
        "offside line is calculated from active defenders only");
    expect(result.state.pendingRestart &&
        result.state.pendingRestart->awardedTeamId == 1U,
        "offside against active defensive line awards defending team a free kick");
}
void testTouchlineOutAndRestart() {
    MatchState state=makeState();
    state.ball.sphere.center={0.0,33.9,1.0};
    state.ball.velocity={0.0,20.0,0.0};
    state.lastTouchPlayerId=state.players[0].id;
    MatchRuntimeConfig cfg{}; cfg.gravityAcceleration=0.0;
    const auto result=advanceMatch(state,1.0/60.0,{},cfg);
    expect(result.restartEvents.size()==1U,"touchline crossing emits restart");
    expect(result.state.pendingRestart.has_value(),"out of play pauses match");
    if(result.state.pendingRestart){
        expect(result.state.pendingRestart->type==MatchRestartType::ThrowIn,"touchline awards throw-in");
        expect(result.state.pendingRestart->awardedTeamId==1U,"throw-in awarded against last touch");
    }
    expect(advanceMatch(result.state,1.0,{},cfg).substepsExecuted==0U,"pending restart stops fixed-step simulation");
    throws([&]{(void)restartMatch(result.state,state.players[0].id);},"rejects restart taker from wrong team");
    const auto resumed=restartMatch(result.state,state.players[11].id);
    expect(!resumed.pendingRestart&&resumed.possession.playerId==state.players[11].id,"valid restart resumes with possession");
}
void testGoalLineRestartClassification() {
    MatchState state=makeState();
    state.ball.sphere.center={52.4,8.0,1.0};
    state.ball.velocity={20.0,0.0,0.0};
    state.lastTouchPlayerId=state.players[0].id;
    MatchRuntimeConfig cfg{}; cfg.gravityAcceleration=0.0;
    auto result=advanceMatch(state,1.0/60.0,{},cfg);
    expect(result.restartEvents.size()==1U,"goal-line exit emits restart");
    if(!result.restartEvents.empty()){
        expect(result.restartEvents[0].restart.type==MatchRestartType::CornerKick,"attacking last touch gives corner");
        expect(result.restartEvents[0].restart.awardedTeamId==1U,"corner goes to defending team");
    }
    state.lastTouchPlayerId=state.players[11].id;
    result=advanceMatch(state,1.0/60.0,{},cfg);
    if(!result.restartEvents.empty()){
        expect(result.restartEvents[0].restart.type==MatchRestartType::GoalKick,"defending last touch gives goal kick");
        expect(result.restartEvents[0].restart.awardedTeamId==0U,"goal kick goes to attacking team");
    }
}

void testSentOffPlayerCannotMoveOrTakeRestart() {
    MatchState state=makeState();
    auto& dismissed=state.players[11];
    dismissed.yellowCards=2U;
    dismissed.sentOff=true;
    dismissed.motion.position={4.0,3.0};
    dismissed.motion.velocity={6.0,-2.0};
    const auto advanced=advanceMatch(state,1.0/60.0,
        {{dismissed.id,{{10.0,0.0},{},0.0}}});
    const auto& after=advanced.state.players[11];
    near(after.motion.position.x,4.0,"sent-off player remains at dismissal position");
    near(after.motion.position.y,3.0,"sent-off player does not drift");
    near(after.motion.velocity.length(),0.0,"sent-off player is immobilized");
    MatchState restart=makeState();
    restart.pendingRestart=MatchRestart{MatchRestartType::FreeKick,1U,{0.0,0.0,0.5},0.0,0U};
    restart.players[11].yellowCards=2U;
    restart.players[11].sentOff=true;
    throws([&]{(void)restartMatch(restart,restart.players[11].id);},
        "sent-off player cannot take a restart");
}
int main() {
    std::cerr << "RUN testKickoffOwnershipAndSecondHalfTransition();\n";
    testKickoffOwnershipAndSecondHalfTransition();
    std::cerr << "RUN testMatchPeriodBoundariesDiscardHalfTimeBacklogAndFreezeFullTime();\n";
    testMatchPeriodBoundariesDiscardHalfTimeBacklogAndFreezeFullTime();
    std::cerr << "RUN testFullTimeResolvesEveryMatchOutcome();\n";
    testFullTimeResolvesEveryMatchOutcome();
    std::cerr << "RUN testSecondHalfRejectsPendingRestart();\n";
    testSecondHalfRejectsPendingRestart();
    std::cerr << "RUN testGoalsOnExactPeriodBoundaryAreCountedBeforeTheMatchStops();\n";
    testGoalsOnExactPeriodBoundaryAreCountedBeforeTheMatchStops();
    std::cerr << "RUN testRosterValidationRequiresElevenPerTeam();\n";
    testRosterValidationRequiresElevenPerTeam();
    std::cerr << "RUN testFixedStepAndBacklogAreDeterministic();\n";
    testFixedStepAndBacklogAreDeterministic();
    std::cerr << "RUN testPlayerCommandAdvancesMotion();\n";
    testPlayerCommandAdvancesMotion();
    std::cerr << "RUN testBallGravityAndClockAdvanceTogether();\n";
    testBallGravityAndClockAdvanceTogether();
    std::cerr << "RUN testRuntimeAcquiresPossessionAndEmitsFirstTouchEvent();\n";
    testRuntimeAcquiresPossessionAndEmitsFirstTouchEvent();
    std::cerr << "RUN testRuntimeRejectsPossessionOwnerOutsideRoster();\n";
    testRuntimeRejectsPossessionOwnerOutsideRoster();
    std::cerr << "RUN testRuntimeDribbleCommandStartsBallCarry();\n";
    testRuntimeDribbleCommandStartsBallCarry();
    std::cerr << "RUN testRuntimeExecutesShotAndDetectsGoal();\n";
    testRuntimeExecutesShotAndDetectsGoal();
    std::cerr << "RUN testRuntimeDetectsGoalCrossingAndRejectsOutsideMouth();\n";
    testRuntimeDetectsGoalCrossingAndRejectsOutsideMouth();
    std::cerr << "RUN testRuntimeExecutesGroundPassAndClearsOwnership();\n";
    testRuntimeExecutesGroundPassAndClearsOwnership();
    std::cerr << "RUN testRuntimeRejectsOpponentPassTarget();\n";
    testRuntimeRejectsOpponentPassTarget();
    std::cerr << "RUN testRuntimeTackleWinsPossessionAndAppliesImpulse();\n";
    testRuntimeTackleWinsPossessionAndAppliesImpulse();
    std::cerr << "RUN testSentOffPlayerCannotExecuteTackle();\n";
    testSentOffPlayerCannotExecuteTackle();
    std::cerr << "RUN testSentOffPlayerCannotPassOrShoot();\n";
    testSentOffPlayerCannotPassOrShoot();
    std::cerr << "RUN testActivePlayerCannotPassToSentOffTeammate();\n";
    testActivePlayerCannotPassToSentOffTeammate();
    std::cerr << "RUN testSentOffPlayerCannotAcquirePossession();\n";
    testSentOffPlayerCannotAcquirePossession();
    std::cerr << "RUN testOnlyOneSuccessfulTackleResolvesPerFixedStep();\n";
    testOnlyOneSuccessfulTackleResolvesPerFixedStep();
    std::cerr << "RUN testRuntimeClassifiesOpponentInterception();\n";
    testRuntimeClassifiesOpponentInterception();
    std::cerr << "RUN testRuntimeGoalAndMatchFlow();\n";
    testRuntimeGoalAndMatchFlow();
    std::cerr << "RUN testGoalAwardsKickoffAndPlayResumes();\n";
    testGoalAwardsKickoffAndPlayResumes();
    std::cerr << "RUN testMultipleGoalsAndKickoffsInOneMatch();\n";
    testMultipleGoalsAndKickoffsInOneMatch();
    std::cerr << "RUN testRestartEnforcesOpponentDistances();\n";
    testRestartEnforcesOpponentDistances();
    std::cerr << "RUN testGoalKickPlacementAndPenaltyAreaRestrictions();\n";
    testGoalKickPlacementAndPenaltyAreaRestrictions();
    std::cerr << "RUN testRuntimeGoalkeeperCatchPreventsGoal();\n";
    testRuntimeGoalkeeperCatchPreventsGoal();
    std::cerr << "RUN testRuntimeGoalkeeperMissAllowsGoal();\n";
    testRuntimeGoalkeeperMissAllowsGoal();
    std::cerr << "RUN testSentOffGoalkeeperCannotSave();\n";
    testSentOffGoalkeeperCannotSave();
    std::cerr << "RUN testRuntimeGoalkeeperParryPreventsGoal();\n";
    testRuntimeGoalkeeperParryPreventsGoal();
    std::cerr << "RUN testParriedReboundCanBeRecoveredByOpponent();\n";
    testParriedReboundCanBeRecoveredByOpponent();
    std::cerr << "RUN testGoalkeeperCanHandleRepeatedShotsInOneMatch();\n";
    testGoalkeeperCanHandleRepeatedShotsInOneMatch();
    std::cerr << "RUN testFoulAwardsFreeKickAndSecondYellowSendsOff();\n";
    testFoulAwardsFreeKickAndSecondYellowSendsOff();
    std::cerr << "RUN testAdvantageAllowsForwardPossessionToContinue();\n";
    testAdvantageAllowsForwardPossessionToContinue();
    std::cerr << "RUN testBasicOffsideStopsPassAndAwardsFreeKick();\n";
    testBasicOffsideStopsPassAndAwardsFreeKick();
    std::cerr << "RUN testSentOffDefenderDoesNotCountForOffsideLine();\n";
    testSentOffDefenderDoesNotCountForOffsideLine();
    std::cerr << "RUN testTouchlineOutAndRestart();\n";
    testTouchlineOutAndRestart();
    std::cerr << "RUN testGoalLineRestartClassification();\n";
    testGoalLineRestartClassification();
    std::cerr << "RUN testSentOffPlayerCannotMoveOrTakeRestart();\n";
    testSentOffPlayerCannotMoveOrTakeRestart();
    std::cerr << "RUN testCommandValidation();\n";
    testCommandValidation();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "Match runtime: all tests passed\n";
    return 0;
}
