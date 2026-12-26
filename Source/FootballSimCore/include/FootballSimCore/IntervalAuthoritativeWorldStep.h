#pragma once

#include "FootballSimCore/IntervalSphereCapsuleCandidateAdapter.h"
#include "FootballSimCore/IntervalSpherePlaneCandidateAdapter.h"
#include "FootballSimCore/IntervalStaticPlaneContactTransaction.h"
#include "FootballSimCore/IntervalWorldStateAdvance.h"
#include "FootballSimCore/IntervalWorldTimeAccounting.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

namespace footballsim::detail {

struct IntervalWorldStepCapsuleCollider {
    std::uint64_t id{};
    IntervalCapsuleState capsule{};
    IntervalVector3 translationVelocity{};
    NumericInterval restitution{};
    NumericInterval frictionCoefficient{};

    [[nodiscard]] bool isValid() const noexcept {
        return capsule.isValid() && translationVelocity.isValid() &&
               restitution.isValid() && restitution.lower >= 0.0L &&
               restitution.upper <= 1.0L &&
               frictionCoefficient.isValid() &&
               frictionCoefficient.lower >= 0.0L;
    }
};

struct IntervalWorldStepPlaneCollider {
    std::uint64_t id{};
    IntervalPlaneState plane{};
    NumericInterval restitution{};
    NumericInterval frictionCoefficient{};

