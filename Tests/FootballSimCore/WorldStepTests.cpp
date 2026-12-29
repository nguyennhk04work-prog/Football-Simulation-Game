#include "FootballSimCore/WorldStep.h"

#include <algorithm>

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

WorldStepPersistentSupportConfig testPersistentSupportConfig();

void testEarliestContactAndRemainderAdvance() {
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(20, 2.0, 0.0), player(10, 0.0, 0.0)},
                         0.0, 0.0, 4, 42};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed, "world step completes");
    expect(!result.events.empty(), "world step emits contact event");
    expect(result.events.front().ballId == 42, "contact event preserves caller-supplied ball ID");
    expect(result.events.front().playerId == 10, "earliest player contact is selected");
    near(result.elapsedSeconds, 1.0, "remaining interval is advanced after response");
    near(result.ball.center.x, -0.5, "ball advances with post-impact velocity for remainder");
}

void testStableIdTieBreak() {
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(9, 0.0, 0.0), player(3, 0.0, 0.0)},
                         0.0, 0.0, 1};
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
                         {}, {player(1, -2.0, 4.0, 1.0), player(2, 2.0, 0.0)}, 0.0, 0.0, 1};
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
                         0.0, 0.0, 1, 42};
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
                         {}, {player(8, 0.0, 0.0)}, 0.0, 0.0, 2, 42};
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
    expect(result.status == WorldStepStatus::NumericalUncertainty,
           "accelerated world step stops safely when post-impact contact cannot be certified");
    expect(!result.events.empty(),
           "accelerated ball records the first gravity-driven plane impact");
    if (!result.events.empty()) {
        expect(std::abs(result.events[0].timeSeconds - std::sqrt(0.9)) < 1e-7,
               "first gravity-driven impact uses a bounded accelerated TOI");
        expect(result.events[0].target == WorldContactTarget::StaticPlane,
               "accelerated impact event identifies static plane target");
        expect(result.events[0].timeSecondsBracket.has_value(),
               "accelerated plane event exposes a bounded absolute TOI");
        if (result.events[0].timeSecondsBracket) {
            expect(result.events[0].timeSecondsBracket->contains(result.events[0].timeSeconds) &&
                       result.events[0].timeSecondsBracket->upper() -
                           result.events[0].timeSecondsBracket->lower() <= 1e-8,
                   "plane event time lies inside its certified bracket");
        }
        expect(std::abs(result.events[0].normalImpulse - 2.0 * std::sqrt(90.0)) < 1e-7,
               "impact response uses gravity-updated incoming velocity at TOI");
    }
    expect(result.remainingSeconds > 0.0,
           "uncertain post-impact remainder is preserved rather than silently simulated");
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "uncertain accelerated world step conserves requested time");
}

void testAcceleratedBallPlayerContactUsesCurvedTrajectory() {
    WorldStepInput input{1.0, {{-2.0, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(1, 0.0, 0.0)}, 1.0, 0.0, 4, 42};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty,
           "accelerated ball-player step fails closed on unresolved post-impact contact");
    expect(!result.events.empty(),
           "curved accelerated path schedules ball-player contact");
    if (!result.events.empty()) {
        near(result.events.front().timeSeconds, std::sqrt(1.5/4.0),
             "world step uses earliest curved-path ball-player TOI");
        expect(result.events.front().target == WorldContactTarget::Player &&
               result.events.front().playerId == 1U,
               "accelerated contact event preserves player target identity");
        expect(result.events.front().timeSecondsBracket.has_value() &&
                   result.events.front().timeSecondsBracket->contains(
                       result.events.front().timeSeconds),
               "accelerated player event exposes a bracket containing its event time");
        expect(result.events.front().normalImpulse > 0.0,
               "accelerated contact response uses incoming velocity at TOI");
    }
    expect(result.ballBody.velocity.x < 0.0,
           "elastic response reverses accelerated incoming velocity");
    expect(result.remainingSeconds > 0.0,
           "uncertain post-impact remainder is returned to the caller");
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
    expect(result.status==WorldStepStatus::NumericalUncertainty,
           "mixed accelerated world fails closed at unresolved post-impact contact");
    expect(!result.events.empty(),"accelerated mixed world emits contacts");
    if(!result.events.empty()) {
        expect(result.events.front().target==WorldContactTarget::Player,
               "accelerated world schedules earlier player contact before plane");
        near(result.events.front().timeSeconds,std::sqrt(1.5/4.0),
             "mixed world player TOI is globally earliest");
    }
    expect(result.remainingSeconds>0.0,
           "mixed world preserves the unprocessed interval after uncertainty");
    near(result.elapsedSeconds+result.remainingSeconds,input.durationSeconds,
         "mixed accelerated world conserves requested time");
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
    expect(tiedResult.status==WorldStepStatus::NumericalUncertainty &&
               tiedResult.events.empty(),
           "accelerated overlapping TOI intervals fail closed instead of tie-breaking estimates");
}

