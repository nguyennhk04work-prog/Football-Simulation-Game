# DOC-094 — Đề xuất resting contact và contact manifold cho World-Step

- **Mã tài liệu:** DOC-094
- **Phiên bản:** 0.1.0
- **Ngày:** 2026-12-22
- **Trạng thái:** APPROVED DIRECTION — IMPLEMENTATION PHASE 1; WORLD-STEP MANIFOLD CLUSTERING AND FULL RESTING LIFECYCLE OPEN
- **Tài liệu liên quan:** DOC-088, DOC-092, DOC-093, DEC-028, DEC-029

## 1. Bối cảnh

DOC-093 đã đưa certified CCD query và TOI interval vào accelerated World-Step. World-Step hiện chủ động trả `NumericalUncertainty` khi:
- TOI intervals của nhiều candidate chồng lấn và chưa thể xác định thứ tự.
- Bóng bắt đầu tại một trạng thái touching chưa đủ bằng chứng để phân biệt touch/near-miss/penetration.
- Sau một impact, bước kế tiếp bắt đầu từ trạng thái tiếp xúc và chưa có solver duy trì non-penetration.
- Contact constraint không thể phân loại chắc chắn bằng interval query.

Đây là hành vi fail-closed có chủ ý. Không được khôi phục cách cũ bằng việc bỏ qua collider trong toàn bộ phần thời gian còn lại, vì có thể làm mất rebound hoặc xuyên vật thể.

## 2. Mục tiêu

Thiết kế một lớp contact constraint để:
1. Duy trì non-penetration sau impact khi bóng chịu gia tốc hướng vào contact normal.
2. Giải nhiều contact gần đồng thời thành một manifold, thay vì tùy tiện chọn một candidate theo thứ tự ID hoặc số TOI ước lượng.
3. Tách impact response (restitution) khỏi persistent/resting contact (support constraint).
4. Có giới hạn iteration, tiêu chí residual và trạng thái fail-closed khi solver không hội tụ.
5. Bảo toàn elapsed/remaining time và determinism.

## 3. Phạm vi đề xuất

Trong giai đoạn đầu:
- Một bóng sphere và N capsule cầu thủ.
- Một static infinite plane tùy chọn.
- Bóng có constant acceleration trong mỗi World-Step.
- Capsule cầu thủ chỉ tịnh tiến tuyến tính, không xoay hoặc biến dạng.
- Giữ nguyên collision filters, stable IDs, contact iteration budget và TOI intervals từ DOC-093.
- Chỉ giải normal constraints cho resting/support contact; friction impulse hiện có vẫn dùng cho impact. Static friction, rolling resistance và spin không thuộc giai đoạn đầu.

Ngoài phạm vi:
- Finite pitch, goal posts/crossbar/net.
- Angular impulse, spin, Magnus effect.
- Player acceleration, capsule rotation/deformation.
- Unreal gameplay binding, calibration bằng dữ liệu trận đấu.
- Contact solver cho nhiều bóng.

## 4. Mô hình constraint

Với contact i:
- Gap `g_i >= 0`: không xuyên hình học.
- Normal relative velocity `v_n,i >= 0` sau khi xử lý impact.
- Normal support multiplier `lambda_i >= 0`.
- Complementarity: `g_i * lambda_i = 0`.

Hai chế độ được tách biệt:

### 4.1 Impact contact
- Chỉ áp dụng restitution khi relative normal velocity trước impact hướng vào nhau và vượt ngưỡng impact đã định.
- Giải impulse tích lũy theo manifold; không áp dụng restitution lặp lại cho resting contact ở các vòng lặp sau.
- Friction impulse hiện tại được áp dụng sau normal response, nhưng không tuyên bố đã có static-friction manifold.

### 4.2 Resting/support contact
- Khi gap nằm trong contact tolerance, normal velocity gần 0 và acceleration tương đối hướng vào contact, solver phải tạo support constraint để loại bỏ thành phần acceleration gây xuyên.
- Không được chỉ sửa velocity một lần rồi tiếp tục tích phân nguyên acceleration hướng vào contact; cách đó sẽ tái tạo xuyên vật thể.
- Nếu contact normal thay đổi đáng kể trong phần thời gian còn lại hoặc constraint geometry không còn đủ tin cậy, phải re-query hoặc trả `NumericalUncertainty`.

