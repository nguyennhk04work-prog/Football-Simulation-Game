# DOC-098 — Coupled dynamic persistent support for ball-player contacts

- **Mã tài liệu:** DOC-098
- **Phiên bản:** 0.1.0
- **Ngày:** 2026-12-22
- **Trạng thái:** ĐÃ DUYỆT PHẠM VI — CHỜ IMPLEMENTATION VÀ VERIFICATION
- **Phụ thuộc:** DOC-093, DOC-095, DOC-097, DEC-030

## 1. Mục tiêu

Mở rộng persistent support từ capsule prescribed/kinematic (`inverseMass == 0`) sang cầu thủ động có `inverseMass > 0`, để bóng và cầu thủ cùng nhận gia tốc hỗ trợ theo định luật phản lực, không coi cầu thủ động như vật cản bất động.

DOC-098 là đề xuất cho support force/acceleration liên tục. Không thay đổi DOC-096 impact impulse path và không thêm friction.

## 2. Trạng thái hiện tại

- DOC-097 phase 1 đã xử lý persistent support của prescribed translating capsules (`inverseMass == 0`) bằng support acceleration projection, certified geometry enclosure và atomic commit.
- `WorldPlayerBody` hiện có velocity và inverse mass nhưng chưa có external acceleration state.
- World-Step chỉ tích phân gia tốc cho bóng; player capsules hiện tịnh tiến tuyến tính theo velocity.
- Nếu một dynamic player cần phản lực để đỡ bóng, DOC-097 chủ động fail-closed vì nếu chỉ sửa vận tốc bóng thì sẽ vi phạm động lượng; nếu coi player đứng yên thì sai động lực học.
- Certified sphere/capsule geometry hiện hỗ trợ sphere acceleration và capsule constant velocity; chưa có capsule translational acceleration.

## 3. Phạm vi phase đầu đề xuất

- Một ball sphere và một hoặc nhiều player capsules không xoay.
- Dynamic support chỉ hoạt động khi ball và mọi target có effective inverse mass hợp lệ; nếu một constraint có tổng inverse mass bằng 0 thì fail-closed.
- Player có external acceleration do caller cung cấp; support acceleration được giải riêng, không ghi đè external acceleration.
- Mỗi support constraint dùng unilateral normal condition:
  `dot(aBall - aPlayer, normal) >= 0`, với support multiplier không âm.
- Solver giải coupled acceleration cho ball và toàn bộ dynamic player targets. Cùng một ball velocity/acceleration snapshot được dùng xuyên suốt manifold.
- Hình học được chứng nhận trong relative frame với relative velocity và relative acceleration của ball so với capsule.
- Support interval caller-supplied; mọi body position, velocity, capsule translation và elapsed/remaining time chỉ commit sau khi geometry + solver + time gates đều pass.
- Kinematic supports của DOC-097 vẫn hoạt động như trường hợp inverse mass bằng 0 trong cùng solver nếu được Project Owner chấp thuận; nếu không, giữ hai adapter riêng.
- Không friction, không positional correction, không angular response và không animation/rig reaction.

## 4. Mô hình solver đề xuất

Với contact i có normal n_i từ capsule tới bóng và support multiplier λ_i >= 0:

- Ball acceleration: `aBall = aBallExternal + inverseMassBall * Σ(λ_i * n_i)`.
- Player j acceleration: `aPlayer_j = aPlayerExternal_j - inverseMassPlayer_j * Σ(λ_i * n_i)` cho các contacts thuộc cùng player.
- Constraint: relative normal acceleration không âm; complementarity giữa λ_i và residual phải được kiểm tra.
- Effective inverse mass mỗi contact là `inverseMassBall + inverseMassPlayer_j`.
- PGS chạy theo thứ tự stable player ID/feature ID, caller-supplied iteration budget và residual tolerance.
- Nếu solver không hội tụ, không có body velocity/position nào được cập nhật.

Đây là mô hình force/acceleration cho interval, không phải impact impulse. Không phát WorldContactEvent cho persistent support.

## 5. Certified geometry cần mở rộng

