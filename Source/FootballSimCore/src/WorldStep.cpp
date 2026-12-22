#include "FootballSimCore/WorldStep.h"
#include "FootballSimCore/CertifiedCollision.h"
#include "FootballSimCore/ContactManifold.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] Vec3 addScaled(const Vec3& a, const Vec3& b, double scale) noexcept {
    return {a.x + b.x * scale, a.y + b.y * scale, a.z + b.z * scale};
}

[[nodiscard]] CapsuleCollider translated(const CapsuleCollider& capsule, const Vec3& delta) noexcept {
    return {addScaled(capsule.segmentStart, delta, 1.0),
            addScaled(capsule.segmentEnd, delta, 1.0), capsule.radius};
}

void validateBody(const CollisionBodyState& body) {
    if (!body.velocity.isFinite() || !std::isfinite(body.inverseMass) || body.inverseMass < 0.0) {
        throw std::invalid_argument("world body velocity must be finite and inverse mass non-negative");
    }
}

enum class ManifoldAttempt { NotApplicable, Committed, Uncertain, IterationLimit };
enum class PersistentSupportAttempt { NotApplicable, Committed, Uncertain, IterationLimit };

[[nodiscard]] double dotProduct(const Vec3& a, const Vec3& b) noexcept {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

[[nodiscard]] PersistentSupportAttempt tryAcceleratedPersistentPlayerSupport(
    const WorldStepInput& input, WorldStepResult& result,
    const Vec3& requestedAcceleration, std::size_t& processedContacts
) {
    if (!input.persistentPlayerSupport) return PersistentSupportAttempt::NotApplicable;
    const auto& config = *input.persistentPlayerSupport;
    const double supportDuration = std::min(
        result.remainingSeconds, config.maxSupportIntervalSeconds);
    if (!(supportDuration > 0.0) || !std::isfinite(supportDuration))
        return PersistentSupportAttempt::Uncertain;

    std::vector<CoupledSupportConstraint> supports;
    std::vector<std::size_t> supportPlayerIndices;
    bool unsupportedTouchingContact = false;
    supports.reserve(result.players.size());
    supportPlayerIndices.reserve(result.players.size());

    for (std::size_t i = 0; i < result.players.size(); ++i) {
        const auto& player = result.players[i];
        if (!shouldCollide(input.ballFilter, player.filter)) continue;
        const auto contact = querySphereCapsuleContact(result.ball, player.capsule);
        if (!contact) continue;

        const Vec3 relativeVelocity{
            result.ballBody.velocity.x - player.body.velocity.x,
            result.ballBody.velocity.y - player.body.velocity.y,
            result.ballBody.velocity.z - player.body.velocity.z};
        const Vec3 relativeAcceleration{
            requestedAcceleration.x - player.externalAcceleration.x,
            requestedAcceleration.y - player.externalAcceleration.y,
            requestedAcceleration.z - player.externalAcceleration.z};
        const auto initialGeometry = encloseSphereCapsuleContactGeometry(
            result.ball.center, relativeVelocity, relativeAcceleration,
            supportDuration, result.ball.radius, player.capsule, {},
            numeric::Interval::point(0.0), config.geometryTolerances);
        if (initialGeometry.status != CertifiedGeometryStatus::Certified ||
            !initialGeometry.signedSeparation.contains(0.0))
            return PersistentSupportAttempt::Uncertain;

        const double relativeNormalSpeed = dotProduct(
            relativeVelocity, initialGeometry.representativeNormal);
        const double requestedNormalAcceleration = dotProduct(
            relativeAcceleration, initialGeometry.representativeNormal);
        if (!std::isfinite(relativeNormalSpeed) ||
            !std::isfinite(requestedNormalAcceleration))
            return PersistentSupportAttempt::Uncertain;

        if (relativeNormalSpeed < -config.maxRelativeNormalSpeed)
            return PersistentSupportAttempt::NotApplicable; // Route inward motion to the impact CCD path.
        if (relativeNormalSpeed > config.maxRelativeNormalSpeed ||
            requestedNormalAcceleration >= -config.solverResidualTolerance) {
            unsupportedTouchingContact = true;
            continue;
        }

        supports.push_back({ManifoldTargetKind::PlayerCapsule, player.id, 0U,
            {initialGeometry.representativeNormal,
             initialGeometry.representativePoint, 0.0},
            player.body, player.externalAcceleration});
        supportPlayerIndices.push_back(i);
    }

    if (supports.empty()) return PersistentSupportAttempt::NotApplicable;
    if (unsupportedTouchingContact) return PersistentSupportAttempt::Uncertain;

    if (input.staticPlane) {
        const double planeClearance =
            dotProduct(result.ball.center, input.staticPlane->normal) -
            input.staticPlane->offset - result.ball.radius;
        const double planeNormalSpeed =
            dotProduct(result.ballBody.velocity, input.staticPlane->normal);
        const double planeNormalAcceleration =
            dotProduct(requestedAcceleration, input.staticPlane->normal);
        if (planeClearance <= config.geometryTolerances.maximumSignedSeparation &&
            planeNormalSpeed <= config.maxRelativeNormalSpeed &&
            (planeNormalSpeed < -config.maxRelativeNormalSpeed ||
             planeNormalAcceleration < -config.solverResidualTolerance))
            return PersistentSupportAttempt::Uncertain; // Mixed plane/player support is out of scope.
    }
    if (processedContacts + supports.size() > input.maxContactIterations)
        return PersistentSupportAttempt::IterationLimit;

    const auto solved = solveCoupledSupportAcceleration(
        result.ballBody, requestedAcceleration, supports,
        config.maxSolverIterations, config.solverResidualTolerance);
    if (solved.status != ManifoldSolveStatus::Converged ||
        !solved.ballAcceleration.isFinite() ||
        solved.targetAccelerations.size() != supports.size())
        return PersistentSupportAttempt::Uncertain;

    // Certify each contact over the proposed interval in its target's translating frame.
    for (std::size_t i = 0; i < supportPlayerIndices.size(); ++i) {
        const auto& player = result.players[supportPlayerIndices[i]];
        const Vec3 relativeVelocity{
            result.ballBody.velocity.x - player.body.velocity.x,
            result.ballBody.velocity.y - player.body.velocity.y,
            result.ballBody.velocity.z - player.body.velocity.z};
        const Vec3 relativeAcceleration{
            solved.ballAcceleration.x - solved.targetAccelerations[i].x,
            solved.ballAcceleration.y - solved.targetAccelerations[i].y,
            solved.ballAcceleration.z - solved.targetAccelerations[i].z};
        const auto enclosure = encloseSphereCapsuleContactGeometry(
            result.ball.center, relativeVelocity, relativeAcceleration,
            supportDuration, result.ball.radius, player.capsule, {},
            numeric::Interval::bounds(0.0, 1.0), config.geometryTolerances);
        if (enclosure.status != CertifiedGeometryStatus::Certified ||
            !enclosure.signedSeparation.contains(0.0))
            return PersistentSupportAttempt::Uncertain;
    }

    // A non-support player with prescribed acceleration would require accelerated
    // target CCD, which is deliberately outside this phase. Never ignore that motion.
    std::vector<Vec3> playerAccelerations(result.players.size(), Vec3{});
    for (std::size_t i = 0; i < supportPlayerIndices.size(); ++i)
        playerAccelerations[supportPlayerIndices[i]] = solved.targetAccelerations[i];
    for (std::size_t i = 0; i < result.players.size(); ++i) {
        const auto& acceleration = playerAccelerations[i];
        const auto& external = result.players[i].externalAcceleration;
        if (acceleration.x == 0.0 && acceleration.y == 0.0 && acceleration.z == 0.0 &&
            (external.x != 0.0 || external.y != 0.0 || external.z != 0.0))
            return PersistentSupportAttempt::Uncertain;
    }

    const BallMotionState supportedBall = integrateConstantAcceleration(
        {result.ball.center, result.ballBody.velocity},
        solved.ballAcceleration, supportDuration);
    if (!supportedBall.position.isFinite() || !supportedBall.velocity.isFinite())
        return PersistentSupportAttempt::Uncertain;

    std::vector<CapsuleCollider> translatedCapsules;
    std::vector<Vec3> translatedVelocities;
    translatedCapsules.reserve(result.players.size());
    translatedVelocities.reserve(result.players.size());
    for (std::size_t i = 0; i < result.players.size(); ++i) {
        const auto& player = result.players[i];
        const Vec3& acceleration = playerAccelerations[i];
        const Vec3 delta{
            player.body.velocity.x * supportDuration +
                0.5 * acceleration.x * supportDuration * supportDuration,
            player.body.velocity.y * supportDuration +
                0.5 * acceleration.y * supportDuration * supportDuration,
            player.body.velocity.z * supportDuration +
                0.5 * acceleration.z * supportDuration * supportDuration};
        const CapsuleCollider moved = translated(player.capsule, delta);
        const Vec3 velocity{
            player.body.velocity.x + acceleration.x * supportDuration,
            player.body.velocity.y + acceleration.y * supportDuration,
            player.body.velocity.z + acceleration.z * supportDuration};
        if (!moved.segmentStart.isFinite() || !moved.segmentEnd.isFinite() ||
            !velocity.isFinite())
            return PersistentSupportAttempt::Uncertain;
        translatedCapsules.push_back(moved);
        translatedVelocities.push_back(velocity);
    }

    // Atomic commit: all geometry, solver, budget and finite-state gates passed.
    result.ball.center = supportedBall.position;
    result.ballBody.velocity = supportedBall.velocity;
    for (std::size_t i = 0; i < result.players.size(); ++i) {
        result.players[i].capsule = translatedCapsules[i];
        result.players[i].body.velocity = translatedVelocities[i];
    }
    result.elapsedSeconds += supportDuration;
    result.remainingSeconds -= supportDuration;
    processedContacts += supports.size();
    return PersistentSupportAttempt::Committed;
}

[[nodiscard]] ManifoldAttempt tryAcceleratedPlayerManifold(
    const WorldStepInput& input, WorldStepResult& result,
    const Vec3& activeAcceleration, bool planeSupportActive,
    std::set<std::uint64_t>& ignoredAtCurrentTime,
    bool& ignoredPlaneAtCurrentTime, std::size_t& processedContacts
) {
    if (!input.multiContactManifold) return ManifoldAttempt::NotApplicable;
    const auto& config = *input.multiContactManifold;
    struct Candidate { std::size_t playerIndex{}; CertifiedCcdHit hit{}; };
    std::vector<Candidate> candidates;
    std::vector<ContactTimeCandidate> timeCandidates;
    candidates.reserve(result.players.size() + 1U);
    timeCandidates.reserve(result.players.size() + 1U);

    for (std::size_t i = 0; i < result.players.size(); ++i) {
        const auto& player = result.players[i];
        if (ignoredAtCurrentTime.contains(player.id) ||
            !shouldCollide(input.ballFilter, player.filter)) continue;
        const auto query = sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
            result.ball.center, result.ballBody.velocity, activeAcceleration,
            result.remainingSeconds, result.ball.radius, player.capsule,
            player.body.velocity, player.externalAcceleration);
        if (query.status == CcdQueryStatus::Uncertain) return ManifoldAttempt::Uncertain;
        if (query.status == CcdQueryStatus::InvalidInput)
            throw std::invalid_argument("certified capsule CCD rejected world-step input");
        if (query.status != CcdQueryStatus::Hit || !query.hit) continue;
        candidates.push_back({i, *query.hit});
        timeCandidates.push_back({ManifoldTargetKind::PlayerCapsule, player.id, 0U,
                                  query.hit->timeFraction});
    }

    if (input.staticPlane && !ignoredPlaneAtCurrentTime && !planeSupportActive) {
        const auto query = sweepAcceleratedSphereAgainstPlaneCertified(
            result.ball.center, result.ballBody.velocity, activeAcceleration,
            result.remainingSeconds, result.ball.radius, *input.staticPlane);
        if (query.status == CcdQueryStatus::Uncertain) return ManifoldAttempt::Uncertain;
        if (query.status == CcdQueryStatus::InvalidInput)
            throw std::invalid_argument("certified plane CCD rejected world-step input");
        if (query.status == CcdQueryStatus::Hit && query.hit)
            timeCandidates.push_back({ManifoldTargetKind::StaticPlane, 0U, 0U,
                                      query.hit->timeFraction});
    }

    if (timeCandidates.size() < 2U) return ManifoldAttempt::NotApplicable;
    const auto cluster = clusterEarliestContactTimes(timeCandidates, config.maxTemporalHullWidth);
    if (cluster.status == TimeClusterStatus::Uncertain ||
        cluster.status == TimeClusterStatus::InvalidInput) return ManifoldAttempt::Uncertain;
    if (cluster.status != TimeClusterStatus::Clustered ||
        cluster.candidateIndices.size() < 2U) return ManifoldAttempt::NotApplicable;
    if (processedContacts + cluster.candidateIndices.size() > input.maxContactIterations)
        return ManifoldAttempt::IterationLimit;

    std::vector<SharedGeometryCandidate> geometryCandidates;
    geometryCandidates.reserve(cluster.candidateIndices.size());
    for (const std::size_t candidateIndex : cluster.candidateIndices) {
        if (candidateIndex >= timeCandidates.size()) return ManifoldAttempt::Uncertain;
        const auto& timeCandidate = timeCandidates[candidateIndex];
        if (timeCandidate.targetKind != ManifoldTargetKind::PlayerCapsule)
            return ManifoldAttempt::Uncertain; // Mixed plane/player is out of phase-one scope.
        const auto found = std::find_if(candidates.begin(), candidates.end(),
            [&](const Candidate& value) {
                return result.players[value.playerIndex].id == timeCandidate.targetId;
            });
        if (found == candidates.end()) return ManifoldAttempt::Uncertain;
        const auto& player = result.players[found->playerIndex];
        geometryCandidates.push_back({ManifoldTargetKind::PlayerCapsule, player.id, 0U,
                                      player.capsule, player.body.velocity,
                                      found->hit.timeFraction, player.externalAcceleration});
    }

    const auto geometry = certifySharedContactGeometryManifold(
        result.ball.center, result.ballBody.velocity, activeAcceleration,
        result.remainingSeconds, result.ball.radius, geometryCandidates,
        config.maxTemporalHullWidth, config.geometryTolerances);
    if (geometry.status != SharedGeometryManifoldStatus::Certified ||
        geometry.contacts.size() != cluster.candidateIndices.size())
        return ManifoldAttempt::Uncertain;

    const double advance = result.remainingSeconds * geometry.sharedTimeFraction;
    const BallMotionState ballAtContact = integrateConstantAcceleration(
        {result.ball.center, result.ballBody.velocity}, activeAcceleration, advance);
    const CollisionBodyState impactBallBody{ballAtContact.velocity, result.ballBody.inverseMass};
    std::vector<NormalManifoldConstraint> constraints;
    std::vector<std::size_t> targetPlayerIndices;
    constraints.reserve(geometry.contacts.size());
    targetPlayerIndices.reserve(geometry.contacts.size());
    for (const auto& contact : geometry.contacts) {
        const auto player = std::find_if(result.players.begin(), result.players.end(),
            [&](const WorldPlayerBody& value) { return value.id == contact.targetId; });
        if (player == result.players.end()) return ManifoldAttempt::Uncertain;
        targetPlayerIndices.push_back(
            static_cast<std::size_t>(player - result.players.begin()));
        const Vec3 targetVelocityAtImpact{
            player->body.velocity.x + player->externalAcceleration.x * advance,
            player->body.velocity.y + player->externalAcceleration.y * advance,
            player->body.velocity.z + player->externalAcceleration.z * advance};
        constraints.push_back({ManifoldTargetKind::PlayerCapsule, contact.targetId,
            contact.featureId,
            {contact.geometry.representativeNormal, contact.geometry.representativePoint, 0.0},
            {targetVelocityAtImpact, player->body.inverseMass}});
    }
    const auto solved = solveNormalImpactManifold(
        impactBallBody, constraints, input.restitution,
        config.maxSolverIterations, config.solverResidualTolerance);
    if (solved.status != ManifoldSolveStatus::Converged ||
        solved.targetVelocities.size() != constraints.size() ||
        solved.accumulatedNormalImpulses.size() != constraints.size())
        return ManifoldAttempt::Uncertain;

    const numeric::Interval absoluteTime =
        numeric::Interval::point(result.elapsedSeconds) +
        numeric::Interval::point(result.remainingSeconds) * geometry.commonIntersection;
    if (!absoluteTime.isValid()) return ManifoldAttempt::Uncertain;

    const bool hasPositiveImpulse = std::any_of(
        solved.accumulatedNormalImpulses.begin(), solved.accumulatedNormalImpulses.end(),
        [](double impulse) { return impulse > 0.0; });
    if (advance == 0.0 && !hasPositiveImpulse) {
        // A zero-time resting/separating manifold must be suppressed, not re-emitted.
        for (const auto& contact : geometry.contacts)
            ignoredAtCurrentTime.insert(contact.targetId);
        return ManifoldAttempt::Committed;
    }
    // A positive zero-time impact is reclassified by accelerated CCD on the
    // next loop: separating contacts become NoHit, while possible reimpact
    // remains Uncertain. Do not suppress those targets for the whole interval.

    if (!ballAtContact.position.isFinite() || !solved.ballVelocity.isFinite())
        return ManifoldAttempt::Uncertain;
    std::vector<CapsuleCollider> capsulesAtContact;
    std::vector<Vec3> playerVelocitiesAtContact;
    capsulesAtContact.reserve(result.players.size());
    playerVelocitiesAtContact.reserve(result.players.size());
    for (const auto& player : result.players) {
        const Vec3 delta{
            player.body.velocity.x * advance +
                0.5 * player.externalAcceleration.x * advance * advance,
            player.body.velocity.y * advance +
                0.5 * player.externalAcceleration.y * advance * advance,
            player.body.velocity.z * advance +
                0.5 * player.externalAcceleration.z * advance * advance};
        const CapsuleCollider moved = translated(player.capsule, delta);
        const Vec3 velocity = addScaled(
            player.body.velocity, player.externalAcceleration, advance);
        if (!moved.segmentStart.isFinite() || !moved.segmentEnd.isFinite() ||
            !velocity.isFinite())
            return ManifoldAttempt::Uncertain;
        capsulesAtContact.push_back(moved);
        playerVelocitiesAtContact.push_back(velocity);
    }
    if (std::any_of(solved.targetVelocities.begin(), solved.targetVelocities.end(),
                    [](const Vec3& velocity) { return !velocity.isFinite(); }))
        return ManifoldAttempt::Uncertain;

    // Allocate event storage before mutating state so allocation failure cannot split the commit.
    result.events.reserve(result.events.size() + geometry.contacts.size());
    // Atomic commit: all geometry, target states, solver and storage gates have passed.
    result.ball.center = ballAtContact.position;
    result.ballBody.velocity = solved.ballVelocity;
    for (std::size_t i = 0; i < result.players.size(); ++i) {
        result.players[i].capsule = capsulesAtContact[i];
        result.players[i].body.velocity = playerVelocitiesAtContact[i];
    }
    result.elapsedSeconds += advance;
    result.remainingSeconds -= advance;
    for (std::size_t i = 0; i < geometry.contacts.size(); ++i) {
        const auto& contact = geometry.contacts[i];
        auto& player = result.players[targetPlayerIndices[i]];
        player.body.velocity = solved.targetVelocities[i];
        result.events.push_back({result.elapsedSeconds, input.ballId, player.id,
            {contact.geometry.representativeNormal, contact.geometry.representativePoint, 0.0},
            solved.accumulatedNormalImpulses[i], 0.0,
            WorldContactTarget::Player, absoluteTime});
    }
    processedContacts += geometry.contacts.size();
    if (advance > 0.0) {
        ignoredAtCurrentTime.clear();
        ignoredPlaneAtCurrentTime = false;
    }
    return ManifoldAttempt::Committed;
}

}  // namespace