## 5. Chiến lược manifold được đề xuất

**Khuyến nghị:** deterministic projected Gauss-Seidel (PGS) trên accumulated normal impulses/support multipliers, với kiểm tra residual và iteration budget hữu hạn.

Quy trình:
1. Lấy các candidate có TOI intervals sớm nhất từ DOC-093.
2. Chỉ gom thành một manifold nếu các bracket có common intersection và tổng hull width không vượt temporal clustering tolerance đã công bố.
3. Nếu intervals overlap nhưng không đủ điều kiện clustering, trả `NumericalUncertainty`; không giả định chúng đồng thời.
4. Sắp xếp contact theo target type, stable player ID và feature ID; thứ tự không phụ thuộc input vector order.
5. Tính effective mass và normal constraint cho từng contact.
6. Chạy PGS theo thứ tự ổn định, project multiplier về miền không âm.
7. Kiểm tra residual non-penetration/normal-velocity/acceleration constraint sau mỗi sweep.
8. Nếu hội tụ trong budget, áp dụng kết quả và tiếp tục phần thời gian còn lại; nếu không, trả `NumericalUncertainty` và giữ nguyên phần thời gian chưa xử lý.

Không dùng fixed substep sampling để thay CCD. Contact manifold chỉ xử lý constraint tại event/active-contact state đã được xác định.

## 6. Điều kiện an toàn và tính xác định

- TOI intervals phải được giữ lại đến bước clustering; không thu gọn thành double trước khi quyết định manifold.
- Nếu common intersection rỗng hoặc temporal hull vượt tolerance, không gom contact.
- Nếu normal gần song song/đối hướng, effective-mass matrix suy biến hoặc interval residual không phân loại được, trả uncertainty.
- PGS có iteration cap cố định và deterministic contact ordering.
- Không warm-start qua nhiều World-Step ở phiên bản đầu; tránh phụ thuộc lịch sử ẩn. Warm-start chỉ xem xét sau khi có replay determinism tests.
- Restitution chỉ chạy một lần ở impact transition; support multiplier không được tạo rebound giả.
- Không dùng positional correction lớn để che lỗi constraint; penetration correction phải có giới hạn riêng và được test.

## 7. Kiểm thử bắt buộc

1. Một bóng resting trên plane với gravity hướng xuống: không xuyên, không bật nảy giả.
2. Bóng chạm capsule đứng yên, acceleration hướng vào/ra contact normal.
3. Bóng trượt dọc capsule với normal thay đổi; solver phải re-query hoặc trả uncertainty.
4. Hai contact đồng thời với hai capsule; manifold kết quả độc lập với thứ tự input.
5. Hai TOI intervals overlap nhưng không có common intersection: trả uncertainty.
6. Hai contact có common intersection nhưng hull width vượt tolerance: trả uncertainty.
7. Nhiều contact normals gần song song, contact geometry suy biến và effective mass gần zero.
8. Impact restitution chỉ áp dụng một lần; resting phase không tái phát impulse.
9. Support constraint dưới constant acceleration bảo toàn elapsed + remaining và không tạo energy tăng giả.
10. Solver hết iteration budget hoặc residual không giảm: trả uncertainty, không tiến thời gian chưa giải.
11. Differential/reference tests cho 1-contact plane/capsule và deterministic replay trên GCC/Clang/MSVC.

## 8. Tiêu chí chấp nhận

- Không có false-negative contact do tie-break point TOI.
- Không xuyên vật thể trong các trường hợp đã khai báo hỗ trợ.
- Resting contact không tạo rebound giả.
- Manifold deterministic theo stable IDs, độc lập thứ tự input.
- Non-convergence và geometric uncertainty trả trạng thái rõ ràng.
- CI warning-as-error + toàn bộ CTest pass trên GCC/Clang/MSVC.
- DOC-093 certified TOI behavior vẫn được bảo toàn; không hạ cấp `Uncertain` thành `NoHit`.

## 9. Quyết định đã được Project Owner duyệt