DOC-095 primitive hiện mô hình sphere gia tốc không đổi so với capsule tịnh tiến đều. Phase đầu không cần thay đổi primitive: chuyển sang hệ quy chiếu tịnh tiến của từng capsule, dùng relative initial velocity và relative acceleration (ball acceleration trừ player acceleration), capsule velocity bằng zero và giữ nguyên hình học capsule tại đầu interval.

Enclosure phải kiểm tra contact normal/point deviation và signed separation trên toàn proposed interval. Không dùng normal đầu interval như hằng số nếu deviation chưa được chứng nhận. Nếu một contact geometry không đạt, toàn manifold không commit. Cách dùng relative frame này không mô hình capsule rotation hoặc angular response.

## 6. API/config candidate

- Mở rộng `WorldPlayerBody` bằng external acceleration do caller cung cấp, hoặc một input acceleration map tách biệt nếu giữ data model hiện tại ổn định hơn.
- Mở rộng persistent support config với maximum support interval, relative normal-speed tolerance, geometry tolerances, solver residual tolerance và iteration budget.
- Không tạo default world-space tolerance, support duration hay solver tuning.
- Tất cả vector, inverse mass, thời gian và tolerance phải finite; inverse mass không âm; effective inverse mass mỗi dynamic constraint phải dương.
- Giữ source compatibility của aggregate initialization nếu có thể; nếu không thể, ghi rõ migration và cập nhật toàn bộ call sites/tests.

## 7. Kiểm thử bắt buộc

1. Một dynamic player đỡ bóng dưới trọng lực: cả ball và player nhận gia tốc hỗ trợ đúng chiều, không xuyên.
2. Hai dynamic players cùng đỡ bóng: coupled solver thỏa mọi unilateral normal constraints.
3. External player acceleration được cộng đúng, không bị support force ghi đè.
4. Với external acceleration bằng 0, tổng momentum change do internal support force bảo toàn trong sai số số học đã quy định.
5. Kinematic player (`inverseMass == 0`) tái hiện DOC-097 behavior.
6. Ball hoặc player inverse mass bằng 0 xử lý đúng; effective inverse mass bằng 0 fail-closed.
7. Separating contact không nhận support force giả.
8. Mixed plane/player support tiếp tục fail-closed.
9. Geometry enclosure không đạt: không body/time partial commit.
10. Solver non-convergence và contact budget exhaustion: không body/time partial commit.
11. Input permutation không đổi acceleration/velocity cuối và stable support ordering.
12. Regression DOC-096 impacts, DOC-097 kinematic supports, non-accelerated path và time conservation không đổi.
13. GCC, Clang, MSVC warning-as-error và toàn bộ CTest suites pass.

## 8. Rủi ro và giới hạn

- **Thiếu player acceleration state:** không được giả định player chỉ có velocity nếu caller có external acceleration.
- **Coupled constraints:** một support force tác động lên ball và player, có thể ảnh hưởng các contact khác cùng manifold; solver phải giải coupled, không giải độc lập từng cặp.
- **Momentum:** không được cập nhật ball mà bỏ qua phản lực player.
- **Geometry interval dependency:** relative-frame enclosure cần tránh interval widening giả khi bodies có acceleration tương quan.
- **Dynamic support transition:** khi contact tách ra hoặc impact mới xuất hiện, chuyển đúng về CCD/impact path; nếu không chứng nhận được thì fail-closed.
- **Gameplay semantics:** capsule translational acceleration chưa tương đương articulated body/foot contact; không được tuyên bố mô phỏng lực chân hoặc animation thực.
- Không bao gồm friction, rolling, spin, Magnus, angular response, capsule rotation, positional correction, foot/leg rig mapping hoặc gameplay calibration.

## 9. Quyết định Project Owner — 2026-12-22

