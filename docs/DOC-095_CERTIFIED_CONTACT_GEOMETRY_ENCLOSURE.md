# DOC-095 — Certified Contact Geometry Enclosure

- **Mã tài liệu:** DOC-095
- **Phiên bản:** 0.1.0
- **Ngày:** 2026-12-22
- **Trạng thái:** IMPLEMENTATION DESIGN — CHƯA NGHIỆM THU
- **Phụ thuộc:** DOC-093, DOC-094, DEC-030
- **Phạm vi:** một sphere chuyển động gia tốc không đổi và capsule chỉ tịnh tiến đều, trục capsule không xoay.

## 1. Mục đích và ranh giới an toàn

CertifiedCcdHit::timeFraction là khoảng TOI được chứng nhận. CertifiedCcdHit::contact hiện chỉ là hình học đại diện tại midpoint; không được diễn giải thành enclosure của contact point hoặc normal.

Tài liệu này xác định hợp đồng cho lớp enclosure cần có trước khi tích hợp PGS manifold vào World-Step. Đây là thiết kế triển khai, không phải tuyên bố API đã tồn tại hoặc đã được chứng minh.

Trong mọi trường hợp enclosure không hợp lệ, không hữu hạn, không đủ chặt hoặc không phân loại được, World-Step phải trả NumericalUncertainty, không áp dụng impulse và không tiêu thụ phần thời gian chưa giải.

## 2. Quy ước hình học

Với thời gian vật lý t thuộc khoảng được xét:

- Tâm bóng: B(t)=B0+v0*t+0.5*a*t^2.
- Đầu capsule: A(t)=A0+vc*t.
- Trục capsule cố định: D=E0-A0.
- Tham số điểm gần nhất trên đoạn: u(t)=clamp(((B(t)-A(t))·D)/(D·D),0,1).
- Điểm trên centerline: C(t)=A(t)+u(t)D.
- Vector từ centerline tới tâm bóng: Q(t)=B(t)-C(t).
- Khoảng cách: r(t)=||Q(t)||.
- Pháp tuyến từ capsule về bóng: n(t)=Q(t)/r(t).
- Điểm trên bề mặt capsule: P(t)=C(t)+Rc*n(t).

Nếu capsule suy biến thành đoạn có độ dài 0, xử lý như sphere tại A(t), không chia cho D·D=0.

Nếu r(t) có lower bound bằng 0 hoặc nhỏ hơn ngưỡng conditioning đã công bố, normal không được chứng nhận; trả uncertainty thay vì tự chọn một normal.

## 3. Interval enclosure

Mọi phép tính enclosure phải dùng numeric::Interval và outward rounding hiện có; không thay interval bằng midpoint trước bước kiểm định.

Với khoảng thời gian T:

1. Dựng interval cho B(T), A(T) từ mô hình chuyển động.
2. Tính interval cho tử số phép chiếu và mẫu số D·D.
3. Chia interval chỉ khi mẫu số được chứng minh không chứa 0.
4. Áp dụng clamp bảo thủ cho u(T), giữ đủ các trường hợp endpoint/interior nếu interval cắt qua 0 hoặc 1.
5. Tính interval cho C(T), Q(T), r²(T)=Qx²+Qy²+Qz², rồi r(T)=sqrt(r²(T)).
6. Chỉ chuẩn hóa khi lower bound của r(T) dương và đạt điều kiện conditioning.
7. Tính enclosure cho từng thành phần n(T) và P(T).

Interval dependency có thể làm enclosure rộng. Không được thu hẹp kết quả bằng cách bỏ qua dependency hoặc dùng mẫu số midpoint. Enclosure quá rộng là uncertainty hợp lệ.

## 4. Shared event time và sai lệch sự kiện

Common intersection của TOI brackets không chứng minh các physical roots giống hệt nhau.

Với cluster DOC-094:

1. Chọn một shared event time nằm trong common intersection; lựa chọn phải deterministic.
2. Dựng lại pose của bóng và mọi target tại đúng shared event time.
3. Đánh giá signed separation/contact residual bằng interval arithmetic tại shared event time.
4. Chứng minh sai lệch vị trí tiếp xúc do root-time uncertainty nằm trong spatial tolerance. Bound phải xét relative speed và acceleration trên toàn temporal hull, không chỉ vận tốc midpoint.
5. Chỉ chấp nhận cluster nếu mọi contact cùng thỏa giới hạn geometric residual, point enclosure và normal enclosure đã cấu hình.

Nếu bất kỳ contact nào không đạt, trả uncertainty cho toàn event cluster. Không giải một phần cluster rồi bỏ candidate còn lại.

## 5. Hợp đồng API đề xuất

Thiết kế API additive; giữ nguyên API CCD hiện có cho đến khi test tương thích hoàn tất.

Kết quả enclosure tối thiểu cần mang:

- status tách bạch Certified, Uncertain, InvalidInput;
- interval shared event time;
- interval cho contact point từng thành phần;
- interval cho normal từng thành phần;
- enclosure hoặc bound cho signed separation/contact residual;
- bound sai lệch hình học do thời gian;
- bound point radius và normal deviation;
- representative geometry chỉ để trình bày/debug, không thay thế enclosure.

