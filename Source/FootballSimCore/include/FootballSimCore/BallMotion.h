#pragma once

namespace footballsim {

struct Vec3 {
    double x{0.0};
    double y{0.0};
    double z{0.0};

    [[nodiscard]] double length() const noexcept;
    [[nodiscard]] bool isFinite() const noexcept;
};

struct BallMotionState {
    Vec3 position{};
    Vec3 velocity{};
};

// Exact constant-acceleration free-flight integration, without collision response.
[[nodiscard]] BallMotionState integrateConstantAcceleration(
    const BallMotionState& state,
    const Vec3& acceleration,
    double dtSeconds
);

struct GroundImpactEvent {
    Vec3 contactPoint{};
    Vec3 contactNormal{0.0, 0.0, 1.0};
    Vec3 incomingVelocity{};
    Vec3 outgoingVelocity{};
    // Change in velocity along the contact normal; not a physical impulse.
    double normalVelocityChange{};
};

struct BallMotionStepResult {
    BallMotionState state{};
    bool groundImpact{false};
    bool restingContact{false};
    GroundImpactEvent impactEvent{};
};

struct BallMotionConfig {
    // Explicit prototype parameters; caller supplies project/world units.
    double gravityAcceleration{};
    double groundHeight{};
    // Normal velocity retention after impact: 0 = no bounce, 1 = ideal rebound.
    double restitution{};
    // Tangential velocity retention after impact: 0 = stop, 1 = no loss.
    double groundTangentialRetention{};
    // Constant horizontal speed loss per second while resting on the ground.
    double rollingDeceleration{};
};

class BallMotionSimulator {
public:
    explicit BallMotionSimulator(BallMotionConfig config);

    // Semi-implicit Euler free-flight step followed by a single-plane ground response.
    [[nodiscard]] BallMotionState step(
        const BallMotionState& state,
        double dtSeconds
    ) const;

    // Apply a physical impulse to velocity using caller-consistent units.
    // The caller must use compatible impulse, mass and velocity units.
    [[nodiscard]] BallMotionState applyImpulse(
        const BallMotionState& state,
        const Vec3& impulse,
        double mass
    ) const;

    // Same simulation result with explicit contact-event flags for gameplay layers.
    [[nodiscard]] BallMotionStepResult stepWithEvents(
        const BallMotionState& state,
        double dtSeconds
    ) const;

    [[nodiscard]] const BallMotionConfig& config() const noexcept;

private:
    BallMotionConfig config_;
};

}  // namespace footballsim