void testAcceleratedStaticPlaneRestingSupportCancelsGravity() {
    WorldStepInput input{1.0, {{0.0, 0.0, 0.5}, 0.5}, {{}, 1.0},
                         {}, {}, 0.5, 0.0, 8, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    input.ballAcceleration = {0.0, 0.0, -9.81};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "static-plane resting support completes under inward acceleration");
    near(result.ball.center.z, 0.5,
         "resting support prevents gravity from moving ball through the plane");
    near(result.ballBody.velocity.z, 0.0,
         "resting support does not create a spurious rebound velocity");
    expect(result.events.empty(),
           "persistent resting support does not fabricate repeated impact events");
    near(result.elapsedSeconds, input.durationSeconds,
         "resting support consumes the full requested duration");
    near(result.remainingSeconds, 0.0,
         "resting support leaves no unprocessed time after convergence");
}

void testAcceleratedBallRejectsUnsupportedRestingContact() {
    WorldStepInput input{0.1, {{0.0, 0.0, 0.5}, 0.5}, {{}, 1.0},
                         {}, {}, 0.5, 0.0, 2};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    input.ballAcceleration = {0.0, 0.0, -9.8};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed &&
               result.events.empty(),
           "static plane resting contact is handled by support acceleration");
    near(result.ball.center.z, 0.5,
         "supported ball remains outside the static plane");
}


void testAcceleratedRestingPlayerContactFailsFastUnderInwardAcceleration() {
    WorldStepInput input{0.25,{{-0.5,0.0,0.0},0.25},{{},1.0},{},
                         {player(1,0.0,0.0)},0.5,0.0,3,42};
    input.ballAcceleration={8.0,0.0,0.0};
    const auto result=stepWorld(input);
    expect(result.status==WorldStepStatus::NumericalUncertainty &&
               result.elapsedSeconds==0.0 &&
               result.remainingSeconds==input.durationSeconds,
           "unresolved initial resting player contact returns uncertainty without advancing time");
}

void testAcceleratedKinematicPlayerPersistentSupportCancelsInwardAcceleration() {
    WorldStepInput input{0.25, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(1U, 0.0, 0.0, 0.0)}, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "certified kinematic player support completes");
    near(result.ball.center.x, -0.5,
         "persistent support prevents inward acceleration from penetrating capsule");
    near(result.ballBody.velocity.x, 0.0,
         "support projection cancels inward normal velocity growth");
    expect(result.events.empty(),
           "persistent support does not fabricate an impact event");
    near(result.elapsedSeconds, input.durationSeconds,
         "persistent support consumes the full requested interval");
    near(result.remainingSeconds, 0.0,
         "persistent support leaves no unprocessed time");
    near(result.players.front().body.velocity.x, 0.0,
         "kinematic support target velocity remains prescribed");
}

void testAcceleratedKinematicSupportFailsClosedOnUnresolvedSeparatingTouch() {
    WorldStepInput input{0.25, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(1U, 0.0, 0.0, 0.0)}, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {-8.0, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty &&
               result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "unresolved separating touch fails closed rather than inventing support");
    near(result.ball.center.x, -0.5,
         "unresolved separating touch does not partially advance ball position");
    near(result.ballBody.velocity.x, 0.0,
         "unresolved separating touch does not apply a fabricated support acceleration");
    expect(result.events.empty(),
           "unresolved separating touch emits no fabricated impact event");
}

void testAcceleratedKinematicSupportTracksPrescribedCapsuleTranslation() {
    auto target = player(1U, 0.0, 1.0, 0.0);
    WorldStepInput input{0.2, {{-0.5, 0.0, 0.0}, 0.25}, {{1.0, 0.0, 0.0}, 1.0},
                         {}, {target}, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "persistent support follows a prescribed translating capsule");
    near(result.ball.center.x, -0.3,
         "supported ball preserves its relative position while translating");
    near(result.players.front().capsule.segmentStart.x, 0.2,
         "kinematic capsule advances by its prescribed velocity");
    near(result.ballBody.velocity.x, 1.0,
         "support projection preserves common tangential/normal translation speed");
    expect(result.events.empty(),
           "translated persistent support emits no impact event");
}

void testAcceleratedMultipleKinematicSupportsUseWholeNormalSet() {
    WorldStepInput input{0.2, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(20U, 0.0, 0.0, 0.0),
                              player(10U, 0.0, 0.0, 0.0)},
                         0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "multiple kinematic contacts share one persistent support solve");
    near(result.ball.center.x, -0.5,
         "multi-support solve prevents penetration at every active normal");
    expect(result.events.empty(),
           "multi-support resting manifold emits no impact events");
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "multi-support commit conserves requested time");
}

