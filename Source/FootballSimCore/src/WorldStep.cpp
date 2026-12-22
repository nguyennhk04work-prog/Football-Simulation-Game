#include "FootballSimCore/WorldStep.h"
#include "FootballSimCore/CertifiedCollision.h"
#include "FootballSimCore/ContactManifold.h"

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
    const bool acceleratedBall = activeAcceleration.x != 0.0 ||
                                 activeAcceleration.y != 0.0 ||
                                 activeAcceleration.z != 0.0;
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
    Vec3 activeAcceleration = input.ballAcceleration;
    bool planeSupportActive = false;

    while (result.remainingSeconds > 0.0) {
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
                earliestInterval = planeInterval;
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
            numeric::Interval candidateInterval = numeric::Interval::invalid();
            if (acceleratedBall) {
                const auto certified = sweepAcceleratedSphereAgainstTranslatingCapsuleCertified(
                    result.ball.center, result.ballBody.velocity, input.ballAcceleration,
                    result.remainingSeconds, result.ball.radius, player.capsule,
                    player.body.velocity);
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
            if (found && acceleratedBall) {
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
                if (acceleratedBall) earliestInterval = candidateInterval;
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
        if (acceleratedBall) {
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
                WorldContactTarget::StaticPlane, eventTimeBracket
            });
        } else {
            auto& player = result.players[selectedIndex];
            result.events.push_back({
                result.elapsedSeconds, input.ballId, player.id, hit.contact,
                selected.normalResponse.impulseMagnitude,
                selected.frictionResponse.impulseMagnitude,
                WorldContactTarget::Player, eventTimeBracket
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
