#include "FootballSimCore/WorldStep.h"

#include <algorithm>
#include <cmath>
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

}  // namespace

WorldStepResult stepWorld(const WorldStepInput& input) {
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
        const double normalLength = input.staticPlane->normal.length();
        const double clearance =
            (input.staticPlane->normal.x * input.ball.center.x +
             input.staticPlane->normal.y * input.ball.center.y +
             input.staticPlane->normal.z * input.ball.center.z -
             input.staticPlane->offset) / normalLength - input.ball.radius;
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
    }

    WorldStepResult result{};
    result.ball = input.ball;
    result.ballBody = input.ballBody;
    result.players = input.players;
    result.remainingSeconds = input.durationSeconds;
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
        double earliestLower = 2.0;
        double earliestUpper = 2.0;
        bool selectedIsPlane = false;

        if (input.staticPlane && !ignoredPlaneAtCurrentTime) {
            std::optional<SweptSphereHit> planeHit;
            double planeLower = 0.0;
            double planeUpper = 0.0;
            if (acceleratedBall) {
                const auto certified = queryCertifiedAcceleratedSphereAgainstPlane(
                    result.ball.center, result.ballBody.velocity, input.ballAcceleration,
                    result.remainingSeconds, result.ball.radius, *input.staticPlane
                );
                if (certified.status == CCDQueryStatus::Uncertain ||
                    certified.status == CCDQueryStatus::InvalidInput) {
                    result.status = WorldStepStatus::UncertainCCD;
                    return result;
                }
                if (certified.status == CCDQueryStatus::Hit && certified.hit) {
                    planeLower = certified.hit->timeLowerFraction;
                    planeUpper = certified.hit->timeUpperFraction;
                    const double fraction = certified.hit->timeLowerFraction +
                        (certified.hit->timeUpperFraction -
                         certified.hit->timeLowerFraction) * 0.5;
                    planeHit = SweptSphereHit{fraction, certified.hit->contact};
                }
            } else {
                planeHit = sweepSphereAgainstPlane(
                    result.ball.center, ballEnd, result.ball.radius, *input.staticPlane
                );
            }
            if (planeHit) {
                if (!acceleratedBall) {
                    planeLower = planeHit->timeFraction;
                    planeUpper = planeHit->timeFraction;
                }
                found = true;
                earliest = planeHit->timeFraction;
                earliestLower = planeLower;
                earliestUpper = planeUpper;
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
                    const double currentClearance =
                        (input.staticPlane->normal.x * result.ball.center.x +
                         input.staticPlane->normal.y * result.ball.center.y +
                         input.staticPlane->normal.z * result.ball.center.z -
                         input.staticPlane->offset) / input.staticPlane->normal.length() -
                        result.ball.radius;
                    if (currentClearance < 0.0 ||
                        separatingSpeed < 0.0 || inwardAcceleration < 0.0) {
                        // A sphere exactly resting on the plane with zero normal
                        // speed and no inward normal acceleration is a valid
                        // persistent support state, not an unresolved impact.
                        // Penetrating/toward-plane states still fail closed.
                        result.status = WorldStepStatus::UncertainCCD;
                        return result;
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
            double candidateLower = 0.0;
            double candidateUpper = 0.0;
            if (acceleratedBall) {
                const auto certified = queryCertifiedAcceleratedSphereAgainstTranslatingCapsule(
                    result.ball.center, result.ballBody.velocity, input.ballAcceleration,
                    result.remainingSeconds, result.ball.radius, player.capsule,
                    player.body.velocity
                );
                if (certified.status == CCDQueryStatus::Uncertain ||
                    certified.status == CCDQueryStatus::InvalidInput) {
                    result.status = WorldStepStatus::UncertainCCD;
                    return result;
                }
                if (certified.status == CCDQueryStatus::Hit && certified.hit) {
                    candidateLower = certified.hit->timeLowerFraction;
                    candidateUpper = certified.hit->timeUpperFraction;
                    const double fraction = certified.hit->timeLowerFraction +
                        (certified.hit->timeUpperFraction -
                         certified.hit->timeLowerFraction) * 0.5;
                    candidate.hit = SweptSphereHit{fraction, certified.hit->contact};
                }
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
                        const double relativeNormalSpeed =
                            (impactState.velocity.x - player.body.velocity.x) *
                                candidate.hit->contact.normal.x +
                            (impactState.velocity.y - player.body.velocity.y) *
                                candidate.hit->contact.normal.y +
                            (impactState.velocity.z - player.body.velocity.z) *
                                candidate.hit->contact.normal.z;
                        const double inwardAcceleration =
                            input.ballAcceleration.x * candidate.hit->contact.normal.x +
                            input.ballAcceleration.y * candidate.hit->contact.normal.y +
                            input.ballAcceleration.z * candidate.hit->contact.normal.z;
                        if (relativeNormalSpeed <= 0.0 || inwardAcceleration < 0.0) {
                            // A zero-time overlap is ignored only if the pair is
                            // strictly separating and cannot turn back during
                            // this constant-acceleration step.
                            result.status = WorldStepStatus::UncertainCCD;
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
                if (candidate.hit) {
                    candidateLower = candidate.hit->timeFraction;
                    candidateUpper = candidate.hit->timeFraction;
                    if (candidate.hit->timeFraction == 0.0 &&
                        !candidate.normalResponse.applied &&
                        !candidate.frictionResponse.applied) {
                        const double relativeNormalSpeed =
                            (result.ballBody.velocity.x - player.body.velocity.x) *
                                candidate.hit->contact.normal.x +
                            (result.ballBody.velocity.y - player.body.velocity.y) *
                                candidate.hit->contact.normal.y +
                            (result.ballBody.velocity.z - player.body.velocity.z) *
                                candidate.hit->contact.normal.z;
                        if (relativeNormalSpeed <= 0.0) {
                            // Constant relative velocity cannot prove separation
                            // from a tangential or stationary initial overlap.
                            // Do not ignore it and advance through the contact.
                            result.status = WorldStepStatus::UncertainCCD;
                            return result;
                        }
                    }
                }
            }
            if (!candidate.hit) {
                continue;
            }
            const double time = candidate.hit->timeFraction;
            bool candidateIsEarlier = !found;
            if (found) {
                if (candidateUpper < earliestLower) {
                    candidateIsEarlier = true;
                } else if (candidateLower > earliestUpper) {
                    candidateIsEarlier = false;
                } else {
                    const bool exactSameTime =
                        candidateLower == candidateUpper &&
                        earliestLower == earliestUpper &&
                        candidateLower == earliestLower;
                    if (!exactSameTime) {
                        // Certified TOI brackets overlap: their event order is
                        // not proven. Never sort them by midpoint.
                        result.status = WorldStepStatus::UncertainCCD;
                        return result;
                    }
                    candidateIsEarlier = !selectedIsPlane &&
                        player.id < result.players[selectedIndex].id;
                }
            }
            if (candidateIsEarlier) {
                found = true;
                earliest = time;
                earliestLower = candidateLower;
                earliestUpper = candidateUpper;
                selectedIndex = i;
                selected = candidate;
                selectedIsPlane = false;
            }
        }

        if (!found) {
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

        if (earliest == 0.0 &&
            (selected.normalResponse.applied || selected.frictionResponse.applied) &&
            (ignoredPlaneAtCurrentTime || !ignoredAtCurrentTime.empty())) {
            // A response at the same simulation time can change the relative
            // velocity of a contact that was previously ignored as separating.
            // Its earlier separation proof is no longer valid; do not advance
            // while skipping that contact.
            result.status = WorldStepStatus::UncertainCCD;
            return result;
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

        if (earliest > 0.0) {
            ignoredAtCurrentTime.clear();
            ignoredPlaneAtCurrentTime = false;
        }
    }

    return result;
}

}  // namespace footballsim