Đầu vào phải nêu rõ geometric point tolerance, normal tolerance, shared-time signed-separation residual tolerance và conditioning threshold. Không hard-code tolerance sản phẩm khi chưa có quyết định hiệu chuẩn. Tất cả tolerance phải hữu hạn, dương và có đơn vị được ghi rõ.

## 6. Tiêu chí pass/fail

Một contact chỉ được chứng nhận khi đồng thời:

- tất cả interval hợp lệ và hữu hạn;
- không có phép chia qua interval chứa 0;
- normal được chứng minh không suy biến;
- point enclosure nằm trong geometric point tolerance;
- normal enclosure nằm trong normal tolerance;
- shared-time contact residual nằm trong giới hạn cho phép;
- temporal uncertainty đã được chuyển thành spatial bound bảo thủ;
- stable identity và deterministic ordering được bảo toàn.

Không đạt bất kỳ điều kiện nào: Uncertain. Input sai cấu trúc hoặc tolerance sai: InvalidInput.

## 7. Kiểm thử bắt buộc

1. Capsule trục không suy biến; bóng tiếp xúc gần endpoint A, endpoint B và phần interior.
2. Capsule suy biến thành point; kết quả tương thích sphere-contact và không chia cho 0.
3. Normal enclosure chứa normal tham chiếu độ chính xác cao trên mọi sample kiểm chứng độc lập trong bracket.
4. Point enclosure chứa điểm bề mặt tham chiếu trên mọi sample kiểm chứng độc lập trong bracket.
5. Bracket thu hẹp phải không làm enclosure mất tính bao chứa; ghi nhận xu hướng độ rộng.
6. Relative speed cao và acceleration lớn: temporal error bound phải tăng bảo thủ.
7. Normal gần suy biến, tâm bóng nằm trên centerline: fail closed.
8. Interval projection cắt qua clamp boundary 0 hoặc 1.
9. Shared event time thuộc common intersection nhưng không trùng các root midpoint: residual vẫn phải được kiểm định.
10. Hai hoặc nhiều contact có common intersection nhưng khác physical roots: chỉ cluster nếu shared-time residual và toàn bộ enclosure đạt tolerance.
11. Input permutation không đổi kết quả theo stable IDs.
12. Non-finite, invalid interval, tolerance không hợp lệ và overflow: fail closed.
13. GCC, Clang, MSVC; warning-as-error, CTest và deterministic replay.

Sample tham chiếu trong test chỉ là oracle kiểm thử bổ sung; không thay thế chứng minh interval enclosure.

## 8. Cổng tích hợp World-Step

Không bật PGS impact manifold vào World-Step cho capsule chỉ vì DOC-095 API được thêm.

Chỉ được tích hợp khi:
- enclosure implementation có test độc lập;
- mọi test enclosure và test DOC-093/DOC-094 hiện hành pass;
- shared-time residual và temporal-to-spatial bound có bằng chứng;
- permutation/replay determinism pass;
- CI GCC/Clang/MSVC pass;
- DOC-094 được cập nhật trạng thái và PR không còn Draft chỉ sau khi toàn bộ tiêu chí nghiệm thu được đáp ứng.

Cho tới khi đó, accelerated overlapping TOI candidates tiếp tục trả NumericalUncertainty.

## 9. Quyết định còn mở

Các giá trị cụ thể cho point tolerance, normal tolerance, conditioning threshold và temporal clustering tolerance chưa được tự đặt trong tài liệu này. Chúng phải được xác định bằng đơn vị world-space, quy mô sân/cầu thủ và phân tích sai số số học trước khi tuyên bố chứng nhận production.

**Kết luận:** DOC-095 là hợp đồng kỹ thuật để triển khai certified contact geometry; không mở rộng phạm vi sang capsule rotation, player acceleration, friction manifold, rolling hoặc spin.

## 10. Phase 1 implementation status — enclosure primitive (2026-12-22)

- Added additive API `CertifiedContactGeometry.h` and implementation `CertifiedContactGeometry.cpp` for sphere versus translating, non-rotating capsule over a caller-supplied normalized event-time interval.
- The implementation encloses ball/capsule motion, segment projection with conservative endpoint/interior clamping, centerline separation, distance, normal, capsule surface point and signed separation using `numeric::Interval` operations.
- The result reports point, normal and absolute signed-separation residual upper bounds and returns `Certified` only when all three caller-supplied tolerances are met. Invalid parameters return `InvalidInput`; broad/ill-conditioned or invalid arithmetic returns `Uncertain`.
- Degenerate capsule segments are treated as sphere centers. Near-zero centerline separation fails closed because the normal is not uniquely conditioned.
- Added a dedicated `certified_contact_geometry_tests` target covering static contact, a shared-time moving case, wide brackets, residual outside its own tolerance, degenerate segments, near-axis ambiguity, strict tolerances and invalid inputs.
- This primitive does not prove a CCD root, does not cluster multiple contacts, and is not connected to World-Step. No production tolerance values are selected by this implementation.
- CI run 51079419632 SUCCESS trên Ubuntu/GCC, Ubuntu/Clang và Windows/MSVC; cả ba đều Build PASS và 11/11 CTest PASS, bao gồm `certified_contact_geometry_tests`.
- Bổ sung kiểm thử endpoint projection, interval projection đi qua clamp boundary và xu hướng tăng độ rộng enclosure khi acceleration tăng. Đây là kiểm thử hồi quy, không thay thế chứng minh hình thức hoặc oracle độc lập.


