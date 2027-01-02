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
                         0.0, 0.0, 4, 42};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed, "world step completes");
    expect(!result.events.empty(), "world step emits contact event");
    expect(result.events.front().ballId == 42, "contact event preserves caller-supplied ball ID");
    expect(result.ballTrajectory.size() >= 2U,
           "trajectory is split at the collision and records both free-flight intervals");
    if (result.ballTrajectory.size() >= 2U) {
        near(result.ballTrajectory.front().startTimeSeconds, 0.0,
             "first trajectory segment begins at world-step time zero");
        near(result.ballTrajectory.front().durationSeconds,
             result.events.front().timeSeconds,
             "first trajectory segment ends at the first contact");
        near(result.ballTrajectory.back().startTimeSeconds,
             result.events.front().timeSeconds,
             "post-contact trajectory begins at the collision time");
        near(result.ballTrajectory.back().start.position.x,
             result.ballTrajectory.front().end.position.x,
             "adjacent trajectory segments share the collision position");
    }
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

void testAcceleratedBallPlayerContactUsesCurvedTrajectory() {
    WorldStepInput input{1.0, {{-2.0, 0.0, 0.0}, 0.25}, {{}, 1.0},
                         {}, {player(1, 0.0, 0.0)}, 1.0, 0.0, 4, 42};
    input.ballAcceleration = {8.0, 0.0, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "accelerated ball-player world step completes");
    expect(result.events.size() == 1U,
           "curved accelerated path schedules ball-player contact");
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
    expect(!result.events.empty(),"accelerated mixed world emits contacts");
    if(!result.events.empty()) {
        expect(result.events.front().target==WorldContactTarget::Player,
               "accelerated world schedules earlier player contact before plane");
        near(result.events.front().timeSeconds,std::sqrt(1.5/4.0),
             "mixed world player TOI is globally earliest");
    }
    if(result.events.size()>1U)
        expect(result.events[1].target==WorldContactTarget::StaticPlane,
               "later accelerated plane impact follows player impact");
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
                        {player(9,0.0,0.0),player(3,0.0,0.0)},1.0,0.0,1,42};
    tied.ballAcceleration={8.0,0.0,0.0};
    const auto tiedResult=stepWorld(tied);
    expect(tiedResult.events.size()==1U&&tiedResult.events.front().playerId==3U,
           "accelerated equal-time player contacts use stable ascending IDs");
}

void testAcceleratedInelasticImpactFailsFastOnUnsupportedRestingContact() {
    WorldStepInput input{1.0,{{-2.0,0.0,0.0},0.25},{{},1.0},{},
                         {player(1,0.0,0.0)},0.0,0.0,3,42};
    input.ballAcceleration={8.0,0.0,0.0};
    throws([&]{(void)stepWorld(input);},
           "inelastic impact followed by inward acceleration fails explicitly until resting-contact solving is supported");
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
    throws([&]{(void)stepWorld(input);},
           "unresolved initial resting player contact under inward acceleration fails explicitly");
}

void testAcceleratedTouchingBallCanAccelerateAwayFromPlayer() {
    WorldStepInput input{0.25,{{-0.5,0.0,0.0},0.25},{{},1.0},{},
                         {player(1,0.0,0.0)},0.5,0.0,3,42};
    input.ballAcceleration={-8.0,0.0,0.0};
    const auto result=stepWorld(input);
    expect(result.status==WorldStepStatus::Completed,
           "touching ball accelerating away from player completes safely");
    expect(result.events.empty(),
           "separating acceleration does not fabricate an impulse event");
    expect(result.ball.center.x < -0.5,
           "ball advances away from the touching player");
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
    expect(result.events.empty(),
           "unresolved tangential plane overlap does not fabricate an impact event");
}

void testTinyScaleLinearPlaneOverlapFailsClosed() {
    WorldStepInput input{1.0, {{0.0, 0.0, 0.49e-16}, 1.0e-16},
                         {{1.0e-16, 0.0, 0.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "scale-relative roundoff guard detects real overlap in a tiny world");
    near(result.elapsedSeconds, 0.0,
         "tiny-scale unresolved overlap does not advance simulated time");
}

void testPlaneOverlapIgnoresLargeCoordinatesTangentToPlane() {
    WorldStepInput input{1.0, {{1.0e16, 0.0, 0.49}, 0.5},
                         {{0.0, 1.0, 0.0}, 1.0},
                         {}, {}, 1.0, 0.0, 4, 42};
    input.staticPlane = PlaneCollider{{0.0, 0.0, 1.0}, 0.0};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "large tangential coordinate does not hide real plane penetration");
    near(result.elapsedSeconds, 0.0,
         "translated tangential plane overlap does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "translated tangential plane overlap preserves the full interval");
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
         "unresolved tangential capsule overlap preserves initial position");
}

void testOverlappingCapsuleWithInwardMotionAndZeroInverseMassFailsClosed() {
    WorldStepInput input{1.0, {{-0.49, 0.0, 0.0}, 0.25}, {{1.0, 0.0, 0.0}, 0.0},
                         {}, {player(1, 0.0, 0.0, 0.0)}, 1.0, 0.0, 4, 42};
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::UncertainCCD,
           "overlapping capsule with inward motion and zero inverse mass fails closed");
    near(result.elapsedSeconds, 0.0,
         "unresolvable inward capsule overlap does not advance simulated time");
    near(result.remainingSeconds, input.durationSeconds,
         "unresolvable inward capsule overlap preserves the full interval");
}

