#include "FootballSimCore/IntervalAuthoritativeWorldStep.h"

#include <algorithm>

#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim::detail;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

IntervalVector3 point(long double x, long double y, long double z) {
    return {{x, x}, {y, y}, {z, z}};
}

IntervalAuthoritativeBodyState stationaryBody() {
    return {{point(0.0L, 0.0L, 5.0L), point(0.0L, 0.0L, 0.0L)},
            point(0.0L, 0.0L, 0.0L), {1.0L, 1.0L}, {0.25L, 0.25L}};
}

void testEmptyColliderInventoryCompletesZeroDurationStep() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{1, stationaryBody()}};
    input.maxContactIterations = 4;

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "empty eligible collider inventory completes a zero-duration step");
    expect(result.bodies.size() == 1 && result.events.empty(),
           "no-event step preserves body and emits no contact event");
    expect(result.time.elapsedSeconds.contains(0.0L) &&
           result.time.remainingSeconds.contains(0.0L),
           "completed zero-duration step closes the time ledger");
}

void testInvalidDuplicateColliderIdsRejected() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{1, stationaryBody()}};
    input.maxContactIterations = 4;
    const IntervalCapsuleState capsule{point(2.0L, -1.0L, 0.0L),
                                       point(2.0L, 1.0L, 0.0L),
                                       {0.5L, 0.5L}};
    input.capsules = {
        {7, capsule, point(0.0L, 0.0L, 0.0L), {0.5L, 0.5L}, {0.0L, 0.0L}},
        {7, capsule, point(0.0L, 0.0L, 0.0L), {0.5L, 0.5L}, {0.0L, 0.0L}}
    };

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::InvalidInput,
           "duplicate eligible collider IDs are rejected before stepping");
    expect(result.events.empty(),
           "invalid world inventory cannot publish contact events");
}

void testLinkedCapsuleAndDynamicBodyCompleteNoEventStep() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{1, stationaryBody()}, {7, stationaryBody()}};
    input.maxContactIterations = 4;
    input.capsules = {{
        7,
        {point(2.0L, -1.0L, 0.0L), point(2.0L, 1.0L, 0.0L),
         {0.5L, 0.5L}},
        point(0.0L, 0.0L, 0.0L),
        {0.5L, 0.5L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "linked dynamic capsule with matching constant body motion completes");
    expect(result.capsules.size() == 1 && result.events.empty(),
           "capsule is retained and no unsupported event is invented");
}

void testBallMustResolveExactlyOnce() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {0.0L, 0.0L};
    input.bodies = {{2, stationaryBody()}};
    input.maxContactIterations = 4;

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::InvalidInput,
           "missing ball identity is rejected");
}

IntervalAuthoritativeBodyState movingBody(
    long double x, long double y, long double z,
    long double vx, long double vy, long double vz,
    long double radius = 0.25L) {
    return {{point(x, y, z), point(vx, vy, vz)},
            point(0.0L, 0.0L, 0.0L), {1.0L, 1.0L}, {radius, radius}};
}

void testProbeCertifiesCapsuleBodyFeatureRoot() {
    const auto sphere = movingBody(2.0L, 0.0L, 0.0L, -2.0L, 0.0L, 0.0L);
    const auto polynomials = buildIntervalSphereCapsuleFeaturePolynomials(
        sphere,
        point(0.0L, -1.0L, 0.0L),
        point(0.0L, 1.0L, 0.0L),
        point(0.0L, 0.0L, 0.0L),
        {0.25L, 0.25L},
        {1.0L, 1.0L});
    expect(polynomials.has_value(),
           "capsule body-root regression builds valid feature polynomials");
    if (!polynomials) return;

    RootIsolationConfig config{};
    config.allowIntervalCoefficientProbe = true;
    const auto root = isolateEarliestIntervalSphereCapsuleFeatureRoot(
        *polynomials, {0.0L, 1.0L}, config);
    expect(root.status == RootIsolationStatus::RootBracket,
           "interval coefficient probe certifies the aggregate capsule root");
    expect(root.feature == CapsuleFeatureRegion::Body,
           "certified aggregate capsule root belongs to the body feature");
    expect(root.normalizedTimeBracket.contains(0.75L),
           "certified body root bracket encloses the analytic normalized time");
    expect(classifyCapsuleFeatureOverBracket(
               *polynomials, root.normalizedTimeBracket) ==
               CapsuleFeatureRegion::Body,
           "the complete certified root bracket remains inside the body feature");
}

void testCoordinatorProcessesCertifiedCapsuleImpact() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.0L, 1.0L};
    input.capsuleRootIsolationConfig.allowIntervalCoefficientProbe = true;
    input.maxContactIterations = 4;
    auto playerBody = movingBody(0.0L, 0.0L, 0.0L, 0.0L, 0.0L, 0.0L);
    playerBody.inverseMass = {0.5L, 0.5L};
    input.bodies = {
        {1, movingBody(2.0L, 0.0L, 0.0L, -2.0L, 0.0L, 0.0L)},
        {7, playerBody}
    };
    input.capsules = {{
        7,
        {point(0.0L, -1.0L, 0.0L), point(0.0L, 1.0L, 0.0L),
         {0.25L, 0.25L}},
        point(0.0L, 0.0L, 0.0L),
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "coordinator resolves a certified moving-ball/capsule impact and finishes");
    expect(result.events.size() == 1,
           "capsule impact is recorded exactly once before full re-query");
    if (result.events.size() == 1) {
        expect(result.events[0].candidate.otherBodyId == 7 &&
               result.events[0].capsuleContact.has_value(),
               "capsule event preserves collider identity and contact enclosure");
        expect(result.events[0].absoluteTimeSeconds.contains(0.75L),
               "capsule event absolute time encloses analytic impact time");
    }
    const auto ball = interval_world_step_detail::findBody(result.bodies, 1);
    const auto player = interval_world_step_detail::findBody(result.bodies, 7);
    expect(ball && player &&
           ball->motion.velocity.x.lower > 0.0L &&
           player->motion.velocity.x.upper < 0.0L,
           "dynamic capsule response reverses ball and transfers impulse to player");
    expect(result.capsules.size() == 1 && player &&
           sameIntervalVector(result.capsules[0].translationVelocity,
                              player->motion.velocity),
           "post-impact capsule velocity is synchronized before re-query");
}


