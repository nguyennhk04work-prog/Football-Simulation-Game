#include "FootballSimCore/WorldStep.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}

WorldPlayerBody player(std::uint64_t id, double x, double vx, double inverseMass = 0.0) {
    return {id, {{x, -1.0, 0.0}, {x, 1.0, 0.0}, 0.25}, {{vx, 0.0, 0.0}, inverseMass}, {}};
}

void testEarliestContactAndRemainderAdvance() {
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(20, 2.0, 0.0), player(10, 0.0, 0.0)},
                         1.0, 0.0, 4, 42};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed, "world step completes");
    expect(!result.events.empty(), "world step emits contact event");
    expect(result.events.front().ballId == 42, "contact event preserves caller-supplied ball ID");
    expect(result.events.front().playerId == 10, "earliest player contact is selected");
    near(result.elapsedSeconds, 1.0, "remaining interval is advanced after response");
    near(result.ball.center.x, -6.0, "elastic response advances ball away during the remainder");
}

void testStableIdTieBreak() {
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(9, 0.0, 0.0), player(3, 0.0, 0.0)},
                         1.0, 0.0, 1};
    const auto result = stepWorld(input);
    expect(result.events.size() == 1U && result.events.front().playerId == 3,
           "equal-time contacts use stable ascending player ID");
}

void testCollisionFilterSuppressesPair() {
    auto p = player(1, 0.0, 0.0);
    p.filter.categoryBits = 2U;
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {1U, 1U}, {p}, 0.0, 0.0, 2};
    const auto result = stepWorld(input);
    expect(result.events.empty(), "collision filters suppress incompatible pair");
    near(result.ball.center.x, 5.0, "filtered ball completes free-flight step");
}

void testIterationLimitReturnsUnconsumedTime() {
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(1, -2.0, 4.0, 1.0), player(2, -0.3, 0.0)}, 1.0, 0.0, 1};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::ContactIterationLimitReached,
           "contact budget exhaustion is explicit");
    expect(result.remainingSeconds > 0.0, "unconsumed time is returned, not silently discarded");
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "iteration-limited world step conserves requested time");
}

void testPlayerOrderDoesNotChangeStableContactSelection() {
    WorldStepInput first{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(9, 0.0, 0.0), player(3, 0.0, 0.0)},
                         1.0, 0.0, 1, 42};
    WorldStepInput second = first;
    std::swap(second.players[0], second.players[1]);

    const auto a = stepWorld(first);
    const auto b = stepWorld(second);
    expect(a.events.size() == 1U && b.events.size() == 1U,
           "permuted player input produces one selected contact");
    if (!a.events.empty() && !b.events.empty()) {
        expect(a.events.front().playerId == 3U && b.events.front().playerId == 3U,
               "stable ID tie-break is independent of player input order");
        near(a.events.front().timeSeconds, b.events.front().timeSeconds,
             "permuted input preserves contact time");
        near(a.ball.center.x, b.ball.center.x,
             "permuted input preserves resulting ball position");
    }
}

void testFreeFlightAdvancesEveryPlayerCapsule() {
    WorldStepInput input{0.5, {{100.0, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(7, 1.0, 2.0)}, 0.0, 0.0, 2, 42};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "free-flight world step completes");
    near(result.players.front().capsule.segmentStart.x, 2.0,
         "free-flight advances player capsule start");
    near(result.players.front().capsule.segmentEnd.x, 2.0,
         "free-flight advances player capsule end");
    near(result.elapsedSeconds + result.remainingSeconds, 0.5,
         "elapsed and remaining time conserve requested duration");
}

void testStaticPlayerDoesNotGainVelocity() {
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(5, 0.0, 0.0, 0.0)}, 1.0, 0.0, 2, 42};
    const auto result = stepWorld(input);
    expect(!result.events.empty(), "static player collision is recorded");
    near(result.players.front().body.velocity.x, 0.0,
         "zero-inverse-mass player remains static after collision");
    near(result.ballBody.velocity.x, -10.0,
         "elastic collision reflects ball from static player");
}

