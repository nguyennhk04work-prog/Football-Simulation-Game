#include "FootballSimCore/MatchSimulation.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, const std::string& message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\\n'; }
}
void near(double actual, double expected, const std::string& message) {
    if (!std::isfinite(actual) || std::abs(actual - expected) > 1e-9) {
        ++failures; std::cerr << "FAIL: " << message << '\\n';
    }
}
void throws(const auto& function, const std::string& message) {
    try { function(); expect(false, message); } catch (const std::exception&) {}
}

MatchSimulation makeSimulation(bool teammate = false) {
    MatchSimulationConfig config{};
    config.match.halfDurationSeconds = 3.0;
    config.restitution = 0.0;
    config.frictionCoefficient = 0.0;
    config.maxContactIterations = 8U;
    config.ballPossession = BallPossessionConfig{0.2, 1.0, 0.5, 2.0, 0.0};
    MatchSimulationInitialState initial{};
    initial.ball = {{-1.0, 0.0, 0.0}, 0.25};
    initial.ballBody = {{2.0, 0.0, 0.0}, 1.0};
    initial.players.push_back({
        10U, {{0.0, -0.5, 0.0}, {0.0, 0.5, 0.0}, 0.25},
        {{}, 0.0}, {}, 7U
    });
    if (teammate) {
        initial.players.push_back({
            20U, {{4.0, -0.5, 0.0}, {4.0, 0.5, 0.0}, 0.25},
            {{}, 0.0}, {}, 7U
        });
    }
    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    (void)simulation.tick(0.5);
    return simulation;
}
ShotExecutionConfig shotConfig() {
    ShotExecutionConfig config{};
    config.perception = {20.0, 6.28318530717958647692};
    config.selection = {
        {1.0, 0.0}, {10.0, -2.0}, {10.0, 2.0},
        1.0, 20.0, 0.0, 0.0, 5U
    };
    config.impulseMagnitude = 4.0;
    config.loftImpulse = 1.5;
    config.ballMass = 2.0;
    return config;
}

void successfulShotUsesSelectedTargetAndReleasesPossession() {
    auto simulation = makeSimulation();
    const Vec3 positionBefore = simulation.ball().center;
    const Vec3 velocityBefore = simulation.ballBody().velocity;
    const auto result = simulation.executeShot(10U, shotConfig());
    expect(result.target.has_value(), "eligible shot target is selected");
    expect(result.execution.action.applied, "non-zero shot impulse is applied");
    if (result.target) {
        const double dx = result.target->targetPosition.x - positionBefore.x;
        const double dy = result.target->targetPosition.y - positionBefore.y;
        const double length = std::hypot(dx, dy);
        near(result.execution.action.velocityChange.x, 2.0 * dx / length,
             "horizontal shot velocity change follows selected target and explicit mass");
        near(result.execution.action.velocityChange.y, 2.0 * dy / length,
             "lateral shot velocity change follows selected target");
    }
    near(result.execution.action.velocityChange.z, 0.75,
         "caller-supplied loft impulse is divided by explicit ball mass");
    near(simulation.ballBody().velocity.x,
         velocityBefore.x + result.execution.action.velocityChange.x,
         "authoritative ball velocity receives shot impulse");
    near(simulation.ball().center.x, positionBefore.x,
         "shot execution does not teleport ball");
    expect(!simulation.ballPossessionState().ownerPlayerId,
           "successful shot releases authoritative possession");
    expect(result.execution.possessionTransition == BallPossessionTransition::Lost,
           "successful shot reports possession loss");
}

void unauthorizedShooterDoesNotMutate() {
    auto simulation = makeSimulation(true);
    const Vec3 velocity = simulation.ballBody().velocity;
    throws([&] { (void)simulation.executeShot(20U, shotConfig()); },
           "non-owner cannot shoot");
    near(simulation.ballBody().velocity.x, velocity.x,
         "unauthorized shot preserves ball velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "unauthorized shot preserves possession");
}

void noEligibleTargetIsNoOp() {
    auto simulation = makeSimulation();
    auto config = shotConfig();
    config.selection.minimumShotDistance = 100.0;
    config.selection.maximumShotDistance = 200.0;
    const Vec3 velocity = simulation.ballBody().velocity;
    const auto result = simulation.executeShot(10U, config);
    expect(!result.target, "distance constraints can reject every target");
    near(simulation.ballBody().velocity.x, velocity.x,
         "no-target shot preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "no-target shot preserves possession");
}

void invalidCalibrationFailsBeforeMutation() {
    auto simulation = makeSimulation();
    auto config = shotConfig();
    config.impulseMagnitude = -1.0;
    const Vec3 velocity = simulation.ballBody().velocity;
    throws([&] { (void)simulation.executeShot(10U, config); },
           "negative shot impulse calibration is rejected");
    near(simulation.ballBody().velocity.x, velocity.x,
         "invalid shot calibration preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "invalid shot calibration preserves possession");
}

void zeroImpulsePreservesPossession() {
    auto simulation = makeSimulation();
    auto config = shotConfig();
    config.impulseMagnitude = 0.0;
    config.loftImpulse = 0.0;
    const Vec3 velocity = simulation.ballBody().velocity;
    const auto result = simulation.executeShot(10U, config);
    expect(result.target.has_value(), "zero-impulse shot still has a geometric target");
    expect(!result.execution.action.applied, "zero impulse is a physical no-op");
    near(simulation.ballBody().velocity.x, velocity.x,
         "zero impulse preserves ball velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "zero impulse preserves possession");
    expect(result.execution.possessionTransition == BallPossessionTransition::None,
           "zero impulse emits no possession transition");
}
}  // namespace

int main() {
    successfulShotUsesSelectedTargetAndReleasesPossession();
    unauthorizedShooterDoesNotMutate();
    noEligibleTargetIsNoOp();
    invalidCalibrationFailsBeforeMutation();
    zeroImpulsePreservesPossession();
    if (failures != 0) {
        std::cerr << failures << " match shooting execution test(s) failed\\n";
        return 1;
    }
    std::cout << "Match shooting execution: all tests passed\\n";
    return 0;
}