void testTwoPlaneEventFamilyContainsBothAnalyticImpactsAndResponses() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.249L, 1.249L};
    input.maxContactIterations = 8;

    constexpr long double stateRadius = 1.0e-13L;
    constexpr long double initialHeight = 2.0L;
    constexpr long double initialVelocity = -2.0L;
    constexpr long double firstContactHeight = 1.5L;
    constexpr long double secondContactHeight = 2.499L;
    constexpr long double secondRestitution = 0.5L;

    auto ball = movingBody(
        0.0L, 0.0L, initialHeight,
        0.0L, 0.0L, initialVelocity, 0.5L);
    ball.motion.position.z = {
        initialHeight - stateRadius, initialHeight + stateRadius};
    ball.motion.velocity.z = {
        initialVelocity - stateRadius, initialVelocity + stateRadius};
    input.bodies = {{1, ball}};
    input.planes = {
        {90, {point(0.0L, 0.0L, 1.0L), {1.0L, 1.0L}},
         {1.0L, 1.0L}, {0.0L, 0.0L}},
        {91, {point(0.0L, 0.0L, -1.0L), {-2.999L, -2.999L}},
         {secondRestitution, secondRestitution}, {0.0L, 0.0L}}
    };

    const auto firstTime = [](long double z, long double vz) {
        return (z - firstContactHeight) / -vz;
    };
    const auto secondTime = [](long double z, long double vz) {
        return (z - 0.501L) / -vz;
    };
    const long double analyticFirstEarliest = firstTime(
        initialHeight - stateRadius, initialVelocity - stateRadius);
    const long double analyticFirstLatest = firstTime(
        initialHeight + stateRadius, initialVelocity + stateRadius);
    const long double analyticSecondEarliest = secondTime(
        initialHeight - stateRadius, initialVelocity - stateRadius);
    const long double analyticSecondLatest = secondTime(
        initialHeight + stateRadius, initialVelocity + stateRadius);

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "two-plane interval event family completes through both certified responses");
    expect(result.events.size() == 2,
           "two-plane interval family produces exactly two ordered events");
    if (result.events.size() == 2) {
        expect(result.events[0].candidate.otherBodyId == 90 &&
               result.events[1].candidate.otherBodyId == 91,
               "the first plane response causes a fresh query and resolves the second plane");
        expect(result.events[0].absoluteTimeSeconds.contains(analyticFirstEarliest) &&
               result.events[0].absoluteTimeSeconds.contains(analyticFirstLatest),
               "first impact-time enclosure contains both analytic family extremes");
        expect(result.events[1].absoluteTimeSeconds.contains(analyticSecondEarliest) &&
               result.events[1].absoluteTimeSeconds.contains(analyticSecondLatest),
               "second absolute impact-time enclosure contains both analytic family extremes");
        expect(result.events[0].normalImpulse.contains(4.0L),
               "first elastic plane impulse encloses the analytic family value");
        expect(result.events[1].normalImpulse.contains(3.0L),
               "second inelastic plane impulse encloses the analytic family value");
    }

    const auto committedBall = interval_world_step_detail::findBody(
        result.bodies, 1);
    expect(committedBall &&
           committedBall->motion.velocity.z.contains(-1.0L - stateRadius / 2.0L) &&
           committedBall->motion.velocity.z.contains(-1.0L + stateRadius / 2.0L),
           "final velocity enclosure contains the complete analytic post-second-impact family");

    long double analyticFinalPositionLower =
        std::numeric_limits<long double>::infinity();
    long double analyticFinalPositionUpper =
        -std::numeric_limits<long double>::infinity();
    for (const long double z : {
             initialHeight - stateRadius, initialHeight + stateRadius}) {
        for (const long double vz : {
                 initialVelocity - stateRadius, initialVelocity + stateRadius}) {
            const long double eventTime = secondTime(z, vz);
            const long double finalPosition =
                secondContactHeight + secondRestitution * vz *
                    (input.durationSeconds.lower - eventTime);
            analyticFinalPositionLower =
                std::min(analyticFinalPositionLower, finalPosition);
            analyticFinalPositionUpper =
                std::max(analyticFinalPositionUpper, finalPosition);
        }
    }
    expect(committedBall &&
           committedBall->motion.position.z.contains(analyticFinalPositionLower) &&
           committedBall->motion.position.z.contains(analyticFinalPositionUpper),
           "final position enclosure contains all analytic corner trajectories after both impacts");
    expect(result.time.elapsedSeconds.contains(input.durationSeconds.lower) &&
           result.time.remainingSeconds.contains(0.0L),
           "two-event interval family closes the complete world-time ledger");
}



