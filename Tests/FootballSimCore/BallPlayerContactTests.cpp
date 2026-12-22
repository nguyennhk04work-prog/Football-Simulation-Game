#include "FootballSimCore/BallPlayerContact.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <string_view>

using footballsim::CapsuleCollider;
using footballsim::CollisionBodyState;
using footballsim::SphereCollider;
using footballsim::resolveBallPlayerContact;
using footballsim::resolveSweptBallPlayerContact;

namespace {
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << message << '\n';
    }
}

void expectNear(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-9, message);
}

template <typename Callable>
void expectThrows(Callable&& callable, std::string_view message) {
    try {
        callable();
        expect(false, message);
    } catch (const std::exception&) {
    }
}

void testApproachingBallContactsPlayerCapsule() {
    const auto result = resolveBallPlayerContact(
        {{-0.8, 0.0, 0.0}, 0.5},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.5},
        {{2.0, 1.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        0.0, 0.4, 0.0, 0.8
    );
    expect(result.contact.has_value(), "overlapping ball and player capsule produce contact");
    expect(result.normalResponse.applied, "approaching ball receives normal response");
    expectNear(result.contact->normal.x, -1.0, "contact normal points from player toward ball");
    expectNear(result.ballVelocity.x, 1.0, "normal impulse shares incoming speed for equal masses");
    expectNear(result.playerVelocity.x, 1.0, "player receives normal collision velocity");
    expect(result.positionalCorrection.applied, "overlap produces positional correction");
}

void testNoContactLeavesVelocitiesUnchanged() {
    const auto result = resolveBallPlayerContact(
        {{-2.0, 0.0, 0.0}, 0.5},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.5},
        {{3.0, 0.0, 0.0}, 1.0},
        {{-1.0, 0.0, 0.0}, 1.0},
        0.2, 0.5, 0.01, 0.8
    );
    expect(!result.contact.has_value(), "separated ball and player have no contact");
    expectNear(result.ballVelocity.x, 3.0, "no-contact ball velocity is unchanged");
    expectNear(result.playerVelocity.x, -1.0, "no-contact player velocity is unchanged");
    expect(!result.normalResponse.applied, "no-contact pair receives no impulse");
}