void testAcceleratedDynamicPlayerPersistentSupportIsCoupled() {
    WorldStepInput input{0.1, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(1U, 0.0, 0.0, 1.0)}, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "certified dynamic-player support completes");
    expect(result.events.empty(),
           "persistent dynamic support does not emit a fabricated impact event");
    near(result.ballBody.velocity.x, 0.4,
         "dynamic support integrates the ball's coupled acceleration");
    near(result.players.front().body.velocity.x, 0.4,
         "dynamic support applies equal/opposite reaction acceleration to player");
    near(result.ball.center.x - result.players.front().capsule.segmentStart.x,
         -0.5, "coupled support preserves relative contact geometry");
    near(result.elapsedSeconds, input.durationSeconds,
         "coupled dynamic support consumes the certified interval");
    near(result.remainingSeconds, 0.0,
         "coupled dynamic support leaves no unprocessed time");
}

void testDynamicSupportPreservesPlayerExternalAcceleration() {
    WorldStepInput input{0.1, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(2U, 0.0, 0.0, 1.0)}, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    input.players.front().externalAcceleration = {1.0, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "dynamic support with player external acceleration completes");
    near(result.ballBody.velocity.x, 0.45,
         "ball acceleration includes its coupled support response");
    near(result.players.front().body.velocity.x, 0.45,
         "player external acceleration is retained alongside support reaction");
}

void testPersistentSupportTransitionsToImpactThenSeparation() {
    WorldStepInput input{0.25, {{-0.5, 0.0, 0.0}, 0.25},
                         {{1.0, 0.0, 0.0}, 1.0}, {},
                         {player(5U, 0.0, 0.0, 1.0)}, 1.0, 0.0, 8U, 42U};
    input.ballAcceleration = {-0.1, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "inward touching state routes from support classification to impact then separation");
    expect(result.events.size() == 1U,
           "support-to-impact transition emits exactly one contact event");
    if (!result.events.empty()) {
        expect(result.events.front().timeSeconds == 0.0 &&
                   result.events.front().normalImpulse > 0.0,
               "initial inward contact is resolved as a zero-time impact");
        expect(result.events.front().timeSecondsBracket.has_value() &&
                   result.events.front().timeSecondsBracket->contains(0.0),
               "zero-time impact retains a certified event bracket");
    }
    near(result.elapsedSeconds, input.durationSeconds,
         "certified post-impact separation advances the remaining interval");
    expect(result.events.size() == 1U,
           "separation does not emit a duplicate impact event");
}

void testAcceleratedPersistentSupportRejectsMixedPlanePlayerSet() {
    WorldStepInput input{0.1, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(1U, 0.0, 0.0, 0.0)}, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {8.0, 0.0, -8.0};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, -0.25};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty &&
               result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "mixed plane/player persistent support fails closed atomically");
}

void testAcceleratedPersistentSupportSolverFailureDoesNotCommit() {
    WorldStepInput input{0.1, {{0.0, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {
                             {1U, {{-0.5, -1.0, 0.0}, {-0.5, 1.0, 0.0}, 0.25}, {{}, 0.0}, {}},
                             {2U, {{0.25, -1.0, -0.4330127018922193},
                                   {0.25, 1.0, -0.4330127018922193}, 0.25}, {{}, 0.0}, {}}
                         }, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {-1.0, 0.0, -1.0};
    auto config = testPersistentSupportConfig();
    config.maxSolverIterations = 1U;
    input.persistentPlayerSupport = config;
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty &&
               result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "non-converged support solver does not commit partial acceleration or time");
}

void testAcceleratedPersistentSupportContactBudgetFailsWithoutCommit() {
    WorldStepInput input{0.1, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(2U, 0.0, 0.0, 0.0),
                              player(1U, 0.0, 0.0, 0.0)},
                         0.5, 0.0, 1U, 42U};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::ContactIterationLimitReached &&
               result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "persistent support contact-budget exhaustion leaves the interval unconsumed");
}

