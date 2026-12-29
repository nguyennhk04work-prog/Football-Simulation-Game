#pragma once

#include <optional>
#include <stdexcept>

namespace footballsim {

struct Vec2 {
    double x{0.0};
    double y{0.0};

    [[nodiscard]] double length() const noexcept;
    [[nodiscard]] bool isFinite() const noexcept;
};

struct PlayerMotionState {
    Vec2 position{};
    Vec2 velocity{};
    double headingRadians{0.0};
};

struct MovementInput {
    // Acceleration request in world space unless MovementConfig enables local-space input.
    // This is not a player attribute or a directly applied velocity.
    Vec2 requestedAcceleration{};
    std::optional<double> desiredHeadingRadians{};
    // Normalized braking request in [0, 1]. Zero means no active braking.
    double brakingIntensity{0.0};
};

struct MovementConfig {
    // Explicit prototype parameters. No football/player defaults are implied.
    double maxAcceleration{};
    double maxSpeed{};
    double maxTurnRateRadiansPerSecond{};
    double maxBrakingDeceleration{};
    // Optional local-control mode: rotate requestedAcceleration by current heading.
    // False preserves the original world-space input contract.
    bool accelerationUsesHeading{false};
    // Passive speed loss in m/s^2 when no acceleration or active braking is requested.
    // Zero preserves momentum and existing behavior.
    double naturalDeceleration{0.0};
};

class PlayerMotionSimulator {
public:
    explicit PlayerMotionSimulator(MovementConfig config);

    // One deterministic semi-implicit Euler step.
    // The caller owns the fixed-step schedule and supplies a positive dt.
    [[nodiscard]] PlayerMotionState step(
        const PlayerMotionState& state,
        const MovementInput& input,
        double dtSeconds
    ) const;

    [[nodiscard]] const MovementConfig& config() const noexcept;

private:
    MovementConfig config_;
};

}  // namespace footballsim