1. Chấp thuận tách impact response và resting/support constraint như Section 4.
2. Chấp thuận PGS deterministic với accumulated normal multipliers, residual check và iteration cap làm solver manifold giai đoạn đầu.
3. Chấp thuận chỉ gom candidate TOI thành manifold khi bracket intersection/hull-width thỏa điều kiện; nếu không, fail-closed.
4. Chấp thuận giai đoạn đầu chỉ giải normal support constraints; static friction/rolling/spin để giai đoạn sau.
5. Chấp thuận không warm-start qua World-Step ở bản đầu, ưu tiên determinism và khả năng replay.

**Phê duyệt:** Project owner xác nhận “Duyệt. Tiếp tục.” ngày 2026-12-22. DEC-030 ghi nhận năm nguyên tắc ở trên là hướng kỹ thuật được duyệt; không đồng nghĩa nghiệm thu triển khai.

## 10. Tiến độ triển khai — Phase 1

- Thêm `ContactManifold.h/.cpp` với deterministic PGS normal-impact solver cho một bóng và N target; accumulated normal impulses, restitution target lấy từ pre-solve velocity, residual check, iteration cap và trạng thái fail-closed.
- Thêm static-support acceleration projection riêng biệt cho nhiều normal cố định/constant-velocity support; solver không tái áp dụng restitution trong resting phase.
- Thêm test độc lập cho orthogonal simultaneous impacts, restitution, dynamic target, input permutation, multi-normal support, outward acceleration và invalid inputs.
- World-Step có nhánh thử nghiệm cho bóng resting chính xác trên static infinite plane, không có player bodies: gravity hướng vào được triệt tiêu bởi support acceleration; không tạo impact event lặp.
- **Giới hạn phase 1:** chưa tích hợp PGS impact manifold vào World-Step; chưa gom TOI intervals, chưa hỗ trợ persistent capsule support hoặc dynamic-body support acceleration; không áp dụng solver plane-support này khi có player bodies. Moving capsule normals, friction manifold, rolling, spin và positional correction vẫn ngoài phạm vi.
- CI #162 SUCCESS: Ubuntu/GCC, Ubuntu/Clang và Windows/MSVC; mỗi cấu hình warning-as-error Build và 10/10 CTest PASS.
- Phase 1 solver foundation đã qua regression CI trên ba toolchain; các giới hạn tích hợp ở trên vẫn còn. Không có tuyên bố production-ready.

## 11. Tiến độ triển khai — Phase 2 (TOI clustering foundation)

- Thêm `clusterEarliestContactTimes()`: sắp xếp candidate theo TOI interval rồi stable identity; chỉ tạo cluster nếu toàn bộ brackets có common intersection và temporal hull không vượt giới hạn caller cung cấp.
- Pairwise overlap nhưng không có common intersection, invalid bracket hoặc hull vượt giới hạn đều trả `Uncertain`; không tie-break bằng midpoint.
- Candidate ở thời điểm muộn hơn, tách biệt khỏi hull đầu tiên, không bị kéo vào manifold đầu tiên.
- Bổ sung test cho common intersection, pairwise overlap không có common intersection, hull quá rộng và candidate muộn.
- CI #165 SUCCESS: Ubuntu/GCC, Ubuntu/Clang và Windows/MSVC; mỗi cấu hình warning-as-error Build và 10/10 CTest PASS.
- **Trạng thái:** helper và test suite đã pass ba toolchain; chưa được nối vào World-Step, chưa tuyên bố end-to-end manifold handling.


## 12. World-Step integration readiness review — CI #169/#170 (2026-12-22)

- CI #169 SUCCESS: GCC, Clang and MSVC; duplicate stable contact identities are rejected by both PGS and TOI clustering.
- Review of the accelerated World-Step path confirmed that TOI interval overlap is still rejected immediately; the TOI clustering helper and PGS manifold solver are not yet invoked by World-Step. This remains an explicit integration gap, not a completed feature.
- CI #170 SUCCESS: GCC, Clang and MSVC; World-Step acceleration handling was made consistent by using the active acceleration value when evaluating impact state for player contacts.
- The current World-Step still resolves one selected contact at a time. It does not yet solve a multi-contact impact manifold, nor persistent capsule support. Frictional multi-contact coupling and re-query of representative contact geometry at a shared certified time remain unresolved design/implementation gates.
- PR #3 remains Draft and based on feat/doc093-interval-certified-ccd; no merge or production certification is implied.


## CI verification follow-up — 2026-12-22