void testAcceleratedPersistentSupportGeometryFailureDoesNotAdvance() {
    auto target = player(1U, 0.0, 0.0, 0.0);
    target.body.velocity.z = 1.0;
    WorldStepInput input{0.1, {{-0.5, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {target}, 0.5, 0.0, 8U, 42U};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    auto config = testPersistentSupportConfig();
    config.geometryTolerances.pointDeviation = 1e-12;
    config.geometryTolerances.normalDeviation = 1e-12;
    config.geometryTolerances.maximumSignedSeparation = 1e-12;
    input.persistentPlayerSupport = config;
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty &&
               result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "uncertified proposed support interval leaves world state and time unchanged");
}

void testAcceleratedTouchingBallCanAccelerateAwayFromPlayer() {
    WorldStepInput input{0.25,{{-0.5,0.0,0.0},0.25},{{},1.0},{},
                         {player(1,0.0,0.0)},0.5,0.0,3,42};
    input.ballAcceleration={-8.0,0.0,0.0};
    const auto result=stepWorld(input);
    expect(result.status==WorldStepStatus::NumericalUncertainty,
           "ambiguous initial player touch returns numerical uncertainty");
    expect(result.events.empty() && result.elapsedSeconds==0.0 &&
               result.remainingSeconds==input.durationSeconds,
           "uncertain initial touch does not fabricate an event or advance the world");
}

WorldStepPersistentSupportConfig testPersistentSupportConfig() {
    return {0.1, 1e-6, {1e-6, 1e-6, 1e-6, 1e-8}, 128U, 1e-9};
}

WorldStepManifoldConfig testManifoldConfig() {
    return {1e-5, {1e-5, 1e-5, 1e-5, 1e-8}, 128U, 1e-9};
}

WorldStepInput simultaneousAcceleratedPlayersInput() {
    WorldStepInput input{1.0, {{-2.0, 0.0, 0.0}, 0.25},
                         {{2.0, 0.0, 0.0}, 1.0}, {},
                         {player(20U, 0.0, 0.0), player(10U, 0.0, 0.0)},
                         0.5, 0.8, 8U, 42U};
    input.ballAcceleration = {0.1, 0.0, 0.0};
    input.multiContactManifold = testManifoldConfig();
    return input;
}

void testAcceleratedTwoPlayerManifoldCommitsAtomically() {
    const auto input = simultaneousAcceleratedPlayersInput();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "certified two-player accelerated manifold completes");
    expect(result.events.size() == 2U,
           "multi-contact manifold emits one event for each clustered player");
    if (result.events.size() == 2U) {
        expect(result.events[0].playerId == 10U && result.events[1].playerId == 20U,
               "manifold events use stable player identity ordering");
        expect(result.events[0].timeSeconds == result.events[1].timeSeconds,
               "all manifold events share one event time");
        expect(result.events[0].timeSecondsBracket.has_value() &&
                   result.events[1].timeSecondsBracket.has_value() &&
                   result.events[0].timeSecondsBracket->contains(result.events[0].timeSeconds) &&
                   result.events[1].timeSecondsBracket->contains(result.events[1].timeSeconds),
               "all manifold events retain an absolute certified time bracket");
        expect(result.events[0].normalImpulse + result.events[1].normalImpulse > 0.0,
               "normal PGS applies a nonzero manifold impulse");
        expect(result.events[0].frictionImpulse == 0.0 &&
                   result.events[1].frictionImpulse == 0.0,
               "multi-contact friction remains disabled");
    }
    expect(result.elapsedSeconds + result.remainingSeconds == input.durationSeconds,
           "multi-contact commit conserves requested simulation time");
}

void testAcceleratedTargetsShareOneCertifiedManifoldTime() {
    auto input = simultaneousAcceleratedPlayersInput();
    input.ballAcceleration = {};
    for (auto& target : input.players) {
        target.externalAcceleration = {0.2, 0.0, 0.0};
        target.body.inverseMass = 1.0;
    }
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed &&
               result.remainingSeconds == 0.0,
           "certified post-impact separation completes the remaining interval");
    expect(result.events.size() == 2U,
           "two accelerated targets are committed in one shared-time manifold");
    if (result.events.size() == 2U) {
        expect(result.events[0].playerId == 10U && result.events[1].playerId == 20U,
               "accelerated target manifold preserves stable ID ordering");
        near(result.events[0].timeSeconds, result.events[1].timeSeconds,
             "accelerated targets share one representative event time");
        expect(result.events[0].timeSecondsBracket.has_value() &&
                   result.events[1].timeSecondsBracket.has_value() &&
                   result.events[0].timeSecondsBracket->contains(result.events[0].timeSeconds) &&
                   result.events[1].timeSecondsBracket->contains(result.events[1].timeSeconds),
               "accelerated target manifold retains certified absolute time brackets");
        expect(result.events[0].normalImpulse + result.events[1].normalImpulse > 0.0,
               "accelerated target manifold solves a nonzero coupled impact");
    }
    for (const auto& target : result.players) {
        expect(target.externalAcceleration.x == 0.2,
               "manifold commit preserves each target's external acceleration");
        expect(target.body.velocity.isFinite(),
               "manifold commit leaves finite target velocity");
    }
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "accelerated target manifold preserves unprocessed remainder");
}