    [[nodiscard]] bool isValid() const noexcept {
        return plane.isValid() && restitution.isValid() &&
               restitution.lower >= 0.0L && restitution.upper <= 1.0L &&
               frictionCoefficient.isValid() &&
               frictionCoefficient.lower >= 0.0L;
    }
};

[[nodiscard]] inline bool sameIntervalVector(
    const IntervalVector3& left, const IntervalVector3& right) noexcept {
    return left.isValid() && right.isValid() &&
           left.x.lower == right.x.lower && left.x.upper == right.x.upper &&
           left.y.lower == right.y.lower && left.y.upper == right.y.upper &&
           left.z.lower == right.z.lower && left.z.upper == right.z.upper;
}

[[nodiscard]] inline bool exactZeroVector(
    const IntervalVector3& value) noexcept {
    return value.isValid() &&
           value.x.lower == 0.0L && value.x.upper == 0.0L &&
           value.y.lower == 0.0L && value.y.upper == 0.0L &&
           value.z.lower == 0.0L && value.z.upper == 0.0L;
}

[[nodiscard]] inline bool sameIntervalExact(
    const NumericInterval& a, const NumericInterval& b) noexcept {
    return a.isValid() && b.isValid() &&
           a.lower == b.lower && a.upper == b.upper;
}

[[nodiscard]] inline bool samePlaneExact(
    const IntervalPlaneState& a, const IntervalPlaneState& b) noexcept {
    return a.isValid() && b.isValid() &&
           sameIntervalExact(a.normal.x, b.normal.x) &&
           sameIntervalExact(a.normal.y, b.normal.y) &&
           sameIntervalExact(a.normal.z, b.normal.z) &&
           sameIntervalExact(a.offset, b.offset);
}

[[nodiscard]] inline bool sameCapsuleExact(
    const IntervalCapsuleState& a, const IntervalCapsuleState& b) noexcept {
    return a.isValid() && b.isValid() &&
           sameIntervalVector(a.segmentStart, b.segmentStart) &&
           sameIntervalVector(a.segmentEnd, b.segmentEnd) &&
           sameIntervalExact(a.radius, b.radius);
}

[[nodiscard]] inline bool exactPointProductMatches(
    const NumericInterval& lhs,
    const NumericInterval& rhs,
    const NumericInterval& expected) noexcept {
    if (!lhs.isValid() || !rhs.isValid() || !expected.isValid()) return false;
    if (lhs.lower == lhs.upper && rhs.lower == rhs.upper &&
        expected.lower == expected.upper) {
        using numerics::fromLongDoubleExact;
        using numerics::multiplyExact;
        using numerics::normalizeExact;
        const auto exactLhs = fromLongDoubleExact(lhs.lower);
        const auto exactRhs = fromLongDoubleExact(rhs.lower);
        const auto exactExpected = fromLongDoubleExact(expected.lower);
        if (!exactLhs.hasValue() || !exactRhs.hasValue() ||
            !exactExpected.hasValue()) return false;
        const auto exactProduct = multiplyExact(exactLhs.value, exactRhs.value);
        if (!exactProduct.hasValue()) return false;
        const auto normalizedProduct = normalizeExact(exactProduct.value);
        const auto normalizedExpected = normalizeExact(exactExpected.value);
        return normalizedProduct.hasValue() && normalizedExpected.hasValue() &&
            normalizedProduct.value.significand == normalizedExpected.value.significand &&
            normalizedProduct.value.exponent2 == normalizedExpected.value.exponent2 &&
            (normalizedProduct.value.significand != 0 ||
             normalizedProduct.value.negativeZero == normalizedExpected.value.negativeZero);
    }
    const auto enclosure = intervalMultiply(lhs, rhs);
    return enclosure && sameIntervalExact(*enclosure, expected);
}

[[nodiscard]] inline bool validatePlaneRootWitness(
    const IntervalSpherePlaneRootWitness& witness,
    const IntervalContactEventCandidate& candidate,
    std::uint64_t ballId,
    std::uint64_t planeId,
    const IntervalPlaneState& plane,
    const NumericInterval& queryDuration) noexcept {
    if (!candidate.isValid() || candidate.ballId != ballId ||
        candidate.otherBodyId != planeId ||
        candidate.target != IntervalWorldContactTarget::StaticPlane ||
        !samePlaneExact(witness.plane, plane) ||
        !witness.normalizedTime.isValid() ||
        witness.normalizedTime.lower <= 0.0L ||
        witness.normalizedTime.upper > 1.0L ||
        !witness.durationSeconds.isValid() ||
        witness.durationSeconds.lower < 0.0L ||
        !sameIntervalExact(witness.durationSeconds, queryDuration) ||
        !witness.physicalTime.isValid() ||
        witness.initialClearance.lower <= 0.0L) return false;

    const bool physicalTimeWitness =
        witness.mode == IntervalPlaneRootWitnessMode::PhysicalTimeStrictSignChange ||
        witness.mode == IntervalPlaneRootWitnessMode::PhysicalTimeExactEndpointRoot;
    const NumericInterval rootDomain = physicalTimeWitness
        ? witness.physicalTime : witness.normalizedTime;
    if (physicalTimeWitness) {
        // A physical-time root must occur before the shortest represented
        // horizon, so every world in the duration family contains the event.
        if (witness.physicalTime.upper > queryDuration.lower ||
            !sameIntervalExact(candidate.timeSeconds, witness.physicalTime)) {
            return false;
        }
    } else if (!exactPointProductMatches(
                   witness.normalizedTime, witness.durationSeconds,
                   witness.physicalTime) ||
               !sameIntervalExact(candidate.timeSeconds, witness.physicalTime)) {
        return false;
    }

    if (!certifiesPlanePrefixMonotonicity(
            witness.polynomial, rootDomain)) return false;

    const auto left = evaluatePolynomialInterval(
        witness.polynomial, {rootDomain.lower, rootDomain.lower});
    const auto right = evaluatePolynomialInterval(
        witness.polynomial, {rootDomain.upper, rootDomain.upper});
    if (!left || !right) return false;

    if (witness.mode == IntervalPlaneRootWitnessMode::ExactEndpointRoot ||
        witness.mode == IntervalPlaneRootWitnessMode::PhysicalTimeExactEndpointRoot) {
        if (rootDomain.lower != rootDomain.upper)
            return false;
        for (const auto& coefficient : witness.polynomial)
            if (coefficient.lower != coefficient.upper) return false;
        const auto exact = evaluatePolynomialPointExactSign(
            witness.polynomial, rootDomain.lower);
        return exact && *exact == 0;
    }

    const auto sign = [](const NumericInterval& value) {
        if (value.upper < 0.0L) return -1;
        if (value.lower > 0.0L) return 1;
        return 0;
    };
    const int leftSign = sign(*left);
    const int rightSign = sign(*right);
    return leftSign != 0 && rightSign != 0 && leftSign != rightSign;
}

struct IntervalPlaneNoRehitToken {
    std::uint64_t ballId{};
    std::uint64_t planeId{};
    IntervalPlaneState plane{};
};

struct IntervalCapsuleNoRehitToken {
    std::uint64_t ballId{};
    std::uint64_t capsuleId{};
    IntervalCapsuleState capsule{};
    IntervalVector3 translationVelocity{};
};

[[nodiscard]] inline bool certifiesCapsulePostResponseSeparation(
    const IntervalAuthoritativeBodyState& ball,
    const IntervalAuthoritativeBodyState& player,
    const IntervalVector3& contactNormal) noexcept {
    if (!ball.isValid() || !player.isValid() || !contactNormal.isValid())
        return false;
    const auto relativeX = intervalSubtract(
        ball.motion.velocity.x, player.motion.velocity.x);
    const auto relativeY = intervalSubtract(
        ball.motion.velocity.y, player.motion.velocity.y);
    const auto relativeZ = intervalSubtract(
        ball.motion.velocity.z, player.motion.velocity.z);
    if (!relativeX || !relativeY || !relativeZ) return false;
    const auto separatingSpeed = intervalDot(
        contactNormal, IntervalVector3{*relativeX, *relativeY, *relativeZ});
    return separatingSpeed && separatingSpeed->lower > 0.0L;
}

[[nodiscard]] inline bool certifiesPlanePostResponseSeparation(
    const IntervalAuthoritativeBodyState& ball,
    const IntervalPlaneState& plane) noexcept {
    if (!ball.isValid() || !plane.isValid()) return false;
    const auto normalVelocity = intervalDot(plane.normal, ball.motion.velocity);
    const auto normalAcceleration = intervalDot(plane.normal, ball.acceleration);
    if (!normalVelocity || !normalAcceleration ||
        normalVelocity->lower <= 0.0L) return false;
    // Exact zero acceleration is a stronger certificate than the outward
    // rounded dot-product enclosure, whose zero endpoint expands by one ULP.
    if (exactZeroVector(ball.acceleration)) return true;
    return normalAcceleration->lower >= 0.0L;
}

struct IntervalWorldStepInput {
    std::uint64_t ballId{};
    NumericInterval durationSeconds{};
    std::vector<IntervalIdentifiedBodyState> bodies{};
    std::vector<IntervalWorldStepCapsuleCollider> capsules{};
    std::vector<IntervalWorldStepPlaneCollider> planes{};
    RootIsolationConfig capsuleRootIsolationConfig = [] {
        RootIsolationConfig config{};
        config.maximumBracketWidth = 1.0e-13L;
        return config;
    }();
    std::size_t maxContactIterations{};