- CI #171 SUCCESS: GCC, Clang and MSVC; validates the active-acceleration consistency fix in World-Step.
- CI #172 SUCCESS: GCC, Clang and MSVC; validates the documentation/catalogue synchronization commit.
- These runs confirm build/test health for their respective commits only. They do not close the outstanding World-Step TOI-cluster/PGS manifold integration gate, and do not constitute empirical or production physics certification.


## Phase 3 integration safety gate — 2026-12-22

Before connecting TOI clustering to World-Step, one additional correctness condition is made explicit:

- A non-empty common intersection between certified TOI brackets does not prove that the physical roots are identical. It only proves the brackets overlap; the bounded temporal hull limits how far apart the represented events may be.
- Therefore World-Step must not combine each candidate's independently sampled representative contact geometry as though all contacts occurred at one exact instant.
- Phase 3 must define a single event-time policy inside the common intersection, reconstruct each target pose and ball state at that event time, and bound the resulting contact-geometry/normal error using the certified time brackets and motion bounds.
- If a valid common-time contact manifold cannot be reconstructed within a documented geometric tolerance, return NumericalUncertainty without applying impulses or consuming the uncertain interval.
- Only after this reconstruction gate passes may PGS solve the normal manifold. Friction remains disabled for multi-contact clusters until a coupled friction solver is available.

This gate prevents a superficially successful cluster integration from applying impulses using mutually inconsistent contact snapshots. It is a prerequisite, not a claim that the integration is implemented.


## Phase 3 implementation review — geometry certification prerequisite (2026-12-22)

A source review of `CertifiedCollision.h/.cpp`, `WorldStep.cpp` and `Collision.h` confirms a concrete blocker to safe TOI-cluster integration:

1. `CertifiedCcdHit::timeFraction` is a certified time bracket, but `CertifiedCcdHit::contact` is only representative geometry evaluated at the bracket midpoint. The API explicitly does not certify the contact point or normal.
2. `querySphereCapsuleContact()` can re-query strict overlap/touching geometry at one instant, but it does not return an enclosure for the normal/point across a time interval. Near a capsule axis, degenerate segment, or near-zero separation, a small time uncertainty can produce a poorly conditioned or non-unique normal.
3. Consequently, a common intersection of multiple TOI brackets is insufficient to establish a physically consistent multi-contact manifold. Choosing its midpoint and reusing each candidate's midpoint geometry would not close this gap.

### Required sequence before World-Step PGS integration

- Add a certified contact-geometry query/enclosure for each supported primitive pair. It must either bound contact point and normal over the selected common event-time interval (or a documented smaller interval), or return `Uncertain` for ill-conditioned/ambiguous geometry.
- Define a shared event-time selection policy wholly inside the common intersection. Reconstruct ball and target poses at that same time; do not reuse per-candidate midpoint geometry.
- Validate that each reconstructed contact is compatible with its certified TOI bracket and that all normal/point enclosures satisfy a documented geometric tolerance.
- Only then construct stable-identity PGS constraints. If geometry cannot be certified, propagate `NumericalUncertainty` without applying impulses or consuming the uncertain interval.
- Until this prerequisite exists, keep current World-Step behavior: disjoint certified brackets may be ordered; overlapping/ambiguous accelerated candidates fail closed. The PGS and clustering helpers remain foundations, not an integrated solver.

This review does not assert a physics defect in already accepted paths. It identifies missing evidence required for the next integration step and prevents a false claim of certified manifold behavior.


## Phase 3 geometry-enclosure design handoff — DOC-095 (2026-12-22)

- DOC-095 v0.1.0 defines the proposed interval-enclosure contract for sphere-versus-translating-capsule contact point, normal, shared-event residual and temporal-to-spatial error.
- It explicitly keeps the API additive and leaves point/normal/conditioning tolerances open for unit-aware calibration; no product threshold is invented.
- Degenerate/ill-conditioned geometry, invalid interval arithmetic, or excessive enclosure width must return Uncertain. World-Step must continue to fail closed for overlapping accelerated TOI candidates.
- DOC-095 is an implementation design only. No certified geometry API or World-Step PGS integration is claimed complete.


## Shared event-time policy implementation handoff — DOC-095 Phase 2 (2026-12-22)