void testZeroTimeManifoldImpactDoesNotHidePossibleReimpact() {
    WorldStepInput input{0.25, {{-0.5, 0.0, 0.0}, 0.25},
                         {{1.0, 0.0, 0.0}, 1.0}, {},
                         {player(20U, 0.0, 0.0, 1.0), player(10U, 0.0, 0.0, 1.0)},
                         1.0, 0.0, 8U, 42U};
    input.players[0].externalAcceleration = {-0.2, 0.0, 0.0};
    input.players[1].externalAcceleration = {-0.2, 0.0, 0.0};
    input.multiContactManifold = testManifoldConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty,
           "possible post-impact recontact remains fail-closed at zero time");
    expect(result.events.size() == 2U,
           "zero-time manifold impact is committed before reimpact classification");
    expect(result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "uncertain zero-time reimpact preserves the unadvanced interval");
}

void testAcceleratedTargetManifoldIsPermutationInvariantAndRepeatable() {
    auto firstInput = simultaneousAcceleratedPlayersInput();
    firstInput.ballAcceleration = {};
    for (auto& target : firstInput.players) {
        target.externalAcceleration = {0.2, 0.0, 0.0};
        target.body.inverseMass = 1.0;
    }
    auto permutedInput = firstInput;
    std::swap(permutedInput.players[0], permutedInput.players[1]);

    const auto first = stepWorld(firstInput);
    const auto permuted = stepWorld(permutedInput);
    expect(first.status == WorldStepStatus::Completed &&
               permuted.status == WorldStepStatus::Completed,
           "accelerated target manifold completes under input permutation");
    expect(first.events.size() == 2U && permuted.events.size() == 2U,
           "permuted accelerated target manifold emits the same event count");
    if (first.events.size() == 2U && permuted.events.size() == 2U) {
        for (std::size_t i = 0; i < 2U; ++i) {
            expect(first.events[i].playerId == permuted.events[i].playerId,
                   "accelerated manifold event ordering is independent of input order");
            near(first.events[i].timeSeconds, permuted.events[i].timeSeconds,
                 "accelerated manifold TOI is permutation invariant");
            near(first.events[i].normalImpulse, permuted.events[i].normalImpulse,
                 "accelerated manifold impulse is permutation invariant");
        }
    }
    near(first.ball.center.x, permuted.ball.center.x,
         "accelerated manifold ball position is permutation invariant");
    near(first.ballBody.velocity.x, permuted.ballBody.velocity.x,
         "accelerated manifold ball velocity is permutation invariant");

    for (int replay = 0; replay < 4; ++replay) {
        const auto repeated = stepWorld(firstInput);
        expect(repeated.status == first.status &&
                   repeated.events.size() == first.events.size(),
               "repeated accelerated manifold replay preserves status and event count");
        if (!repeated.events.empty() && !first.events.empty()) {
            expect(repeated.events[0].timeSeconds == first.events[0].timeSeconds &&
                       repeated.events[0].normalImpulse == first.events[0].normalImpulse &&
                       repeated.events[1].normalImpulse == first.events[1].normalImpulse,
                   "repeated accelerated manifold replay is deterministic");
        }
    }
}

void testAcceleratedTwoPlayerManifoldIsPermutationInvariant() {
    auto firstInput = simultaneousAcceleratedPlayersInput();
    auto secondInput = firstInput;
    std::swap(secondInput.players[0], secondInput.players[1]);
    const auto first = stepWorld(firstInput);
    const auto second = stepWorld(secondInput);
    expect(first.status == WorldStepStatus::Completed &&
               second.status == WorldStepStatus::Completed,
           "permuted accelerated manifolds both complete");
    expect(first.events.size() == second.events.size() && first.events.size() == 2U,
           "permuted manifold emits the same number of events");
    if (first.events.size() == 2U && second.events.size() == 2U) {
        expect(first.events[0].playerId == second.events[0].playerId &&
                   first.events[1].playerId == second.events[1].playerId,
               "permuted manifold preserves stable event ordering");
        expect(first.events[0].normalImpulse == second.events[0].normalImpulse &&
                   first.events[1].normalImpulse == second.events[1].normalImpulse,
               "permuted manifold preserves per-player normal impulses");
    }
    expect(first.ballBody.velocity.x == second.ballBody.velocity.x &&
               first.ballBody.velocity.y == second.ballBody.velocity.y &&
               first.ballBody.velocity.z == second.ballBody.velocity.z,
           "permuted manifold produces identical final ball velocity");
    for (const auto id : {10U, 20U}) {
        const auto a = std::find_if(first.players.begin(), first.players.end(),
            [&](const WorldPlayerBody& value) { return value.id == id; });
        const auto b = std::find_if(second.players.begin(), second.players.end(),
            [&](const WorldPlayerBody& value) { return value.id == id; });
        expect(a != first.players.end() && b != second.players.end() &&
                   a->body.velocity.x == b->body.velocity.x &&
                   a->body.velocity.y == b->body.velocity.y &&
                   a->body.velocity.z == b->body.velocity.z,
               "permuted manifold preserves each target velocity by stable identity");
    }
}