    [[nodiscard]] bool isValid() const noexcept {
        if (!intervalEnvironmentSupported() || ballId == 0 ||
            !durationSeconds.isValid() || durationSeconds.lower < 0.0L ||
            maxContactIterations == 0 || bodies.empty()) {
            return false;
        }

        std::size_t ballCount = 0;
        for (std::size_t i = 0; i < bodies.size(); ++i) {
            if (bodies[i].id == 0 || !bodies[i].body.isValid()) return false;
            if (bodies[i].id == ballId) ++ballCount;
            for (std::size_t j = 0; j < i; ++j) {
                if (bodies[i].id == bodies[j].id) return false;
            }
        }
        if (ballCount != 1) return false;

        for (std::size_t i = 0; i < capsules.size(); ++i) {
            if (capsules[i].id == 0 || capsules[i].id == ballId ||
                !capsules[i].isValid()) return false;
            std::size_t matchingDynamicBodies = 0;
            for (const auto& body : bodies) {
                if (body.id == capsules[i].id) ++matchingDynamicBodies;
            }
            if (matchingDynamicBodies != 1) return false;
            const IntervalAuthoritativeBodyState* linkedBody = nullptr;
            for (const auto& body : bodies) {
                if (body.id == capsules[i].id) linkedBody = &body.body;
            }
            if (linkedBody == nullptr ||
                !exactZeroVector(linkedBody->acceleration) ||
                !sameIntervalVector(
                    capsules[i].translationVelocity,
                    linkedBody->motion.velocity)) {
                return false;
            }
            for (std::size_t j = 0; j < i; ++j) {
                if (capsules[i].id == capsules[j].id) return false;
            }
        }
        for (std::size_t i = 0; i < planes.size(); ++i) {
            if (planes[i].id == 0 || planes[i].id == ballId ||
                !planes[i].isValid()) return false;
            for (const auto& body : bodies) {
                if (body.id == planes[i].id) return false;
            }
            for (const auto& capsule : capsules) {
                if (capsule.id == planes[i].id) return false;
            }
            for (std::size_t j = 0; j < i; ++j) {
                if (planes[i].id == planes[j].id) return false;
            }
        }
        return true;
    }
};

enum class IntervalWorldStepStatus {
    Completed,
    InvalidInput,
    Uncertain,
    ContactIterationLimitReached
};

struct IntervalWorldStepEvent {
    IntervalContactEventCandidate candidate{};
    std::optional<IntervalContactGeometry> capsuleContact{};
    std::optional<IntervalSpherePlaneContactGeometry> planeContact{};
    NumericInterval normalImpulse{};
    NumericInterval absoluteTimeSeconds{};
};

struct IntervalWorldStepResult {
    IntervalWorldStepStatus status{IntervalWorldStepStatus::InvalidInput};
    std::vector<IntervalIdentifiedBodyState> bodies{};
    std::vector<IntervalWorldStepCapsuleCollider> capsules{};
    IntervalWorldTimeState time{};
    std::vector<IntervalWorldStepEvent> events{};
};

namespace interval_world_step_detail {

// Reuse the shared certified-response dot product and expose the plane-only
// witness validators to the coordinator's private helper namespace.
using ::footballsim::detail::certifiesCapsulePostResponseSeparation;
using ::footballsim::detail::certifiesPlanePostResponseSeparation;
using ::footballsim::detail::intervalDot;
using ::footballsim::detail::sameCapsuleExact;
using ::footballsim::detail::samePlaneExact;
using ::footballsim::detail::validatePlaneRootWitness;

[[nodiscard]] inline std::optional<std::vector<IntervalIdentifiedBodyState>>
advanceIdentifiedBodies(
    const std::vector<IntervalIdentifiedBodyState>& bodies,
    const NumericInterval& time) {
    std::vector<IntervalAuthoritativeBodyState> plain;
    plain.reserve(bodies.size());
    for (const auto& body : bodies) plain.push_back(body.body);
    const auto advanced = advanceIntervalAuthoritativeBodies(plain, time);
    if (advanced.status != IntervalWorldAdvanceStatus::Advanced) return std::nullopt;
    auto result = bodies;
    for (std::size_t i = 0; i < result.size(); ++i)
        result[i].body = advanced.bodies[i];
    return result;
}

[[nodiscard]] inline std::optional<std::vector<IntervalWorldStepCapsuleCollider>>
advanceCapsules(
    const std::vector<IntervalWorldStepCapsuleCollider>& capsules,
    const NumericInterval& time) {
    auto result = capsules;
    for (auto& collider : result) {
        // A capsule with an exact zero translation vector is invariant over
        // every physical-time interval; retain its exact endpoint enclosures.
        if (exactZeroVector(collider.translationVelocity)) continue;
        const auto start = propagateLinearPosition(
            collider.capsule.segmentStart, collider.translationVelocity, time);
        const auto end = propagateLinearPosition(
            collider.capsule.segmentEnd, collider.translationVelocity, time);
        if (!start || !end) return std::nullopt;
        collider.capsule.segmentStart = *start;
        collider.capsule.segmentEnd = *end;
    }
    return result;
}

[[nodiscard]] inline std::optional<IntervalAuthoritativeBodyState>
findBody(const std::vector<IntervalIdentifiedBodyState>& bodies,
         std::uint64_t id) noexcept {
    for (const auto& body : bodies)
        if (body.id == id) return body.body;
    return std::nullopt;
}

}  // namespace interval_world_step_detail

// Interval-authoritative repeated-contact coordinator for one ball, translating
// capsule colliders, and static planes. Each free-flight segment queries every
// eligible collider. Event state, collider state, time, and event log are
// published together only after the selected contact response succeeds.
// No scalar representative time, midpoint, epsilon nudge, or tie-break is used.
[[nodiscard]] inline IntervalWorldStepResult
stepIntervalAuthoritativeWorld(const IntervalWorldStepInput& input) {
    IntervalWorldStepResult result{};
    result.bodies = input.bodies;
    result.capsules = input.capsules;

    if (!input.isValid()) {
        result.status = IntervalWorldStepStatus::InvalidInput;
        return result;
    }
    const auto initialTime = makeIntervalWorldTimeState(input.durationSeconds);
    if (!initialTime) {
        result.status = IntervalWorldStepStatus::InvalidInput;
        return result;
    }
    result.time = *initialTime;

    std::size_t completedIterations = 0;
    std::optional<IntervalPlaneNoRehitToken> planeNoRehitToken;
    std::optional<IntervalCapsuleNoRehitToken> capsuleNoRehitToken;
    while (true) {
        const auto ball = interval_world_step_detail::findBody(
            result.bodies, input.ballId);
        if (!ball) {
            result.status = IntervalWorldStepStatus::InvalidInput;
            return result;
        }

        std::vector<std::uint64_t> eligibleIds;
        std::vector<IntervalColliderQueryResult> queryResults;
        std::vector<IntervalSphereCapsuleColliderQuery> capsuleQueries;
        std::vector<IntervalSpherePlaneColliderQuery> planeQueries;
        eligibleIds.reserve(result.capsules.size() + input.planes.size());
        queryResults.reserve(eligibleIds.capacity());
        capsuleQueries.reserve(result.capsules.size());
        planeQueries.reserve(input.planes.size());

        for (const auto& collider : result.capsules) {
            eligibleIds.push_back(collider.id);
            if (capsuleNoRehitToken &&
                capsuleNoRehitToken->ballId == input.ballId &&
                capsuleNoRehitToken->capsuleId == collider.id &&
                interval_world_step_detail::sameCapsuleExact(
                    capsuleNoRehitToken->capsule, collider.capsule) &&
                sameIntervalVector(capsuleNoRehitToken->translationVelocity,
                                   collider.translationVelocity)) {
                IntervalSphereCapsuleColliderQuery skipped{};
                skipped.query.colliderId = collider.id;
                skipped.query.status = IntervalColliderQueryStatus::NoHit;
                capsuleQueries.push_back(std::move(skipped));
                queryResults.push_back(capsuleQueries.back().query);
                continue;
            }
            auto query = queryIntervalSphereCapsuleColliderCandidate(
                input.ballId, collider.id, *ball, collider.capsule,
                collider.translationVelocity, result.time.remainingSeconds,
                input.capsuleRootIsolationConfig);
            queryResults.push_back(query.query);
            capsuleQueries.push_back(std::move(query));
        }
        for (const auto& collider : input.planes) {
            eligibleIds.push_back(collider.id);
            if (planeNoRehitToken &&
                planeNoRehitToken->ballId == input.ballId &&
                planeNoRehitToken->planeId == collider.id &&
                interval_world_step_detail::samePlaneExact(
                    planeNoRehitToken->plane, collider.plane)) {
                IntervalSpherePlaneColliderQuery skipped{};
                skipped.query.colliderId = collider.id;
                skipped.query.status = IntervalColliderQueryStatus::NoHit;
                planeQueries.push_back(std::move(skipped));
                queryResults.push_back(planeQueries.back().query);
                continue;
            }
            auto query = queryIntervalSpherePlaneColliderCandidate(
                input.ballId, collider.id, *ball, collider.plane,
                result.time.remainingSeconds);
            queryResults.push_back(query.query);
            planeQueries.push_back(std::move(query));
        }
        // Tokens are valid for exactly this immediate all-collider query pass.
        planeNoRehitToken.reset();
        capsuleNoRehitToken.reset();

        // Once the event budget is consumed, a complete all-NoHit query
        // set may still certify normal step completion. The budget forbids
        // another response, not the final proof that no response is needed.
        const bool everyColliderCertifiedNoHit =
            std::all_of(queryResults.begin(), queryResults.end(),
                [](const IntervalColliderQueryResult& query) {
                    return query.status == IntervalColliderQueryStatus::NoHit;
                });
        IntervalCandidateAggregationResult aggregate{};
        if (everyColliderCertifiedNoHit) {
            aggregate.status = IntervalCandidateAggregationStatus::NoEvent;
        } else {
            aggregate = aggregateIntervalColliderCandidates(
                queryResults, eligibleIds, input.ballId,
                result.time.remainingSeconds, completedIterations,
                input.maxContactIterations);
        }

        if (aggregate.status == IntervalCandidateAggregationStatus::InvalidInput) {
            result.status = IntervalWorldStepStatus::InvalidInput;
            return result;
        }
        if (aggregate.status == IntervalCandidateAggregationStatus::Uncertain) {
            result.status = IntervalWorldStepStatus::Uncertain;
            return result;
        }
        if (aggregate.status ==
            IntervalCandidateAggregationStatus::ContactIterationLimitReached) {
            result.status = IntervalWorldStepStatus::ContactIterationLimitReached;
            return result;
        }

        if (aggregate.status == IntervalCandidateAggregationStatus::NoEvent) {
            const auto advancedBodies =
                interval_world_step_detail::advanceIdentifiedBodies(
                    result.bodies, result.time.remainingSeconds);
            const auto advancedCapsules =
                interval_world_step_detail::advanceCapsules(
                    result.capsules, result.time.remainingSeconds);
            const auto elapsed = intervalAdd(
                result.time.elapsedSeconds, result.time.remainingSeconds);
            const auto zero = makeInterval(0.0L, 0.0L);
            if (!advancedBodies || !advancedCapsules || !elapsed || !zero) {
                result.status = IntervalWorldStepStatus::Uncertain;
                return result;
            }
            result.bodies = std::move(*advancedBodies);
            result.capsules = std::move(*advancedCapsules);
            result.time = {*elapsed, *zero};
            result.status = IntervalWorldStepStatus::Completed;
            return result;
        }

        if (aggregate.status != IntervalCandidateAggregationStatus::Complete ||
            !aggregate.schedule.selected) {
            result.status = IntervalWorldStepStatus::Uncertain;
            return result;
        }
        const auto selected = *aggregate.schedule.selected;

        const auto advancedBodies =
            interval_world_step_detail::advanceIdentifiedBodies(
                result.bodies, selected.timeSeconds);
        const auto advancedCapsules =
            interval_world_step_detail::advanceCapsules(
                result.capsules, selected.timeSeconds);
        const auto advancedTime = advanceIntervalWorldTime(
            result.time, selected.timeSeconds);
        if (!advancedBodies || !advancedCapsules ||
            advancedTime.status != IntervalWorldTimeStatus::Advanced) {
            result.status = IntervalWorldStepStatus::Uncertain;
            return result;
        }

        auto stagedBodies = *advancedBodies;
        auto stagedCapsuleCollection = *advancedCapsules;
        std::optional<IntervalWorldStepEvent> stagedEvent;
        std::optional<IntervalPlaneNoRehitToken> stagedPlaneNoRehitToken;

        if (selected.target == IntervalWorldContactTarget::Player) {
            const auto queryIt = [&]() -> const IntervalSphereCapsuleColliderQuery* {
                for (const auto& query : capsuleQueries)
                    if (query.query.colliderId == selected.otherBodyId) return &query;
                return nullptr;
            }();
            const auto colliderIt = [&]() -> const IntervalWorldStepCapsuleCollider* {
                for (const auto& collider : result.capsules)
                    if (collider.id == selected.otherBodyId) return &collider;
                return nullptr;
            }();
            if (!queryIt || !colliderIt || !queryIt->impact ||
                !queryIt->impact->contact.normal.isValid() ||
                !sameIntervalExact(
                    selected.timeSeconds, queryIt->impact->physicalTimeBracket)) {
                result.status = IntervalWorldStepStatus::Uncertain;
                return result;
            }
            // The impact enclosure carries a certified contact-position
            // witness intersected with the free-flight position enclosure.
            // Reuse that refinement in the state being committed, but only
            // after proving it refers to the exact same physical-time bracket.
            std::size_t ballIndex = stagedBodies.size();
            for (std::size_t i = 0; i < stagedBodies.size(); ++i) {
                if (stagedBodies[i].id == input.ballId) {
                    ballIndex = i;
                    break;
                }
            }
            if (ballIndex == stagedBodies.size()) {
                result.status = IntervalWorldStepStatus::InvalidInput;
                return result;
            }
            NumericInterval* stagedPosition[] = {
                &stagedBodies[ballIndex].body.motion.position.x,
                &stagedBodies[ballIndex].body.motion.position.y,
                &stagedBodies[ballIndex].body.motion.position.z};
            const NumericInterval* witnessedPosition[] = {
                &queryIt->impact->sphereAtImpact.motion.position.x,
                &queryIt->impact->sphereAtImpact.motion.position.y,
                &queryIt->impact->sphereAtImpact.motion.position.z};
            for (std::size_t i = 0; i < 3; ++i) {
                const long double lower = std::max(
                    stagedPosition[i]->lower, witnessedPosition[i]->lower);
                const long double upper = std::min(
                    stagedPosition[i]->upper, witnessedPosition[i]->upper);
                if (lower > upper) {
                    result.status = IntervalWorldStepStatus::Uncertain;
                    return result;
                }
                *stagedPosition[i] = {lower, upper};
            }
            const auto response = applyIntervalWorldContactTransaction(
                stagedBodies, selected, queryIt->impact->contact.normal,
                colliderIt->restitution, colliderIt->frictionCoefficient);
            if (response.status != IntervalWorldContactTransitionStatus::Applied) {
                result.status = response.status ==
                    IntervalWorldContactTransitionStatus::InvalidInput
                    ? IntervalWorldStepStatus::InvalidInput
                    : IntervalWorldStepStatus::Uncertain;
                return result;
            }
            stagedBodies = response.bodies;
            const auto updatedPlayer = interval_world_step_detail::findBody(
                stagedBodies, selected.otherBodyId);
            const auto updatedBall = interval_world_step_detail::findBody(
                stagedBodies, input.ballId);
            if (!updatedPlayer || !updatedBall ||
                !interval_world_step_detail::certifiesCapsulePostResponseSeparation(
                    *updatedBall, *updatedPlayer, queryIt->impact->contact.normal)) {
                result.status = IntervalWorldStepStatus::Uncertain;
                return result;
            }
            for (auto& capsule : stagedCapsuleCollection) {
                if (capsule.id == selected.otherBodyId)
                    capsule.translationVelocity = updatedPlayer->motion.velocity;
            }
            for (const auto& capsule : stagedCapsuleCollection) {
                if (capsule.id == selected.otherBodyId) {
                    capsuleNoRehitToken = IntervalCapsuleNoRehitToken{
                        input.ballId, selected.otherBodyId,
                        capsule.capsule, capsule.translationVelocity};
                    break;
                }
            }
            stagedEvent = IntervalWorldStepEvent{
                selected, queryIt->impact->contact, std::nullopt,
                response.normalImpulse};
        } else if (selected.target == IntervalWorldContactTarget::StaticPlane) {
            const auto queryIt = [&]() -> const IntervalSpherePlaneColliderQuery* {
                for (const auto& query : planeQueries)
                    if (query.query.colliderId == selected.otherBodyId) return &query;
                return nullptr;
            }();
            const auto colliderIt = [&]() -> const IntervalWorldStepPlaneCollider* {
                for (const auto& collider : input.planes)
                    if (collider.id == selected.otherBodyId) return &collider;
                return nullptr;
            }();
            if (!queryIt || !colliderIt || !queryIt->contact ||
                !queryIt->rootWitness || queryIt->ballId != input.ballId ||
                !interval_world_step_detail::samePlaneExact(
                    queryIt->planeSnapshot, colliderIt->plane) ||
                !interval_world_step_detail::validatePlaneRootWitness(
                    *queryIt->rootWitness, selected, input.ballId,
                    selected.otherBodyId, colliderIt->plane,
                    result.time.remainingSeconds)) {
                result.status = IntervalWorldStepStatus::Uncertain;
                return result;
            }
            const auto response = applyIntervalStaticPlaneContactTransaction(
                stagedBodies, input.ballId, selected.otherBodyId,
                *queryIt->contact, colliderIt->restitution,
                colliderIt->frictionCoefficient);
            if (response.status != IntervalStaticPlaneContactStatus::Applied) {
                result.status = response.status ==
                    IntervalStaticPlaneContactStatus::InvalidInput
                    ? IntervalWorldStepStatus::InvalidInput
                    : IntervalWorldStepStatus::Uncertain;
                return result;
            }
            stagedBodies = response.bodies;
            const auto committedBall = interval_world_step_detail::findBody(
                stagedBodies, input.ballId);
            if (!committedBall ||
                !interval_world_step_detail::certifiesPlanePostResponseSeparation(
                    *committedBall, colliderIt->plane)) {
                result.status = IntervalWorldStepStatus::Uncertain;
                return result;
            }
            stagedPlaneNoRehitToken = IntervalPlaneNoRehitToken{
                input.ballId, selected.otherBodyId, colliderIt->plane};
            stagedEvent = IntervalWorldStepEvent{
                selected, std::nullopt, queryIt->contact,
                response.normalImpulse};
        } else {
            result.status = IntervalWorldStepStatus::InvalidInput;
            return result;
        }

        if (!stagedEvent) {
            result.status = IntervalWorldStepStatus::Uncertain;
            return result;
        }

        stagedEvent->absoluteTimeSeconds = advancedTime.state.elapsedSeconds;
        // Prepare every potentially allocating object before publishing any
        // part of the event. Vector copies/push_back may throw; those operations
        // must happen while the authoritative result still has its old state.
        auto stagedEventCollection = result.events;
        stagedEventCollection.push_back(*stagedEvent);

        // Atomic publication point. With standard allocators, moving the
        // prepared vectors does not allocate; state, time, and event log now
        // become visible as one committed event.
        result.bodies = std::move(stagedBodies);
        result.capsules = std::move(stagedCapsuleCollection);
        result.time = advancedTime.state;
        result.events = std::move(stagedEventCollection);
        planeNoRehitToken = std::move(stagedPlaneNoRehitToken);
        ++completedIterations;
    }
}

}  // namespace footballsim::detail