void testCoordinatorBudgetExhaustionPreservesLastCommittedEvent() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.249L, 1.249L};
    input.maxContactIterations = 1;
    input.bodies = {{
        1, movingBody(0.0L, 0.0L, 2.0L, 0.0L, 0.0L, -2.0L, 0.5L)
    }};
    input.planes = {
        {90, {point(0.0L, 0.0L, 1.0L), {1.0L, 1.0L}},
         {1.0L, 1.0L}, {0.0L, 0.0L}},
        {91, {point(0.0L, 0.0L, -1.0L), {-2.999L, -2.999L}},
         {0.5L, 0.5L}, {0.0L, 0.0L}}
    };

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status ==
               IntervalWorldStepStatus::ContactIterationLimitReached,
           "coordinator reports budget exhaustion when a second event remains");
    expect(result.events.size() == 1 &&
           result.events[0].candidate.otherBodyId == 90,
           "budget exhaustion retains exactly the first fully committed event");
    const auto committedBall = interval_world_step_detail::findBody(
        result.bodies, 1);
    expect(committedBall && committedBall->motion.velocity.z.lower > 0.0L,
           "budget exhaustion preserves the first response and does not apply the second");
    expect(result.time.elapsedSeconds.contains(0.25L) &&
           result.time.remainingSeconds.contains(0.999L),
           "budget exhaustion preserves the time ledger at the last committed event");
}

void testCoordinatorRejectsInitialZeroTimePlaneContactWithoutCommit() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.0L, 1.0L};
    input.maxContactIterations = 4;
    input.bodies = {{
        1, movingBody(0.0L, 0.0L, 1.5L, 0.0L, 0.0L, -2.0L, 0.5L)
    }};
    input.planes = {{
        90,
        {point(0.0L, 0.0L, 1.0L), {1.0L, 1.0L}},
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Uncertain,
           "initial zero-clearance contact fails closed rather than creating a zero-time event");
    expect(result.events.empty(),
           "initial touching cannot publish a repeated zero-time contact");
    const auto returnedBall = interval_world_step_detail::findBody(
        result.bodies, 1);
    expect(returnedBall && returnedBall->motion.velocity.z.contains(-2.0L),
           "zero-time uncertainty leaves the incoming body state unchanged");
    expect(result.time.elapsedSeconds.contains(0.0L) &&
           result.time.remainingSeconds.contains(1.0L),
           "zero-time uncertainty leaves the original time ledger unchanged");
}