void testAcceleratedObliqueDynamicPlayerManifold() {
    WorldStepInput input{1.05, {{-2.0, 0.0, 0.0}, 0.25},
                         {{2.0, 0.0, 0.0}, 1.0}, {},
                         {
                             {20U, {{0.3, 0.4, -1.0}, {0.3, 0.4, 1.0}, 0.25},
                              {{}, 1.0}, {}},
                             {10U, {{0.3, -0.4, -1.0}, {0.3, -0.4, 1.0}, 0.25},
                              {{}, 1.0}, {}}
                         },
                         0.2, 0.8, 8U, 42U};
    input.ballAcceleration = {0.1, 0.0, 0.0};
    input.multiContactManifold = testManifoldConfig();

    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "oblique dynamic-player manifold completes");
    expect(result.events.size() == 2U,
           "oblique manifold emits both player contact events");
    if (result.events.size() == 2U) {
        expect(result.events[0].playerId == 10U && result.events[1].playerId == 20U,
               "oblique manifold event order follows stable player IDs");
        expect(result.events[0].normalImpulse > 0.0 &&
                   result.events[1].normalImpulse > 0.0,
               "both oblique contacts receive positive normal impulses");
        expect(result.events[0].contact.normal.x < 0.0 &&
                   result.events[1].contact.normal.x < 0.0 &&
                   result.events[0].contact.normal.y *
                       result.events[1].contact.normal.y < 0.0,
               "oblique contact normals preserve their distinct lateral directions");
    }
    const auto first = std::find_if(result.players.begin(), result.players.end(),
        [](const WorldPlayerBody& value) { return value.id == 10U; });
    const auto second = std::find_if(result.players.begin(), result.players.end(),
        [](const WorldPlayerBody& value) { return value.id == 20U; });
    expect(first != result.players.end() && second != result.players.end() &&
               first->body.velocity.length() > 0.0 &&
               second->body.velocity.length() > 0.0,
           "dynamic players receive their coupled manifold velocity changes");
    expect(result.elapsedSeconds + result.remainingSeconds == input.durationSeconds,
           "oblique dynamic manifold conserves requested simulation time");
}

WorldStepInput obliqueDynamicManifoldInput() {
    WorldStepInput input{1.05, {{-2.0, 0.0, 0.0}, 0.25},
                         {{2.0, 0.0, 0.0}, 1.0}, {},
                         {
                             {20U, {{0.3, 0.4, -1.0}, {0.3, 0.4, 1.0}, 0.25},
                              {{}, 1.0}, {}},
                             {10U, {{0.3, -0.4, -1.0}, {0.3, -0.4, 1.0}, 0.25},
                              {{}, 1.0}, {}}
                         },
                         0.2, 0.8, 8U, 42U};
    input.ballAcceleration = {0.1, 0.0, 0.0};
    input.multiContactManifold = testManifoldConfig();
    return input;
}

void testAcceleratedThreePlayerManifold() {
    WorldStepInput input{1.05, {{-2.0, 0.0, 0.0}, 0.25},
                         {{2.0, 0.0, 0.0}, 1.0}, {},
                         {
                             {30U, {{0.5, 0.0, -1.0}, {0.5, 0.0, 1.0}, 0.25},
                              {{}, 1.0}, {}},
                             {20U, {{0.3, 0.4, -1.0}, {0.3, 0.4, 1.0}, 0.25},
                              {{}, 1.0}, {}},
                             {10U, {{0.3, -0.4, -1.0}, {0.3, -0.4, 1.0}, 0.25},
                              {{}, 1.0}, {}}
                         },
                         0.2, 0.8, 8U, 42U};
    input.ballAcceleration = {0.1, 0.0, 0.0};
    input.multiContactManifold = testManifoldConfig();
    input.multiContactManifold->maxSolverIterations = 512U;
    input.multiContactManifold->solverResidualTolerance = 1e-8;

    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "three-player accelerated manifold completes");
    expect(result.events.size() == 3U,
           "three-player manifold emits one event per clustered player");
    if (result.events.size() == 3U) {
        expect(result.events[0].playerId == 10U &&
                   result.events[1].playerId == 20U &&
                   result.events[2].playerId == 30U,
               "three-player manifold events are sorted by stable player ID");
        expect(std::all_of(result.events.begin(), result.events.end(),
                   [](const WorldContactEvent& event) { return event.normalImpulse > 0.0; }),
               "all three simultaneous contacts receive normal impulses");
    }
    expect(result.elapsedSeconds + result.remainingSeconds == input.durationSeconds,
           "three-player manifold conserves requested simulation time");
}

