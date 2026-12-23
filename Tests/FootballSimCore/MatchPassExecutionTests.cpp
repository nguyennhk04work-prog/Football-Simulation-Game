#include "FootballSimCore/MatchSimulation.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, const std::string& message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, const std::string& message) {
    if (!std::isfinite(actual) || std::abs(actual - expected) > 1e-9) {
        ++failures; std::cerr << "FAIL: " << message << '\n';
    }
}
void throws(const auto& function, const std::string& message) {
    try { function(); expect(false, message); } catch (const std::exception&) {}
}

MatchSimulation makeSimulation(bool receiver, bool opponent = false) {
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
    if (receiver) {
        initial.players.push_back({
            20U, {{4.0, -0.5, 0.0}, {4.0, 0.5, 0.0}, 0.25},
            {{}, 0.0}, {}, 7U
        });
    }
    if (opponent) {
        initial.players.push_back({
            30U, {{4.0, 0.7, 0.0}, {4.0, 1.7, 0.0}, 0.25},
            {{}, 0.0}, {}, 9U
        });
    }
    MatchSimulation simulation(config, initial);
    simulation.kickOff();
    (void)simulation.tick(0.5);
    return simulation;
}
PassExecutionConfig passConfig() {
    PassExecutionConfig config{};
    config.perception = {20.0, 6.28318530717958647692};
    config.selection = {{1.0, 0.0}, 0.1, 10.0, 0.1, 0.0};
    config.impulseMagnitude = 4.0;
    config.loftImpulse = 1.5;
    config.ballMass = 2.0;
    return config;
}
void successfulPassAppliesImpulseAndReleasesPossession() {
    auto simulation = makeSimulation(true);
    const auto position = simulation.ball().center;
    const auto velocity = simulation.ballBody().velocity;
    const auto result = simulation.executePass(10U, passConfig());
    expect(result.target && result.target->receiverPlayerId == 20U,
           "receiver is selected from visible teammates");
    expect(result.execution.action.applied, "non-zero pass impulse is applied");
    near(result.execution.action.velocityChange.x, 2.0, "horizontal impulse divided by mass");
    near(result.execution.action.velocityChange.y, 0.0, "impulse aims toward receiver");
    near(result.execution.action.velocityChange.z, 0.75, "caller loft impulse applied");
    near(simulation.ballBody().velocity.x, velocity.x + 2.0, "authoritative X velocity updated");
    near(simulation.ballBody().velocity.z, velocity.z + 0.75, "authoritative Z velocity updated");
    near(simulation.ball().center.x, position.x, "pass does not teleport ball");
    expect(!simulation.ballPossessionState().ownerPlayerId, "successful pass releases possession");
    expect(result.execution.possessionTransition == BallPossessionTransition::Lost,
           "pass reports possession loss");
}
void unauthorizedPassDoesNotMutate() {
    auto simulation = makeSimulation(true);
    const auto velocity = simulation.ballBody().velocity;
    throws([&] { (void)simulation.executePass(20U, passConfig()); },
           "non-owner cannot pass");
    near(simulation.ballBody().velocity.x, velocity.x, "unauthorized pass preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "unauthorized pass preserves owner");
}
void noEligibleReceiverIsNoOp() {
    auto simulation = makeSimulation(false);
    const auto velocity = simulation.ballBody().velocity;
    const auto result = simulation.executePass(10U, passConfig());
    expect(!result.target, "no eligible teammate yields no target");
    near(simulation.ballBody().velocity.x, velocity.x, "no-target pass preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "no-target pass preserves possession");
}
void opponentObstructionRejectsReceiver() {
    auto simulation = makeSimulation(true, true);
    auto config = passConfig();
    config.selection.minimumOpponentClearance = 1.5;
    const auto velocity = simulation.ballBody().velocity;
    const auto result = simulation.executePass(10U, config);
    expect(!result.target, "nearby opponent blocks pass under configured clearance");
    near(simulation.ballBody().velocity.x, velocity.x, "obstructed pass preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "obstructed pass preserves possession");
}
void invalidCalibrationFailsBeforeMutation() {
    auto simulation = makeSimulation(true);
    auto config = passConfig();
    config.impulseMagnitude = -1.0;
    const auto velocity = simulation.ballBody().velocity;
    throws([&] { (void)simulation.executePass(10U, config); },
           "negative impulse magnitude rejected");
    near(simulation.ballBody().velocity.x, velocity.x, "invalid input preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "invalid input preserves possession");
}
} // namespace

int main() {
    successfulPassAppliesImpulseAndReleasesPossession();
    unauthorizedPassDoesNotMutate();
    noEligibleReceiverIsNoOp();
    opponentObstructionRejectsReceiver();
    invalidCalibrationFailsBeforeMutation();
    if (failures != 0) {
        std::cerr << failures << " match pass execution test(s) failed\n";
        return 1;
    }
    std::cout << "Match pass execution: all tests passed\n";
    return 0;
}