void testFirstCapsuleImpactCreatesCandidateAtSecondCapsule() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.7L, 1.7L};
    input.capsuleRootIsolationConfig.allowIntervalCoefficientProbe = true;
    input.maxContactIterations = 4;

    auto firstPlayer = movingBody(0.0L, 0.0L, 0.0L, 0.0L, 0.0L, 0.0L);
    firstPlayer.inverseMass = {0.0L, 0.0L};
    auto secondPlayer = movingBody(2.7L, 0.0L, 0.0L, 0.0L, 0.0L, 0.0L);
    secondPlayer.inverseMass = {0.0L, 0.0L};
    const auto firstCapsule = IntervalCapsuleState{
        point(0.0L, -1.0L, 0.0L),
        point(0.0L, 1.0L, 0.0L),
        {0.25L, 0.25L}};
    const auto secondCapsule = IntervalCapsuleState{
        point(2.7L, -1.0L, 0.0L),
        point(2.7L, 1.0L, 0.0L),
        {0.25L, 0.25L}};

    input.bodies = {
        {1, movingBody(2.0L, 0.0L, 0.0L, -2.0L, 0.0L, 0.0L)},
        {7, firstPlayer},
        {8, secondPlayer}
    };
    input.capsules = {
        {7, firstCapsule, point(0.0L, 0.0L, 0.0L),
         {1.0L, 1.0L}, {0.0L, 0.0L}},
        {8, secondCapsule, point(0.0L, 0.0L, 0.0L),
         {1.0L, 1.0L}, {0.0L, 0.0L}}
    };

    const auto initialSecondQuery = queryIntervalSphereCapsuleColliderCandidate(
        1, 8, input.bodies[0].body, secondCapsule,
        point(0.0L, 0.0L, 0.0L), input.durationSeconds,
        input.capsuleRootIsolationConfig);
    expect(initialSecondQuery.query.status == IntervalColliderQueryStatus::NoHit,
           "second capsule is not a candidate on the initial incoming trajectory");

    const auto result = stepIntervalAuthoritativeWorld(input);
    if (result.status != IntervalWorldStepStatus::Completed ||
        result.events.size() != 2) {
        const auto postFirstBall = interval_world_step_detail::findBody(
            result.bodies, 1);
        if (postFirstBall) {
            const auto postSecondQuery = queryIntervalSphereCapsuleColliderCandidate(
                1, 8, *postFirstBall, secondCapsule,
                point(0.0L, 0.0L, 0.0L), result.time.remainingSeconds,
                input.capsuleRootIsolationConfig);
            const auto rawPostSecondToi = queryIntervalSphereCapsuleToi(
                *postFirstBall, secondCapsule.segmentStart,
                secondCapsule.segmentEnd, point(0.0L, 0.0L, 0.0L),
                secondCapsule.radius, result.time.remainingSeconds,
                input.capsuleRootIsolationConfig);
            std::cerr.precision(20);
            if (!result.events.empty() && result.events[0].capsuleContact) {
                const auto& firstContact = *result.events[0].capsuleContact;
                const auto& n = firstContact.normal;
                std::cerr << "DIAG first-impact absolute-time=["
                          << result.events[0].absoluteTimeSeconds.lower << ","
                          << result.events[0].absoluteTimeSeconds.upper << "]"
                          << " impulse=[" << result.events[0].normalImpulse.lower
                          << "," << result.events[0].normalImpulse.upper << "]"
                          << " normal-x=[" << n.x.lower << "," << n.x.upper << "]"
                          << " normal-y=[" << n.y.lower << "," << n.y.upper << "]"
                          << " normal-z=[" << n.z.lower << "," << n.z.upper << "]\\n";
            }
            std::cerr << "DIAG post-first-state"
                      << " position-x=[" << postFirstBall->motion.position.x.lower
                      << "," << postFirstBall->motion.position.x.upper << "]"
                      << " position-y=[" << postFirstBall->motion.position.y.lower
                      << "," << postFirstBall->motion.position.y.upper << "]"
                      << " position-z=[" << postFirstBall->motion.position.z.lower
                      << "," << postFirstBall->motion.position.z.upper << "]"
                      << " velocity-x=[" << postFirstBall->motion.velocity.x.lower
                      << "," << postFirstBall->motion.velocity.x.upper << "]"
                      << " velocity-y=[" << postFirstBall->motion.velocity.y.lower
                      << "," << postFirstBall->motion.velocity.y.upper << "]"
                      << " velocity-z=[" << postFirstBall->motion.velocity.z.lower
                      << "," << postFirstBall->motion.velocity.z.upper << "]"
                      << " remaining=[" << result.time.remainingSeconds.lower
                      << "," << result.time.remainingSeconds.upper << "]\\n";
            std::cerr << "DIAG post-second-query adapter="
                      << static_cast<int>(postSecondQuery.query.status)
                      << " raw-toi=" << static_cast<int>(rawPostSecondToi.status)
                      << " feature=" << static_cast<int>(rawPostSecondToi.feature)
                      << " bracket=[" << rawPostSecondToi.normalizedTimeBracket.lower
                      << "," << rawPostSecondToi.normalizedTimeBracket.upper << "]"
                      << " remaining=[" << result.time.remainingSeconds.lower
                      << "," << result.time.remainingSeconds.upper << "]"
                      << " ball-x=[" << postFirstBall->motion.position.x.lower
                      << "," << postFirstBall->motion.position.x.upper << "]"
                      << " ball-vx=[" << postFirstBall->motion.velocity.x.lower
                      << "," << postFirstBall->motion.velocity.x.upper << "]\\n";
            for (std::size_t rootIndex = 0;
                 rootIndex < rawPostSecondToi.featureRoots.featureRoots.size(); ++rootIndex) {
                const auto& featureRoot = rawPostSecondToi.featureRoots.featureRoots[rootIndex];
                std::cerr.precision(20);
                std::cerr << "DIAG feature-root index=" << rootIndex
                          << " feature=" << static_cast<int>(featureRoot.feature)
                          << " status=" << static_cast<int>(featureRoot.root.status)
                          << " bracket=[" << featureRoot.root.lower
                          << "," << featureRoot.root.upper << "]"
                          << " processed=" << featureRoot.root.processedIntervals << '\n';
            }
            const auto postPolynomials = buildIntervalSphereCapsuleFeaturePolynomials(
                *postFirstBall, secondCapsule.segmentStart, secondCapsule.segmentEnd,
                point(0.0L, 0.0L, 0.0L), secondCapsule.radius,
                result.time.remainingSeconds);
            if (postPolynomials) {
                const auto bodyDerivative = derivativePolynomialInterval(postPolynomials->body);
                for (std::size_t coefficientIndex = 0;
                     coefficientIndex < postPolynomials->body.size(); ++coefficientIndex) {
                    const auto& coefficient = postPolynomials->body[coefficientIndex];
                    std::cerr << "DIAG body-coeff[" << coefficientIndex << "]=["
                              << coefficient.lower << "," << coefficient.upper << "]\\n";
                }
                const auto& bodyRoot = rawPostSecondToi.featureRoots.featureRoots[1].root;
                const NumericInterval bodyBracket{bodyRoot.lower, bodyRoot.upper};
                const auto derivativeAtBracket = bodyDerivative
                    ? evaluatePolynomialInterval(*bodyDerivative, bodyBracket)
                    : std::nullopt;
                const auto leftAtBracket = evaluatePolynomialInterval(
                    postPolynomials->body, {bodyBracket.lower, bodyBracket.lower});
                const auto rightAtBracket = evaluatePolynomialInterval(
                    postPolynomials->body, {bodyBracket.upper, bodyBracket.upper});
                if (derivativeAtBracket && leftAtBracket && rightAtBracket) {
                    std::cerr << "DIAG body-derivative=[" << derivativeAtBracket->lower
                              << "," << derivativeAtBracket->upper << "]"
                              << " left=[" << leftAtBracket->lower << ","
                              << leftAtBracket->upper << "] right=["
                              << rightAtBracket->lower << "," << rightAtBracket->upper
                              << "]\\n";
                }
            }
        }
        std::cerr << "DIAG capsule re-query status="
                  << static_cast<int>(result.status)
                  << " events=" << result.events.size()
                  << " initialSecondQuery="
                  << static_cast<int>(initialSecondQuery.query.status) << '\n';
        for (const auto& event : result.events) {
            std::cerr << "DIAG committed collider=" << event.candidate.otherBodyId
                      << " time=[" << event.absoluteTimeSeconds.lower
                      << "," << event.absoluteTimeSeconds.upper << "]\\n";
        }
    }
    expect(result.status == IntervalWorldStepStatus::Completed,
           "first capsule response is followed by a certified second-capsule impact");
    expect(result.events.size() == 2,
           "the changed ball trajectory creates exactly one later candidate at capsule two");
    if (result.events.size() == 2) {
        expect(result.events[0].candidate.otherBodyId == 7 &&
               result.events[1].candidate.otherBodyId == 8,
               "the coordinator re-queries the full collider set and selects capsule two second");
        expect(result.events[0].absoluteTimeSeconds.contains(0.75L) &&
               result.events[1].absoluteTimeSeconds.contains(1.6L),
               "both capsule event-time enclosures contain the independent analytic TOIs");
        expect(result.events[0].normalImpulse.contains(4.0L) &&
               result.events[1].normalImpulse.contains(4.0L),
               "both static-capsule responses enclose their analytic impulse");
    }

    const auto committedBall = interval_world_step_detail::findBody(
        result.bodies, 1);
    const auto committedFirstPlayer = interval_world_step_detail::findBody(
        result.bodies, 7);
    const auto committedSecondPlayer = interval_world_step_detail::findBody(
        result.bodies, 8);
    expect(committedBall &&
           committedBall->motion.velocity.x.upper < 0.0L &&
           committedBall->motion.velocity.x.contains(-2.0L),
           "the second response reverses the ball back toward capsule one");
    expect(committedBall && committedBall->motion.position.x.contains(2.0L),
           "the final position contains the analytic post-second-impact location");
    expect(committedFirstPlayer && committedSecondPlayer &&
           exactZeroVector(committedFirstPlayer->motion.velocity) &&
           exactZeroVector(committedSecondPlayer->motion.velocity),
           "both static capsule bodies remain unchanged by their contact transactions");
    expect(result.time.elapsedSeconds.contains(1.7L) &&
           result.time.remainingSeconds.contains(0.0L),
           "the two-capsule re-query sequence closes the complete 1.7-second horizon");
}