1. Chấp thuận mô hình coupled support acceleration với unilateral normal constraints và support multipliers không âm, cập nhật đồng thời ball + dynamic player.
2. Chấp thuận bổ sung external acceleration do caller cung cấp cho player bodies; support acceleration không ghi đè external acceleration.
3. Chấp thuận mở rộng DOC-095 geometry enclosure sang capsule translational acceleration và relative-frame certification trên toàn support interval.
4. Chấp thuận giữ friction, positional correction, angular response và articulated/animation reaction ngoài phạm vi phase đầu.
5. Chấp thuận fail-closed cho effective inverse mass bằng 0, mixed plane/player support, geometry/solver uncertainty; không partial body/time commit.
6. Chấp thuận dùng caller-supplied support interval, normal-speed threshold, geometry tolerances, residual tolerance và solver budget; không tự đặt defaults.

**Quyết định:** Project Owner đã duyệt cả 6 nguyên tắc của DOC-098 ngày 2026-12-22. Cho phép triển khai phase đầu theo đúng giới hạn trên.

**Ranh giới nghiệm thu:** Việc duyệt phạm vi không đồng nghĩa dynamic player support đã được triển khai, kiểm thử hoặc nghiệm thu. Runtime chỉ được bật sau khi coupled solver, relative-frame geometry certification, atomic World-Step commit, regression và CI GCC/Clang/MSVC đều đạt.

## 10. Implementation phase 1 — standalone coupled support solver (2026-12-22)

- Added `CoupledSupportConstraint`, `CoupledSupportAccelerationResult` and `solveCoupledSupportAcceleration()` to the C++ contact-manifold layer.
- Implemented deterministic projected Gauss-Seidel over unilateral relative-normal-acceleration constraints. Each support multiplier is non-negative; the ball and target receive equal/opposite internal support-force contributions scaled by their inverse masses.
- Contact features sharing `(targetKind, targetId)` share one target acceleration state. Conflicting inverse-mass or external-acceleration snapshots are rejected.
- Caller-supplied external acceleration is retained for both ball and target; the solver does not mutate input bodies and does not integrate positions or velocities.
- Added regression coverage for coupled dynamic response, preservation of external target acceleration, multiple features sharing one target, input permutation, zero effective inverse mass and inconsistent target snapshots.
- **Not yet integrated into World-Step.** No runtime behavior changes; DOC-097 kinematic support remains the only enabled persistent player-support path.
- Three-toolchain CI and World-Step integration/certified relative-frame interval gates remain pending. This phase is not yet accepted as runtime functionality.

## 11. Implementation phase 2 — World-Step candidate integration (2026-12-22)

- Added caller-supplied `WorldPlayerBody::externalAcceleration`; existing aggregate initializers remain source-compatible because the field is appended.
- Replaced the player persistent-support adapter with the coupled support solver for initial touching contacts. The solver now updates ball and dynamic player acceleration together, including prescribed/kinematic targets as inverse-mass-zero cases.
- Uses DOC-095 enclosure in each capsule's translating reference frame: relative velocity and relative acceleration are certified over the complete caller-bounded support interval with no capsule rotation.
- Precomputes ball position/velocity, all player capsule translations and velocities before the atomic World-Step commit. Persistent support emits no impact event.
- Added World-Step regressions for one dynamic player, caller-supplied player external acceleration, two dynamic players pressing the ball from opposite sides, and unsupported accelerated-player motion.
- Accelerated player motion outside an initial certified support set returns `NumericalUncertainty`; it is not silently integrated or ignored because accelerated-target CCD is not part of this phase.
- Mixed static-plane/player support remains fail-closed. Friction, angular response, capsule rotation, positional correction and articulated reaction remain out of scope.
- The earlier CI run on commit `8391fd08c3f4b50d4e0e9dd226895d53a6d3f434` failed because the pre-update regression still expected dynamic-player support to be rejected. The test was replaced with the new approved behavior in a later commit; this historical failure is not evidence about the latest branch head.
- GitHub Actions run [51104098923](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51104098923) SUCCESS on commit `b309246c9d7d4434ce742b584ac35901a8af1b69`: GCC, Clang and MSVC Build PASS; all 11/11 CTest suites PASS.
- **Status:** implementation candidate; GCC/Clang/MSVC and 11/11 CTest PASS on run 51104098923. Not merged; gameplay calibration and the explicitly excluded physics features remain open.
