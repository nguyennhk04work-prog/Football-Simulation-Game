#include "FootballSimCore/WorldStep.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <limits>
#include <set>

namespace footballsim {
namespace {

[[nodiscard]] Vec3 addScaled(const Vec3& a, const Vec3& b, double scale) noexcept {
    return {a.x + b.x * scale, a.y + b.y * scale, a.z + b.z * scale};
}

[[nodiscard]] CapsuleCollider translated(const CapsuleCollider& capsule, const Vec3& delta) noexcept {
    return {addScaled(capsule.segmentStart, delta, 1.0),
            addScaled(capsule.segmentEnd, delta, 1.0), capsule.radius};
}

[[nodiscard]] bool exceedsPenetrationRoundoff(double penetration, double scale) noexcept {
    // Keep the guard scale-relative: a unit-sized floor would hide real
    // penetrations in otherwise valid very small worlds.
    const double tolerance = 64.0 * std::numeric_limits<double>::epsilon() * scale;
    return penetration > tolerance;
}

[[nodiscard]] double planeProjectionScale(
    const Vec3& center,
    const PlaneCollider& plane,
    double radius
) noexcept {
    // Bound roundoff using only terms participating in dot(center, normal) - offset.
    // Large coordinates tangent to the plane must not mask a real penetration.
    const long double projectedMagnitude =
        std::abs(static_cast<long double>(plane.normal.x) * center.x) +
        std::abs(static_cast<long double>(plane.normal.y) * center.y) +
        std::abs(static_cast<long double>(plane.normal.z) * center.z) +
        std::abs(static_cast<long double>(plane.offset)) +
        static_cast<long double>(radius);
    return static_cast<double>(std::min(
        projectedMagnitude,
        static_cast<long double>(std::numeric_limits<double>::max())
    ));
}

void validateBody(const CollisionBodyState& body) {
    if (!body.velocity.isFinite() || !std::isfinite(body.inverseMass) || body.inverseMass < 0.0) {
        throw std::invalid_argument("world body velocity must be finite and inverse mass non-negative");
    }
}

}  // namespace

void stepWorld(const WorldStepInput& input, WorldStepResult& result) {
    result.status = WorldStepStatus::Completed;
    result.elapsedSeconds = 0.0;
    result.remainingSeconds = input.durationSeconds;
    result.ball = input.ball;
    result.ballBody = input.ballBody;
    result.players.assign(input.players.begin(), input.players.end());
    result.events.clear();
    result.ballTrajectory.clear();
    if (!std::isfinite(input.durationSeconds) || input.durationSeconds <= 0.0 ||
        !std::isfinite(input.restitution) || input.restitution < 0.0 || input.restitution > 1.0 ||
        !std::isfinite(input.frictionCoefficient) || input.frictionCoefficient < 0.0 ||
        input.maxContactIterations == 0U) {
        throw std::invalid_argument("world-step duration, coefficients and contact budget are invalid");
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
    if (input.staticPlane) {
        (void)sweepSphereAgainstPlane(input.ball.center, input.ball.center,
                                      input.ball.radius, *input.staticPlane);
        const double clearance = input.staticPlane->normal.x * input.ball.center.x +
                                 input.staticPlane->normal.y * input.ball.center.y +
                                 input.staticPlane->normal.z * input.ball.center.z -
                                 input.staticPlane->offset - input.ball.radius;
        const double normalVelocity =
            input.staticPlane->normal.x * input.ballBody.velocity.x +
            input.staticPlane->normal.y * input.ballBody.velocity.y +
            input.staticPlane->normal.z * input.ballBody.velocity.z;
        const double normalAcceleration =
            input.staticPlane->normal.x * input.ballAcceleration.x +
            input.staticPlane->normal.y * input.ballAcceleration.y +
            input.staticPlane->normal.z * input.ballAcceleration.z;
        if (acceleratedBall && clearance == 0.0 &&
            normalVelocity <= 0.0 && normalAcceleration < 0.0) {
            throw std::invalid_argument(
                "accelerated world step does not yet support a ball initially resting against the plane under inward acceleration"
            );
        }
    }

    for (std::size_t i = 0; i < input.players.size(); ++i) {
        const auto& player = input.players[i];
        if (player.id == input.ballId) {
            throw std::invalid_argument("world player identifiers must be unique");
        }
        for (std::size_t previous = 0; previous < i; ++previous) {
            if (input.players[previous].id == player.id) {
                throw std::invalid_argument("world player identifiers must be unique");
            }
        }
        if (!player.capsule.segmentStart.isFinite() || !player.capsule.segmentEnd.isFinite() ||
            !std::isfinite(player.capsule.radius) || player.capsule.radius <= 0.0) {
            throw std::invalid_argument("world player capsule geometry is invalid");
        }
        validateBody(player.body);
    }

    std::set<std::uint64_t> ignoredAtCurrentTime;
    bool ignoredPlaneAtCurrentTime = false;
    std::size_t processedContacts = 0U;

    while (result.remainingSeconds > 0.0) {
        const BallMotionState integratedBall = integrateConstantAcceleration(
            {result.ball.center, result.ballBody.velocity},
            input.ballAcceleration, result.remainingSeconds
        );
        const Vec3 ballEnd = integratedBall.position;
        bool found = false;
        std::size_t selectedIndex = 0U;
        SweptBallPlayerContactResult selected{};
        double earliest = 2.0;
        bool selectedIsPlane = false;

        if (input.staticPlane && !ignoredPlaneAtCurrentTime) {
            const auto planeHit = acceleratedBall
                ? sweepAcceleratedSphereAgainstPlane(
                    result.ball.center, result.ballBody.velocity, input.ballAcceleration,
                    result.remainingSeconds, result.ball.radius, *input.staticPlane
                )
                : sweepSphereAgainstPlane(
                    result.ball.center, ballEnd, result.ball.radius, *input.staticPlane
                );
            if (planeHit) {
                found = true;
                earliest = planeHit->timeFraction;
                selectedIsPlane = true;
                selected.hit = planeHit;
                const double contactAdvance =
                    result.remainingSeconds * planeHit->timeFraction;
                const BallMotionState impactState = integrateConstantAcceleration(
                    {result.ball.center, result.ballBody.velocity},
                    input.ballAcceleration, contactAdvance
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
                if (!selected.normalResponse.applied &&
                    !selected.frictionResponse.applied) {
                    const double separatingSpeed =
                        impactState.velocity.x * planeHit->contact.normal.x +
                        impactState.velocity.y * planeHit->contact.normal.y +
                        impactState.velocity.z * planeHit->contact.normal.z;
                    const double inwardAcceleration =
                        input.ballAcceleration.x * planeHit->contact.normal.x +
                        input.ballAcceleration.y * planeHit->contact.normal.y +
                        input.ballAcceleration.z * planeHit->contact.normal.z;
                    const double planeScale = planeProjectionScale(
                        result.ball.center, *input.staticPlane, result.ball.radius
                    );
                    if ((exceedsPenetrationRoundoff(planeHit->contact.penetration, planeScale) &&
                         separatingSpeed <= 0.0) || inwardAcceleration < 0.0) {
                        result.status = WorldStepStatus::UncertainCCD;
                        return;
                    }
                }
            }
        }

        for (std::size_t i = 0; i < result.players.size(); ++i) {
            const auto& player = result.players[i];
            if (ignoredAtCurrentTime.contains(player.id) ||
                !shouldCollide(input.ballFilter, player.filter)) {
                continue;
            }
            const Vec3 playerDisplacement{
                player.body.velocity.x * result.remainingSeconds,
                player.body.velocity.y * result.remainingSeconds,
                player.body.velocity.z * result.remainingSeconds
            };
            SweptBallPlayerContactResult candidate{};
            if (acceleratedBall) {
                candidate.hit = sweepAcceleratedSphereAgainstTranslatingCapsule(
                    result.ball.center, result.ballBody.velocity, input.ballAcceleration,
                    result.remainingSeconds, result.ball.radius, player.capsule,
                    player.body.velocity
                );
                if (candidate.hit) {
                    const double contactAdvance =
                        result.remainingSeconds * candidate.hit->timeFraction;
                    const BallMotionState impactState = integrateConstantAcceleration(
                        {result.ball.center, result.ballBody.velocity},
                        input.ballAcceleration, contactAdvance
                    );
                    const CollisionBodyState impactBallBody{
                        impactState.velocity, result.ballBody.inverseMass
                    };
                    candidate.normalResponse = resolveNormalImpulse(
                        impactBallBody, player.body, candidate.hit->contact, input.restitution
                    );
                    const CollisionBodyState postNormalBall{
                        candidate.normalResponse.firstVelocity, impactBallBody.inverseMass
                    };
                    const CollisionBodyState postNormalPlayer{
                        candidate.normalResponse.secondVelocity, player.body.inverseMass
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
                        const double inwardAcceleration =
                            input.ballAcceleration.x * candidate.hit->contact.normal.x +
                            input.ballAcceleration.y * candidate.hit->contact.normal.y +
                            input.ballAcceleration.z * candidate.hit->contact.normal.z;
                        if (inwardAcceleration < 0.0) {
                            throw std::invalid_argument(
                                "accelerated world step does not yet support an unresolved resting ball-player contact under inward acceleration"
                            );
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
            if (!acceleratedBall && candidate.hit->timeFraction == 0.0 &&
                !candidate.normalResponse.applied &&
                !candidate.frictionResponse.applied) {
                const double relativeNormalSpeed =
                    (result.ballBody.velocity.x - player.body.velocity.x) *
                        candidate.hit->contact.normal.x +
                    (result.ballBody.velocity.y - player.body.velocity.y) *
                        candidate.hit->contact.normal.y +
                    (result.ballBody.velocity.z - player.body.velocity.z) *
                        candidate.hit->contact.normal.z;
                const double contactScale = std::max({
                    std::abs(result.ball.center.x), std::abs(result.ball.center.y),
                    std::abs(result.ball.center.z),
                    std::abs(player.capsule.segmentStart.x),
                    std::abs(player.capsule.segmentStart.y),
                    std::abs(player.capsule.segmentStart.z),
                    std::abs(player.capsule.segmentEnd.x),
                    std::abs(player.capsule.segmentEnd.y),
                    std::abs(player.capsule.segmentEnd.z),
                    result.ball.radius, player.capsule.radius
                });
                if (exceedsPenetrationRoundoff(candidate.hit->contact.penetration, contactScale) &&
                    relativeNormalSpeed <= 0.0) {
                    result.status = WorldStepStatus::UncertainCCD;
                    return;
                }
            }
            const double time = candidate.hit->timeFraction;
            if (!found || time < earliest ||
                (time == earliest && !selectedIsPlane &&
                 player.id < result.players[selectedIndex].id)) {
                found = true;
                earliest = time;
                selectedIndex = i;
                selected = candidate;
                selectedIsPlane = false;
            }
        }

        if (!found) {
            result.ballTrajectory.push_back({
                result.elapsedSeconds, result.remainingSeconds,
                {result.ball.center, result.ballBody.velocity},
                {ballEnd, integratedBall.velocity}, input.ballAcceleration
            });
            result.ball.center = ballEnd;
            result.ballBody.velocity = integratedBall.velocity;
            for (auto& player : result.players) {
                const Vec3 delta{player.body.velocity.x * result.remainingSeconds,
                                 player.body.velocity.y * result.remainingSeconds,
                                 player.body.velocity.z * result.remainingSeconds};
                player.capsule = translated(player.capsule, delta);
            }
            result.elapsedSeconds += result.remainingSeconds;
            result.remainingSeconds = 0.0;
            break;
        }

        if (earliest == 0.0 && !selected.normalResponse.applied &&
            !selected.frictionResponse.applied) {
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

        const double advance = result.remainingSeconds * earliest;
        const BallMotionState ballAtContact = integrateConstantAcceleration(
            {result.ball.center, result.ballBody.velocity},
            input.ballAcceleration, advance
        );
        if (advance > 0.0) {
            result.ballTrajectory.push_back({
                result.elapsedSeconds, advance,
                {result.ball.center, result.ballBody.velocity},
                ballAtContact, input.ballAcceleration
            });
        }
        result.ball.center = ballAtContact.position;
        result.ballBody.velocity = ballAtContact.velocity;
        for (auto& player : result.players) {
            const Vec3 delta{player.body.velocity.x * advance,
                             player.body.velocity.y * advance,
                             player.body.velocity.z * advance};
            player.capsule = translated(player.capsule, delta);
        }
        result.elapsedSeconds += advance;
        result.remainingSeconds -= advance;

        const auto& hit = *selected.hit;
        if (selectedIsPlane) {
            result.events.push_back({
                result.elapsedSeconds, input.ballId, 0U, hit.contact,
                selected.normalResponse.impulseMagnitude,
                selected.frictionResponse.impulseMagnitude,
                WorldContactTarget::StaticPlane
            });
        } else {
            auto& player = result.players[selectedIndex];
            result.events.push_back({
                result.elapsedSeconds, input.ballId, player.id, hit.contact,
                selected.normalResponse.impulseMagnitude,
                selected.frictionResponse.impulseMagnitude,
                WorldContactTarget::Player
            });
            player.body.velocity = selected.playerVelocity;
        }
        result.ballBody.velocity = selected.ballVelocity;
        ++processedContacts;

        if (input.stopAfterFirstContact && result.remainingSeconds > 0.0) {
            result.status = WorldStepStatus::ContactIterationLimitReached;
            break;
        }

        if (earliest > 0.0) {
            ignoredAtCurrentTime.clear();
            ignoredPlaneAtCurrentTime = false;
        }
    }

}

WorldStepResult stepWorld(const WorldStepInput& input) {
    WorldStepResult result{};
    stepWorld(input, result);
    return result;
}

}  // namespace footballsim