void testPlaneRootWitnessStrictSignAndAdversarialBindings() {
    const auto sphere = movingBody(0.0L, 0.0L, 2.0L, 0.0L, 0.0L, -2.0L, 0.5L);
    const IntervalPlaneState plane{point(0.0L, 0.0L, 1.0L), {0.0L, 0.0L}};
    const auto query = queryIntervalSpherePlaneColliderCandidate(
        1, 90, sphere, plane, {1.0L, 1.0L});
    expect(query.query.status == IntervalColliderQueryStatus::Hit &&
           query.rootWitness.has_value(),
           "plane adapter carries a self-contained strict-sign root witness");
    if (!query.rootWitness) return;

    const auto& witness = *query.rootWitness;
    const auto candidate = query.query.candidate;
    expect(interval_world_step_detail::validatePlaneRootWitness(
               witness, candidate, 1, 90, plane, {1.0L, 1.0L}),
           "strict-sign plane witness validates against its exact candidate");

    auto wrongTime = candidate;
    wrongTime.timeSeconds = {0.70L, 0.70L};
    expect(!interval_world_step_detail::validatePlaneRootWitness(
               witness, wrongTime, 1, 90, plane, {1.0L, 1.0L}),
           "plane witness rejects a candidate with a different time enclosure");

    auto wrongPlane = plane;
    wrongPlane.offset = {0.1L, 0.1L};
    expect(!interval_world_step_detail::validatePlaneRootWitness(
               witness, candidate, 1, 90, wrongPlane, {1.0L, 1.0L}),
           "plane witness rejects a changed plane snapshot");

    auto wrongDerivative = witness;
    wrongDerivative.polynomial[1] = {2.0L, 2.0L};
    expect(!interval_world_step_detail::validatePlaneRootWitness(
               wrongDerivative, candidate, 1, 90, plane, {1.0L, 1.0L}),
           "plane witness rejects a prefix derivative with the wrong sign");

    auto touchingStart = witness;
    touchingStart.initialClearance = {0.0L, 0.0L};
    expect(!interval_world_step_detail::validatePlaneRootWitness(
               touchingStart, candidate, 1, 90, plane, {1.0L, 1.0L}),
           "plane witness rejects initial touching rather than relaxing generic CCD");
}

void testPlanePostResponseSeparationBounds() {
    const IntervalPlaneState plane{point(0.0L, 0.0L, 1.0L), {0.0L, 0.0L}};
    const auto separating = movingBody(
        0.0L, 0.0L, 0.5L, 0.0L, 0.0L, 2.0L, 0.5L);
    expect(interval_world_step_detail::certifiesPlanePostResponseSeparation(
               separating, plane),
           "strictly outward velocity with exact zero acceleration certifies separation");

    const auto zeroVelocity = movingBody(
        0.0L, 0.0L, 0.5L, 0.0L, 0.0L, 0.0L, 0.5L);
    expect(!interval_world_step_detail::certifiesPlanePostResponseSeparation(
               zeroVelocity, plane),
           "zero post-response normal velocity cannot certify separation");

    const auto inwardAcceleration = IntervalAuthoritativeBodyState{
        {point(0.0L, 0.0L, 0.5L), point(0.0L, 0.0L, 2.0L)},
        point(0.0L, 0.0L, -1.0L), {1.0L, 1.0L}, {0.5L, 0.5L}};
    expect(!interval_world_step_detail::certifiesPlanePostResponseSeparation(
               inwardAcceleration, plane),
           "inward normal acceleration cannot certify separation");
}