void testSeparatingContactDoesNotReceiveImpulse() {
    const auto result = resolveBallPlayerContact(
        {{-0.8, 0.0, 0.0}, 0.5},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.5},
        {{-2.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        0.2, 0.5, 0.0, 0.8
    );
    expect(result.contact.has_value(), "separating pair still reports geometric contact");
    expect(!result.normalResponse.applied, "separating contact receives no normal impulse");
    expectNear(result.ballVelocity.x, -2.0, "separating ball velocity remains unchanged");
}

void testStaticPlayerReceivesNoVelocityChange() {
    const auto result = resolveBallPlayerContact(
        {{-0.8, 0.0, 0.0}, 0.5},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.5},
        {{2.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 0.0},
        0.0, 0.3, 0.0, 0.8
    );
    expect(result.normalResponse.applied, "dynamic ball responds to static player");
    expectNear(result.playerVelocity.x, 0.0, "static player velocity remains unchanged");
    expectNear(result.ballVelocity.x, 0.0, "inelastic response stops ball normal motion");
    expectNear(result.positionalCorrection.secondOffset.x, 0.0,
               "static player receives no positional offset");
}

void testTangentialFrictionUsesPostNormalVelocity() {
    const auto result = resolveBallPlayerContact(
        {{-0.8, 0.0, 0.0}, 0.5},
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.5},
        {{2.0, 2.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        0.0, 0.5, 0.0, 0.8
    );
    expect(result.frictionResponse.applied, "tangential contact motion receives friction");
    expectNear(result.ballVelocity.x, 1.0, "friction does not alter post-normal velocity");
    expectNear(result.ballVelocity.y, 1.5, "friction reduces ball tangential velocity");
    expectNear(result.playerVelocity.y, 0.5, "friction transfers tangential velocity to player");
}


void testSweptFastBallReceivesPlayerCapsuleImpactResponse() {
    const auto result = resolveSweptBallPlayerContact(
        {-5.0, 0.0, 0.0}, {5.0, 0.0, 0.0}, 0.25,
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
        {},
        {{10.0, 0.0, 0.0}, 1.0},
        {{0.0, 0.0, 0.0}, 1.0},
        0.0, 0.0
    );
    expect(result.hit.has_value(), "swept fast ball detects player capsule impact");
    expectNear(result.hit->timeFraction, 0.45, "swept ball impact time is reported");
    expect(result.normalResponse.applied, "approaching swept impact resolves normal impulse");
    expectNear(result.ballVelocity.x, 5.0, "ball receives equal-mass inelastic impact response");
    expectNear(result.playerVelocity.x, 5.0, "player receives equal-mass inelastic impact response");
}

void testSweptMovingPlayerCanStrikeStationaryBall() {
    const auto result = resolveSweptBallPlayerContact(
        {}, {}, 0.25,
        {{5.0, -1.0, 0.0}, {5.0, 1.0, 0.0}, 0.25},
        {-10.0, 0.0, 0.0},
        {{}, 1.0},
        {{-10.0, 0.0, 0.0}, 1.0},
        0.0, 0.0
    );
    expect(result.hit.has_value(), "moving player capsule detects stationary ball");
    expect(result.normalResponse.applied, "moving player impact resolves impulse");
    expectNear(result.ballVelocity.x, -5.0, "stationary ball receives moving player impact velocity");
    expectNear(result.playerVelocity.x, -5.0, "player receives equal-mass impact response");
}



void testSweptImpactRestitutionAgainstStaticPlayer() {
    const auto result = resolveSweptBallPlayerContact(
        {-5.0, 0.0, 0.0}, {5.0, 0.0, 0.0}, 0.25,
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
        {},
        {{10.0, 0.0, 0.0}, 1.0},
        {{}, 0.0},
        0.5, 0.0
    );
    expect(result.hit.has_value(), "swept ball detects static player impact");
    expect(result.normalResponse.applied, "static player impact applies normal impulse");
    expectNear(result.ballVelocity.x, -5.0, "restitution produces expected rebound velocity");
    expectNear(result.playerVelocity.x, 0.0, "static player velocity remains unchanged");
}

void testSweptImpactFrictionUsesPostNormalRelativeVelocity() {
    const auto result = resolveSweptBallPlayerContact(
        {-5.0, 0.0, 0.0}, {5.0, 0.0, 0.0}, 0.25,
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
        {},
        {{10.0, 2.0, 0.0}, 1.0},
        {{}, 1.0},
        0.0, 0.5
    );
    expect(result.hit.has_value(), "swept impact with tangential motion is detected");
    expect(result.normalResponse.applied, "swept impact applies normal response before friction");
    expect(result.frictionResponse.applied, "swept impact applies Coulomb tangential friction");
    expectNear(result.ballVelocity.x, 5.0, "swept friction preserves post-normal ball x velocity");
    expectNear(result.ballVelocity.y, 1.0, "swept friction reduces ball tangential velocity");
    expectNear(result.playerVelocity.y, 1.0, "swept friction transfers tangential velocity to player");
}

void testSweptMissLeavesBodyVelocitiesUnchanged() {
    const auto result = resolveSweptBallPlayerContact(
        {-5.0, 2.0, 0.0}, {5.0, 2.0, 0.0}, 0.25,
        {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.25},
        {},
        {{10.0, 1.0, 0.0}, 1.0},
        {{}, 1.0},
        0.0, 0.0
    );
    expect(!result.hit.has_value(), "swept path outside combined radii has no contact");
    expect(!result.normalResponse.applied, "swept miss applies no impulse");
    expectNear(result.ballVelocity.x, 10.0, "swept miss preserves ball velocity");
    expectNear(result.playerVelocity.x, 0.0, "swept miss preserves player velocity");
}

void testInvalidParametersAreRejectedWithoutContact() {
    expectThrows([] {
        (void)resolveBallPlayerContact(
            {{-2.0, 0.0, 0.0}, 0.5},
            {{0.0, -1.0, 0.0}, {0.0, 1.0, 0.0}, 0.5},
            {{}, 1.0}, {{}, 1.0}, 0.2, -0.1, 0.0, 0.8
        );
    }, "negative friction is rejected even when shapes do not touch");
}

}  // namespace

int main() {
    testApproachingBallContactsPlayerCapsule();
    testNoContactLeavesVelocitiesUnchanged();
    testSeparatingContactDoesNotReceiveImpulse();
    testStaticPlayerReceivesNoVelocityChange();
    testTangentialFrictionUsesPostNormalVelocity();
    testInvalidParametersAreRejectedWithoutContact();
    testSweptFastBallReceivesPlayerCapsuleImpactResponse();
    testSweptMovingPlayerCanStrikeStationaryBall();
    testSweptMissLeavesBodyVelocitiesUnchanged();
    testSweptImpactFrictionUsesPostNormalRelativeVelocity();
    testSweptImpactRestitutionAgainstStaticPlayer();

    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\\n";
        return 1;
    }
    std::cout << "Ball-player contact: all tests passed\\n";
    return 0;
}
