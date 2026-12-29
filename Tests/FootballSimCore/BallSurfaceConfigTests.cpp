#include "FootballSimCore/BallSurfaceConfig.h"

#include <cmath>
#include <iostream>
#include <string_view>

using namespace footballsim;

namespace {
int failures = 0;
void expect(bool value, std::string_view message) {
    if (!value) { ++failures; std::cerr << "FAIL: " << message << '\n'; }
}
void near(double actual, double expected, std::string_view message) {
    expect(std::abs(actual - expected) < 1e-12, message);
}
}

int main() {
    const BallSurfaceConfig surface{0.52, 0.81, 0.17, 0.29};
    const auto motion = makeBallMotionConfig(surface, 9.81, 0.0);
    near(motion.gravityAcceleration, 9.81, "motion adapter preserves caller gravity");
    near(motion.groundHeight, 0.0, "motion adapter preserves caller ground height");
    near(motion.restitution, 0.52, "normal restitution is shared");
    near(motion.groundTangentialRetention, 0.81,
         "impact tangential retention maps only to impact retention");
    near(motion.rollingDeceleration, 0.17,
         "rolling deceleration maps only to rolling deceleration");

    WorldStepInput input{};
    input.durationSeconds = 0.1;
    input.frictionCoefficient = 0.04;
    input.maxContactIterations = 8;
    input.ballId = 42;
    input.ballAcceleration = {0.0, 0.0, -9.81};
    const auto world = applyBallSurfaceConfig(input, surface);
    near(world.restitution, 0.52, "world adapter shares normal restitution");
    near(world.frictionCoefficient, 0.29,
         "dynamic Coulomb friction maps only to impulse friction");
    near(world.durationSeconds, input.durationSeconds,
         "world adapter preserves unrelated input fields");
    expect(world.maxContactIterations == input.maxContactIterations,
           "world adapter preserves contact budget");
    expect(world.ballId == input.ballId, "world adapter preserves ball identity");
    near(world.ballAcceleration.z, input.ballAcceleration.z,
         "world adapter preserves acceleration");

    // The legacy aggregate APIs remain source-compatible and retain their
    // original parameter order and interpretation.
    const BallMotionConfig legacyMotion{9.81, 0.0, 0.5, 0.8, 0.2};
    near(legacyMotion.groundTangentialRetention, 0.8,
         "legacy BallMotion aggregate layout remains unchanged");
    near(legacyMotion.rollingDeceleration, 0.2,
         "legacy rolling parameter semantics remain unchanged");
    WorldStepInput legacyWorld{0.1, {}, {}, {}, {}, 0.5, 0.2, 4, 7};
    near(legacyWorld.frictionCoefficient, 0.2,
         "legacy WorldStep aggregate layout remains unchanged");

    if (failures != 0) return 1;
    std::cout << "BallSurfaceConfig tests passed\n";
    return 0;
}