WorldStepResult stepWorld(const WorldStepInput& input) {
    if (!std::isfinite(input.durationSeconds) || input.durationSeconds <= 0.0 ||
        !std::isfinite(input.restitution) || input.restitution < 0.0 || input.restitution > 1.0 ||
        !std::isfinite(input.frictionCoefficient) || input.frictionCoefficient < 0.0 ||
        input.maxContactIterations == 0U) {
        throw std::invalid_argument("world-step duration, coefficients and contact budget are invalid");
    }
    if (input.persistentPlayerSupport) {
        const auto& config = *input.persistentPlayerSupport;
        const auto& tolerance = config.geometryTolerances;
        if (!std::isfinite(config.maxSupportIntervalSeconds) ||
            config.maxSupportIntervalSeconds <= 0.0 ||
            !std::isfinite(config.maxRelativeNormalSpeed) ||
            config.maxRelativeNormalSpeed < 0.0 ||
            config.maxSolverIterations == 0U ||
            !std::isfinite(config.solverResidualTolerance) ||
            config.solverResidualTolerance <= 0.0 ||
            !std::isfinite(tolerance.pointDeviation) || tolerance.pointDeviation <= 0.0 ||
            !std::isfinite(tolerance.normalDeviation) || tolerance.normalDeviation <= 0.0 ||
            !std::isfinite(tolerance.maximumSignedSeparation) ||
                tolerance.maximumSignedSeparation <= 0.0 ||
            !std::isfinite(tolerance.minimumSeparation) || tolerance.minimumSeparation <= 0.0)
            throw std::invalid_argument("persistent player support configuration is invalid");
    }
    if (input.multiContactManifold) {
        const auto& config = *input.multiContactManifold;
        const auto& tolerance = config.geometryTolerances;
        if (!std::isfinite(config.maxTemporalHullWidth) || config.maxTemporalHullWidth <= 0.0 ||
            config.maxSolverIterations == 0U ||
            !std::isfinite(config.solverResidualTolerance) || config.solverResidualTolerance <= 0.0 ||
            !std::isfinite(tolerance.pointDeviation) || tolerance.pointDeviation <= 0.0 ||
            !std::isfinite(tolerance.normalDeviation) || tolerance.normalDeviation <= 0.0 ||
            !std::isfinite(tolerance.maximumSignedSeparation) ||
                tolerance.maximumSignedSeparation <= 0.0 ||
            !std::isfinite(tolerance.minimumSeparation) || tolerance.minimumSeparation <= 0.0)
            throw std::invalid_argument("multi-contact manifold configuration is invalid");
    }
    if (!input.ball.center.isFinite() || !std::isfinite(input.ball.radius) || input.ball.radius <= 0.0) {
        throw std::invalid_argument("world ball geometry is invalid");
    }
    validateBody(input.ballBody);
    if (!input.ballAcceleration.isFinite()) {
        throw std::invalid_argument("world ball acceleration must be finite");
    }
    const bool acceleratedBall = input.ballAcceleration.x != 0.0 ||
                                 input.ballAcceleration.y != 0.0 ||
                                 input.ballAcceleration.z != 0.0;
    const bool acceleratedPlayers = std::any_of(
        input.players.begin(), input.players.end(), [](const WorldPlayerBody& player) {
            return player.externalAcceleration.x != 0.0 ||
                   player.externalAcceleration.y != 0.0 ||
                   player.externalAcceleration.z != 0.0;
        });
    const bool acceleratedMotion = acceleratedBall || acceleratedPlayers;
    if (input.staticPlane) {
        (void)sweepSphereAgainstPlane(input.ball.center, input.ball.center,
                                      input.ball.radius, *input.staticPlane);
    }

    std::set<std::uint64_t> ids;
    for (const auto& player : input.players) {
        if (player.id == input.ballId || !ids.insert(player.id).second) {
            throw std::invalid_argument("world player identifiers must be unique");
        }
        if (!player.capsule.segmentStart.isFinite() || !player.capsule.segmentEnd.isFinite() ||
            !std::isfinite(player.capsule.radius) || player.capsule.radius <= 0.0) {
            throw std::invalid_argument("world player capsule geometry is invalid");
        }
        validateBody(player.body);
        if (!player.externalAcceleration.isFinite()) {
            throw std::invalid_argument("world player external acceleration must be finite");
        }
    }

    WorldStepResult result{};
    result.ball = input.ball;
    result.ballBody = input.ballBody;
    result.players = input.players;
    result.remainingSeconds = input.durationSeconds;
    std::set<std::uint64_t> ignoredAtCurrentTime;
    bool ignoredPlaneAtCurrentTime = false;
    std::size_t processedContacts = 0U;
    Vec3 activeAcceleration = input.ballAcceleration;
    bool planeSupportActive = false;

    if (acceleratedPlayers && !input.persistentPlayerSupport &&
        !input.multiContactManifold && input.players.size() != 1U) {
        result.status = WorldStepStatus::NumericalUncertainty;
        return result;
    }

    while (result.remainingSeconds > 0.0) {
        if ((acceleratedBall || acceleratedPlayers) && input.persistentPlayerSupport) {
            const auto supportAttempt = tryAcceleratedPersistentPlayerSupport(
                input, result, input.ballAcceleration, processedContacts);
            if (supportAttempt == PersistentSupportAttempt::Uncertain) {
                result.status = WorldStepStatus::NumericalUncertainty;
                return result;
            }
            if (supportAttempt == PersistentSupportAttempt::IterationLimit) {
                result.status = WorldStepStatus::ContactIterationLimitReached;
                return result;
            }
            if (supportAttempt == PersistentSupportAttempt::Committed) continue;
        }
        if (acceleratedBall && input.staticPlane && input.players.empty() &&
            !planeSupportActive) {
            const auto& plane = *input.staticPlane;
            const double clearance = plane.normal.x * result.ball.center.x +
                plane.normal.y * result.ball.center.y +
                plane.normal.z * result.ball.center.z - plane.offset - result.ball.radius;
            const double normalVelocity = plane.normal.x * result.ballBody.velocity.x +
                plane.normal.y * result.ballBody.velocity.y +
                plane.normal.z * result.ballBody.velocity.z;
            const double normalAcceleration = plane.normal.x * activeAcceleration.x +
                plane.normal.y * activeAcceleration.y + plane.normal.z * activeAcceleration.z;
            if (clearance == 0.0 && normalVelocity == 0.0 &&
                normalAcceleration < 0.0) {
                const ContactGeometry supportContact{
                    plane.normal,
                    {result.ball.center.x - plane.normal.x * result.ball.radius,
                     result.ball.center.y - plane.normal.y * result.ball.radius,
                     result.ball.center.z - plane.normal.z * result.ball.radius},
                    0.0};
                const auto support = solveStaticSupportAcceleration(
                    activeAcceleration, {supportContact},
                    input.maxContactIterations, 1e-10);
                if (support.status != ManifoldSolveStatus::Converged) {
                    result.status = WorldStepStatus::NumericalUncertainty;
                    return result;
                }
                activeAcceleration = support.acceleration;
                planeSupportActive = true;
            }
        }
        if (acceleratedMotion && input.multiContactManifold) {
            const auto attempt = tryAcceleratedPlayerManifold(
                input, result, activeAcceleration, planeSupportActive,
                ignoredAtCurrentTime, ignoredPlaneAtCurrentTime, processedContacts);
            if (attempt == ManifoldAttempt::Uncertain) {
                result.status = WorldStepStatus::NumericalUncertainty;
                return result;
            }
            if (attempt == ManifoldAttempt::IterationLimit) {
                result.status = WorldStepStatus::ContactIterationLimitReached;
                return result;
            }
            if (attempt == ManifoldAttempt::Committed) continue;
        }
        const BallMotionState integratedBall = integrateConstantAcceleration(
            {result.ball.center, result.ballBody.velocity},
            activeAcceleration, result.remainingSeconds
        );
        const Vec3 ballEnd = integratedBall.position;
        bool found = false;
        std::size_t selectedIndex = 0U;
        SweptBallPlayerContactResult selected{};
        double earliest = 2.0;
        numeric::Interval earliestInterval = numeric::Interval::invalid();
        bool selectedIsPlane = false;

        if (input.staticPlane && !ignoredPlaneAtCurrentTime && !planeSupportActive) {
            std::optional<SweptSphereHit> planeHit;
            numeric::Interval planeInterval = numeric::Interval::invalid();
            if (acceleratedBall) {
                const auto certified = sweepAcceleratedSphereAgainstPlaneCertified(
                    result.ball.center, result.ballBody.velocity, activeAcceleration,
                    result.remainingSeconds, result.ball.radius, *input.staticPlane);
                if (certified.status == CcdQueryStatus::Uncertain) {
                    result.status = WorldStepStatus::NumericalUncertainty;
                    return result;
                }
                if (certified.status == CcdQueryStatus::InvalidInput) {
                    throw std::invalid_argument("certified plane CCD rejected world-step input");
                }
                if (certified.status == CcdQueryStatus::Hit && certified.hit) {
                    planeInterval = certified.hit->timeFraction;
                    planeHit = SweptSphereHit{
                        certified.hit->representativeTimeFraction, certified.hit->contact};
                }
            } else {
                planeHit = sweepSphereAgainstPlane(
                    result.ball.center, ballEnd, result.ball.radius, *input.staticPlane);
            }
            if (planeHit) {
                found = true;
                earliest = planeHit->timeFraction;
                if (acceleratedMotion && !acceleratedBall)
                    planeInterval = numeric::Interval::point(planeHit->timeFraction);
                earliestInterval = planeInterval;
                selectedIsPlane = true;
                selected.hit = planeHit;
                const double contactAdvance =
                    result.remainingSeconds * planeHit->timeFraction;
                const BallMotionState impactState = integrateConstantAcceleration(
                    {result.ball.center, result.ballBody.velocity},
                    activeAcceleration, contactAdvance
                );
                const CollisionBodyState impactBallBody{
                    impactState.velocity, result.ballBody.inverseMass
                };
                const CollisionBodyState staticPlaneBody{{}, 0.0};
                selected.normalResponse = resolveNormalImpulse(
                    impactBallBody, staticPlaneBody, planeHit->contact, input.restitution
                );
                const CollisionBodyState postNormalBall{
                    selected.normalResponse.firstVelocity, result.ballBody.inverseMass
                };
                selected.frictionResponse = resolveFrictionImpulse(
                    postNormalBall, staticPlaneBody, planeHit->contact,
                    selected.normalResponse.impulseMagnitude, input.frictionCoefficient
                );
                selected.ballVelocity = selected.frictionResponse.applied
                    ? selected.frictionResponse.firstVelocity
                    : selected.normalResponse.firstVelocity;
                selected.playerVelocity = {};
            }
        }

        for (std::size_t i = 0; i < result.players.size(); ++i) {
            const auto& player = result.players[i];
            if (ignoredAtCurrentTime.contains(player.id) ||
                !shouldCollide(input.ballFilter, player.filter)) {
                continue;
            }
            const Vec3 playerDisplacement{
                player.body.velocity.x * result.remainingSeconds +
                    0.5 * player.externalAcceleration.x * result.remainingSeconds * result.remainingSeconds,
                player.body.velocity.y * result.remainingSeconds +
                    0.5 * player.externalAcceleration.y * result.remainingSeconds * result.remainingSeconds,
                player.body.velocity.z * result.remainingSeconds +
                    0.5 * player.externalAcceleration.z * result.remainingSeconds * result.remainingSeconds
            };
            SweptBallPlayerContactResult candidate{};
            numeric::Interval candidateInterval = numeric::Interval::invalid();
            if (acceleratedMotion) {
                const auto certified = sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified(
                    result.ball.center, result.ballBody.velocity, activeAcceleration,
                    result.remainingSeconds, result.ball.radius, player.capsule,
                    player.body.velocity, player.externalAcceleration);
                if (certified.status == CcdQueryStatus::Uncertain) {
                    result.status = WorldStepStatus::NumericalUncertainty;
                    return result;
                }
                if (certified.status == CcdQueryStatus::InvalidInput) {
                    throw std::invalid_argument("certified capsule CCD rejected world-step input");
                }
                if (certified.status == CcdQueryStatus::Hit && certified.hit) {
                    candidateInterval = certified.hit->timeFraction;
                    candidate.hit = SweptSphereHit{
                        certified.hit->representativeTimeFraction, certified.hit->contact};
                }
                if (candidate.hit) {
                    const double contactAdvance =
                        result.remainingSeconds * candidate.hit->timeFraction;
                    const BallMotionState impactState = integrateConstantAcceleration(
                        {result.ball.center, result.ballBody.velocity},
                        activeAcceleration, contactAdvance
                    );
                    const Vec3 targetVelocityAtImpact{
                        player.body.velocity.x + player.externalAcceleration.x * contactAdvance,
                        player.body.velocity.y + player.externalAcceleration.y * contactAdvance,
                        player.body.velocity.z + player.externalAcceleration.z * contactAdvance
                    };
                    const CollisionBodyState impactBallBody{
                        impactState.velocity, result.ballBody.inverseMass
                    };
                    const CollisionBodyState impactPlayerBody{
                        targetVelocityAtImpact, player.body.inverseMass
                    };
                    candidate.normalResponse = resolveNormalImpulse(
                        impactBallBody, impactPlayerBody, candidate.hit->contact, input.restitution
                    );
                    const CollisionBodyState postNormalBall{
                        candidate.normalResponse.firstVelocity, impactBallBody.inverseMass
                    };
                    const CollisionBodyState postNormalPlayer{
                        candidate.normalResponse.secondVelocity, impactPlayerBody.inverseMass
                    };
                    candidate.frictionResponse = resolveFrictionImpulse(
                        postNormalBall, postNormalPlayer, candidate.hit->contact,
                        candidate.normalResponse.impulseMagnitude, input.frictionCoefficient
                    );
                    candidate.ballVelocity = candidate.frictionResponse.applied
                        ? candidate.frictionResponse.firstVelocity
                        : candidate.normalResponse.firstVelocity;
                    candidate.playerVelocity = candidate.frictionResponse.applied
                        ? candidate.frictionResponse.secondVelocity
                        : candidate.normalResponse.secondVelocity;
                    if (!candidate.normalResponse.applied &&
                        !candidate.frictionResponse.applied) {
                        const Vec3 relativeAcceleration{
                            activeAcceleration.x - player.externalAcceleration.x,
                            activeAcceleration.y - player.externalAcceleration.y,
                            activeAcceleration.z - player.externalAcceleration.z
                        };
                        const double inwardAcceleration =
                            relativeAcceleration.x * candidate.hit->contact.normal.x +
                            relativeAcceleration.y * candidate.hit->contact.normal.y +
                            relativeAcceleration.z * candidate.hit->contact.normal.z;
                        if (inwardAcceleration < 0.0) {
                            result.status = WorldStepStatus::NumericalUncertainty;
                            return result;
                        }
                    }
                }
            } else {
                candidate = resolveSweptBallPlayerContact(
                    result.ball.center, ballEnd, result.ball.radius, player.capsule,
                    playerDisplacement, result.ballBody, player.body,
                    input.restitution, input.frictionCoefficient
                );
            }
            if (!candidate.hit) {
                continue;
            }
            const double time = candidate.hit->timeFraction;
            bool candidateIsEarlier = !found;
            if (found && acceleratedMotion) {
                if (!candidateInterval.isValid() || !earliestInterval.isValid()) {
                    result.status = WorldStepStatus::NumericalUncertainty;
                    return result;
                }
                if (candidateInterval.upper() < earliestInterval.lower()) {
                    candidateIsEarlier = true;
                } else if (earliestInterval.upper() < candidateInterval.lower()) {
                    candidateIsEarlier = false;
                } else {
                    result.status = WorldStepStatus::NumericalUncertainty;
                    return result;
                }
            } else if (found) {
                candidateIsEarlier = time < earliest ||
                    (time == earliest && !selectedIsPlane &&
                     player.id < result.players[selectedIndex].id);
            }
            if (candidateIsEarlier) {
                found = true;
                earliest = time;
                if (acceleratedMotion) earliestInterval = candidateInterval;
                selectedIndex = i;
                selected = candidate;
                selectedIsPlane = false;
            }
        }

        if (!found) {
            if (!ballEnd.isFinite() || !integratedBall.velocity.isFinite()) {
                result.status = WorldStepStatus::NumericalUncertainty;
                return result;
            }
            std::vector<CapsuleCollider> capsulesAtEnd;
            std::vector<Vec3> playerVelocitiesAtEnd;
            capsulesAtEnd.reserve(result.players.size());
            playerVelocitiesAtEnd.reserve(result.players.size());
            for (const auto& player : result.players) {
                const double dt = result.remainingSeconds;
                const Vec3 delta{
                    player.body.velocity.x * dt + 0.5 * player.externalAcceleration.x * dt * dt,
                    player.body.velocity.y * dt + 0.5 * player.externalAcceleration.y * dt * dt,
                    player.body.velocity.z * dt + 0.5 * player.externalAcceleration.z * dt * dt};
                const CapsuleCollider moved = translated(player.capsule, delta);
                const Vec3 velocity = addScaled(
                    player.body.velocity, player.externalAcceleration, dt);
                if (!moved.segmentStart.isFinite() || !moved.segmentEnd.isFinite() ||
                    !velocity.isFinite()) {
                    result.status = WorldStepStatus::NumericalUncertainty;
                    return result;
                }
                capsulesAtEnd.push_back(moved);
                playerVelocitiesAtEnd.push_back(velocity);
            }
            // Commit free flight only after every body's end state is finite.
            result.ball.center = ballEnd;
            result.ballBody.velocity = integratedBall.velocity;
            for (std::size_t i = 0; i < result.players.size(); ++i) {
                result.players[i].capsule = capsulesAtEnd[i];
                result.players[i].body.velocity = playerVelocitiesAtEnd[i];
            }
            result.elapsedSeconds += result.remainingSeconds;
            result.remainingSeconds = 0.0;
            break;
        }

        if (earliest == 0.0 && !selected.normalResponse.applied &&
            !selected.frictionResponse.applied) {
            if (acceleratedBall) {
                result.status = WorldStepStatus::NumericalUncertainty;
                return result;
            }
            if (selectedIsPlane) {
                ignoredPlaneAtCurrentTime = true;
            } else {
                ignoredAtCurrentTime.insert(result.players[selectedIndex].id);
            }
            continue;
        }
        if (processedContacts >= input.maxContactIterations) {
            result.status = WorldStepStatus::ContactIterationLimitReached;
            break;
        }

        std::optional<numeric::Interval> eventTimeBracket;
        if (acceleratedMotion) {
            const auto absoluteTime = numeric::Interval::point(result.elapsedSeconds) +
                numeric::Interval::point(result.remainingSeconds) * earliestInterval;
            if (!absoluteTime.isValid()) {
                result.status = WorldStepStatus::NumericalUncertainty;
                return result;
            }
            eventTimeBracket = absoluteTime;
        }
        const double advance = result.remainingSeconds * earliest;
        const BallMotionState ballAtContact = integrateConstantAcceleration(
            {result.ball.center, result.ballBody.velocity},
            activeAcceleration, advance
        );
        if (!ballAtContact.position.isFinite() || !ballAtContact.velocity.isFinite() ||
            !selected.ballVelocity.isFinite() ||
            !std::isfinite(selected.normalResponse.impulseMagnitude) ||
            !std::isfinite(selected.frictionResponse.impulseMagnitude)) {
            result.status = WorldStepStatus::NumericalUncertainty;
            return result;
        }
        const double contactTime = result.elapsedSeconds + advance;
        if (!std::isfinite(contactTime) || !selected.hit->contact.normal.isFinite() ||
            !selected.hit->contact.point.isFinite()) {
            result.status = WorldStepStatus::NumericalUncertainty;
            return result;
        }

        std::vector<CapsuleCollider> capsulesAtContact;
        std::vector<Vec3> playerVelocitiesAtContact;
        capsulesAtContact.reserve(result.players.size());
        playerVelocitiesAtContact.reserve(result.players.size());
        for (const auto& player : result.players) {
            const Vec3 delta{
                player.body.velocity.x * advance +
                    0.5 * player.externalAcceleration.x * advance * advance,
                player.body.velocity.y * advance +
                    0.5 * player.externalAcceleration.y * advance * advance,
                player.body.velocity.z * advance +
                    0.5 * player.externalAcceleration.z * advance * advance};
            const CapsuleCollider moved = translated(player.capsule, delta);
            const Vec3 velocity = addScaled(
                player.body.velocity, player.externalAcceleration, advance);
            if (!moved.segmentStart.isFinite() || !moved.segmentEnd.isFinite() ||
                !velocity.isFinite()) {
                result.status = WorldStepStatus::NumericalUncertainty;
                return result;
            }
            capsulesAtContact.push_back(moved);
            playerVelocitiesAtContact.push_back(velocity);
        }
        if (!selectedIsPlane && !selected.playerVelocity.isFinite()) {
            result.status = WorldStepStatus::NumericalUncertainty;
            return result;
        }

        const auto& hit = *selected.hit;
        const WorldContactEvent event{
            contactTime, input.ballId,
            selectedIsPlane ? 0U : result.players[selectedIndex].id,
            hit.contact, selected.normalResponse.impulseMagnitude,
            selected.frictionResponse.impulseMagnitude,
            selectedIsPlane ? WorldContactTarget::StaticPlane : WorldContactTarget::Player,
            eventTimeBracket};
        // Reserve event storage before mutating any world state.
        result.events.reserve(result.events.size() + 1U);

        // Atomic commit: every body's contact-time pose/velocity and event are ready.
        result.ball.center = ballAtContact.position;
        result.ballBody.velocity = selected.ballVelocity;
        for (std::size_t i = 0; i < result.players.size(); ++i) {
            result.players[i].capsule = capsulesAtContact[i];
            result.players[i].body.velocity = playerVelocitiesAtContact[i];
        }
        if (!selectedIsPlane)
            result.players[selectedIndex].body.velocity = selected.playerVelocity;
        result.elapsedSeconds += advance;
        result.remainingSeconds -= advance;
        result.events.push_back(event);
        ++processedContacts;

        if (earliest > 0.0) {
            ignoredAtCurrentTime.clear();
            ignoredPlaneAtCurrentTime = false;
        }
    }

    return result;
}

}  // namespace footballsim
