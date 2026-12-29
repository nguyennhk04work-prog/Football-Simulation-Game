#include "FootballSimCore/ContactManifold.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <tuple>

namespace footballsim {
namespace {

[[nodiscard]] double dot(const Vec3& a, const Vec3& b) noexcept {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

[[nodiscard]] Vec3 subtract(const Vec3& a, const Vec3& b) noexcept {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

[[nodiscard]] Vec3 addScaled(const Vec3& value, const Vec3& direction,
                             double scale) noexcept {
    return {value.x + direction.x * scale,
            value.y + direction.y * scale,
            value.z + direction.z * scale};
}

[[nodiscard]] bool validTargetKind(ManifoldTargetKind kind) noexcept {
    return kind == ManifoldTargetKind::StaticPlane ||
           kind == ManifoldTargetKind::PlayerCapsule;
}

[[nodiscard]] bool validContact(const ContactGeometry& contact) noexcept {
    if (!contact.normal.isFinite() || !contact.point.isFinite() ||
        !std::isfinite(contact.penetration) || contact.penetration < 0.0) return false;
    const double length = contact.normal.length();
    return std::isfinite(length) && std::abs(length - 1.0) <= 1e-6;
}

[[nodiscard]] bool validBody(const CollisionBodyState& body) noexcept {
    return body.velocity.isFinite() && std::isfinite(body.inverseMass) &&
           body.inverseMass >= 0.0;
}

}  // namespace

NormalManifoldSolveResult solveNormalImpactManifold(
    const CollisionBodyState& ball,
    const std::vector<NormalManifoldConstraint>& constraints,
    double restitution,
    std::size_t maxIterations,
    double residualTolerance
) {
    NormalManifoldSolveResult result{};
    result.ballVelocity = ball.velocity;
    if (!validBody(ball) || !std::isfinite(restitution) || restitution < 0.0 ||
        restitution > 1.0 || maxIterations == 0U ||
        !std::isfinite(residualTolerance) || residualTolerance <= 0.0) {
        result.status = ManifoldSolveStatus::InvalidInput;
        return result;
    }
    if (constraints.empty()) {
        result.status = ManifoldSolveStatus::Converged;
        return result;
    }

    std::vector<std::size_t> order(constraints.size());
    std::iota(order.begin(), order.end(), 0U);
    for (const auto& constraint : constraints) {
        if (!validTargetKind(constraint.targetKind) ||
            !validContact(constraint.contact) || !validBody(constraint.targetBody)) {
            result.status = ManifoldSolveStatus::InvalidInput;
            return result;
        }
    }
    std::sort(order.begin(), order.end(), [&](std::size_t lhs, std::size_t rhs) {
        const auto& a = constraints[lhs];
        const auto& b = constraints[rhs];
        return std::tie(a.targetKind, a.targetId, a.featureId) <
               std::tie(b.targetKind, b.targetId, b.featureId);
    });
    for (std::size_t position = 1U; position < order.size(); ++position) {
        const auto& previous = constraints[order[position - 1U]];
        const auto& current = constraints[order[position]];
        if (std::tie(previous.targetKind, previous.targetId, previous.featureId) ==
            std::tie(current.targetKind, current.targetId, current.featureId)) {
            result.status = ManifoldSolveStatus::InvalidInput;
            return result;
        }
    }

    struct TargetState {
        ManifoldTargetKind kind{};
        std::uint64_t id{};
        Vec3 initialVelocity{};
        Vec3 velocity{};
        double inverseMass{};
    };
    std::vector<TargetState> targetStates;
    std::vector<std::size_t> targetGroupByConstraint(constraints.size(), 0U);
    result.accumulatedNormalImpulses.assign(constraints.size(), 0.0);
    std::vector<double> restitutionTargets(constraints.size(), 0.0);
    std::vector<double> effectiveMasses(constraints.size(), 0.0);
    bool hasEffectiveMass = false;

    for (const std::size_t index : order) {
        const auto& constraint = constraints[index];
        const bool sameTargetAsPrevious = !targetStates.empty() &&
            targetStates.back().kind == constraint.targetKind &&
            targetStates.back().id == constraint.targetId;
        if (sameTargetAsPrevious) {
            const auto& existing = targetStates.back();
            if (existing.inverseMass != constraint.targetBody.inverseMass ||
                existing.initialVelocity.x != constraint.targetBody.velocity.x ||
                existing.initialVelocity.y != constraint.targetBody.velocity.y ||
                existing.initialVelocity.z != constraint.targetBody.velocity.z) {
                result.status = ManifoldSolveStatus::InvalidInput;
                return result;
            }
            targetGroupByConstraint[index] = targetStates.size() - 1U;
        } else {
            targetGroupByConstraint[index] = targetStates.size();
            targetStates.push_back({constraint.targetKind, constraint.targetId,
                                    constraint.targetBody.velocity,
                                    constraint.targetBody.velocity,
                                    constraint.targetBody.inverseMass});
        }
        const double inverseMassSum =
            ball.inverseMass + targetStates[targetGroupByConstraint[index]].inverseMass;
        effectiveMasses[index] = inverseMassSum;
        if (inverseMassSum > 0.0) hasEffectiveMass = true;
        const double initialNormalSpeed =
            dot(subtract(ball.velocity, constraint.targetBody.velocity), constraint.contact.normal);
        restitutionTargets[index] = initialNormalSpeed < 0.0
            ? -restitution * initialNormalSpeed : 0.0;
    }
    const auto syncTargetVelocities = [&]() {
        result.targetVelocities.resize(constraints.size());
        for (std::size_t i = 0; i < constraints.size(); ++i) {
            result.targetVelocities[i] = targetStates[targetGroupByConstraint[i]].velocity;
        }
    };
    syncTargetVelocities();
    if (!hasEffectiveMass) {
        result.status = ManifoldSolveStatus::NoEffectiveMass;
        return result;
    }

    for (std::size_t iteration = 0; iteration < maxIterations; ++iteration) {
        for (const std::size_t index : order) {
            const auto& constraint = constraints[index];
            const std::size_t targetGroup = targetGroupByConstraint[index];
            auto& targetState = targetStates[targetGroup];
            const double effectiveMass = effectiveMasses[index];
            if (effectiveMass <= 0.0) continue;
            const double normalSpeed =
                dot(subtract(result.ballVelocity, targetState.velocity),
                    constraint.contact.normal);
            const double delta = (restitutionTargets[index] - normalSpeed) / effectiveMass;
            const double oldImpulse = result.accumulatedNormalImpulses[index];
            const double newImpulse = std::max(0.0, oldImpulse + delta);
            const double appliedDelta = newImpulse - oldImpulse;
            result.accumulatedNormalImpulses[index] = newImpulse;
            result.ballVelocity = addScaled(
                result.ballVelocity, constraint.contact.normal,
                appliedDelta * ball.inverseMass);
            targetState.velocity = addScaled(
                targetState.velocity, constraint.contact.normal,
                -appliedDelta * targetState.inverseMass);
            if (!result.ballVelocity.isFinite() ||
                !targetState.velocity.isFinite() ||
                !std::isfinite(newImpulse)) {
                syncTargetVelocities();
                result.status = ManifoldSolveStatus::NumericalFailure;
                return result;
            }
        }

        result.maxConstraintResidual = 0.0;
        for (const std::size_t index : order) {
            const auto& constraint = constraints[index];
            const Vec3& targetVelocity = targetStates[targetGroupByConstraint[index]].velocity;
            const double normalSpeed =
                dot(subtract(result.ballVelocity, targetVelocity), constraint.contact.normal);
            const double impulse = result.accumulatedNormalImpulses[index];
            const double complementarityResidual = impulse > 0.0
                ? std::abs(normalSpeed - restitutionTargets[index])
                : std::max(0.0, restitutionTargets[index] - normalSpeed);
            result.maxConstraintResidual = std::max(
                result.maxConstraintResidual, complementarityResidual);
        }
        syncTargetVelocities();
        result.iterations = iteration + 1U;
        if (result.maxConstraintResidual <= residualTolerance) {
            result.status = ManifoldSolveStatus::Converged;
            return result;
        }
    }
    result.status = ManifoldSolveStatus::IterationLimit;
    return result;
}


SharedEventTimeSelection selectSharedContactEventTime(
    const numeric::Interval& commonIntersection
) noexcept {
    if (!commonIntersection.isValid() ||
        commonIntersection.lower() < 0.0 ||
        commonIntersection.upper() > 1.0) {
        return {SharedEventTimeStatus::InvalidInput, 0.0};
    }
    const double selected = commonIntersection.midpoint();
    if (!std::isfinite(selected) ||
        !commonIntersection.contains(selected)) {
        return {SharedEventTimeStatus::Uncertain, 0.0};
    }
    return {SharedEventTimeStatus::Selected, selected};
}


SharedGeometryManifoldResult certifySharedContactGeometryManifold(
    const Vec3& sphereStartCenter,
    const Vec3& sphereInitialVelocity,
    const Vec3& sphereAcceleration,
    double durationSeconds,
    double sphereRadius,
    const std::vector<SharedGeometryCandidate>& candidates,
    double maxTemporalHullWidth,
    const CertifiedContactGeometryTolerances& tolerances
) {
    SharedGeometryManifoldResult result{};
    if (!sphereStartCenter.isFinite() || !sphereInitialVelocity.isFinite() ||
        !sphereAcceleration.isFinite() || !std::isfinite(durationSeconds) ||
        durationSeconds < 0.0 || !std::isfinite(sphereRadius) ||
        sphereRadius <= 0.0 || !std::isfinite(maxTemporalHullWidth) ||
        maxTemporalHullWidth <= 0.0) {
        result.status = SharedGeometryManifoldStatus::InvalidInput;
        return result;
    }
    if (candidates.empty()) {
        result.status = SharedGeometryManifoldStatus::NoContacts;
        return result;
    }

    std::vector<ContactTimeCandidate> timeCandidates;
    timeCandidates.reserve(candidates.size());
    for (const auto& candidate : candidates) {
        // This coordinator certifies sphere-versus-capsule geometry only.
        // Static-plane candidates require a distinct geometry query and must fail closed.
        if (candidate.targetKind != ManifoldTargetKind::PlayerCapsule) {
            result.status = SharedGeometryManifoldStatus::InvalidInput;
            return result;
        }
        if (!candidate.capsuleAtStart.segmentStart.isFinite() ||
            !candidate.capsuleAtStart.segmentEnd.isFinite() ||
            !std::isfinite(candidate.capsuleAtStart.radius) ||
            candidate.capsuleAtStart.radius <= 0.0 ||
            !candidate.capsuleVelocity.isFinite() ||
            !candidate.capsuleAcceleration.isFinite()) {
            result.status = SharedGeometryManifoldStatus::InvalidInput;
            return result;
        }
        timeCandidates.push_back({candidate.targetKind, candidate.targetId,
                                  candidate.featureId, candidate.timeFraction});
    }

    const ContactTimeCluster cluster =
        clusterEarliestContactTimes(timeCandidates, maxTemporalHullWidth);
    if (cluster.status == TimeClusterStatus::NoContacts) {
        result.status = SharedGeometryManifoldStatus::NoContacts;
        return result;
    }
    if (cluster.status == TimeClusterStatus::InvalidInput) {
        result.status = SharedGeometryManifoldStatus::InvalidInput;
        return result;
    }
    if (cluster.status != TimeClusterStatus::Clustered) {
        result.status = SharedGeometryManifoldStatus::Uncertain;
        return result;
    }

    const SharedEventTimeSelection selection =
        selectSharedContactEventTime(cluster.commonIntersection);
    if (selection.status != SharedEventTimeStatus::Selected) {
        result.status = selection.status == SharedEventTimeStatus::InvalidInput
            ? SharedGeometryManifoldStatus::InvalidInput
            : SharedGeometryManifoldStatus::Uncertain;
        return result;
    }

    const numeric::Interval sharedTime = numeric::Interval::point(selection.timeFraction);
    if (!sharedTime.isValid() ||
        !cluster.commonIntersection.contains(selection.timeFraction)) {
        result.status = SharedGeometryManifoldStatus::Uncertain;
        return result;
    }

    result.contacts.reserve(cluster.candidateIndices.size());
    for (const std::size_t index : cluster.candidateIndices) {
        const auto& candidate = candidates[index];
        const auto geometry = encloseSphereCapsuleContactGeometry(
            sphereStartCenter, sphereInitialVelocity, sphereAcceleration,
            durationSeconds, sphereRadius, candidate.capsuleAtStart,
            candidate.capsuleVelocity, sharedTime, tolerances,
            candidate.capsuleAcceleration);
        if (geometry.status != CertifiedGeometryStatus::Certified) {
            result.contacts.clear();
            result.status = geometry.status == CertifiedGeometryStatus::InvalidInput
                ? SharedGeometryManifoldStatus::InvalidInput
                : SharedGeometryManifoldStatus::Uncertain;
            return result;
        }
        result.contacts.push_back({candidate.targetKind, candidate.targetId,
                                   candidate.featureId, geometry});
    }

    result.sharedTimeFraction = selection.timeFraction;
    result.commonIntersection = cluster.commonIntersection;
    result.temporalHull = cluster.temporalHull;
    result.status = SharedGeometryManifoldStatus::Certified;
    return result;
}

ContactTimeCluster clusterEarliestContactTimes(
    const std::vector<ContactTimeCandidate>& candidates,
    double maxHullWidth
) {
    ContactTimeCluster result{};
    if (!std::isfinite(maxHullWidth) || maxHullWidth <= 0.0) {
        result.status = TimeClusterStatus::InvalidInput;
        return result;
    }
    if (candidates.empty()) {
        result.status = TimeClusterStatus::NoContacts;
        return result;
    }
    for (const auto& candidate : candidates) {
        if (!validTargetKind(candidate.targetKind)) {
            result.status = TimeClusterStatus::InvalidInput;
            return result;
        }
        if (!candidate.timeFraction.isValid() ||
            candidate.timeFraction.lower() < 0.0 ||
            candidate.timeFraction.upper() > 1.0) {
            result.status = TimeClusterStatus::Uncertain;
            return result;
        }
    }

    std::vector<std::size_t> order(candidates.size());
    std::iota(order.begin(), order.end(), 0U);
    std::sort(order.begin(), order.end(), [&](std::size_t lhs, std::size_t rhs) {
        const auto& a = candidates[lhs];
        const auto& b = candidates[rhs];
        if (a.timeFraction.lower() != b.timeFraction.lower())
            return a.timeFraction.lower() < b.timeFraction.lower();
        if (a.timeFraction.upper() != b.timeFraction.upper())
            return a.timeFraction.upper() < b.timeFraction.upper();
        return std::tie(a.targetKind, a.targetId, a.featureId) <
               std::tie(b.targetKind, b.targetId, b.featureId);
    });
    for (std::size_t position = 1U; position < order.size(); ++position) {
        const auto& previous = candidates[order[position - 1U]];
        const auto& current = candidates[order[position]];
        if (std::tie(previous.targetKind, previous.targetId, previous.featureId) ==
            std::tie(current.targetKind, current.targetId, current.featureId)) {
            result.status = TimeClusterStatus::InvalidInput;
            return result;
        }
    }

    const auto& first = candidates[order.front()].timeFraction;
    double commonLower = first.lower();
    double commonUpper = first.upper();
    double hullLower = first.lower();
    double hullUpper = first.upper();
    result.candidateIndices.push_back(order.front());

    for (std::size_t position = 1U; position < order.size(); ++position) {
        const std::size_t index = order[position];
        const auto& interval = candidates[index].timeFraction;
        if (interval.lower() > hullUpper) break;

        const double nextCommonLower = std::max(commonLower, interval.lower());
        const double nextCommonUpper = std::min(commonUpper, interval.upper());
        if (nextCommonLower > nextCommonUpper) {
            result.status = TimeClusterStatus::Uncertain;
            result.candidateIndices.clear();
            return result;
        }
        const double nextHullLower = std::min(hullLower, interval.lower());
        const double nextHullUpper = std::max(hullUpper, interval.upper());
        if (nextHullUpper - nextHullLower > maxHullWidth) {
            result.status = TimeClusterStatus::Uncertain;
            result.candidateIndices.clear();
            return result;
        }
        commonLower = nextCommonLower;
        commonUpper = nextCommonUpper;
        hullLower = nextHullLower;
        hullUpper = nextHullUpper;
        result.candidateIndices.push_back(index);
    }

    std::sort(result.candidateIndices.begin(), result.candidateIndices.end(),
        [&](std::size_t lhs, std::size_t rhs) {
            const auto& a = candidates[lhs];
            const auto& b = candidates[rhs];
            return std::tie(a.targetKind, a.targetId, a.featureId) <
                   std::tie(b.targetKind, b.targetId, b.featureId);
        });
    result.commonIntersection = numeric::Interval::bounds(commonLower, commonUpper);
    result.temporalHull = numeric::Interval::bounds(hullLower, hullUpper);
    if (!result.commonIntersection.isValid() || !result.temporalHull.isValid()) {
        result.status = TimeClusterStatus::Uncertain;
        result.candidateIndices.clear();
        return result;
    }
    result.status = TimeClusterStatus::Clustered;
    return result;
}

SupportAccelerationResult solveStaticSupportAcceleration(
    const Vec3& requestedAcceleration,
    const std::vector<ContactGeometry>& activeContacts,
    std::size_t maxIterations,
    double residualTolerance
) {
    SupportAccelerationResult result{};
    result.acceleration = requestedAcceleration;
    if (!requestedAcceleration.isFinite() || maxIterations == 0U ||
        !std::isfinite(residualTolerance) || residualTolerance <= 0.0) {
        result.status = ManifoldSolveStatus::InvalidInput;
        return result;
    }
    for (const auto& contact : activeContacts) {
        if (!validContact(contact)) {
            result.status = ManifoldSolveStatus::InvalidInput;
            return result;
        }
    }
    if (activeContacts.empty()) {
        result.status = ManifoldSolveStatus::Converged;
        return result;
    }

    std::vector<std::size_t> order(activeContacts.size());
    std::iota(order.begin(), order.end(), 0U);
    std::sort(order.begin(), order.end(), [&](std::size_t lhs, std::size_t rhs) {
        const auto& a = activeContacts[lhs].normal;
        const auto& b = activeContacts[rhs].normal;
        return std::tie(a.x, a.y, a.z) < std::tie(b.x, b.y, b.z);
    });
    std::vector<double> multipliers(activeContacts.size(), 0.0);

    for (std::size_t iteration = 0; iteration < maxIterations; ++iteration) {
        for (const std::size_t index : order) {
            const Vec3& normal = activeContacts[index].normal;
            const double delta = -dot(result.acceleration, normal);
            const double next = std::max(0.0, multipliers[index] + delta);
            const double appliedDelta = next - multipliers[index];
            multipliers[index] = next;
            result.acceleration = addScaled(result.acceleration, normal, appliedDelta);
            if (!result.acceleration.isFinite() || !std::isfinite(next)) {
                result.status = ManifoldSolveStatus::NumericalFailure;
                return result;
            }
        }
        result.maxConstraintResidual = 0.0;
        for (const std::size_t index : order) {
            result.maxConstraintResidual = std::max(
                result.maxConstraintResidual,
                std::max(0.0, -dot(result.acceleration,
                                  activeContacts[index].normal)));
        }
        result.iterations = iteration + 1U;
        if (result.maxConstraintResidual <= residualTolerance) {
            result.status = ManifoldSolveStatus::Converged;
            return result;
        }
    }
    result.status = ManifoldSolveStatus::IterationLimit;
    return result;
}


CoupledSupportAccelerationResult solveCoupledSupportAcceleration(
    const CollisionBodyState& ball,
    const Vec3& ballExternalAcceleration,
    const std::vector<CoupledSupportConstraint>& constraints,
    std::size_t maxIterations,
    double residualTolerance
) {
    CoupledSupportAccelerationResult result{};
    result.ballAcceleration = ballExternalAcceleration;
    if (!validBody(ball) || !ballExternalAcceleration.isFinite() ||
        maxIterations == 0U || !std::isfinite(residualTolerance) ||
        residualTolerance <= 0.0) {
        result.status = ManifoldSolveStatus::InvalidInput;
        return result;
    }
    if (constraints.empty()) {
        result.status = ManifoldSolveStatus::Converged;
        return result;
    }

    struct TargetState {
        ManifoldTargetKind kind{};
        std::uint64_t id{};
        double inverseMass{};
        Vec3 initialVelocity{};
        Vec3 externalAcceleration{};
        Vec3 acceleration{};
    };
    std::vector<std::size_t> order(constraints.size());
    std::iota(order.begin(), order.end(), 0U);
    for (std::size_t i = 0; i < constraints.size(); ++i) {
        const auto& constraint = constraints[i];
        if (!validTargetKind(constraint.targetKind) ||
            !validContact(constraint.contact) || !validBody(constraint.targetBody) ||
            !constraint.targetExternalAcceleration.isFinite()) {
            result.status = ManifoldSolveStatus::InvalidInput;
            return result;
        }
        order[i] = i;
    }
    std::sort(order.begin(), order.end(), [&](std::size_t lhs, std::size_t rhs) {
        const auto& a = constraints[lhs];
        const auto& b = constraints[rhs];
        return std::tie(a.targetKind, a.targetId, a.featureId) <
               std::tie(b.targetKind, b.targetId, b.featureId);
    });
    for (std::size_t position = 1U; position < order.size(); ++position) {
        const auto& previous = constraints[order[position - 1U]];
        const auto& current = constraints[order[position]];
        if (std::tie(previous.targetKind, previous.targetId, previous.featureId) ==
            std::tie(current.targetKind, current.targetId, current.featureId)) {
            result.status = ManifoldSolveStatus::InvalidInput;
            return result;
        }
    }

    std::vector<TargetState> targets;
    std::vector<std::size_t> targetGroup(constraints.size(), 0U);
    std::vector<double> effectiveInverseMass(constraints.size(), 0.0);
    result.accumulatedSupportMultipliers.assign(constraints.size(), 0.0);
    for (const std::size_t index : order) {
        const auto& constraint = constraints[index];
        const bool sameTarget = !targets.empty() &&
            targets.back().kind == constraint.targetKind &&
            targets.back().id == constraint.targetId;
        if (sameTarget) {
            const auto& existing = targets.back();
            if (existing.inverseMass != constraint.targetBody.inverseMass ||
                existing.externalAcceleration.x != constraint.targetExternalAcceleration.x ||
                existing.externalAcceleration.y != constraint.targetExternalAcceleration.y ||
                existing.externalAcceleration.z != constraint.targetExternalAcceleration.z ||
                existing.initialVelocity.x != constraint.targetBody.velocity.x ||
                existing.initialVelocity.y != constraint.targetBody.velocity.y ||
                existing.initialVelocity.z != constraint.targetBody.velocity.z) {
                result.status = ManifoldSolveStatus::InvalidInput;
                return result;
            }
            targetGroup[index] = targets.size() - 1U;
        } else {
            targetGroup[index] = targets.size();
            targets.push_back({constraint.targetKind, constraint.targetId,
                constraint.targetBody.inverseMass,
                constraint.targetBody.velocity,
                constraint.targetExternalAcceleration,
                constraint.targetExternalAcceleration});
        }
        effectiveInverseMass[index] =
            ball.inverseMass + targets[targetGroup[index]].inverseMass;
        if (!std::isfinite(effectiveInverseMass[index]) ||
            effectiveInverseMass[index] <= 0.0) {
            result.status = ManifoldSolveStatus::NoEffectiveMass;
            return result;
        }
    }

    const auto syncTargetAccelerations = [&]() {
        result.targetAccelerations.resize(constraints.size());
        for (std::size_t i = 0; i < constraints.size(); ++i)
            result.targetAccelerations[i] = targets[targetGroup[i]].acceleration;
    };

    for (std::size_t iteration = 0; iteration < maxIterations; ++iteration) {
        for (const std::size_t index : order) {
            const auto& constraint = constraints[index];
            auto& target = targets[targetGroup[index]];
            const Vec3 relativeAcceleration{
                result.ballAcceleration.x - target.acceleration.x,
                result.ballAcceleration.y - target.acceleration.y,
                result.ballAcceleration.z - target.acceleration.z};
            const double residual = dot(relativeAcceleration, constraint.contact.normal);
            if (!std::isfinite(residual)) {
                syncTargetAccelerations();
                result.status = ManifoldSolveStatus::NumericalFailure;
                return result;
            }
            const double oldMultiplier = result.accumulatedSupportMultipliers[index];
            const double nextMultiplier = std::max(
                0.0, oldMultiplier - residual / effectiveInverseMass[index]);
            const double appliedDelta = nextMultiplier - oldMultiplier;
            result.accumulatedSupportMultipliers[index] = nextMultiplier;
            result.ballAcceleration = addScaled(
                result.ballAcceleration, constraint.contact.normal,
                appliedDelta * ball.inverseMass);
            target.acceleration = addScaled(
                target.acceleration, constraint.contact.normal,
                -appliedDelta * target.inverseMass);
            if (!result.ballAcceleration.isFinite() || !target.acceleration.isFinite() ||
                !std::isfinite(nextMultiplier)) {
                syncTargetAccelerations();
                result.status = ManifoldSolveStatus::NumericalFailure;
                return result;
            }
        }

        result.maxConstraintResidual = 0.0;
        for (const std::size_t index : order) {
            const auto& constraint = constraints[index];
            const auto& target = targets[targetGroup[index]];
            const double relativeNormalAcceleration = dot(
                {result.ballAcceleration.x - target.acceleration.x,
                 result.ballAcceleration.y - target.acceleration.y,
                 result.ballAcceleration.z - target.acceleration.z},
                constraint.contact.normal);
            const double multiplier = result.accumulatedSupportMultipliers[index];
            if (!std::isfinite(relativeNormalAcceleration)) {
                syncTargetAccelerations();
                result.status = ManifoldSolveStatus::NumericalFailure;
                return result;
            }
            const double complementarityResidual = multiplier > 0.0
                ? std::abs(relativeNormalAcceleration)
                : std::max(0.0, -relativeNormalAcceleration);
            result.maxConstraintResidual = std::max(
                result.maxConstraintResidual, complementarityResidual);
        }
        syncTargetAccelerations();
        result.iterations = iteration + 1U;
        if (result.maxConstraintResidual <= residualTolerance) {
            result.status = ManifoldSolveStatus::Converged;
            return result;
        }
    }
    syncTargetAccelerations();
    result.status = ManifoldSolveStatus::IterationLimit;
    return result;
}


}  // namespace footballsim