void testAcceleratedCcdDoesNotRejectRepresentablePostContactMotion() {
    // This regression requires an extended-range long double implementation.
    // On platforms where long double has double's exponent range (notably MSVC),
    // the current CCD polynomial representation cannot represent the full
    // relative displacement either, so this scenario is not portable there.
    if (std::numeric_limits<long double>::max_exponent <=
        std::numeric_limits<double>::max_exponent) {
        return;
    }

    constexpr double playerSpeed = 1.3e308;
    WorldStepInput input{
        2.0, {{0.0, 0.0, 0.0}, 0.25}, {{}, 1.0},
        {}, {player(1U, -1.0, playerSpeed, 1.0)},
        0.0, 0.0, 4U, 42U
    };
    input.ballAcceleration = {0.0, 0.0, 1.0e-300};

    // The full pre-impact player displacement overflows double, but the
    // accelerated CCD finds an early impact. With zero restitution and equal
    // inverse masses, both post-impact velocities are approximately half speed;
    // their remaining-interval displacements are representable.
    expect(!std::isfinite(playerSpeed * input.durationSeconds),
           "regression setup has an overflowing full-interval player displacement");

    const auto directHit = sweepAcceleratedSphereAgainstTranslatingCapsule(
        input.ball.center, input.ballBody.velocity, input.ballAcceleration,
        input.durationSeconds, input.ball.radius, input.players.front().capsule,
        input.players.front().body.velocity
    );
    expect(directHit.has_value(),
           "accelerated capsule CCD isolates the subnormal-time contact root");
    if (!directHit) return;

    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::Completed,
           "accelerated CCD completes when only the unused full displacement overflows");
    expect(result.events.size() == 1U,
           "accelerated CCD records the early player impact exactly once");
    expect(result.elapsedSeconds == input.durationSeconds &&
           result.remainingSeconds == 0.0,
           "accelerated CCD conserves the complete requested duration");
    expect(result.ballBody.velocity.isFinite() &&
           result.players.front().body.velocity.isFinite(),
           "post-impact ball and player velocities remain finite");
    expect(std::abs(result.players.front().body.velocity.x) < playerSpeed &&
           std::abs(result.ballBody.velocity.x) < playerSpeed,
           "collision response reduces both velocities enough for safe remainder motion");
    expect(result.ball.center.isFinite() &&
           result.players.front().capsule.segmentStart.isFinite() &&
           result.players.front().capsule.segmentEnd.isFinite(),
           "post-impact remainder advances finite ball and capsule positions");
}