## 11. Shared event-time selector handoff

- `selectSharedContactEventTime()` selects the midpoint of a valid normalized common-intersection interval deterministically.
- The helper rejects invalid or out-of-range intervals. A singleton interval selects its only representable time.
- Selection is not geometric certification: every candidate still requires its own DOC-095 enclosure at this same selected time, including the signed-separation residual tolerance.
- The helper is not yet called from World-Step; no TOI cluster is currently promoted into an impact manifold by this change.


## 12. Atomic shared-time manifold geometry coordinator — implementation draft (2026-12-22)

- Added `certifySharedContactGeometryManifold()` as a standalone coordinator above TOI clustering, common-time selection and DOC-095 geometry enclosure.
- It takes the earliest TOI cluster, selects one deterministic time from the common intersection, and evaluates every sphere/capsule geometry enclosure at that exact singleton time.
- Acceptance is atomic: every candidate must meet point-deviation, normal-deviation and signed-separation residual tolerances. If one candidate is uncertain or invalid, the returned contact list is empty; no partial manifold escapes.
- Returned contacts are ordered by stable target kind/id/feature identity. The result carries the common TOI intersection and temporal hull for audit.
- Added regression coverage for a two-contact certified cluster, exact shared time, stable ordering, one-contact residual failure, missing common time and invalid geometry.
- This coordinator is not called by World-Step and does not apply impulses. Multi-contact friction and body-state mutation remain outside its scope.
- The three-toolchain CI run for this coordinator and its tests is pending; earlier successful runs do not certify this new code.


## 12. Atomic shared-time geometry coordinator — implementation follow-up (2026-12-22)

- The standalone coordinator now applies TOI clustering and deterministic shared-time selection before invoking the sphere-capsule geometry enclosure for each member.
- It returns a certified manifold only when every member passes at the same normalized event time; a single failure clears the entire contact list.
- The coordinator's supported target kind is PlayerCapsule only. StaticPlane is rejected until a dedicated plane geometry representation and enclosure query exist; accepting it through capsule-shaped placeholder data would be unsafe.
- The shared event-time point interval is a coordination policy, not proof of exact physical root identity. Signed-separation and point/normal enclosure checks remain mandatory.
- The previous implementation passed CI #51085216729 on GCC/Clang/MSVC (11/11 tests each). The explicit unsupported-target rejection is a new hardening change and is not yet CI-verified.
- Status remains IMPLEMENTATION DESIGN — CHƯA NGHIỆM THU; World-Step integration remains gated.


## 13. PGS target-body state coupling — implementation follow-up (2026-12-22)

- PGS now groups contact features by stable target identity `(targetKind, targetId)` and updates one shared target velocity state across all features of that body.
- Each contact feature retains its own accumulated normal impulse and restitution target. Output target velocities remain input-aligned, with identical final values for features on the same target.
- Multiple records for one target are accepted only when their initial velocity and inverse mass match exactly; inconsistent snapshots fail closed as InvalidInput.
- Regression tests cover orthogonal contact features on one dynamic target and conflicting snapshots. Awaiting three-toolchain CI.
- Limitations remain: normal-only translational solve; no frictional coupling, angular mass/inertia, persistent contact cache, or World-Step integration.


## 14. Independent enclosure sample regression and cross-toolchain verification (2026-12-22)

- Added an independent test-side geometric reconstruction for 101 sample times across the certified interval [0.499, 0.501]. The test independently computes the moving sphere center, translating capsule segment, closest segment point, surface point and unit normal.
- Each sampled surface-point and normal component is checked against the returned interval enclosure with an explicit 1e-12 comparison allowance. This is a finite regression sample, not a formal proof of enclosure soundness; the production certification still relies on outward-rounded interval operations and conservative bounds.
- CI #219 initially exposed an over-strict test assertion that required the enclosure to extend beyond exact zero components by the tolerance. The test assertion was corrected to check overlap with the sample's numerical tolerance; no production algorithm or product tolerance was changed.
- The independent sample test passed on GCC, Clang and MSVC in CI run [51091627888](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51091627888).
- The PGS replay regression added in commit `ee3c2e9c89dd5e30c13cd8d6b41ba36c7e77078e` checks bitwise equality for repeated identical solves and exact equality of the solved ball velocity, iteration count and residual after contact permutation; accumulated impulses remain aligned to stable contact identity.
- CI run [51092435510](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51092435510) passed GCC, Clang and MSVC, including the replay regression.
- These checks strengthen regression evidence but do not constitute formal verification, broad randomized/property testing, gameplay calibration or World-Step integration. The document remains unaccepted, and all production tolerance choices remain caller-supplied.