void testExactEndpointPlaneRootWitness() {
    const IntervalPolynomial polynomial{{
        {1.0L, 1.0L}, {-1.0L, -1.0L}, {0.0L, 0.0L},
        {0.0L, 0.0L}, {0.0L, 0.0L}
    }};
    const auto isolated = isolateEarliestPolynomialRoot(
        polynomial, {0.0L, 1.0L});
    expect(isolated.status == RootIsolationStatus::RootBracket &&
           isolated.lower == 1.0L && isolated.upper == 1.0L,
           "root isolator preserves an exact right-endpoint root");

    const IntervalPlaneState plane{point(0.0L, 0.0L, 1.0L), {0.0L, 0.0L}};
    const IntervalSpherePlaneRootWitness witness{
        polynomial, {1.0L, 1.0L}, {1.0L, 1.0L}, {1.0L, 1.0L},
        {1.0L, 1.0L}, plane,
        IntervalPlaneRootWitnessMode::ExactEndpointRoot};
    const IntervalContactEventCandidate candidate{
        {1.0L, 1.0L}, 1, 90, IntervalWorldContactTarget::StaticPlane};
    expect(interval_world_step_detail::validatePlaneRootWitness(
               witness, candidate, 1, 90, plane, {1.0L, 1.0L}),
           "exact-dyadic endpoint witness validates with strict prefix monotonicity");

    auto intervalCoefficient = witness;
    intervalCoefficient.polynomial[1] = {-1.0L, -0.999L};
    expect(!interval_world_step_detail::validatePlaneRootWitness(
               intervalCoefficient, candidate, 1, 90, plane, {1.0L, 1.0L}),
           "exact-endpoint mode rejects non-point polynomial coefficients");

    auto falseEndpoint = witness;
    falseEndpoint.polynomial[0] = {1.0L, 1.0001L};
    expect(!interval_world_step_detail::validatePlaneRootWitness(
               falseEndpoint, candidate, 1, 90, plane, {1.0L, 1.0L}),
           "exact-endpoint mode rejects a point that is not an exact dyadic root");
}

void testCoordinatorProcessesPlaneImpactAndRemainingHorizon() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.0L, 1.0L};
    input.maxContactIterations = 4;
    input.bodies = {{
        1,
        movingBody(0.0L, 0.0L, 2.0L, 0.0L, 0.0L, -2.0L, 0.5L)
    }};
    input.planes = {{
        90,
        {point(0.0L, 0.0L, 1.0L), {0.0L, 0.0L}},
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "coordinator resolves plane bounce and certifies the remaining horizon");
    expect(result.events.size() == 1,
           "plane impact is recorded once and the post-impact segment is re-queried");
    if (result.events.size() == 1) {
        expect(result.events[0].candidate.otherBodyId == 90 &&
               result.events[0].planeContact.has_value(),
               "plane event preserves static collider identity and contact frame");
        expect(result.events[0].absoluteTimeSeconds.contains(0.75L),
               "plane event absolute time encloses analytic impact time");
    }
    const auto ball = interval_world_step_detail::findBody(result.bodies, 1);
    expect(ball && ball->motion.velocity.z.lower > 0.0L,
           "elastic plane response leaves ball moving away from the plane");
    expect(result.time.elapsedSeconds.contains(1.0L) &&
           result.time.remainingSeconds.contains(0.0L),
           "repeated-contact loop accounts for the full one-second horizon");
}


void testPlaneIntervalEventFamilyIsContainedThroughResponse() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.0L, 1.0L};
    input.maxContactIterations = 4;
    auto ball = movingBody(0.0L, 0.0L, 2.0L, 0.0L, 0.0L, -2.0L);
    // The interval state represents a family of nearby trajectories. The
    // plane is z=1 and every member contacts near 0.375 seconds: the center
    // reaches plane height + radius (1.25) from z=2 at vz=-2.
    // The event enclosure must contain the whole family, not its midpoint.
    constexpr long double stateRadius = 1.0e-13L;
    ball.motion.position.z = {2.0L - stateRadius, 2.0L + stateRadius};
    ball.motion.velocity.z = {-2.0L - stateRadius, -2.0L + stateRadius};
    input.bodies = {{1, ball}};
    input.planes = {{
        90,
        {point(0.0L, 0.0L, 1.0L), {1.0L, 1.0L}},
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "interval-valued plane event family completes without selecting a representative state");
    expect(result.events.size() == 1,
           "the interval event family produces exactly one plane response");
    if (result.events.size() == 1) {
        expect(result.events[0].candidate.otherBodyId == 90 &&
               result.events[0].planeContact.has_value(),
               "the interval event family remains bound to its queried plane");
        const long double analyticEarliest =
            (0.75L - stateRadius) / (2.0L + stateRadius);
        const long double analyticLatest =
            (0.75L + stateRadius) / (2.0L - stateRadius);
        expect(result.events[0].absoluteTimeSeconds.contains(analyticEarliest) &&
               result.events[0].absoluteTimeSeconds.contains(analyticLatest),
               "the certified event-time enclosure contains both analytic family extremes");
    }
    const auto committedBall = interval_world_step_detail::findBody(result.bodies, 1);
    expect(committedBall && committedBall->motion.velocity.z.lower > 0.0L,
           "the complete interval response family is certified moving away from the plane");
    expect(committedBall &&
           committedBall->motion.velocity.z.lower <= 2.0L - stateRadius &&
           committedBall->motion.velocity.z.upper >= 2.0L + stateRadius,
           "the committed response enclosure contains the analytic elastic rebound family");
    expect(result.time.elapsedSeconds.contains(1.0L) &&
           result.time.remainingSeconds.contains(0.0L),
           "the interval-family response and post-contact re-query close the full time ledger");
}