void testAcceleratedManifoldSolverFailureDoesNotCommit() {
    auto input = obliqueDynamicManifoldInput();
    input.multiContactManifold->maxSolverIterations = 1U;
    input.multiContactManifold->solverResidualTolerance = 1e-12;
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty,
           "non-converged normal PGS rejects the complete manifold");
    expect(result.events.empty() && result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "solver failure does not partially commit events or simulation time");
    expect(result.ball.center.x == input.ball.center.x &&
               result.ballBody.velocity.x == input.ballBody.velocity.x,
           "solver failure preserves ball state");
    for (std::size_t i = 0; i < result.players.size(); ++i) {
        expect(result.players[i].body.velocity.x == input.players[i].body.velocity.x &&
                   result.players[i].body.velocity.y == input.players[i].body.velocity.y,
               "solver failure preserves dynamic player velocities");
    }
}

void testAcceleratedManifoldContactBudgetFailsWithoutCommit() {
    auto input = simultaneousAcceleratedPlayersInput();
    input.maxContactIterations = 1U;
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::ContactIterationLimitReached,
           "manifold larger than remaining contact budget is rejected");
    expect(result.events.empty() && result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "contact budget exhaustion does not partially commit a manifold");
}

void testAcceleratedMixedPlanePlayerManifoldFailsClosed() {
    WorldStepInput input{1.0, {{0.0, 0.0, 5.0}, 0.5},
                         {{0.0, 0.0, -10.0}, 1.0}, {},
                         {player(7U, 0.0, 0.0)}, 0.5, 0.0, 8U, 42U};
    input.players.front().capsule.segmentStart = {-2.0, 0.0, -0.25};
    input.players.front().capsule.segmentEnd = {2.0, 0.0, -0.25};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    input.ballAcceleration = {0.0, 0.0, -0.1};
    input.multiContactManifold = testManifoldConfig();

    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty,
           "mixed static-plane/player accelerated cluster remains unsupported");
    expect(result.events.empty() && result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "mixed cluster rejection does not partially commit events or time");
    expect(result.ball.center.z == input.ball.center.z &&
               result.ballBody.velocity.z == input.ballBody.velocity.z,
           "mixed cluster rejection preserves ball state");
}

void testAcceleratedManifoldGeometryFailureDoesNotCommit() {
    auto input = simultaneousAcceleratedPlayersInput();
    input.multiContactManifold->geometryTolerances.pointDeviation = 1e-30;
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty,
           "failed shared geometry enclosure rejects the complete manifold");
    expect(result.events.empty() && result.elapsedSeconds == 0.0 &&
               result.remainingSeconds == input.durationSeconds,
           "geometry rejection leaves events and simulation time uncommitted");
    expect(result.ballBody.velocity.x == input.ballBody.velocity.x &&
               result.ball.center.x == input.ball.center.x,
           "geometry rejection leaves ball state unchanged");
    for (std::size_t i = 0; i < result.players.size(); ++i) {
        expect(result.players[i].body.velocity.x == input.players[i].body.velocity.x &&
                   result.players[i].capsule.segmentStart.x ==
                       input.players[i].capsule.segmentStart.x,
               "geometry rejection leaves every player state unchanged");
    }
}


void testCoupledSupportHandlesTwoDynamicPlayersPressingTheBall() {
    WorldStepInput input{0.1, {{0.0, 0.0, 0.0}, 0.25}, {{}, 1.0}, {},
        {
            {10U, {{-0.5, -1.0, 0.0}, {-0.5, 1.0, 0.0}, 0.25},
             {{}, 1.0}, {}, {8.0, 0.0, 0.0}},
            {20U, {{0.5, -1.0, 0.0}, {0.5, 1.0, 0.0}, 0.25},
             {{}, 1.0}, {}, {-8.0, 0.0, 0.0}}
        }, 0.5, 0.0, 8U, 42U};
    input.persistentPlayerSupport = testPersistentSupportConfig();
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "coupled support solves two dynamic players pressing from opposite sides");
    expect(result.events.empty(),
           "multi-player persistent support emits no impact events");
    near(result.ballBody.velocity.x, 0.0,
         "opposing support forces preserve the ball's zero net acceleration");
    near(result.players[0].body.velocity.x, 0.0,
         "left dynamic player receives its support reaction");
    near(result.players[1].body.velocity.x, 0.0,
         "right dynamic player receives its support reaction");
    near(result.elapsedSeconds, input.durationSeconds,
         "multi-player dynamic support consumes the certified interval");
}

