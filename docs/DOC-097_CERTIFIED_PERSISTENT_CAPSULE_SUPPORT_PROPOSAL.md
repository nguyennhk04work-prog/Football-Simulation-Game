# DOC-097 — Certified persistent support for translating player capsules

- **Mã tài liệu:** DOC-097
- **Phiên bản:** 0.4.0
- **Ngày:** 2026-12-22
- **Trạng thái:** PHASE 1 IMPLEMENTED CANDIDATE — CI GCC/CLANG/MSVC PASS
- **Phụ thuộc:** DOC-093, DOC-094, DOC-095, DOC-096, DEC-030

## 1. Mục tiêu

Thiết kế bước tiếp theo sau DOC-096: xử lý trường hợp bóng đã tiếp xúc và tiếp tục được đỡ bởi một hoặc nhiều capsule cầu thủ đang tịnh tiến đều, trong khi bóng chịu gia tốc không đổi (ví dụ trọng lực), mà không tạo impact event lặp, xuyên vật thể hoặc âm thầm tiêu thụ thời gian khi phép chứng nhận thất bại.

DOC-097 chỉ đề xuất persistent support. Nó không mở rộng impact manifold đã được triển khai trong DOC-096 và không tuyên bố có ma sát đa tiếp xúc.

## 2. Trạng thái hiện tại

- DOC-096 phase 1 tích hợp accelerated impact manifold cho nhiều player capsules: certified TOI cluster → shared-time geometry → normal PGS → atomic commit.
- World-Step hiện có support-acceleration solver cho các contact normal tĩnh/constant-velocity, nhưng nhánh đang dùng chỉ xử lý static plane khi không có player.
- Accelerated ball-player contact còn fail-closed nếu có tiếp xúc ban đầu không tạo impulse trong khi gia tốc hướng vào capsule.
- Player body có velocity và inverse mass, nhưng chưa có player acceleration integration. Vì vậy không thể giả định một player có inverse mass dương sẽ nhận được lực support liên tục mà vẫn giữ đúng động lực học.
- Geometry enclosure hiện hỗ trợ sphere gia tốc không đổi so với capsule tịnh tiến đều, không xoay, với deviation/residual tolerances do caller cung cấp.

## 3. Phạm vi phase đầu được đề xuất

- Một ball sphere và một hoặc nhiều player capsules tịnh tiến tuyến tính, không xoay.
- Chỉ support target có inverse mass bằng 0 (static/kinematic prescribed motion). Player có inverse mass dương tiếp tục fail-closed cho persistent support cho đến khi có mô hình tích phân gia tốc/force cho player.
- Chỉ tiếp nhận support đã tồn tại tại đầu interval. Va chạm mới vẫn đi qua DOC-096 impact path.
- Dùng normal support acceleration projection; không tạo friction impulse, không positional correction và không thay đổi tangential velocity bằng một ma sát giả lập.
- Mọi support candidate phải vượt certified contact geometry enclosure. Nếu một support không đạt, hủy toàn bộ support set.
- Không trộn static-plane support với player-capsule support trong phase này; mixed support set tiếp tục fail-closed.

## 4. Quy trình đề xuất

1. **Gather current supports:** từ snapshot World-Step, lấy các player capsule đủ collision filter có thể đang chạm bóng. Không mutate.
2. **Certify contact geometry:** dùng geometry enclosure tại đầu interval và/hoặc trên proposed support interval để kiểm tra contact point, normal deviation và signed-separation residual bằng tolerances caller cung cấp.
3. **Validate support kinematics:** chỉ chấp nhận prescribed constant capsule velocity; yêu cầu relative normal speed phù hợp ngưỡng caller cung cấp. Nếu đang có inward impact velocity, quay lại DOC-096 impact solver thay vì gọi support solver.
4. **Solve support acceleration:** gọi support-acceleration projection trên toàn bộ representative normals đã được chứng nhận. Bộ giải phải hội tụ trong caller-supplied iteration budget và residual tolerance.
5. **Certify proposed interval:** dùng acceleration đã chiếu để enclosure sphere/capsule geometry trên interval được caller cho phép. Nếu deviation hoặc signed-separation bound vượt tolerance, không commit interval đó.
6. **Atomic commit:** chỉ khi mọi support geometry và support solver đều pass mới advance ball/player capsules, cập nhật ball velocity và elapsed/remaining time. Resting support không phát impact event giả.
7. **Re-query:** sau interval đã commit, tìm impact/support tiếp theo. Nếu không thể chứng nhận interval kế tiếp, trả NumericalUncertainty và giữ nguyên phần thời gian chưa xử lý.

## 5. Caller-supplied configuration

Không tự đặt product/world-space tuning. API candidate cần nhận rõ:
- maximum support interval duration hoặc subdivision budget;
- geometry tolerances của DOC-095;
- maximum relative normal-speed tolerance để phân biệt resting support với impact;
- support acceleration residual tolerance;
- support solver iteration budget;
- temporal hull/deviation limits nếu enclosure cần chia interval.

Thiếu, không hữu hạn hoặc không hợp lệ phải fail closed hoặc input validation error theo contract; không tự thay bằng default.

## 6. Ngoài phạm vi

- Persistent support của player có inverse mass dương/dynamic player.
- Player acceleration, reaction force, articulated body response hoặc animation-driven compliance.
- Multi-contact friction, static/dynamic friction split, rolling resistance, spin hoặc Magnus effect.
- Capsule rotation, angular response, foot/leg rig mapping.
- StaticPlane + PlayerCapsule mixed support.
- Positional correction/penetration recovery.
- Empirical tuning theo kích thước sân, quả bóng, giày hoặc cầu thủ.
- Production gameplay acceptance.

