#include "FootballSimCore/FootballCommandAdapter.h"

#include <cmath>
#include <exception>
#include <iostream>
#include <limits>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-8, message);
}
template <typename F> void throws(F&& f, std::string_view message) {
    try { f(); expect(false, message); } catch (const std::exception&) {}
}

FootballCommandAdapterContext context() {
    return {7U, {0.0, 0.0}, 0.0, {20.0, 8.0, 8.0, 12.0, false, 0.0}, {0.5, 2.0}};
}
FootballActionCandidate movementCandidate(FootballIntentType intent, Vec2 target) {
    return {intent, 0U, target, 1.0, 0.8, 0.0, 0.0};
}

void movementCandidateProducesBoundedWorldAcceleration() {
    auto c = context();
    const auto command = translateFootballCandidate(
        movementCandidate(FootballIntentType::Support, {10.0, 0.0}), c);
    expect(command.playerId == c.playerId, "adapter preserves player identity");
    near(command.movement.requestedAcceleration.x, 20.0,
         "movement adapter uses caller's max acceleration");
    near(command.movement.requestedAcceleration.y, 0.0,
         "movement adapter preserves target direction");
    near(command.movement.brakingIntensity, 0.0,
         "movement outside braking radius does not brake");
    expect(!command.ballAction, "movement intent emits no ball action");
    near(*command.movement.desiredHeadingRadians, 0.0,
         "movement intent faces its target");
}

void arrivalPolicyBlendsAccelerationAndBraking() {
    auto c = context();
    const auto approach = translateFootballCandidate(
        movementCandidate(FootballIntentType::Press, {1.25, 0.0}), c);
    near(approach.movement.brakingIntensity, 0.5,
         "braking ramps linearly between caller-supplied radii");
    near(approach.movement.requestedAcceleration.x, 10.0,
         "approach acceleration falls with braking blend");

    const auto arrived = translateFootballCandidate(
        movementCandidate(FootballIntentType::Recover, {0.25, 0.0}), c);
    near(arrived.movement.brakingIntensity, 1.0,
         "arrival radius requests full braking");
    near(arrived.movement.requestedAcceleration.length(), 0.0,
         "arrival radius suppresses further acceleration");
}

void localAccelerationIsConvertedFromWorldTargetDirection() {
    auto c = context();
    c.actorHeadingRadians = 1.5707963267948966;
    c.movement.accelerationUsesHeading = true;
    const auto command = translateFootballCandidate(
        movementCandidate(FootballIntentType::Cover, {10.0, 0.0}), c);
    near(command.movement.requestedAcceleration.x, 0.0,
         "world-x target converts to local zero-x at quarter-turn heading");
    near(command.movement.requestedAcceleration.y, -20.0,
         "world-x target converts to local negative-y at quarter-turn heading");
}

void passRequiresCallerSuppliedFootActionPayload() {
    auto c = context();
    auto candidate = movementCandidate(FootballIntentType::Pass, {10.0, 0.0});
    candidate.targetEntityId = 2U;
    throws([&] { (void)translateFootballCandidate(candidate, c); },
           "pass candidate without foot action is rejected");

    c.hasPossession = true;
    BallFootActionInput payload{};
    payload.action.type = BallActionType::Pass;
    payload.foot = {{0.0, -0.1, 0.0}, {0.0, 0.1, 0.0}, 0.1};
    payload.ballRadius = 0.11;
    const auto command = translateFootballCandidate(candidate, c, payload);
    expect(command.ballAction.has_value(), "pass payload is attached to MatchPlayerCommand");
    expect(command.ballAction->action.type == BallActionType::Pass,
           "pass adapter cannot silently change action type");
    near(command.movement.requestedAcceleration.length(), 0.0,
         "pass candidate does not invent a movement acceleration");

    auto stationary = c;
    stationary.movement.maxAcceleration = 0.0;
    stationary.movement.maxSpeed = 0.0;
    stationary.movement.maxBrakingDeceleration = 0.0;
    const auto stationaryPass = translateFootballCandidate(candidate, stationary, payload);
    expect(stationaryPass.ballAction.has_value(),
           "stationary player can still translate a supplied pass action");
}

void actionAndMovementIntentsCannotBeMixed() {
    auto c = context();
    BallFootActionInput payload{};
    payload.action.type = BallActionType::Pass;
    auto missingTarget = movementCandidate(FootballIntentType::Pass, {10.0, 0.0});
    throws([&] { (void)translateFootballCandidate(missingTarget, c, payload); },
           "pass intent without a target entity is rejected");
    throws([&] {
        (void)translateFootballCandidate(
            movementCandidate(FootballIntentType::Support, {10.0, 0.0}), c, payload);
    }, "movement intent rejects a ball-action payload");
    payload.action.type = BallActionType::Kick;
    auto passWithTarget = movementCandidate(FootballIntentType::Pass, {10.0, 0.0});
    passWithTarget.targetEntityId = 2U;
    throws([&] {
        (void)translateFootballCandidate(passWithTarget, c, payload);
    }, "pass intent rejects a non-pass action payload");
}


