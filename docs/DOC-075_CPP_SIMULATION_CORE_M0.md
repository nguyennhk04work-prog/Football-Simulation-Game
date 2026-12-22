<!-- DOC-075 | C++ Simulation Core M0 | Phiên bản 0.1.0 | ENGINE-INDEPENDENT PROTOTYPE BASELINE -->

# DOC-075 — C++ Simulation Core: Player Motion Kernel

- Mã: DOC-075
- Phiên bản: 0.1.0
- Trạng thái: ENGINE-INDEPENDENT PROTOTYPE BASELINE; CHỜ TÍCH HỢP UNREAL

## Mục tiêu

Thiết lập một lõi C++ độc lập engine, có thể build/test bằng CMake trước khi có Unreal project. Slice đầu tiên là bộ tích phân chuyển động 2D tối giản: nhận acceleration request từ lớp điều khiển, giới hạn acceleration/speed theo config tường minh, cập nhật velocity rồi position bằng semi-implicit Euler.

## Phạm vi đã viết

- Vec2, PlayerMotionState, MovementInput, MovementConfig.
- PlayerMotionSimulator với tham số maxAcceleration/maxSpeed bắt buộc do caller cung cấp.
- Fixed-step schedule do caller quản lý; test replay sử dụng dt 1/60 giây.
- Kiểm tra input hữu hạn, dt dương và overflow state.
- CMake target và test executable độc lập engine.

## Giới hạn / không tuyên bố

- Đây chưa phải mô hình chuyển động cầu thủ chân thực, không có ma sát/phanh, hướng thân, góc quay, bước chạy, animation, va chạm, possession hoặc tương tác bóng.
- Chưa gắn thông số theo cầu thủ, thuộc tính PSCIS, OVR hoặc profile mùa.
- Các giới hạn acceleration/speed trong test chỉ là số tổng hợp để kiểm tra thuật toán, không phải chỉ tiêu bóng đá hoặc calibration.
- Chưa có Unreal Engine project/build; chưa kiểm chứng adapter, frame pacing, 22 cầu thủ hoặc hiệu năng game.
- Kernel này không thay thế game physics/locomotion cuối cùng; là một slice kiểm thử được để mở rộng từng bước.

## Tiêu chí M0

- CMake configure/build thành công trên CI Linux.
- Unit tests xác minh tích phân, clamp, momentum khi không có input, replay repeatability và invalid-input rejection.
- Giữ simulation kernel độc lập Presentation/Unreal.


## CI verification — C++ Simulation Core #1

GitHub Actions [C++ Simulation Core run #1](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51035503321) completed **SUCCESS** on commit `5dead0125fcc8b25841ee576f2fb707f2547fcf2`: CMake configure, C++20 build and CTest all passed.

This closes the portable M0 kernel build/test gate only. It does not establish Unreal Editor integration, realistic football locomotion, collision, animation, ball interaction, multi-player performance or a playable match.


## M1 locomotion foundation — heading and bounded turning

The portable kernel now also stores `headingRadians` and accepts an optional desired heading. The simulator uses the shortest angular path across the wrap boundary and limits heading change by an explicit `maxTurnRateRadiansPerSecond` configuration. A missing desired heading preserves current heading. Non-finite heading input/state and negative turn-rate configuration are rejected.

GitHub Actions [C++ Simulation Core run #2](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51035865602) completed **SUCCESS** on commit `4f63b7de34e8bcd0a7939d11edaad828a09ef11c`; CMake configure, build and CTest passed, including shortest-path, turn-rate-cap and no-target tests.

This is still a kinematic prototype component. It does not couple heading to velocity/traction, and does not yet model braking, acceleration curves, foot planting, collision, ball possession, animation or Unreal integration. No real-player tuning values have been introduced.


## M2 locomotion foundation — bounded braking/deceleration

MovementInput now includes normalized `brakingIntensity` in [0, 1], and MovementConfig includes explicit `maxBrakingDeceleration`. Braking opposes the post-acceleration velocity, reduces speed by deceleration × intensity × dt, preserves the current direction, and clamps at zero so the player cannot reverse solely because of braking. Invalid intensity and negative/non-finite braking configuration are rejected.

Synthetic unit tests cover full braking, partial braking, stop-without-reversal, normalized-input validation and invalid configuration. These values are algorithm test inputs only; they are not real-player tuning or calibrated football measurements.


## M2 braking/deceleration slice — GitHub Actions #3 SUCCESS

MovementInput now carries normalized `brakingIntensity` [0, 1], and MovementConfig carries explicit `maxBrakingDeceleration`. Braking opposes post-acceleration velocity, scales the speed reduction by intensity and timestep, preserves velocity direction and clamps at zero to prevent braking-induced reversal.

GitHub Actions [C++ Simulation Core run #3](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51036276523) completed **SUCCESS** on commit `4f20dc1d0f63ca1b7a1b919b98f77e9cd66db01f`; CMake configure, build and CTest passed, including full/partial braking, stop-without-reversal and invalid-input checks.

This remains a simplified kinematic braking rule. It does not model ground friction, traction, gait, foot planting, directional change under load, fatigue or calibrated player differences.


## M3 ball motion prototype — GitHub Actions #5 SUCCESS

A separate 3D ball-motion kernel now models semi-implicit free flight under an explicit gravity parameter and response against one horizontal ground plane. Ground contact clamps penetration, applies configurable normal restitution and tangential velocity retention. The model uses caller-supplied world units and parameters; synthetic test values are not calibration data.

GitHub Actions [C++ Simulation Core run #5](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51036729818) completed **SUCCESS** on commit `4a1d9b97400aa93e0cde48d8cff3a84bb146a5e4`. CMake configure/build passed, and CTest ran both `football_sim_core_tests` and `ball_motion_tests` successfully. The ball test executable was explicitly registered in CMake/CTest in this commit.

Scope limitations: no spin, Magnus effect, aerodynamic drag, rolling resistance, slope, irregular pitch, post/net collision, player contact, kicks, trapping or ball possession. This is not yet a complete football ball-physics model.