## 7. Kiểm thử bắt buộc

1. Một kinematic capsule đỡ bóng dưới gia tốc hướng vào: không xuyên và không phát impact event lặp.
2. Nhiều kinematic capsules cùng đỡ bóng: support acceleration thỏa tất cả unilateral normal constraints.
3. Capsule translation theo prescribed velocity: kết quả giữ đúng trong relative frame.
4. Gia tốc tách khỏi support: không tạo support impulse/acceleration giả.
5. Relative normal speed vượt ngưỡng resting: không phân loại nhầm thành persistent support; quay lại impact path hoặc fail closed.
6. Một geometry enclosure fail: toàn bộ support set không commit.
7. Support solver không hội tụ: không partial acceleration/state/time commit.
8. Interval enclosure không đạt deviation/residual: giữ nguyên remaining time.
9. Mixed plane/player support: fail-closed.
10. Dynamic player support: fail-closed trong phase đầu.
11. Input permutation không đổi kết quả và ordering event (nếu có).
12. Regression DOC-096 multi-impact, single-contact, non-accelerated và time conservation không đổi.
13. GCC, Clang, MSVC warning-as-error và toàn bộ CTest suite pass.

## 8. Rủi ro

- **Normal thay đổi khi capsule trượt tương đối:** cần enclosure trên proposed interval; không được giữ normal đầu interval như một hằng số nếu deviation chưa được chứng nhận.
- **Dynamic target thiếu acceleration state:** giới hạn inverse mass bằng 0 trong phase đầu để không tạo phản lực không nhất quán.
- **Resting bị nhầm thành impact:** dùng relative normal-speed tolerance caller-supplied và tách rõ DOC-096 impact path.
- **Partial support application:** gather/certify/solve trước, commit một lần.
- **Tuning chưa hiệu chuẩn:** không thêm defaults cho world units hoặc support interval.

## 9. Nội dung Project Owner đã duyệt (2026-12-22)

1. Chấp thuận phase đầu chỉ persistent support với player capsules inverseMass = 0, tịnh tiến đều, không xoay; dynamic player support tiếp tục fail-closed.
2. Chấp thuận dùng certified geometry enclosure trên proposed support interval cùng caller-supplied tolerances.
3. Chấp thuận support acceleration projection theo toàn bộ normal manifold; không thêm multi-contact friction hoặc positional correction.
4. Chấp thuận transaction model gather → certify → solve → certify interval → atomic commit; khi một gate fail thì không advance thời gian.
5. Chấp thuận không có default support duration, relative-speed threshold, geometry tolerance hoặc solver tuning trước world-scale calibration.

**Lưu ý:** Project Owner đã duyệt phạm vi phase đầu. Việc triển khai hiện đang được kiểm thử; chưa tuyên bố nghiệm thu cho đến khi CI GCC/Clang/MSVC và các regression bắt buộc hoàn tất.

## 10. Kết quả triển khai phase 1 (2026-12-22)

Đã thêm `WorldStepPersistentSupportConfig` và nhánh persistent support vào `stepWorld`. Cấu hình yêu cầu caller cung cấp maximum support interval, relative normal-speed tolerance, geometry tolerances, support solver iteration budget và residual tolerance; không có product/world-scale default.

Triển khai:
- Gather các initial touching contacts qua collision filter và kiểm tra hình học ban đầu bằng certified sphere/capsule enclosure.
- Chỉ chấp nhận prescribed translating capsules có `inverseMass == 0`; inward impact velocity hoặc dynamic-player support cần phản lực đều fail-closed.
- Solve support acceleration trên toàn bộ normal set đã xác nhận.
- Certify proposed interval trong hệ quy chiếu capsule tịnh tiến để giữ tương quan vận tốc giữa bóng và target, tránh interval widening giả do trừ hai tọa độ thế giới độc lập.
- Chỉ commit ball state, capsule translations và elapsed/remaining time sau khi tất cả support geometry và solver gates pass. Persistent support không phát impact event.
- Mixed static-plane/player support fail-closed.

Regression bổ sung: support đơn; capsule tịnh tiến prescribed; nhiều support normals; dynamic player fail-closed; mixed plane/player fail-closed; geometry enclosure failure; solver non-convergence; contact-budget exhaustion; initial separating touch không tạo support acceleration giả và nếu CCD chưa chứng nhận được thì fail-closed, không advance. Các failure cases giữ nguyên world state và thời gian chưa xử lý.

Guard bổ sung: nếu một manifold có bất kỳ touching target đồng thời nào nằm ngoài phạm vi persistent kinematic support, toàn bộ support interval fail-closed; mixed plane/player được phát hiện cả khi plane đang có inward velocity hoặc inward acceleration. Geometry proposed interval được kiểm tra trong capsule reference frame để bảo toàn tương quan chuyển động.

GitHub Actions [run 51101664533](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51101664533) SUCCESS trên commit `e041110dc63e3018046724848750d3d06e6e65b4`: GCC, Clang và MSVC; 11/11 CTest suites pass. Run [51100671211](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51100671211) cũng pass trên implementation candidate trước khi bổ sung các guard cuối.

**Giới hạn còn mở:** persistent support của dynamic player, multi-contact friction, capsule rotation/angular response, positional correction, player acceleration/reaction-force integration và gameplay calibration chưa được triển khai hoặc nghiệm thu.