void translatedMovementCommandIsConsumedByMatchRuntime() {
    MatchState state{};
    state.ball = {99U, {{100.0, 100.0, 5.0}, 0.11}, {}, 1.0};
    for (std::uint64_t i = 0; i < 22U; ++i) {
        MatchPlayerState player{};
        player.id = i + 1U;
        player.teamId = static_cast<std::uint8_t>(i / 11U);
        player.motion.position = {static_cast<double>(i % 11U) * 4.0,
                                  static_cast<double>(i / 11U) * 20.0};
        player.movement = {20.0, 8.0, 8.0, 12.0};
        state.players.push_back(player);
    }
    const auto& player = state.players.front();
    FootballCommandAdapterContext c{
        player.id, player.motion.position, player.motion.headingRadians,
        player.movement, {0.5, 2.0}
    };
    const auto command = translateFootballCandidate(
        movementCandidate(FootballIntentType::Support, {10.0, 0.0}), c);
    const auto result = advanceMatch(state, 1.0 / 60.0, {command});
    expect(result.state.players.front().motion.position.x > state.players.front().motion.position.x,
           "MatchRuntime consumes the upstream adapter's movement command");
}



void carryRequiresPossessionAndUsesMovementChannel() {
    auto c = context();
    throws([&] {
        (void)translateFootballCandidate(
            movementCandidate(FootballIntentType::Carry, {10.0, 0.0}), c);
    }, "Carry without confirmed possession is rejected");
    c.hasPossession = true;
    const auto command = translateFootballCandidate(
        movementCandidate(FootballIntentType::Carry, {10.0, 0.0}), c);
    expect(!command.ballAction, "Carry does not invent a ball strike action");
    near(command.movement.requestedAcceleration.x, 20.0,
         "Carry uses the normal movement command channel");
}

void shootRequiresCallerSuppliedKickPayload() {
    auto c = context();
    auto candidate = movementCandidate(FootballIntentType::Shoot, {20.0, 0.0});
    throws([&] { (void)translateFootballCandidate(candidate, c); },
           "Shoot without possession/payload is rejected");
    c.hasPossession = true;
    throws([&] {
        BallFootActionInput wrong{};
        wrong.action.type = BallActionType::Pass;
        (void)translateFootballCandidate(candidate, c, wrong);
    }, "Shoot rejects a Pass payload");

    BallFootActionInput kick{};
    kick.action.type = BallActionType::Kick;
    kick.foot = {{0.0, -0.1, 0.0}, {0.0, 0.1, 0.0}, 0.1};
    kick.ballRadius = 0.11;
    const auto command = translateFootballCandidate(candidate, c, kick);
    expect(command.ballAction.has_value(), "Shoot attaches caller-supplied Kick payload");
    expect(command.ballAction->action.type == BallActionType::Kick,
           "Shoot maps to the existing Kick execution contract");
    near(*command.movement.desiredHeadingRadians, 0.0,
         "Shoot faces the supplied goal target");
}

void onBallIntentsAreNotSilentlyTranslatedAsMovementOrPass() {
    auto c = context();
    auto noPossession = c;
    noPossession.hasPossession = false;
    throws([&] {
        (void)translateFootballCandidate(
            movementCandidate(FootballIntentType::Carry, {10.0, 0.0}), noPossession);
    }, "Carry without possession is rejected");
    throws([&] {
        (void)translateFootballCandidate(
            movementCandidate(FootballIntentType::Shoot, {10.0, 0.0}), noPossession);
    }, "Shoot without possession is rejected");
}

void invalidCandidateAndContextAreRejected() {
    auto c = context();
    auto candidate = movementCandidate(FootballIntentType::Support, {10.0, 0.0});
    candidate.interceptionRisk = 1.1;
    throws([&] { (void)translateFootballCandidate(candidate, c); },
           "candidate risk outside normalized range is rejected");
    candidate = movementCandidate(FootballIntentType::Support, {10.0, 0.0});
    c.adapter.brakingRadius = c.adapter.arrivalRadius;
    throws([&] { (void)translateFootballCandidate(candidate, c); },
           "invalid arrival/braking radii are rejected");
}

}  // namespace

int main() {
    movementCandidateProducesBoundedWorldAcceleration();
    arrivalPolicyBlendsAccelerationAndBraking();
    localAccelerationIsConvertedFromWorldTargetDirection();
    passRequiresCallerSuppliedFootActionPayload();
    actionAndMovementIntentsCannotBeMixed();
    invalidCandidateAndContextAreRejected();
    onBallIntentsAreNotSilentlyTranslatedAsMovementOrPass();
    carryRequiresPossessionAndUsesMovementChannel();
    shootRequiresCallerSuppliedKickPayload();
    translatedMovementCommandIsConsumedByMatchRuntime();
    if (failures != 0) {
        std::cerr << failures << " test assertion(s) failed\n";
        return 1;
    }
    std::cout << "Football command adapter: all tests passed\n";
    return 0;
}