void testAcceleratedCapsuleCcdDetectsTangencyAndEndpointRoots() {
    const CapsuleCollider capsule{{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25};

    const auto tangent = sweepAcceleratedSphereAgainstTranslatingCapsule(
        {1.5, 0.0, 0.0}, {-2.0, 0.0, 0.0}, {2.0, 0.0, 0.0},
        2.0, 0.25, capsule, {}
    );
    expect(tangent.has_value(),
           "accelerated capsule CCD detects a tangential double root");
    if (tangent) {
        near(tangent->timeFraction, 0.5,
             "tangential double root is isolated at the trajectory midpoint");
    }

    const auto endpoint = sweepAcceleratedSphereAgainstTranslatingCapsule(
        {1.5, 0.0, 0.0}, {-0.5, 0.0, 0.0}, {},
        2.0, 0.25, capsule, {}
    );
    expect(endpoint.has_value(),
           "accelerated capsule CCD retains a root exactly at the interval endpoint");
    if (endpoint) {
        near(endpoint->timeFraction, 1.0,
             "endpoint contact root is returned at normalized time one");
    }
}

void testAcceleratedCapsuleCcdFindsTinyNormalizedTimeOnDoubleRange() {
    // All intermediate coefficients remain representable even when long double
    // has the same exponent range as double (e.g. MSVC).
    constexpr double scale = 1.0e-150;
    const CapsuleCollider capsule{
        {0.0, -scale, 0.0}, {0.0, scale, 0.0}, scale
    };
    const auto hit = sweepAcceleratedSphereAgainstTranslatingCapsule(
        {3.0 * scale, 0.0, 0.0},
        {-1.0e150, 0.0, 0.0},
        {},
        scale,
        scale,
        capsule,
        {}
    );

    expect(hit.has_value(),
           "accelerated capsule CCD finds a tiny normalized-time contact without extended long double");
    if (hit) {
        expect(hit->timeFraction > 0.0 && hit->timeFraction < 2.0e-150,
               "tiny normalized-time contact remains positive and correctly scaled");
        expect(hit->contact.normal.isFinite() && hit->contact.point.isFinite(),
               "tiny-time contact geometry remains finite");
    }
}

void testReusableResultRetainsCapacityAndClearsEvents() {
    WorldStepInput input{1.0, {{-5.0, 0.0, 0.0}, 0.25}, {{10.0, 0.0, 0.0}, 1.0},
                         {}, {player(1, 0.0, 0.0)}, 0.0, 0.0, 4, 42};
    WorldStepResult reused{};
    stepWorld(input, reused);
    expect(reused.status == WorldStepStatus::Completed && !reused.events.empty(),
           "reusable result receives first step contacts");
    const auto playerCapacity = reused.players.capacity();
    const auto eventCapacity = reused.events.capacity();
    const auto trajectoryCapacity = reused.ballTrajectory.capacity();

    input.ball = {{100.0, 0.0, 0.0}, 0.25};
    input.ballBody = {{}, 1.0};
    stepWorld(input, reused);
    expect(reused.status == WorldStepStatus::Completed && reused.events.empty(),
           "reusable result clears previous contact events");
    expect(reused.ballTrajectory.size() == 1U,
           "reusable result replaces old trajectory with current free-flight segment");
    expect(reused.players.capacity() >= playerCapacity &&
           reused.events.capacity() >= eventCapacity &&
           reused.ballTrajectory.capacity() >= trajectoryCapacity,
           "reusable result retains player and event vector capacity");
    const auto fresh = stepWorld(input);
    near(reused.ball.center.x, fresh.ball.center.x,
         "reused result matches value-returning world step");
    expect(reused.players.size() == fresh.players.size(),
           "reused result matches value-returning player output");
}

void testStopAfterFirstContactReturnsImpactContinuation() {
    WorldStepInput input{1.0, {{-2.0, 0.0, 0.0}, 0.25},
                         {{4.0, 0.0, 0.0}, 1.0}, {},
                         {player(10U, 0.0, 0.0, 0.0)},
                         1.0, 0.0, 4U, 42U};
    input.stopAfterFirstContact = true;
    const auto result = stepWorld(input);
    expect(result.status == WorldStepStatus::ContactIterationLimitReached,
           "one-event WorldStep query returns a continuation after its first impact");
    expect(result.events.size() == 1U,
           "one-event WorldStep query resolves exactly one contact");
    near(result.elapsedSeconds, 0.375,
         "one-event WorldStep query advances only to the earliest impact");
    near(result.remainingSeconds, 0.625,
         "one-event WorldStep query preserves the unconsumed interval");
    near(result.ball.center.x, -0.5,
         "one-event WorldStep query returns the ball at the impact position");
    near(result.ballBody.velocity.x, -4.0,
         "one-event WorldStep query returns the post-impact velocity");
    expect(result.ballTrajectory.size() == 1U,
           "one-event WorldStep query does not simulate a stale post-impact suffix");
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
    testAcceleratedTouchingBallCanAccelerateAwayFromPlayer();
    testAcceleratedInelasticImpactFailsFastOnUnsupportedRestingContact();
    testAcceleratedBallRejectsUnsupportedRestingContact();
    testLinearOverlappingPlaneWithTangentialMotionFailsClosed();
    testTinyScaleLinearPlaneOverlapFailsClosed();
    testPlaneOverlapIgnoresLargeCoordinatesTangentToPlane();
    testLinearOverlappingCapsuleWithTangentialMotionFailsClosed();
    testOverlappingCapsuleWithInwardMotionAndZeroInverseMassFailsClosed();
    testAcceleratedCcdDoesNotRejectRepresentablePostContactMotion();
    testAcceleratedCapsuleCcdDetectsTangencyAndEndpointRoots();
    testAcceleratedCapsuleCcdFindsTinyNormalizedTimeOnDoubleRange();
    testReusableResultRetainsCapacityAndClearsEvents();
    testStopAfterFirstContactReturnsImpactContinuation();
    testDuplicateIdsRejected();
    if (failures != 0) { std::cerr << failures << " test assertion(s) failed\n"; return 1; }
    std::cout << "World step: all tests passed\n";
    return 0;
}
