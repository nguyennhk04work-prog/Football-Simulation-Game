# DOC-090 — Constant-Acceleration Free-Flight Primitive

- Version: 0.1.0
- Date: 2026-12-22
- Status: IMPLEMENTED PRIMITIVE — CI #91 SUCCESS
- Related: DOC-076, DOC-088

## 1. Purpose

Provide a pure, engine-independent integration primitive for a point state under constant acceleration over a non-negative duration. It is collision-agnostic and does not schedule or resolve contacts.

## 2. Equations

For initial position p₀, velocity v₀, constant acceleration a and duration dt:

- p₁ = p₀ + v₀·dt + ½·a·dt²
- v₁ = v₀ + a·dt

The equations are applied independently to x, y and z. Units must be consistent across position, velocity, acceleration and time.

## 3. API behavior

- `integrateConstantAcceleration(state, acceleration, dtSeconds)` returns a new `BallMotionState`.
- Input position, velocity and acceleration must be finite.
- Duration must be finite and non-negative; zero duration returns the input state.
- Non-finite computed output is rejected with overflow error.
- Existing `BallMotionSimulator::step/stepWithEvents` semi-implicit Euler and ground-response behavior remains unchanged.

## 4. Verification

- Analytic three-axis position/velocity case.
- Partition invariance for constant acceleration over one second versus ten equal substeps.
- Zero-duration identity.
- Invalid duration, non-finite acceleration and overflow rejection.
- CI #90 built successfully but failed two incorrect expected Y/Z values in the test fixture. Those expected values were corrected. CI #91 SUCCESS: Configure, warning-as-error Build and 7/7 CTest suites passed.

## 5. Explicit limitations

- No collision detection, contact response or TOI calculation.
- No variable/time-dependent acceleration, drag, lift, Magnus force or rotational state.
- Not integrated into World-Step; the existing coordinator still assumes linear constant-velocity segments between contacts.
- No real-world gravity or gameplay calibration is imposed by this generic API.

## 6. Next gate

Define acceleration-aware event scheduling. In particular, a ball under constant acceleration follows a curved trajectory; a linear sphere sweep over the whole frame is not exact. Future integration must either solve supported TOI equations or use deterministic bounded substeps with documented error bounds and preserve event ordering/remainder-time guarantees.
