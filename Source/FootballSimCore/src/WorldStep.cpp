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
        const Vec3 ballEnd = addScaled(result.ball.center, result.ballBody.velocity,
                                      result.remainingSeconds);
        bool found = false;
        std::size_t selectedIndex = 0U;
        SweptBallPlayerContactResult selected{};
        double earliest = 2.0;
        bool selectedIsPlane = false;

        if (input.staticPlane && !ignoredPlaneAtCurrentTime) {
            const auto planeHit = sweepSphereAgainstPlane(
                result.ball.center, ballEnd, result.ball.radius, *input.staticPlane
            );
            if (planeHit) {
                found = true;
                earliest = planeHit->timeFraction;
                selectedIsPlane = true;
                selected.hit = planeHit;
                const CollisionBodyState staticPlaneBody{{}, 0.0};
                selected.normalResponse = resolveNormalImpulse(
                    result.ballBody, staticPlaneBody, planeHit->contact, input.restitution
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
            const auto candidate = resolveSweptBallPlayerContact(
                result.ball.center, ballEnd, result.ball.radius, player.capsule,
                playerDisplacement, result.ballBody, player.body,
                input.restitution, input.frictionCoefficient
            );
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

        if (!found) {
            result.ball.center = ballEnd;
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
        result.ball.center = addScaled(result.ball.center, result.ballBody.velocity, advance);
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
