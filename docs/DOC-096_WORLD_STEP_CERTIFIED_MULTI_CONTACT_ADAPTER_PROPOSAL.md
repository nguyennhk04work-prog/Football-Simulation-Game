# DOC-096 — World-Step adapter cho certified multi-contact manifold

- **Mã tài liệu:** DOC-096
- **Phiên bản:** 0.6.0
- **Ngày:** 2026-12-22
- **Trạng thái:** ĐÃ ĐƯỢC PROJECT OWNER DUYỆT — PHASE 1 IMPLEMENTATION IN PROGRESS; CI ĐA TRÌNH BIÊN DỊCH ĐÃ PASS TẠI COMMIT 3d71de6
- **Phụ thuộc:** DOC-088, DOC-093, DOC-094, DOC-095, DEC-030

## 1. Mục tiêu

Nối các nền tảng đã có — certified accelerated TOI, interval clustering, shared-event-time geometry enclosure và deterministic normal PGS — vào World-Step mà không làm suy yếu chính sách fail-closed.

DOC-096 không tuyên bố integration đã tồn tại. Đây là hợp đồng đề xuất cho bước kế tiếp; World-Step hiện tại tiếp tục giữ hành vi cũ cho accelerated TOI overlap.

## 2. Phạm vi phase đầu

- Chỉ áp dụng cho accelerated ball với một sphere và từ hai player capsules tịnh tiến đều, không xoay.
- Chỉ xử lý cluster gồm PlayerCapsule. Nếu cluster đồng thời chứa StaticPlane và PlayerCapsule, trả NumericalUncertainty cho đến khi có certified plane geometry adapter.
- Chỉ giải normal impact impulses bằng PGS. Multi-contact friction bị tắt; không phân phối friction impulse độc lập theo từng contact vì sẽ phá coupling của manifold.
- Không thay đổi đường đi single-contact hiện có, non-accelerated World-Step, collision filters, stable IDs hoặc các hành vi đã kiểm thử.
- Không thêm static/persistent capsule support, angular response, positional correction, spin, rolling hoặc warm-start.

## 3. Quy trình adapter đề xuất

1. **Gather — không mutate:** truy vấn certified TOI cho tất cả player đủ collision filter; giữ nguyên time interval và candidate identity. Không giải impulse khi đang thu thập.
2. **Classify:** nếu interval sớm nhất tách rời mọi candidate khác, giữ nguyên single-contact path. Nếu có interval overlap, gọi TOI cluster helper trên toàn bộ candidate hit liên quan.
3. **Cluster gate:** chỉ tiếp tục khi common intersection tồn tại và temporal hull không vượt caller-supplied maximum width. Pairwise overlap không có common intersection, invalid interval hoặc vượt width đều trả NumericalUncertainty.
4. **Shared geometry gate:** gọi atomic geometry coordinator để dựng tất cả contact tại cùng một selected event time. Mọi point/normal/signed-separation enclosure phải đạt tolerances do caller cung cấp. Một contact không đạt thì hủy toàn cluster.
5. **Build constraints:** dùng representative point/normal được enclosure trả về, target velocity snapshot tại cùng event time, inverse mass và stable identity. Mọi feature của cùng target phải dùng cùng một body snapshot.
6. **Solve:** chạy deterministic PGS với restitution target lấy từ pre-solve relative normal velocity; iteration budget và residual tolerance do caller cung cấp. Không áp dụng restitution lần hai trong phần resting/support.
7. **Commit atomically:** chỉ sau khi geometry và solver đều đạt mới advance ball/player tới shared event time, cập nhật toàn bộ target velocities và phát event cho mọi contact. Nếu bất kỳ gate nào thất bại, không áp dụng một phần impulse và không tiêu thụ phần thời gian chưa giải.
8. **Continue:** re-query CCD cho phần thời gian còn lại sau khi commit; iteration budget tổng của World-Step vẫn là giới hạn cứng.

## 4. Tolerance và API

- Không hardcode product/world-space tolerance trong DOC-096.
- World-Step adapter phải nhận rõ `maxTemporalHullWidth`, `CertifiedContactGeometryTolerances`, PGS residual tolerance và iteration budget từ caller/config có version.
- Giá trị thiếu, không hữu hạn, không dương hoặc không hợp lệ không được thay bằng default âm thầm; manifold path trả trạng thái fail-closed hoặc input validation error theo đúng contract.
- Chưa có calibration world unit, player scale hay sân; vì vậy chưa được gán các con số tuning mặc định.

## 5. Thời gian và trạng thái

- TOI intervals là normalized fraction của remaining step tại mỗi vòng lặp; absolute event-time bracket phải được tính từ elapsed time và remaining duration bằng interval arithmetic.
- Scalar shared event time chỉ là policy chọn một thời điểm nằm trong common intersection; không chứng minh các physical roots trùng nhau.
- Mọi geometry phải được dựng lại từ ball/player state tại cùng selected time và vượt enclosure tolerance.
- Khi uncertain, kết quả phải bảo toàn `elapsedSeconds + remainingSeconds = requested duration`; không advance qua interval chưa giải.
- Event records phải có stable target identity và cùng shared event time; không phát event một phần nếu manifold solve thất bại.

## 6. Kiểm thử bắt buộc

