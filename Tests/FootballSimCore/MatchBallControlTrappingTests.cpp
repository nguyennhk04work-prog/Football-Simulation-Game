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
TrapExecutionConfig trapConfig(double retention = 0.25) {
    return {2.0, retention};
}

void trapDampsRelativeVelocityAndRetainsPossession() {
    auto simulation = makeSimulation();
    const Vec3 positionBefore = simulation.ball().center;
    const Vec3 velocityBefore = simulation.ballBody().velocity;
    const auto player = simulation.players().front();
    const auto result = simulation.executeTrap(10U, trapConfig());
    expect(result.action.type == BallActionType::Trap, "match trap uses trap primitive");
    expect(result.action.applied, "retention below one applies control response");
    near(result.action.ball.velocity.x,
         player.body.velocity.x + (velocityBefore.x - player.body.velocity.x) * 0.25,
         "trap damps X velocity relative to authoritative player velocity");
    near(result.action.ball.velocity.y,
         player.body.velocity.y + (velocityBefore.y - player.body.velocity.y) * 0.25,
         "trap damps Y velocity relative to authoritative player velocity");
    near(simulation.ballBody().velocity.x, result.action.ball.velocity.x,
         "authoritative ball velocity updated");
    near(simulation.ball().center.x, positionBefore.x,
         "trapping does not teleport ball");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "trapping retains current possession owner");
    expect(result.possessionTransition == BallPossessionTransition::None,
           "trap emits no possession transition");
}

void unauthorizedPlayerCannotTrap() {
    auto simulation = makeSimulation(true);
    const Vec3 velocity = simulation.ballBody().velocity;
    throws([&] { (void)simulation.executeTrap(20U, trapConfig()); },
           "non-owner cannot invoke owner ball-control trap");
    near(simulation.ballBody().velocity.x, velocity.x,
         "unauthorized trap preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "unauthorized trap preserves possession");
}

void invalidCalibrationDoesNotMutate() {
    auto simulation = makeSimulation();
    const Vec3 velocity = simulation.ballBody().velocity;
    auto config = trapConfig(1.01);
    throws([&] { (void)simulation.executeTrap(10U, config); },
           "retention above one is rejected");
    near(simulation.ballBody().velocity.x, velocity.x,
         "invalid retention preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "invalid retention preserves possession");

    config = trapConfig();
    config.ballMass = 0.0;
    throws([&] { (void)simulation.executeTrap(10U, config); },
           "non-positive ball mass is rejected");
    near(simulation.ballBody().velocity.x, velocity.x,
         "invalid mass preserves velocity");
}

void fullRetentionIsNoOp() {
    auto simulation = makeSimulation();
    const Vec3 velocity = simulation.ballBody().velocity;
    const auto result = simulation.executeTrap(10U, trapConfig(1.0));
    expect(!result.action.applied, "retention one leaves relative velocity unchanged");
    near(simulation.ballBody().velocity.x, velocity.x,
         "full retention preserves velocity");
    expect(simulation.ballPossessionState().ownerPlayerId == 10U,
           "full retention preserves possession");
    expect(result.possessionTransition == BallPossessionTransition::None,
           "full retention emits no possession transition");
}
}  // namespace

int main() {
    trapDampsRelativeVelocityAndRetainsPossession();
    unauthorizedPlayerCannotTrap();
    invalidCalibrationDoesNotMutate();
    fullRetentionIsNoOp();
    if (failures != 0) {
        std::cerr << failures << " match ball-control trapping test(s) failed\\n";
        return 1;
    }
    std::cout << "Match ball-control trapping: all tests passed\\n";
    return 0;
}
