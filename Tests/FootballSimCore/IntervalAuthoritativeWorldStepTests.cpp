#include "FootballSimCore/IntervalAuthoritativeWorldStep.h"

#include <iostream>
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
    playerBody.inverseMass = {2.0L, 2.0L};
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
    if (result.status != IntervalWorldStepStatus::Completed) {
        const auto ballAfter = interval_world_step_detail::findBody(result.bodies, 1);
        if (ballAfter && result.capsules.size() == 1) {
            const auto postQuery = queryIntervalSphereCapsuleColliderCandidate(
                1, result.capsules[0].id, *ballAfter, result.capsules[0].capsule,
                result.capsules[0].translationVelocity, result.time.remainingSeconds,
                input.capsuleRootIsolationConfig);
            const auto rawToi = queryIntervalSphereCapsuleToi(
                *ballAfter, result.capsules[0].capsule.segmentStart,
                result.capsules[0].capsule.segmentEnd,
                result.capsules[0].translationVelocity,
                result.capsules[0].capsule.radius, result.time.remainingSeconds,
                input.capsuleRootIsolationConfig);
            const auto featurePolynomials = buildIntervalSphereCapsuleFeaturePolynomials(
                *ballAfter, result.capsules[0].capsule.segmentStart,
                result.capsules[0].capsule.segmentEnd,
                result.capsules[0].translationVelocity,
                result.capsules[0].capsule.radius, result.time.remainingSeconds);
            if (featurePolynomials) {
                const NumericInterval initialTime{0.0L, 0.0L};
                std::cerr << "DIAG capsule initialFeature="
                          << static_cast<int>(classifyCapsuleFeatureOverBracket(
                                 *featurePolynomials, initialTime))
                          << " segmentLengthSquared=["
                          << featurePolynomials->segmentLengthSquared.lower << ","
                          << featurePolynomials->segmentLengthSquared.upper << "]";
                const auto initialFeature = classifyCapsuleFeatureOverBracket(
                    *featurePolynomials, initialTime);
                const IntervalPolynomial* initialEquation = nullptr;
                switch (initialFeature) {
                    case CapsuleFeatureRegion::CapA: initialEquation = &featurePolynomials->capA; break;
                    case CapsuleFeatureRegion::Body: initialEquation = &featurePolynomials->body; break;
                    case CapsuleFeatureRegion::CapB: initialEquation = &featurePolynomials->capB; break;
                    case CapsuleFeatureRegion::Uncertain: break;
                }
                if (initialEquation != nullptr) {
                    const auto initialClearance = evaluatePolynomialInterval(
                        *initialEquation, initialTime);
                    if (initialClearance) {
                        std::cerr << " initialClearance=["
                                  << initialClearance->lower << ","
                                  << initialClearance->upper << "]";
                    }
                }
                const std::array<const char*, 3> featureNames{"CapA", "Body", "CapB"};
                const std::array<const IntervalPolynomial*, 3> equations{
                    &featurePolynomials->capA, &featurePolynomials->body,
                    &featurePolynomials->capB};
                for (std::size_t i = 0; i < equations.size(); ++i) {
                    const auto directRoot = isolateEarliestPolynomialRoot(
                        *equations[i], {0.0L, 1.0L});
                    RootIsolationConfig probeConfig{};
                    probeConfig.allowIntervalCoefficientProbe = true;
                    const auto probeRoot = isolateEarliestPolynomialRoot(
                        *equations[i], {0.0L, 1.0L}, probeConfig);
                    const auto derivative = derivativePolynomialInterval(*equations[i]);
                    const auto atZero = evaluatePolynomialInterval(
                        *equations[i], {0.0L, 0.0L});
                    const auto atThreeQuarters = evaluatePolynomialInterval(
                        *equations[i], {0.75L, 0.75L});
                    const auto atOne = evaluatePolynomialInterval(
                        *equations[i], {1.0L, 1.0L});
                    const auto derivativeAtThreeQuarters = derivative
                        ? evaluatePolynomialInterval(*derivative, {0.75L, 0.75L})
                        : std::nullopt;
                    std::cerr << " DIAG_DIRECT " << featureNames[i]
                              << " status=" << static_cast<int>(directRoot.status)
                              << " bracket=[" << directRoot.lower << ","
                              << directRoot.upper << "] processed="
                              << directRoot.processedIntervals
                              << " probeEnabledStatus=" << static_cast<int>(probeRoot.status)
                              << " probeBracket=[" << probeRoot.lower << ","
                              << probeRoot.upper << "] probeProcessed="
                              << probeRoot.processedIntervals << " coefficients=";
                    for (const auto& coefficient : *equations[i]) {
                        std::cerr << "[" << coefficient.lower << ","
                                  << coefficient.upper << "]";
                    }
                    const auto printEnclosure = [](const char* name,
                        const std::optional<NumericInterval>& value) {
                        std::cerr << " " << name << "=";
                        if (value) std::cerr << "[" << value->lower << ","
                                             << value->upper << "]";
                        else std::cerr << "INVALID";
                    };
                    printEnclosure("p0", atZero);
                    printEnclosure("p075", atThreeQuarters);
                    printEnclosure("p1", atOne);
                    printEnclosure("dp075", derivativeAtThreeQuarters);
                    const auto exact075 = evaluatePolynomialPointExactSign(
                        *equations[i], 0.75L);
                    std::cerr << " exactSign075=";
                    if (exact075) std::cerr << *exact075;
                    else std::cerr << "UNAVAILABLE";
                    std::cerr << '\n';
                }
                RootIsolationConfig aggregateProbeConfig{};
                aggregateProbeConfig.allowIntervalCoefficientProbe = true;
                const auto aggregateProbe = isolateEarliestIntervalSphereCapsuleFeatureRoot(
                    *featurePolynomials, {0.0L, 1.0L}, aggregateProbeConfig);
                std::cerr << " DIAG_AGGREGATE_PROBE status="
                          << static_cast<int>(aggregateProbe.status)
                          << " feature=" << static_cast<int>(aggregateProbe.feature)
                          << " bracket=[" << aggregateProbe.normalizedTimeBracket.lower
                          << "," << aggregateProbe.normalizedTimeBracket.upper << "]\\n";
                for (std::size_t i = 0; i < rawToi.featureRoots.featureRoots.size(); ++i) {
                    const auto& featureRoot = rawToi.featureRoots.featureRoots[i];
                    std::cerr << " root" << featureNames[i]
                              << "Status=" << static_cast<int>(featureRoot.root.status)
                              << " bracket=[" << featureRoot.root.lower << ","
                              << featureRoot.root.upper << "]"
                              << " classifiedFeature="
                              << static_cast<int>(featureRoot.feature);
                    if (featureRoot.root.status == RootIsolationStatus::RootBracket) {
                        const auto classified = classifyCapsuleFeatureOverBracket(
                            *featurePolynomials,
                            NumericInterval{featureRoot.root.lower, featureRoot.root.upper});
                        std::cerr << " verifiedFeature=" << static_cast<int>(classified);
                    }
                }
                std::cerr << '\n';
            } else {
                std::cerr << "DIAG capsule: feature polynomial construction failed\n";
            }
            std::cerr << "DIAG capsule: worldStatus="
                      << static_cast<int>(result.status)
                      << " events=" << result.events.size()
                      << " elapsed=[" << result.time.elapsedSeconds.lower << ","
                      << result.time.elapsedSeconds.upper << "] remaining=["
                      << result.time.remainingSeconds.lower << ","
                      << result.time.remainingSeconds.upper << "] adapterStatus="
                      << static_cast<int>(postQuery.query.status)
                      << " toiStatus=" << static_cast<int>(rawToi.status)
                      << " feature=" << static_cast<int>(rawToi.feature)
                      << " initialOverlap=" << rawToi.initialOverlap << '\n';
        }
    }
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
    if (ball && player && result.capsules.size() == 1) {
        const auto printInterval = [](const char* label, const NumericInterval& value) {
            std::cerr << " " << label << "=[" << value.lower << "," << value.upper << "]";
        };
        std::cerr << " DIAG capsule-response status=" << static_cast<int>(result.status)
                  << " events=" << result.events.size();
        printInterval("ballVx", ball->motion.velocity.x);
        printInterval("ballVy", ball->motion.velocity.y);
        printInterval("ballVz", ball->motion.velocity.z);
        printInterval("playerVx", player->motion.velocity.x);
        printInterval("playerVy", player->motion.velocity.y);
        printInterval("playerVz", player->motion.velocity.z);
        printInterval("capsuleVx", result.capsules[0].translationVelocity.x);
        printInterval("capsuleVy", result.capsules[0].translationVelocity.y);
        printInterval("capsuleVz", result.capsules[0].translationVelocity.z);
        printInterval("inverseBall", ball->inverseMass);
        printInterval("inversePlayer", player->inverseMass);
        if (!result.events.empty()) {
            printInterval("impulse", result.events[0].normalImpulse);
            if (result.events[0].capsuleContact) {
                printInterval("normalX", result.events[0].capsuleContact->normal.x);
                printInterval("normalY", result.events[0].capsuleContact->normal.y);
                printInterval("normalZ", result.events[0].capsuleContact->normal.z);
            }
        }
        std::cerr << '\n';
    }
    expect(ball && player &&
           ball->motion.velocity.x.lower > 0.0L &&
           player->motion.velocity.x.upper < 0.0L,
           "dynamic capsule response reverses ball and transfers impulse to player");
    expect(result.capsules.size() == 1 && player &&
           sameIntervalVector(result.capsules[0].translationVelocity,
                              player->motion.velocity),
           "post-impact capsule velocity is synchronized before re-query");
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
    if (result.status != IntervalWorldStepStatus::Completed) {
        const auto ballAfter = interval_world_step_detail::findBody(result.bodies, 1);
        if (ballAfter) {
            const auto postQuery = queryIntervalSpherePlaneColliderCandidate(
                1, input.planes[0].id, *ballAfter, input.planes[0].plane,
                result.time.remainingSeconds);
            std::cerr << "DIAG plane: worldStatus="
                      << static_cast<int>(result.status)
                      << " events=" << result.events.size()
                      << " elapsed=[" << result.time.elapsedSeconds.lower << ","
                      << result.time.elapsedSeconds.upper << "] remaining=["
                      << result.time.remainingSeconds.lower << ","
                      << result.time.remainingSeconds.upper << "] adapterStatus="
                      << static_cast<int>(postQuery.query.status) << '\n';
        }
    }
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
    std::cerr << "DIAG token status=" << static_cast<int>(result.status)
              << " events=" << result.events.size()
              << " elapsed=[" << result.time.elapsedSeconds.lower << ","
              << result.time.elapsedSeconds.upper << "] remaining=["
              << result.time.remainingSeconds.lower << ","
              << result.time.remainingSeconds.upper << "]";
    for (const auto& event : result.events) {
        std::cerr << " event{id=" << event.candidate.otherBodyId
                  << ",time=[" << event.absoluteTimeSeconds.lower << ","
                  << event.absoluteTimeSeconds.upper << "]}";
    }
    const auto finalBall = interval_world_step_detail::findBody(result.bodies, 1);
    if (finalBall) {
        std::cerr << " ballPosZ=[" << finalBall->motion.position.z.lower << ","
                  << finalBall->motion.position.z.upper << "] ballVelZ=["
                  << finalBall->motion.velocity.z.lower << ","
                  << finalBall->motion.velocity.z.upper << "]";
    }
    std::cerr << '\n';
    if (finalBall) {
        const auto secondPlaneCCD = queryIntervalSphereAgainstPlane(*finalBall, input.planes[1].plane, result.time.remainingSeconds);
        if (secondPlaneCCD.diagnosticPolynomial) {
            const auto& p = *secondPlaneCCD.diagnosticPolynomial;
            std::cerr << " PROD plane91 status=" << static_cast<int>(secondPlaneCCD.status)
                      << " rootStatus=" << static_cast<int>(secondPlaneCCD.diagnosticRootStatus)
                      << " bracket=[" << secondPlaneCCD.diagnosticRootBracket.lower << ","
                      << secondPlaneCCD.diagnosticRootBracket.upper << "]";
            for (std::size_t ci = 0; ci < p.size(); ++ci)
                std::cerr << " c" << ci << "=[" << p[ci].lower << "," << p[ci].upper << "]";
            std::cerr << '\\n';
        }
        const auto secondPlaneCCD = queryIntervalSphereAgainstPlane(*finalBall, input.planes[1].plane, result.time.remainingSeconds);
        if (secondPlaneCCD.diagnosticPolynomial) {
            const auto& p = *secondPlaneCCD.diagnosticPolynomial;
            std::cerr << " PROD plane91 status=" << static_cast<int>(secondPlaneCCD.status)
                      << " rootStatus=" << static_cast<int>(secondPlaneCCD.diagnosticRootStatus)
                      << " bracket=[" << secondPlaneCCD.diagnosticRootBracket.lower << ","
                      << secondPlaneCCD.diagnosticRootBracket.upper << "]";
            for (std::size_t ci = 0; ci < p.size(); ++ci)
                std::cerr << " c" << ci << "=[" << p[ci].lower << "," << p[ci].upper << "]";
            std::cerr << '\n';
        }
        const auto secondPlaneQuery = queryIntervalSpherePlaneColliderCandidate(1, 91, *finalBall, input.planes[1].plane, result.time.remainingSeconds);
        const auto firstPlaneQuery = queryIntervalSpherePlaneColliderCandidate(1, 90, *finalBall, input.planes[0].plane, result.time.remainingSeconds);
        std::cerr << " DIAG directPlane91 status=" << static_cast<int>(secondPlaneQuery.query.status)
                  << " candidateTime=[" << secondPlaneQuery.query.candidate.timeSeconds.lower << "," << secondPlaneQuery.query.candidate.timeSeconds.upper << "]"
                  << " witness=" << secondPlaneQuery.rootWitness.has_value()
                  << " plane90Status=" << static_cast<int>(firstPlaneQuery.query.status);
        const auto inspectPlanePolynomial = [&](const char* label, const IntervalPlaneState& plane) {
            const auto dot = [](const IntervalVector3& a, const IntervalVector3& b) {
                const auto x = intervalMultiply(a.x, b.x);
                const auto y = intervalMultiply(a.y, b.y);
                const auto z = intervalMultiply(a.z, b.z);
                const auto xy = x && y ? intervalAdd(*x, *y) : std::nullopt;
                return xy && z ? intervalAdd(*xy, *z) : std::nullopt;
            };
            const auto nx2 = intervalMultiply(plane.normal.x, plane.normal.x);
            const auto ny2 = intervalMultiply(plane.normal.y, plane.normal.y);
            const auto nz2 = intervalMultiply(plane.normal.z, plane.normal.z);
            const auto xy = nx2 && ny2 ? intervalAdd(*nx2, *ny2) : std::nullopt;
            const auto normSquared = xy && nz2 ? intervalAdd(*xy, *nz2) : std::nullopt;
            const auto norm = normSquared ? intervalSqrt(*normSquared) : std::nullopt;
            const auto radiusSupport = norm ? intervalMultiply(finalBall->radius, *norm) : std::nullopt;
            const auto positionProjection = dot(plane.normal, finalBall->motion.position);
            const auto velocityProjection = dot(plane.normal, finalBall->motion.velocity);
            const auto accelerationProjection = dot(plane.normal, finalBall->acceleration);
            const auto positionMinusOffset = positionProjection
                ? intervalSubtract(*positionProjection, plane.offset) : std::nullopt;
            const auto clearance = positionMinusOffset && radiusSupport
                ? intervalSubtract(*positionMinusOffset, *radiusSupport) : std::nullopt;
            const auto linear = velocityProjection
                ? intervalMultiply(*velocityProjection, result.time.remainingSeconds) : std::nullopt;
            const auto durationSquared = intervalMultiply(
                result.time.remainingSeconds, result.time.remainingSeconds);
            const auto halfAcceleration = accelerationProjection
                ? intervalMultiply(*accelerationProjection, {0.5L, 0.5L}) : std::nullopt;
            const auto quadratic = durationSquared && halfAcceleration
                ? intervalMultiply(*durationSquared, *halfAcceleration) : std::nullopt;
            std::cerr << " POLY " << label;
            const auto print = [&](const char* name, const std::optional<NumericInterval>& value) {
                std::cerr << " " << name << "=";
                if (value) std::cerr << "[" << value->lower << "," << value->upper << "]";
                else std::cerr << "null";
            };
            print("clearance", clearance);
            print("vproj", velocityProjection);
            print("aproj", accelerationProjection);
            print("linear", linear);
            print("quadratic", quadratic);
            if (clearance && linear && quadratic) {
                const IntervalPolynomial polynomial{{*clearance, *linear, *quadratic,
                    NumericInterval{0.0L, 0.0L}, NumericInterval{0.0L, 0.0L}}};
                const auto derivative = derivativePolynomialInterval(polynomial);
                const auto derivativeRange = derivative
                    ? evaluatePolynomialInterval(*derivative, {0.0L, 1.0L}) : std::nullopt;
                const auto root = isolateEarliestPolynomialRoot(
                    polynomial, {0.0L, 1.0L}, {4096U, 80U, 1.0e-12L, true});
                const NumericInterval probeDomain{
                    0.5L - 2.5e-13L, 0.5L + 2.5e-13L};
                const auto probeLeft = evaluatePolynomialInterval(
                    polynomial, {probeDomain.lower, probeDomain.lower});
                const auto probeRight = evaluatePolynomialInterval(
                    polynomial, {probeDomain.upper, probeDomain.upper});
                const auto probeDerivative = derivative
                    ? evaluatePolynomialInterval(*derivative, probeDomain) : std::nullopt;
                print("probeLeft", probeLeft);
                print("probeRight", probeRight);
                print("probeDerivative", probeDerivative);
                print("derivative01", derivativeRange);
                std::cerr << " rootStatus=" << static_cast<int>(root.status)
                          << " rootBracket=[" << root.lower << "," << root.upper
                          << "] processed=" << root.processedIntervals;
            }
            std::cerr << '\n';
        };
        inspectPlanePolynomial("plane91", input.planes[1].plane);
        inspectPlanePolynomial("plane90", input.planes[0].plane);
    }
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
    testPlaneNoRehitTokenIsOnePassAndColliderLocal();
    testPlaneRootWitnessStrictSignAndAdversarialBindings();
    testPlanePostResponseSeparationBounds();
    testExactEndpointPlaneRootWitness();
    if (failures != 0) return 1;
    std::cout << "All interval authoritative WorldStep coordinator tests passed\n";
    return 0;
}