void testWorldStepDoesNotMutateCallerInput() {
    WorldStepInput input{0.5, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(8, 0.0, 0.0)}, 1.0, 0.0, 2, 42};
    const auto originalBall = input.ball;
    const auto originalBallBody = input.ballBody;
    const auto originalPlayer = input.players.front();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "input-ownership scenario completes");
    near(input.ball.center.x, originalBall.center.x,
         "world step does not mutate caller ball geometry");
    near(input.ballBody.velocity.x, originalBallBody.velocity.x,
         "world step does not mutate caller ball velocity");
    near(input.players.front().capsule.segmentStart.x,
         originalPlayer.capsule.segmentStart.x,
         "world step does not mutate caller player geometry");
    near(input.players.front().body.velocity.x, originalPlayer.body.velocity.x,
         "world step does not mutate caller player velocity");
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "completed world step conserves requested time");
}

void testStaticPlaneContactIsScheduledAndResolved() {
    WorldStepInput input{1.0, {{0.0, 0.0, 5.0}, 0.5}, {{0.0, 0.0, -10.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "world step completes after plane impact");
    expect(result.events.size() == 1U,
           "world step emits one static-plane contact event");
    if (!result.events.empty()) {
        expect(result.events.front().target == WorldContactTarget::StaticPlane,
               "plane contact event identifies its target kind");
        expect(result.events.front().playerId == 0U,
               "static-plane event does not invent a player ID");
        near(result.events.front().timeSeconds, 0.45,
             "plane contact is scheduled at earliest time of impact");
    }
    near(result.ballBody.velocity.z, 10.0,
         "elastic static-plane response reverses incoming normal velocity");
    near(result.ball.center.z, 6.0,
         "ball advances through the remainder after plane response");
    near(result.elapsedSeconds, 1.0,
         "plane impact and remainder consume the requested duration");
}

void testPlaneAndPlayerContactsUseEarliestTime() {
    auto tiedPlayer = player(7, 0.0, 0.0);
    tiedPlayer.capsule.segmentStart.z = -0.25;
    tiedPlayer.capsule.segmentEnd.z = -0.25;
    WorldStepInput input{1.0, {{0.0, 0.0, 5.0}, 0.5}, {{0.0, 0.0, -10.0}, 1.0},
                         {}, {tiedPlayer}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    const auto result = stepWorld(input);
    expect(!result.events.empty(), "mixed plane/player scene emits contact");
    if (!result.events.empty()) {
        expect(result.events.front().target == WorldContactTarget::StaticPlane,
               "exact-time tie is resolved by the documented plane-before-player rule");
    }
}

void testPlaneValidationRejectsInvalidNormal() {
    WorldStepInput input{0.1, {{0.0, 0.0, 2.0}, 0.5}, {{}, 1.0},
                         {}, {}, 0.5, 0.0, 2, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 2.0}, 0.0};
    throws([&] { (void)stepWorld(input); },
           "world step rejects a non-unit static-plane normal");
}

void testAcceleratedBallPlaneImpactsAndRemainder() {
    WorldStepInput input{3.5, {{0.0, 0.0, 5.0}, 0.5}, {{}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    input.ballAcceleration = {0.0, 0.0, -10.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "accelerated ball world step completes through repeated plane impacts");
    expect(result.events.size() == 2U,
           "accelerated ball detects both the first impact and later return impact");
    if (result.events.size() == 2U) {
        near(result.events[0].timeSeconds, std::sqrt(0.9),
             "first gravity-driven impact uses exact accelerated TOI");
        expect(result.events[1].timeSeconds > result.events[0].timeSeconds,
               "second impact occurs after the rebound flight");
        expect(result.events[0].target == WorldContactTarget::StaticPlane &&
               result.events[1].target == WorldContactTarget::StaticPlane,
               "accelerated impact events identify static plane target");
        near(result.events[0].normalImpulse, 2.0 * std::sqrt(90.0),
             "impact response uses gravity-updated incoming velocity at exact contact");
    }
    expect(result.ball.center.z >= 0.5 - 1e-8,
           "accelerated ball remains outside plane after impact scheduling");
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "accelerated world step conserves requested time");
}

void testAcceleratedOverlappingPlaneSeparatingThenReturningFailsClosed() {
    WorldStepInput input{1.0, {{0.0, 0.0, 0.49}, 0.5}, {{0.0, 0.0, 1.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    input.ballAcceleration = {0.0, 0.0, -8.0};

    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "separating initial plane overlap under inward acceleration fails closed");
    expect(result.events.empty(),
           "unresolved initial overlap does not fabricate a contact impulse");
    near(result.elapsedSeconds, 0.0,
         "unresolved separating-overlap scenario does not advance time");
    near(result.remainingSeconds, input.durationSeconds,
         "unresolved separating-overlap scenario preserves the full interval");
    near(result.ball.center.z, input.ball.center.z,
         "unresolved separating-overlap scenario preserves ball state");
}

void testAcceleratedOverlappingPlaneWithTangentialMotionFailsClosed() {
    WorldStepInput input{1.0, {{0.0, 0.0, 0.49}, 0.5}, {{1.0, 0.0, 0.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    // Non-zero acceleration in the plane makes this exercise accelerated CCD.
    input.ballAcceleration = {1.0, 0.0, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "accelerated persistent plane overlap with tangential motion fails closed");
    near(result.elapsedSeconds, 0.0,
         "tangential plane overlap does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "tangential plane overlap preserves the full interval");
}

void testLinearOverlappingPlaneWithTangentialMotionFailsClosed() {
    WorldStepInput input{1.0, {{0.0, 0.0, 0.49}, 0.5}, {{1.0, 0.0, 0.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "linear persistent plane overlap with tangential motion fails closed");
    near(result.elapsedSeconds, 0.0,
         "linear tangential plane overlap does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "linear tangential plane overlap preserves the full interval");
}

void testAcceleratedOverlappingCapsuleWithTangentialMotionFailsClosed() {
    WorldStepInput input{1.0, {{-0.49, 0.0, 0.0}, 0.25}, {{0.0, 1.0, 0.0}, 1.0},
                         {}, {player(1, 0.0, 0.0)}, 1.0, 0.0, 4, 42};
    // Non-zero tangential acceleration ensures this regression exercises the
    // certified accelerated-CCD path rather than the legacy linear sweep.
    input.ballAcceleration = {0.0, 0.0, 1.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "persistent capsule overlap with tangential motion fails closed");
    near(result.elapsedSeconds, 0.0,
         "tangential capsule overlap does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "tangential capsule overlap preserves the full interval");
}

void testLinearOverlappingCapsuleWithTangentialMotionFailsClosed() {
    WorldStepInput input{1.0, {{-0.49, 0.0, 0.0}, 0.25}, {{0.0, 1.0, 0.0}, 1.0},
                         {}, {player(1, 0.0, 0.0)}, 1.0, 0.0, 4, 42};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "linear persistent capsule overlap with tangential motion fails closed");
    near(result.elapsedSeconds, 0.0,
         "linear tangential capsule overlap does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "linear tangential capsule overlap preserves the full interval");
    near(result.ball.center.x, input.ball.center.x,
         "linear tangential capsule overlap preserves the initial ball position");
}

void testAcceleratedBallPlayerContactUsesCurvedTrajectory() {
    WorldStepInput input{1.0, {{-2.0, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(1, 0.0, 0.0)}, 1.0, 0.0, 4, 42};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "accelerated ball-player world step preserves time after unresolved post-impact resting contact");
    expect(result.events.size() == 1U,
           "curved accelerated path schedules ball-player contact");
    expect(result.remainingSeconds > 0.0,
           "unresolved post-impact contact returns unconsumed time");
    if (!result.events.empty()) {
        near(result.events.front().timeSeconds, std::sqrt(1.5/4.0),
             "world step uses earliest curved-path ball-player TOI");
        expect(result.events.front().target == WorldContactTarget::Player &&
               result.events.front().playerId == 1U,
               "accelerated contact event preserves player target identity");
        expect(result.events.front().normalImpulse > 0.0,
               "accelerated contact response uses incoming velocity at TOI");
    }
    expect(result.ballBody.velocity.x < 0.0,
           "elastic response reverses accelerated incoming velocity");
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "accelerated ball-player step conserves requested time");
}


void testAcceleratedWorldStepSchedulesEarliestMixedPlayerAndPlaneContact() {
    auto p=player(7,0.0,0.0);
    p.capsule.segmentStart.z=0.5;
    p.capsule.segmentEnd.z=0.5;
    WorldStepInput input{1.0, {{-2.0,0.0,2.0},0.25}, {{},1.0},
                         {}, {p}, 1.0, 0.0, 5, 42};
    input.ballAcceleration={8.0,0.0,-8.0};
    input.staticPlane=PlaneCollider{{0.0,0.0,1.0},0.0};
    const auto result=stepWorld(input);
    expect(result.status==WorldStepStatus::UncertainCCD,
           "mixed accelerated world stops when a later resting contact is unresolved");
    expect(!result.events.empty(),"accelerated mixed world records its proven first contact");
    if(!result.events.empty()) {
        expect(result.events.front().target==WorldContactTarget::Player,
               "accelerated world schedules earlier player contact before plane");
        near(result.events.front().timeSeconds,std::sqrt(1.5/4.0),
             "mixed world player TOI is globally earliest");
    }
    expect(result.remainingSeconds>0.0,
           "uncertain mixed world returns unconsumed time instead of guessing");
    near(result.elapsedSeconds+result.remainingSeconds,input.durationSeconds,
         "mixed accelerated world conserves requested time on uncertainty");
}

void testAcceleratedWorldStepRespectsPlayerFiltersAndStableIds() {
    auto filtered=player(1,0.0,0.0);
    filtered.filter.categoryBits=2U;
    WorldStepInput filteredInput{1.0,{{-2.0,0.0,0.0},0.25},{{},1.0},
                                 {1U,1U},{filtered},0.5,0.0,3,42};
    filteredInput.ballAcceleration={8.0,0.0,0.0};
    const auto filteredResult=stepWorld(filteredInput);
    expect(filteredResult.events.empty(),
           "accelerated curved-path collision respects mutual collision filters");

    WorldStepInput tied{1.0,{{-2.0,0.0,0.0},0.25},{{},1.0},{},
                        {player(9,0.0,0.0),player(3,0.0,0.0)},0.0,0.0,1,42};
    tied.ballAcceleration={8.0,0.0,0.0};
    const auto tiedResult=stepWorld(tied);
    expect(tiedResult.status==WorldStepStatus::UncertainCCD,
           "overlapping certified accelerated TOI brackets are not ordered by player ID");
    expect(tiedResult.events.empty(),
           "ambiguous simultaneous accelerated contacts are not guessed or partially resolved");
    near(tiedResult.elapsedSeconds+tiedResult.remainingSeconds,tied.durationSeconds,
         "ambiguous accelerated contact ordering preserves the unconsumed interval");
}

void testOverlappingAcceleratedPlaneAndPlayerBracketsFailClosed() {
    auto p = player(17, 0.0, 0.0);
    p.capsule.segmentStart = {0.0, 0.0, 0.0};
    p.capsule.segmentEnd = {0.0, 0.0, 0.0};
    WorldStepInput input{1.0, {{0.0, 0.0, 2.0}, 0.25}, {{}, 1.0},
                         {}, {p}, 0.0, 0.0, 3, 42};
    input.ballAcceleration = {0.0, 0.0, -8.0};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.25};

    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "overlapping accelerated plane/player TOI brackets fail closed");
    expect(result.events.empty(),
           "ambiguous plane/player ordering is not partially resolved");
    near(result.elapsedSeconds, 0.0,
         "ambiguous plane/player ordering does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "ambiguous plane/player ordering preserves the full interval");
}

void testNearUnitPlaneNormalDoesNotInventRestingContact() {
    WorldStepInput input{1.0e-4, {{0.0, 0.0, 0.50000025}, 0.5},
                         {{}, 1.0}, {}, {}, 0.5, 0.0, 2, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 0.9999995}, 0.0};
    input.ballAcceleration = {0.0, 0.0, -1.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "near-unit plane normal does not classify a separated ball as resting contact");
    expect(result.events.empty(),
           "near-unit plane normal does not fabricate an initial contact event");
}

void testAcceleratedBallRejectsUnsupportedRestingContact() {
    WorldStepInput input{0.1, {{0.0, 0.0, 0.5}, 0.5}, {{}, 1.0},
                         {}, {}, 0.5, 0.0, 2};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    input.ballAcceleration = {0.0, 0.0, -9.8};
    throws([&] { (void)stepWorld(input); },
           "accelerated ball rejects unsupported initial resting contact");
}


void testAcceleratedRestingPlayerContactFailsFastUnderInwardAcceleration() {
    WorldStepInput input{0.25,{{-0.5,0.0,0.0},0.25},{{},1.0},{},
                         {player(1,0.0,0.0)},0.5,0.0,3,42};
    input.ballAcceleration={8.0,0.0,0.0};
    const auto result=stepWorld(input);
    expect(result.status==WorldStepStatus::UncertainCCD,
           "unresolved initial resting player contact under inward acceleration is reported as uncertain");
    near(result.elapsedSeconds+result.remainingSeconds,input.durationSeconds,
         "initial resting player uncertainty preserves the full unconsumed interval");
}

void testAmbiguousInitialTouchWithSeparatingAccelerationFailsClosed() {
    WorldStepInput input{0.25,{{-0.5,0.0,0.0},0.25},{{},1.0},{},
                         {player(1,0.0,0.0)},0.5,0.0,3,42};
    input.ballAcceleration={-8.0,0.0,0.0};
    const auto result=stepWorld(input);
    expect(result.status==WorldStepStatus::UncertainCCD,
           "ambiguous initial touch with separating acceleration fails closed");
    expect(result.events.empty(),
           "unresolved initial touch does not fabricate an impulse event");
    near(result.elapsedSeconds, 0.0,
         "unresolved initial touch does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "unresolved initial touch preserves the full interval");
    near(result.ball.center.x, input.ball.center.x,
         "unresolved initial touch preserves the initial ball position");
}

void testTinyScaleLinearPlaneOverlapFailsClosed() {
    WorldStepInput input{1.0, {{0.0, 0.0, 0.49e-16}, 1.0e-16},
                         {{1.0e-16, 0.0, 0.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "scale-relative tiny plane overlap fails closed");
    expect(result.elapsedSeconds == 0.0,
           "tiny plane overlap does not advance simulated time");
    expect(result.remainingSeconds == input.durationSeconds,
           "tiny plane overlap preserves the full interval");
}

void testPlaneOverlapIgnoresLargeCoordinatesTangentToPlane() {
    WorldStepInput input{1.0, {{1.0e16, 0.0, 0.49}, 0.5},
                         {{0.0, 1.0, 0.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "large tangential coordinate does not hide a real plane overlap");
    expect(result.elapsedSeconds == 0.0,
           "large-coordinate tangential plane overlap does not advance time");
    expect(result.remainingSeconds == input.durationSeconds,
           "large-coordinate tangential plane overlap preserves the full interval");
}

void testOverlappingCapsuleWithInwardMotionAndZeroInverseMassFailsClosed() {
    WorldStepInput input{1.0, {{-0.49, 0.0, 0.0}, 0.25},
                         {{1.0, 0.0, 0.0}, 0.0},
                         {}, {player(1, 0.0, 0.0, 0.0)},
                         1.0, 0.0, 4, 42};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "inward capsule overlap with zero inverse mass fails closed");
    expect(result.events.empty(),
           "unresolvable zero-mass overlap does not fabricate an impulse event");
    expect(result.elapsedSeconds == 0.0,
           "unresolvable zero-mass overlap does not advance time");
    expect(result.remainingSeconds == input.durationSeconds,
           "unresolvable zero-mass overlap preserves the full interval");
}

void testZeroTimeResponseRechecksPreviouslyIgnoredPlane() {
    WorldStepInput input{1.0, {{0.0, 0.0, 0.49}, 0.5},
                         {{0.0, 0.0, 1.0}, 1.0}, {},
                         {player(7, 0.0, 0.0, 0.0)}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    input.players.front().capsule.segmentStart = {0.0, 0.0, 0.8};
    input.players.front().capsule.segmentEnd = {0.0, 0.0, 1.8};

    const auto result = stepWorld(input);
    expect(result.status != WorldStepStatus::Completed,
           "a zero-time player impulse cannot invalidate an ignored plane contact and still complete");
    near(result.elapsedSeconds, 0.0,
         "simultaneous unresolved zero-time contacts do not consume simulation time");
    near(result.remainingSeconds, input.durationSeconds,
         "simultaneous unresolved zero-time contacts preserve the full interval");
    near(result.ball.center.z, input.ball.center.z,
         "unresolved zero-time contact chain preserves the ball position");
}

void testDuplicateIdsRejected() {
    WorldStepInput input{0.1, {{}, 0.25}, {{}, 1.0}, {},
                         {player(4, 1.0, 0.0), player(4, 2.0, 0.0)}, 0.0, 0.0, 2};
    throws([&] { (void)stepWorld(input); }, "duplicate player IDs are rejected");
}
}

int main() {
    testEarliestContactAndRemainderAdvance();
    testStableIdTieBreak();
    testCollisionFilterSuppressesPair();
    testIterationLimitReturnsUnconsumedTime();
    testPlayerOrderDoesNotChangeStableContactSelection();
    testFreeFlightAdvancesEveryPlayerCapsule();
    testStaticPlayerDoesNotGainVelocity();
    testWorldStepDoesNotMutateCallerInput();
    testStaticPlaneContactIsScheduledAndResolved();
    testPlaneAndPlayerContactsUseEarliestTime();
    testPlaneValidationRejectsInvalidNormal();
    testAcceleratedBallPlaneImpactsAndRemainder();
    testAcceleratedOverlappingPlaneSeparatingThenReturningFailsClosed();
    testAcceleratedOverlappingPlaneWithTangentialMotionFailsClosed();
    testLinearOverlappingPlaneWithTangentialMotionFailsClosed();
    testAcceleratedOverlappingCapsuleWithTangentialMotionFailsClosed();
    testLinearOverlappingCapsuleWithTangentialMotionFailsClosed();
    testAcceleratedBallPlayerContactUsesCurvedTrajectory();
    testAcceleratedWorldStepSchedulesEarliestMixedPlayerAndPlaneContact();
    testAcceleratedWorldStepRespectsPlayerFiltersAndStableIds();
    testOverlappingAcceleratedPlaneAndPlayerBracketsFailClosed();
    testAcceleratedRestingPlayerContactFailsFastUnderInwardAcceleration();
    testAmbiguousInitialTouchWithSeparatingAccelerationFailsClosed();
    testNearUnitPlaneNormalDoesNotInventRestingContact();
    testZeroTimeResponseRechecksPreviouslyIgnoredPlane();
    testTinyScaleLinearPlaneOverlapFailsClosed();
    testPlaneOverlapIgnoresLargeCoordinatesTangentToPlane();
    testOverlappingCapsuleWithInwardMotionAndZeroInverseMassFailsClosed();
    testAcceleratedBallRejectsUnsupportedRestingContact();
    testDuplicateIdsRejected();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "World step: all tests passed\n";
    return 0;
}
