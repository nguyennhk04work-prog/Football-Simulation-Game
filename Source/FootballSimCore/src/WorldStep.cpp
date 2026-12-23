#include "FootballSimCore/WorldStep.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>
#include <stdexcept>

namespace footballsim {
namespace {

[[nodiscard]] Vec3 checkedDisplacement(const Vec3& velocity, double seconds) {
    const Vec3 displacement{
        velocity.x * seconds, velocity.y * seconds, velocity.z * seconds
    };
    if (!displacement.isFinite()) {
        throw std::overflow_error("player displacement overflowed world coordinates");
    }
    return displacement;
}

[[nodiscard]] Vec3 checkedTranslatePoint(const Vec3& point, const Vec3& delta) {
    const Vec3 translatedPoint{
        point.x + delta.x, point.y + delta.y, point.z + delta.z
    };
    if (!translatedPoint.isFinite()) {
        throw std::overflow_error("player capsule translation overflowed world coordinates");
    }
    return translatedPoint;
}

[[nodiscard]] CapsuleCollider translated(const CapsuleCollider& capsule, const Vec3& delta) {
    const CapsuleCollider result{
        checkedTranslatePoint(capsule.segmentStart, delta),
        checkedTranslatePoint(capsule.segmentEnd, delta),
        capsule.radius
    };
    return result;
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
        std::fprintf(stderr, "WS loop remaining=%g\n", result.remainingSeconds);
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
            std::fprintf(stderr, "WS plane sweep done hit=%d\n", planeHit.has_value() ? 1 : 0);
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
            }
        }

        for (std::size_t i = 0; i < result.players.size(); ++i) {
            std::fprintf(stderr, "WS player i=%zu before sweep\n", i);
            const auto& player = result.players[i];
            if (ignoredAtCurrentTime.contains(player.id) ||
                !shouldCollide(input.ballFilter, player.filter)) {
                continue;
            }
            SweptBallPlayerContactResult candidate{};
            if (acceleratedBall) {
                candidate.hit = sweepAcceleratedSphereAgainstTranslatingCapsule(
                    result.ball.center, result.ballBody.velocity, input.ballAcceleration,
                    result.remainingSeconds, result.ball.radius, player.capsule,
                    player.body.velocity
                );
                std::fprintf(stderr, "WS player i=%zu sweep done hit=%d\n", i, candidate.hit.has_value() ? 1 : 0);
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
                    std::fprintf(stderr, "WS player i=%zu before normal impulse\n", i);
                    candidate.normalResponse = resolveNormalImpulse(
                        impactBallBody, player.body, candidate.hit->contact, input.restitution
                    );
                    const CollisionBodyState postNormalBall{
                        candidate.normalResponse.firstVelocity, impactBallBody.inverseMass
                    };
                    const CollisionBodyState postNormalPlayer{
                        candidate.normalResponse.secondVelocity, player.body.inverseMass
                    };
                    std::fprintf(stderr, "WS player i=%zu before friction impulse\n", i);
                    candidate.frictionResponse = resolveFrictionImpulse(
                        postNormalBall, postNormalPlayer, candidate.hit->contact,
                        candidate.normalResponse.impulseMagnitude, input.frictionCoefficient
                    );
                    std::fprintf(stderr, "WS friction returned applied=%d\n", candidate.frictionResponse.applied ? 1 : 0);
                    candidate.ballVelocity = candidate.frictionResponse.applied
                        ? candidate.frictionResponse.firstVelocity
                        : candidate.normalResponse.firstVelocity;
                    std::fprintf(stderr, "WS ball velocity assigned\n");
                    candidate.playerVelocity = candidate.frictionResponse.applied
                        ? candidate.frictionResponse.secondVelocity
                        : candidate.normalResponse.secondVelocity;
                    std::fprintf(stderr, "WS player velocity assigned\n");
                    if (!candidate.normalResponse.applied &&
                        !candidate.frictionResponse.applied) {
                        const double inwardAcceleration =
                            input.ballAcceleration.x * candidate.hit->contact.normal.x +
                            input.ballAcceleration.y * candidate.hit->contact.normal.y +
                            input.ballAcceleration.z * candidate.hit->contact.normal.z;
                        if (inwardAcceleration < 0.0) {
                            std::fprintf(stderr, "WS unresolved contact tfrac=%.17g normal=(%.17g,%.17g,%.17g) inwardAcc=%.17g normalApplied=%d frictionApplied=%d\n", candidate.hit->timeFraction, candidate.hit->contact.normal.x, candidate.hit->contact.normal.y, candidate.hit->contact.normal.z, inwardAcceleration, candidate.normalResponse.applied ? 1 : 0, candidate.frictionResponse.applied ? 1 : 0);
                            throw std::invalid_argument(
                                "accelerated world step does not yet support an unresolved resting ball-player contact under inward acceleration"
                            );
                        }
                    }
                    std::fprintf(stderr, "WS candidate response processing done\n");
                }
            } else {
                const Vec3 playerDisplacement =
                    checkedDisplacement(player.body.velocity, result.remainingSeconds);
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

        std::fprintf(stderr, "WS candidate scan done found=%d plane=%d earliest=%g\n", found ? 1 : 0, selectedIsPlane ? 1 : 0, earliest);
        if (!found) {
            result.ball.center = ballEnd;
            result.ballBody.velocity = integratedBall.velocity;
            for (auto& player : result.players) {
                const Vec3 delta =
                    checkedDisplacement(player.body.velocity, result.remainingSeconds);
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
        result.ball.center = ballAtContact.position;
        result.ballBody.velocity = ballAtContact.velocity;
        for (auto& player : result.players) {
            const Vec3 delta = checkedDisplacement(player.body.velocity, advance);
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