void testPlaneIntervalEventFamilyWithIntervalDuration() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    // Every represented world has a horizon between one and 1.1 seconds.
    // The analytic contact precedes the shortest horizon.
    input.durationSeconds = {1.0L, 1.1L};
    input.maxContactIterations = 4;
    auto ball = movingBody(0.0L, 0.0L, 2.0L, 0.0L, 0.0L, -2.0L);
    constexpr long double stateRadius = 1.0e-13L;
    ball.motion.position.z = {2.0L - stateRadius, 2.0L + stateRadius};
    ball.motion.velocity.z = {-2.0L - stateRadius, -2.0L + stateRadius};
    input.bodies = {{1, ball}};
    input.planes = {{
        90,
        {point(0.0L, 0.0L, 1.0L), {1.0L, 1.0L}},
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "interval event family completes across an interval-valued world horizon");
    expect(result.events.size() == 1,
           "interval-duration world produces one certified plane response");
    if (result.events.size() == 1) {
        const long double analyticEarliest =
            (0.75L - stateRadius) / (2.0L + stateRadius);
        const long double analyticLatest =
            (0.75L + stateRadius) / (2.0L - stateRadius);
        expect(result.events[0].absoluteTimeSeconds.contains(analyticEarliest) &&
               result.events[0].absoluteTimeSeconds.contains(analyticLatest),
               "event-time enclosure retains the analytic family across interval duration");
    }
    expect(result.time.elapsedSeconds.contains(1.0L) &&
           result.time.elapsedSeconds.contains(1.1L) &&
           result.time.remainingSeconds.contains(0.0L),
           "interval-duration ledger closes over both requested horizon extremes");
}

void testPlaneIntervalEventFamilyWithNonzeroAcceleration() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.0L, 1.0L};
    input.maxContactIterations = 4;

    constexpr long double stateRadius = 1.0e-13L;
    constexpr long double planeHeight = 1.0L;
    constexpr long double sphereRadius = 0.5L;
    constexpr long double initialHeight = 2.0L;
    constexpr long double initialVelocity = -2.0L;
    constexpr long double initialAcceleration = 0.5L;

    auto ball = movingBody(
        0.0L, 0.0L, initialHeight,
        0.0L, 0.0L, initialVelocity, sphereRadius);
    ball.motion.position.z = {
        initialHeight - stateRadius, initialHeight + stateRadius};
    ball.motion.velocity.z = {
        initialVelocity - stateRadius, initialVelocity + stateRadius};
    ball.acceleration.z = {
        initialAcceleration - stateRadius,
        initialAcceleration + stateRadius};
    input.bodies = {{1, ball}};
    input.planes = {{
        90,
        {point(0.0L, 0.0L, planeHeight), {1.0L, 1.0L}},
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};

    const auto rootTime = [](long double clearance,
                             long double velocity,
                             long double acceleration) {
        const long double discriminant =
            velocity * velocity - 2.0L * acceleration * clearance;
        return 2.0L * clearance /
            (-velocity + std::sqrt(discriminant));
    };
    const long double baseClearance =
        initialHeight - planeHeight - sphereRadius;
    const long double analyticEarliest = rootTime(
        baseClearance - stateRadius,
        initialVelocity - stateRadius,
        initialAcceleration - stateRadius);
    const long double analyticLatest = rootTime(
        baseClearance + stateRadius,
        initialVelocity + stateRadius,
        initialAcceleration + stateRadius);

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "nonzero-acceleration plane event family completes without selecting a representative state");
    expect(result.events.size() == 1,
           "nonzero-acceleration interval family produces exactly one plane response");
    if (result.events.size() == 1) {
        expect(result.events[0].candidate.otherBodyId == 90 &&
               result.events[0].planeContact.has_value(),
               "accelerated event remains bound to its queried static plane");
        expect(result.events[0].absoluteTimeSeconds.contains(analyticEarliest) &&
               result.events[0].absoluteTimeSeconds.contains(analyticLatest),
               "accelerated event-time enclosure contains both analytic family extremes");
    }
    const auto committedBall = interval_world_step_detail::findBody(
        result.bodies, 1);
    expect(committedBall && committedBall->motion.velocity.z.lower > 0.0L,
           "accelerated plane response certifies the ball moving away after impact");
    expect(committedBall &&
           committedBall->acceleration.z.lower <= initialAcceleration - stateRadius &&
           committedBall->acceleration.z.upper >= initialAcceleration + stateRadius,
           "accelerated event preserves the complete acceleration enclosure");
    expect(result.time.elapsedSeconds.contains(1.0L) &&
           result.time.remainingSeconds.contains(0.0L),
           "accelerated interval response and re-query close the full time ledger");
}