void testAcceleratedPlayerFreeFlightUsesExactKinematics() {
    WorldStepInput input{0.5, {{100.0, 0.0, 0.0}, 0.25}, {{}, 1.0}, {},
                         {player(3U, 0.0, 2.0, 1.0)}, 0.5, 0.0, 8U, 42U};
    input.players.front().externalAcceleration = {2.0, 0.0, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "single accelerated player free flight completes");
    near(result.players.front().capsule.segmentStart.x, 1.25,
         "accelerated player capsule advances with exact constant-acceleration position");
    near(result.players.front().body.velocity.x, 3.0,
         "accelerated player velocity advances over the free-flight interval");
    near(result.elapsedSeconds, input.durationSeconds,
         "accelerated player free flight consumes the requested interval");
}

void testAcceleratedTargetImpactUsesVelocityAtToi() {
    WorldStepInput input{1.0, {{-2.0, 0.0, 0.0}, 0.25}, {{}, 1.0}, {},
                         {player(3U, 0.0, 0.0, 1.0)}, 1.0, 0.0, 8U, 42U};
    input.players.front().externalAcceleration = {-8.0, 0.0, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::NumericalUncertainty,
           "post-impact touching transition remains fail-closed until Phase D");
    expect(result.events.size() == 1U,
           "accelerated target CCD schedules and commits the first player impact");
    if (!result.events.empty()) {
        near(result.events.front().timeSeconds, std::sqrt(0.375),
             "accelerated target impact uses relative-acceleration TOI");
        expect(result.events.front().timeSecondsBracket.has_value() &&
                   result.events.front().timeSecondsBracket->contains(
                       result.events.front().timeSeconds),
               "accelerated target event exposes a certified absolute time bracket");
        expect(result.events.front().normalImpulse > 0.0,
               "impact impulse uses target's instantaneous incoming velocity");
    }
    near(result.elapsedSeconds + result.remainingSeconds, input.durationSeconds,
         "uncertain post-impact remainder is preserved");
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
    testAcceleratedBallPlayerContactUsesCurvedTrajectory();
    testAcceleratedWorldStepSchedulesEarliestMixedPlayerAndPlaneContact();
    testAcceleratedWorldStepRespectsPlayerFiltersAndStableIds();
    testAcceleratedRestingPlayerContactFailsFastUnderInwardAcceleration();
    testAcceleratedKinematicPlayerPersistentSupportCancelsInwardAcceleration();
    testAcceleratedKinematicSupportTracksPrescribedCapsuleTranslation();
    testAcceleratedKinematicSupportFailsClosedOnUnresolvedSeparatingTouch();
    testAcceleratedMultipleKinematicSupportsUseWholeNormalSet();
    testAcceleratedDynamicPlayerPersistentSupportIsCoupled();
    testDynamicSupportPreservesPlayerExternalAcceleration();
    testCoupledSupportHandlesTwoDynamicPlayersPressingTheBall();
    testAcceleratedPlayerFreeFlightUsesExactKinematics();
    testAcceleratedTargetImpactUsesVelocityAtToi();
    testPersistentSupportTransitionsToImpactThenSeparation();
    testAcceleratedPersistentSupportRejectsMixedPlanePlayerSet();
    testAcceleratedPersistentSupportGeometryFailureDoesNotAdvance();
    testAcceleratedPersistentSupportSolverFailureDoesNotCommit();
    testAcceleratedPersistentSupportContactBudgetFailsWithoutCommit();
    testAcceleratedTouchingBallCanAccelerateAwayFromPlayer();
    testAcceleratedBallRejectsUnsupportedRestingContact();
    testAcceleratedStaticPlaneRestingSupportCancelsGravity();
    testAcceleratedTwoPlayerManifoldCommitsAtomically();
    testAcceleratedTargetsShareOneCertifiedManifoldTime();
    testAcceleratedTargetManifoldIsPermutationInvariantAndRepeatable();
    testZeroTimeManifoldImpactDoesNotHidePossibleReimpact();
    testAcceleratedTwoPlayerManifoldIsPermutationInvariant();
    testAcceleratedObliqueDynamicPlayerManifold();
    testAcceleratedThreePlayerManifold();
    testAcceleratedManifoldSolverFailureDoesNotCommit();
    testAcceleratedManifoldContactBudgetFailsWithoutCommit();
    testAcceleratedMixedPlanePlayerManifoldFailsClosed();
    testAcceleratedManifoldGeometryFailureDoesNotCommit();
    testDuplicateIdsRejected();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "World step: all tests passed\n";
    return 0;
}