- Added `selectSharedContactEventTime()` as a deterministic policy: select the midpoint of the certified common TOI intersection, with range/validity checks.
- Added tests for repeatability, singleton intersections, invalid intervals and out-of-range intervals.
- The selected scalar time is only a coordination policy. It does not prove that candidate physical roots are identical and does not authorize impulse application by itself.
- Every candidate must still pass DOC-095 contact-point, normal and signed-separation enclosure tolerances at the same selected event time. World-Step remains unchanged and fails closed for overlapping accelerated TOI candidates.


## DOC-095 Phase 2 — atomic shared-time geometry coordinator (2026-12-22)

- Added `certifySharedContactGeometryManifold()`: forms the earliest certified TOI cluster, selects one shared event-time fraction, and evaluates every capsule candidate at that exact time.
- Certification is atomic: if any candidate geometry is uncertain or invalid, the result contains no contacts and no impulse is applied. Returned contacts use stable target/feature identity order.
- The coordinator is explicitly sphere-versus-translating-capsule only. Static-plane candidates are rejected as InvalidInput because this API does not carry plane geometry or a plane enclosure query.
- CI run #51085216729 passed GCC, Clang and MSVC with 11/11 CTest tests per toolchain for commit `5db58e8cb7c7ba9c093b5ee18721febc3468512e`. This is the pre-guard baseline; the unsupported-target guard and its regression test require a new CI run.
- World-Step remains unchanged; no manifold impulse integration, persistent capsule support, or multi-contact friction is claimed.


## PGS shared target-body state hardening (2026-12-22)

- Multiple contact features with the same stable `(targetKind, targetId)` now share one accumulated target velocity during projected Gauss-Seidel iterations. Per-feature impulses remain separately accumulated.
- Repeated feature records for one target must provide exactly consistent initial velocity and inverse mass; conflicting body snapshots fail as InvalidInput rather than silently treating one player as multiple bodies.
- Added regression tests for two orthogonal features on one dynamic target and for inconsistent duplicate body snapshots.
- Solver output remains aligned to input constraints; each feature belonging to one target reports the same final target velocity.
- This is still a standalone normal-only solver. No friction, angular response, persistent contact, or World-Step integration is included. New CI is required before treating this hardening as verified.


### PGS complementarity residual hardening

- The normal-impact PGS convergence residual now checks both sides of the unilateral contact complementarity condition: inactive constraints may not remain below their restitution target, while constraints carrying positive accumulated impulse must match that target (within tolerance).
- This prevents false convergence when a later contact feature changes shared-body velocity and leaves an earlier active feature overspeeding its target.
- A regression test covers this multi-feature/shared-target case with a deliberately limited one-sweep budget. The solver must report IterationLimit, not Converged.
- This is a solver correctness hardening only; it does not authorize World-Step manifold integration or expand supported contact geometry.


## Regression hardening follow-up — shared geometry and deterministic replay (2026-12-22)

- CI #219 SUCCESS: the independent 101-time sample regression checks that reconstructed moving sphere/capsule surface points and normals lie within the returned interval enclosures (with explicit floating comparison allowance). This is a finite sample check, not a formal enclosure proof.
- CI #220 SUCCESS: GCC, Clang and MSVC pass a non-orthogonal three-contact PGS replay test. Repeating an identical solve yields bitwise-identical outputs; permuting the contact input preserves the solved ball velocity, iteration count and residual, while impulses remain mapped to stable contact identities.
- The standalone normal PGS, TOI cluster and atomic shared-time geometry coordinator now have cross-toolchain regression evidence for the above cases. They remain helper foundations only.
- **DOC-096 / DOC-097 phase-one update (2026-12-22):** accelerated World-Step integrates certified TOI clustering, shared-time geometry and normal-only multi-impact PGS. DOC-097 additionally implements certified persistent support for prescribed translating player capsules with `inverseMass == 0`, caller-supplied tolerances, support-acceleration projection, whole-interval geometry certification and atomic interval commit. GCC, Clang and MSVC CI pass; see [DOC-097](DOC-097_CERTIFIED_PERSISTENT_CAPSULE_SUPPORT_PROPOSAL.md) and [CI run 51100671211](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51100671211).
- **Still open:** persistent support of dynamic players, multi-contact friction, mixed plane/player manifolds, rotation/angular response, positional correction, player acceleration/reaction-force integration and gameplay calibration. These are not implemented or claimed.
