#include "FootballSimCore/BallPlayerContact.h"

#include <cmath>
#include <stdexcept>

namespace footballsim {

BallPlayerContactResult resolveBallPlayerContact(
    const SphereCollider& ball,
    const CapsuleCollider& player,
    const CollisionBodyState& ballBody,
    const CollisionBodyState& playerBody,
    double restitution,
    double frictionCoefficient,
    double penetrationSlop,
    double correctionPercentage
) {
    if (!ballBody.velocity.isFinite() || !playerBody.velocity.isFinite() ||
        !std::isfinite(ballBody.inverseMass) || ballBody.inverseMass < 0.0 ||
        !std::isfinite(playerBody.inverseMass) || playerBody.inverseMass < 0.0) {
        throw std::invalid_argument("body velocities must be finite and inverse masses non-negative");
    }
    if (!std::isfinite(restitution) || restitution < 0.0 || restitution > 1.0 ||
        !std::isfinite(frictionCoefficient) || frictionCoefficient < 0.0 ||
        !std::isfinite(penetrationSlop) || penetrationSlop < 0.0 ||
        !std::isfinite(correctionPercentage) ||
        correctionPercentage < 0.0 || correctionPercentage > 1.0) {
        throw std::invalid_argument("contact coefficients are outside their valid ranges");
    }

    BallPlayerContactResult result{};
    result.ballVelocity = ballBody.velocity;
    result.playerVelocity = playerBody.velocity;

    result.contact = querySphereCapsuleContact(ball, player);
    if (!result.contact) {
        return result;
    }

    result.normalResponse = resolveNormalImpulse(
        ballBody, playerBody, *result.contact, restitution
    );

    const CollisionBodyState postNormalBall{
        result.normalResponse.firstVelocity, ballBody.inverseMass
    };
    const CollisionBodyState postNormalPlayer{
        result.normalResponse.secondVelocity, playerBody.inverseMass
    };
    result.frictionResponse = resolveFrictionImpulse(
        postNormalBall, postNormalPlayer, *result.contact,
        result.normalResponse.impulseMagnitude, frictionCoefficient
    );

    result.ballVelocity = result.frictionResponse.applied
        ? result.frictionResponse.firstVelocity
        : result.normalResponse.firstVelocity;
    result.playerVelocity = result.frictionResponse.applied
        ? result.frictionResponse.secondVelocity
        : result.normalResponse.secondVelocity;

    result.positionalCorrection = computePositionalCorrection(
        ballBody.inverseMass, playerBody.inverseMass, *result.contact,
        penetrationSlop, correctionPercentage
    );
    return result;
}

SweptBallPlayerContactResult resolveSweptBallPlayerContact(
    const Vec3& ballStart,
    const Vec3& ballEnd,
    double ballRadius,
    const CapsuleCollider& playerStart,
    const Vec3& playerDisplacement,
    const CollisionBodyState& ballBody,
    const CollisionBodyState& playerBody,
    double restitution,
    double frictionCoefficient
) {
    if (!ballBody.velocity.isFinite() || !playerBody.velocity.isFinite() ||
        !std::isfinite(ballBody.inverseMass) || ballBody.inverseMass < 0.0 ||
        !std::isfinite(playerBody.inverseMass) || playerBody.inverseMass < 0.0) {
        throw std::invalid_argument("body velocities must be finite and inverse masses non-negative");
    }
    if (!std::isfinite(ballRadius) || ballRadius <= 0.0 ||
        !std::isfinite(restitution) || restitution < 0.0 || restitution > 1.0 ||
        !std::isfinite(frictionCoefficient) || frictionCoefficient < 0.0) {
        throw std::invalid_argument("swept contact parameters are outside their valid ranges");
    }

    SweptBallPlayerContactResult result{};
    result.ballVelocity = ballBody.velocity;
    result.playerVelocity = playerBody.velocity;
    result.hit = sweepSphereAgainstTranslatingCapsule(
        ballStart, ballEnd, ballRadius, playerStart, playerDisplacement
    );
    if (!result.hit) {
        return result;
    }

    result.normalResponse = resolveNormalImpulse(
        ballBody, playerBody, result.hit->contact, restitution
    );
    const CollisionBodyState postNormalBall{
        result.normalResponse.firstVelocity, ballBody.inverseMass
    };
    const CollisionBodyState postNormalPlayer{
        result.normalResponse.secondVelocity, playerBody.inverseMass
    };
    result.frictionResponse = resolveFrictionImpulse(
        postNormalBall, postNormalPlayer, result.hit->contact,
        result.normalResponse.impulseMagnitude, frictionCoefficient
    );

    result.ballVelocity = result.frictionResponse.applied
        ? result.frictionResponse.firstVelocity
        : result.normalResponse.firstVelocity;
    result.playerVelocity = result.frictionResponse.applied
        ? result.frictionResponse.secondVelocity
        : result.normalResponse.secondVelocity;
    return result;
}

}  // namespace footballsim