void testPlaneNoRehitTokenIsOnePassAndColliderLocal() {
    IntervalWorldStepInput input{};
    // The first contact occurs at t=0.25. The second plane is positioned so
    // its root is exactly u=0.5 on the remaining 0.999-second interval.
    // Its lower restitution keeps the ball from reaching plane 90 again
    // before the requested horizon ends.
    input.ballId = 1;
    input.durationSeconds = {1.249L, 1.249L};
    input.maxContactIterations = 8;
    input.bodies = {{
        1, movingBody(0.0L, 0.0L, 2.0L, 0.0L, 0.0L, -2.0L, 0.5L)
    }};
    input.planes = {
        {90, {point(0.0L, 0.0L, 1.0L), {1.0L, 1.0L}},
         {1.0L, 1.0L}, {0.0L, 0.0L}},
        {91, {point(0.0L, 0.0L, -1.0L), {-2.999L, -2.999L}},
         {0.5L, 0.5L}, {0.0L, 0.0L}}
    };

    const auto result = stepIntervalAuthoritativeWorld(input);
        expect(result.status == IntervalWorldStepStatus::Completed,
           "one-pass plane token permits the next distinct plane to resolve");
    expect(result.events.size() == 2,
           "the immediate re-query skips only the just-hit plane and resolves the other plane");
    if (result.events.size() == 2) {
        expect(result.events[0].candidate.otherBodyId == 90 &&
               result.events[1].candidate.otherBodyId == 91,
               "plane 90 is skipped for one pass while plane 91 remains eligible");
        expect(result.events[0].absoluteTimeSeconds.contains(0.25L) &&
               result.events[1].absoluteTimeSeconds.contains(0.7495L),
               "two-plane token regression preserves analytic event times");
    }
    expect(result.time.elapsedSeconds.contains(1.249L) &&
           result.time.remainingSeconds.contains(0.0L),
           "one-pass token sequence certifies the full remaining horizon");
}


void testMixedCapsuleAndPlaneCandidateSetResolvesCertifiedPlaneEvent() {
    IntervalWorldStepInput input{};
    input.ballId = 1;
    input.durationSeconds = {1.0L, 1.0L};
    input.capsuleRootIsolationConfig.allowIntervalCoefficientProbe = true;
    input.maxContactIterations = 4;

    auto playerBody = movingBody(5.0L, 0.0L, 0.0L, 0.0L, 0.0L, 0.0L);
    playerBody.inverseMass = {0.0L, 0.0L};
    input.bodies = {
        {1, movingBody(0.0L, 0.0L, 2.0L, 0.0L, 0.0L, -2.0L)},
        {7, playerBody}
    };
    input.capsules = {{
        7,
        {point(5.0L, -1.0L, 0.0L), point(5.0L, 1.0L, 0.0L),
         {0.25L, 0.25L}},
        point(0.0L, 0.0L, 0.0L),
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};
    input.planes = {{
        90,
        {point(0.0L, 0.0L, 1.0L), {1.0L, 1.0L}},
        {1.0L, 1.0L},
        {0.0L, 0.0L}
    }};

    const auto result = stepIntervalAuthoritativeWorld(input);
    expect(result.status == IntervalWorldStepStatus::Completed,
           "mixed capsule/plane inventory completes after the certified plane event");
    expect(result.events.size() == 1,
           "mixed inventory records only the plane hit while the distant capsule is NoHit");
    if (result.events.size() == 1) {
        expect(result.events[0].candidate.otherBodyId == 90 &&
               result.events[0].candidate.target ==
                   IntervalWorldContactTarget::StaticPlane &&
               result.events[0].planeContact.has_value(),
               "mixed inventory preserves the selected static-plane identity and target");
        expect(result.events[0].absoluteTimeSeconds.contains(0.375L),
               "mixed inventory plane event encloses the analytic impact time");
    }
    expect(result.capsules.size() == 1 &&
           result.capsules[0].id == 7,
           "mixed inventory retains the non-hit capsule after plane response");
    const auto ball = interval_world_step_detail::findBody(result.bodies, 1);
    expect(ball && ball->motion.velocity.z.lower > 0.0L,
           "mixed inventory commits the plane response and certifies separation");
    expect(result.time.elapsedSeconds.contains(1.0L) &&
           result.time.remainingSeconds.contains(0.0L),
           "mixed inventory re-query certifies the complete remaining horizon");
}

}  // namespace

int main() {
    if (!intervalEnvironmentSupported()) return 1;
    testEmptyColliderInventoryCompletesZeroDurationStep();
    testInvalidDuplicateColliderIdsRejected();
    testLinkedCapsuleAndDynamicBodyCompleteNoEventStep();
    testBallMustResolveExactlyOnce();
    testProbeCertifiesCapsuleBodyFeatureRoot();
    testCoordinatorProcessesCertifiedCapsuleImpact();
    testCoordinatorProcessesPlaneImpactAndRemainingHorizon();
    testMixedCapsuleAndPlaneCandidateSetResolvesCertifiedPlaneEvent();
    testPlaneIntervalEventFamilyIsContainedThroughResponse();
    testPlaneIntervalEventFamilyWithIntervalDuration();
    testPlaneIntervalEventFamilyWithNonzeroAcceleration();
    testPlaneNoRehitTokenIsOnePassAndColliderLocal();
    testTwoPlaneEventFamilyContainsBothAnalyticImpactsAndResponses();
    testCoordinatorBudgetExhaustionPreservesLastCommittedEvent();
    testCoordinatorRejectsInitialZeroTimePlaneContactWithoutCommit();
    testFirstCapsuleImpactCreatesCandidateAtSecondCapsule();
    testPlaneRootWitnessStrictSignAndAdversarialBindings();
    testPlanePostResponseSeparationBounds();
    testExactEndpointPlaneRootWitness();
    if (failures != 0) return 1;
    std::cout << "All interval authoritative WorldStep coordinator tests passed\n";
    return 0;
}