1. Hai player capsules có certified TOI intervals cùng intersection: phát đủ hai event tại shared time và solve normal manifold.
2. Đảo thứ tự player input: state cuối, event ordering theo stable identity, impulse và elapsed/remaining time không đổi.
3. Hai/ba contact oblique với dynamic targets: bảo toàn shared target body state và deterministic replay.
4. TOI overlap nhưng không common intersection: NumericalUncertainty, không event/impulse/advance.
5. Temporal hull vượt giới hạn: fail-closed.
6. Một geometry enclosure fail: hủy nguyên cluster, không partial mutation.
7. Geometry tolerance thiếu/không hợp lệ: không tự chọn tuning mặc định.
8. PGS iteration limit/residual fail: không commit partial impulses.
9. Sau cluster impact, re-query remainder; elapsed + remaining bảo toàn, không bỏ sót contact tiếp theo.
10. Cluster hỗn hợp plane/player: fail-closed trong phase đầu.
11. Regression single-contact accelerated, non-accelerated, filters, stable IDs và các CI suites hiện có không đổi.
12. GCC, Clang, MSVC warning-as-error build/test và deterministic replay.

## 7. Rủi ro và biện pháp

- **Sai khác event-time đại diện:** shared-time geometry residual và point/normal deviation phải được chứng nhận trước solve.
- **Partial mutation:** gather/geometry/solve dùng snapshot; commit duy nhất sau khi tất cả gate pass.
- **Friction không nhất quán:** tắt multi-contact friction thay vì áp dụng từng friction impulse độc lập. Giữ nguyên single-contact friction path.
- **Plane/capsule mixed manifold:** chưa có plane geometry enclosure tương ứng; từ chối thay vì giả lập plane bằng capsule placeholder.
- **Tolerance chưa hiệu chuẩn:** caller-supplied và versioned; không tự đặt số mặc định.
- **False claim:** CI chỉ xác nhận test cases đã chạy; không phải formal proof hoặc gameplay calibration.

## 8. Tiêu chí chấp nhận

- Multi-contact cluster chỉ được commit khi TOI, shared geometry và PGS đều đạt.
- Không có partial impulse, partial event hoặc thời gian bị tiêu thụ khi một gate fail.
- Player order không làm thay đổi kết quả.
- Single-contact và non-accelerated regression không đổi.
- Multi-contact friction và persistent capsule support vẫn được đánh dấu ngoài phạm vi.
- CI GCC/Clang/MSVC pass trên commit cuối.

## 9. Nội dung cần Project Owner duyệt

1. Chấp thuận phạm vi phase đầu chỉ accelerated sphere + từ hai translating player capsules; mixed static-plane/player cluster tiếp tục fail-closed.
2. Chấp thuận dùng certified representative normal/point từ shared-time enclosure cho normal-only PGS, với enclosure deviation và signed-separation tolerance do caller cung cấp.
3. Chấp thuận tắt multi-contact friction trong phase đầu; giữ single-contact friction hiện hành.
4. Chấp thuận transaction model gather → certify → solve → atomic commit; không mutate state hoặc tiêu thụ thời gian trước khi toàn cluster pass.
5. Chấp thuận chưa đặt default tolerance/tuning cho tới khi world scale được xác nhận và hiệu chuẩn.

**Lưu ý:** Phê duyệt DOC-096 chỉ cho phép triển khai adapter theo phạm vi trên; không đồng nghĩa nghiệm thu World-Step integration hoặc chứng nhận vật lý production.


## 10. Hồ sơ triển khai phase 1 (2026-12-22)

Project Owner đã duyệt toàn bộ năm nguyên tắc tại mục 9. Phase 1 đã được nối vào World-Step bằng cấu hình caller-supplied tùy chọn:

- WorldStepManifoldConfig cung cấp maxTemporalHullWidth, CertifiedContactGeometryTolerances, maxSolverIterations và solverResidualTolerance. Thiếu config thì adapter không tự kích hoạt; đường xử lý hiện hữu vẫn giữ fail-closed khi gặp TOI overlap.
- Với accelerated ball, adapter thu thập certified TOI của các player đủ collision filter và plane (nếu có), sau đó chỉ xử lý earliest cluster có ít nhất hai candidate. Mixed StaticPlane/PlayerCapsule cluster vẫn trả NumericalUncertainty.
- Cluster capsule-only phải vượt common-intersection/hull gate, shared-time geometry enclosure và deterministic normal PGS trước khi commit.
- Adapter lưu target index trước commit; chỉ sau khi mọi gate thành công mới advance ball/capsules, cập nhật target velocity và phát toàn bộ event tại cùng shared time. Event giữ absolute time bracket. Multi-contact friction impulse bằng 0; single-contact path hiện hành không đổi.
- Regression mới bao phủ hai player cùng contact, hai dynamic player với normal xiên khác nhau, ba player cùng contact, stable event ordering, input permutation invariance, geometry-gate failure không advance time/không phát event, mixed plane/player cluster bị từ chối nguyên tử, zero-time manifold không impulse không phát event lặp, PGS không hội tụ và contact budget không đủ đều không commit.
- GitHub Actions [run 51097724705](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51097724705) SUCCESS trên commit 5f78690bf32dda3825830cbc19468b0407eac27a: GCC, Clang và MSVC; 11/11 CTest suites pass, gồm ba player đồng thời, solver-failure, contact-budget atomic rejection và pre-commit zero-time suppression. Run [51097324439](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51097324439) cũng SUCCESS trên commit trước đó. Run [51096903181](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51096903181) cũng SUCCESS trên commit trước đó. Run [51096408548](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51096408548) cũng SUCCESS cho oblique dynamic manifold.
- Giới hạn chưa đóng: runtime tuning/world-scale calibration; mixed plane/player manifold; multi-contact friction; persistent capsule support/resting contact; broader non-identical oblique multi-player geometry scenarios; production gameplay validation. CI pass là regression evidence, không phải formal proof hoặc gameplay acceptance.

**Trạng thái nghiệm thu:** phase-one implementation candidate đã có CI GCC/Clang/MSVC pass trên commit 5f78690. Đây là nghiệm thu kỹ thuật cho phạm vi test hiện có, chưa phải gameplay/production acceptance; PR #3 vẫn Draft, chưa merge.
