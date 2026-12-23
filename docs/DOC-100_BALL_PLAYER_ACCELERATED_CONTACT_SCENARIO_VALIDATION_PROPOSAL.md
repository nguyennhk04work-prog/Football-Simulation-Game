<!-- DOC-100 | Scenario-based validation cho ball/player accelerated contact | v0.1.2 | OWNER APPROVED — PHASE A–B PASS; PHASE C IMPLEMENTATION CANDIDATE -->

# DOC-100 — Scenario-Based Validation cho Ball/Player Accelerated Contact

- Mã: DOC-100
- Phiên bản: 0.1.2
- Trạng thái: **OWNER APPROVED — PHASE A–B PASS; PHASE C IMPLEMENTATION CANDIDATE**
- Phụ thuộc kỹ thuật: DOC-098, DOC-099
- Ngày: 2026-12-22

## 1. Mục tiêu

DOC-099 đã hoàn tất implementation candidate cho accelerated sphere/capsule CCD, shared-time manifold và contact-state transitions; GCC, Clang, MSVC đều vượt 11/11 CTest. Kết quả đó xác nhận các hợp đồng thuật toán và regression hiện có, **không chứng minh rằng kích thước capsule, vận tốc cầu thủ, phản ứng va chạm hoặc cảm giác gameplay đã giống bóng đá thực tế**.

DOC-100 đề xuất một lớp kiểm chứng theo kịch bản bóng đá, tách biệt với unit tests của thuật toán. Mục tiêu là biến các tình huống vật lý thành fixture tái lập được, có kết quả tham chiếu độc lập, tiêu chí chấp nhận có căn cứ và báo cáo rõ phần nào đã/ chưa được hiệu chuẩn.

## 2. Phạm vi đề xuất

### 2.1 Kịch bản cần có

1. **Cầu thủ tăng tốc tiếp cận bóng đứng yên:** kiểm tra thời điểm chạm, vận tốc tức thời và hướng xung lực.
2. **Bóng đang lăn/chạy tới cầu thủ tăng tốc:** kiểm tra relative motion, target acceleration và TOI.
3. **Va chạm trực diện và chéo:** kiểm tra contact normal, impulse direction và tính ổn định của geometry.
4. **Hai cầu thủ cùng tiếp xúc trong một cụm thời gian:** kiểm tra shared-time manifold, stable ID và permutation invariance.
5. **Chạm → support → separation:** kiểm tra trạng thái nghỉ, rời tiếp xúc và phần thời gian còn lại.
6. **Va chạm → tách ra → có khả năng tái va chạm:** xác nhận hệ thống chỉ tiếp tục khi chứng minh được separation; nếu chưa chứng minh được thì giữ fail-closed.
7. **Va chạm sượt/biên và tốc độ cao:** đánh giá uncertainty rate, false positive/negative và độ nhạy theo timestep.

### 2.2 Reference oracle độc lập

- Với chuyển động một chiều và gia tốc không đổi: dùng nghiệm giải tích độc lập để đối chiếu TOI, vận tốc và vị trí.
- Với va chạm chéo/capsule: dùng reference solver độ chính xác cao độc lập với production CCD; không dùng chính kết quả của production solver làm oracle.
- Ghi rõ sai số oracle, độ phân giải thời gian và giới hạn của fixture.
- Nếu chưa có oracle đủ tin cậy, scenario phải được gắn nhãn exploratory, không được tính là nghiệm thu.

### 2.3 Invariants và metric

- Không xuyên vật thể vượt quá bound hình học đã được duyệt.
- Xung lực pháp tuyến không kéo hai vật vào nhau sau impact.
- Bảo toàn động lượng trong trường hợp hệ kín phù hợp; ghi rõ ngoại lực và kinematic body khi invariant không áp dụng.
- Restitution/energy phải tuân theo cấu hình đầu vào và không tự sinh năng lượng ngoài sai số số học cho phép.
- Kết quả không đổi theo thứ tự input player; replay cùng fixture phải tái lập.
- Tổng thời gian đã xử lý + remaining time phải bằng timestep yêu cầu trong sai số được duyệt.
- Ghi nhận tỷ lệ Certified / NoHit / Uncertain; không tối ưu giảm Uncertain bằng cách nới lỏng tiêu chí chứng nhận.

## 3. Đơn vị, dữ liệu và hiệu chuẩn

- Đề xuất dùng SI: mét, giây, kilogram, m/s, m/s², Newton và Joule.
- Mọi fixture phải ghi rõ đơn vị, kích thước sphere/capsule, khối lượng hoặc inverse mass, vận tốc, gia tốc, restitution, timestep và điều kiện đầu.
- Giai đoạn đầu có thể dùng fixture tổng hợp để kiểm tra thuật toán; phải gắn nhãn **synthetic / chưa hiệu chuẩn gameplay**.
- Không tự đặt kích thước cơ thể, envelope vận tốc/gia tốc hay ngưỡng TOI/geometry như dữ liệu thực tế nếu không có nguồn.
- Tolerance chỉ được đề xuất sau sensitivity sweep theo đơn vị và được ghi lại trong báo cáo; không hard-code ngưỡng gameplay tùy ý.

## 4. Phân kỳ triển khai đề xuất

- **Phase A — Fixture contract:** schema fixture, units, deterministic seed, reference metadata và quy tắc lưu kết quả.
- **Phase B — Independent oracle:** nghiệm giải tích 1D và reference numerical path cho các scenario chéo; kiểm chứng oracle riêng.
- **Phase C — Football scenarios:** triển khai fixture cho single-player, accelerated target, multi-player manifold và support/separation/reimpact.
- **Phase D — Robustness matrix:** timestep sweep, velocity/acceleration envelope, permutation/replay, near-grazing và numerical uncertainty report.
- **Phase E — Calibration report:** tổng hợp metric, nguồn dữ liệu, sai số, giới hạn và quyết định go/no-go cho bước prototype gameplay/engine integration.

Mỗi phase cần test, báo cáo và CI riêng; không đánh dấu gameplay validation complete chỉ vì CTest pass.

## 5. Ngoài phạm vi

- Không thay đổi production physics/World-Step trước khi DOC-100 được duyệt và fixture/oracle contract được chấp nhận.
- Không thêm friction nâng cao, spin, capsule rotation, articulated skeleton, foot/boot contact hoặc goalkeeper interactions.
- Không hiệu chuẩn theo dữ liệu người thật/motion capture nếu chưa có nguồn hợp lệ và quyết định sử dụng.
- Không tích hợp Unreal Engine 5 hoặc Unity trong DOC-100.
- Không cân bằng gameplay, OVR, thuộc tính cầu thủ hoặc economy.
- Không merge PR #4/#5 hoặc thay đổi `main`.

## 6. Quyết định Project Owner

**Decision record:** Project Owner đã duyệt toàn bộ sáu nguyên tắc dưới đây ngày 2026-12-22. Phạm vi DOC-100 được phép triển khai theo từng phase; mỗi phase phải qua kiểm thử trước khi mở phase kế tiếp:

1. Dùng SI làm hệ đơn vị chuẩn cho fixture và báo cáo.
2. Chấp nhận fixture tổng hợp ở giai đoạn đầu nhưng luôn gắn nhãn chưa hiệu chuẩn gameplay.
3. Yêu cầu reference oracle độc lập; không lấy production solver làm chuẩn tự kiểm chứng.
4. Chỉ chốt tolerance sau sensitivity sweep và báo cáo sai số, không tự đặt ngưỡng tùy ý.
5. Giữ fail-closed khi reference hoặc geometry chưa đủ chắc chắn; báo cáo Uncertain thay vì che giấu.
6. Giữ DOC-100 độc lập với UE5/Unity integration; chỉ mở engine integration sau khi có kết quả scenario validation.

## 7. Nhật ký triển khai

- **Approval:** Project Owner duyệt sáu nguyên tắc tại Mục 6 ngày 2026-12-22.
- **Phase A — IMPLEMENTATION CANDIDATE / CI PENDING:** thêm ScenarioFixture schema cố định SI; metadata provenance/calibration/reference; deterministic seed; stable player IDs; validation cho duration, geometry, motion, inverse mass, duplicate IDs và tính nhất quán giữa synthetic/empirical provenance với calibration status; empirical calibration bắt buộc có metadata truy xuất nguồn/chứng cứ, synthetic fixture không được mang trường chứng cứ empirical.
- Fixture synthetic bắt buộc NotGameplayCalibrated; reference oracle không khai báo được gắn NoneExploratory; reference analytic/numerical phải nêu phương pháp và error bound.
- Chỉ thêm fixture contract và unit tests; chưa thêm scenario physics execution, oracle solver, gameplay tuning hoặc thay đổi World-Step.
- CI [run 51117331056](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51117331056) SUCCESS: GCC, Clang và MSVC đều build thành công, 12/12 CTest suites mỗi compiler.
- Phase A PASS. **Phase B PASS:** thêm analytic 1D TOI reference oracle độc lập dùng long-double closed-form root solving, stable quadratic formula, phân loại initial penetration/touch/reimpact, và trả Uncertain khi discriminant gần suy biến. Error field là ước lượng floating-point, không phải interval certificate. Phase B CI [run 51121053533](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51121053533) SUCCESS trên GCC, Clang và MSVC; 13/13 CTest suites mỗi compiler. Cross-check oracle 1D được đối chiếu với accelerated sphere/plane CCD ở một tình huống có vận tốc ban đầu và gia tốc; không dùng production solver làm oracle độc lập, chỉ dùng làm đối chiếu triển khai. **Phase C — IMPLEMENTATION CANDIDATE:** bắt đầu xây dựng scenario fixtures đại diện bóng đá; fixture synthetic vẫn chưa hiệu chuẩn gameplay.


- **Phase C — PASS (2026-12-22):** deterministic five-fixture synthetic football scenario catalog is implemented and validated. Coverage includes accelerating player → stationary ball, moving ball → accelerating target, oblique approach, two-player contact window, and support/separation/reimpact. Fixture identity/seed replay, stable player IDs, SI contract, single-/multi-player coverage and the two available 1D analytic expectations pass. CI [run 51121911375](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51121911375) SUCCESS on Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC; Configure, warning-as-error Build and CTest succeeded on all three jobs. All fixtures remain Synthetic / NotGameplayCalibrated. This is scenario-catalog validation, not execution of every scenario through World-Step and not gameplay calibration.

- **Phase D — IN PROGRESS, fixture-level robustness foundation:** added metamorphic fixture checks for (a) uniform scene translation, (b) uniform spatial/motion scaling at (10^{-150}), (1), and (10^{150}), and (c) player storage-order permutation while preserving stable identity/seed metadata. These tests verify fixture contract robustness only; they do not claim physical solver scale invariance, contact correctness, timestep convergence, or calibrated gameplay behavior. The next Phase D increment must execute scenario trajectories through the supported World-Step path and compare only cases with a suitable independent reference; unsupported/mixed cases must remain explicitly Uncertain/Exploratory. CI is required before marking this increment PASS.


- **Phase D2 — IN PROGRESS (World-Step scenario execution):** added a dedicated integration-test executable that maps the synthetic fixture contract into the existing World-Step API. It exercises accelerating-player approach and moving-ball/accelerating-target cases against the independent 1D analytic TOI oracle; an oblique near-miss that must not invent contact; a two-player contact through the configured certified manifold path; and a separating initial touch followed by accelerated reimpact. Assertions cover stable target identity, certified absolute TOI brackets where emitted, shared manifold event time, and elapsed-plus-remaining time conservation. This remains synthetic integration validation, not empirical calibration or a claim that every World-Step response/reimpact remainder is fully resolved. CI is required before Phase D2 can be marked PASS.


- **Phase D2 scope correction:** the first cross-compiler CI run confirmed that the support/separation/reimpact fixture does not currently produce a certified later reimpact event through World-Step. The integration test was narrowed to the behavior it can honestly verify (no immediate false impact at a separating t=0 touch); it no longer claims later reimpact detection. This is recorded as an open solver-coverage gap, not treated as a pass for reimpact physics. A dedicated follow-up should investigate the certified CCD path for a separating initial contact that later reverses under relative acceleration.


- **Phase D3 — IN PROGRESS (CCD query-window partition robustness):** added a deterministic accelerated sphere/accelerated capsule case with an analytic TOI at sqrt(0.5) seconds. The test queries the full interval and a split interval, reconstructs absolute TOI and absolute certified brackets, and checks both agree with the same analytic reference. This is a CCD query-window partition check only; it is not a full World-Step timestep-convergence claim and does not close the known initial-separation/later-reimpact uncertainty case. GCC, Clang and MSVC CI must pass before marking this increment complete.


- **Phase D4 — IN PROGRESS (normal impulse invariants):** added an unequal-mass, oblique-velocity collision-response test for the frictionless normal impulse. It independently checks all three momentum components, the Newton restitution relation for relative normal speed, unchanged tangential velocity components, and the exact kinetic-energy loss implied by restitution. This is an isolated two-body impulse invariant test; it does not establish conservation for systems with external forces, static/kinematic bodies, friction, positional correction, or multi-contact solver iteration. GCC, Clang and MSVC CI must pass before this increment is marked complete.


- **Phase D4 — PASS:** the unequal-mass two-body normal-impulse invariant test passed on GCC, Clang and MSVC. It verifies momentum components, restitution, tangential velocity preservation and the expected kinetic-energy loss for the isolated frictionless normal impact. This does not imply conservation with external forces, friction, positional correction or iterative multi-contact solves.

- **Phase D5 — IN PROGRESS (closed multi-body manifold invariants):** added a deterministic synthetic orthogonal-contact case with one dynamic ball and two distinct dynamic targets of unequal masses. The test checks total system momentum on all three axes, non-negative unilateral contact impulses, solver convergence and no kinetic-energy creation for zero restitution. The setup deliberately uses independent orthogonal contacts so the expected conservation statement is unambiguous. It does not validate general oblique coupled-contact convergence, friction, external forces, or empirical gameplay calibration. GCC, Clang and MSVC CI must pass before this increment is marked complete.


- **Phase D5 — PASS (2026-12-23):** the closed three-body orthogonal-contact regression passed GCC, Clang and MSVC CI. It checks all three total-momentum components, non-negative normal impulses, convergence and no kinetic-energy creation at zero restitution. This is a synthetic solver invariant only; no gameplay calibration is implied.

- **Phase D6 — PASS (2026-12-23):** the synthetic oblique two-target manifold regression passed GCC, Clang and MSVC CI (workflow run [51211583735](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51211583735)). All three jobs completed build and test successfully. The test verifies convergence under either contact input order, target-velocity association by stable identity, closed-system momentum conservation on all axes, non-negative unilateral impulses, and no kinetic-energy creation at zero restitution. Scope remains a focused deterministic synthetic solver invariant; it does not validate arbitrary contact networks, friction, positional correction, external forces or empirical gameplay calibration.

- **Phase D7 — PASS (2026-12-23):** the bounded synthetic oblique-manifold stress matrix passed GCC, Clang and MSVC CI (workflow run [51216462200](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51216462200)). Cases with 4, 8, 16 and 24 non-parallel dynamic targets, unequal masses, and forward/reversed contact order all converged and preserved stable-identity output association, closed-system momentum on all axes, non-negative unilateral impulses, and non-increasing kinetic energy at zero restitution. This remains a deterministic bounded solver stress regression; it is not proof for arbitrary contact graphs, friction, positional correction, external forces or calibrated gameplay.

- **Phase D8 — PASS (2026-12-23):** the shared-target feature stress matrix passed GCC, Clang and MSVC CI (workflow run [51217341503](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51217341503)). Synthetic cases with 4, 8 and 16 distinct contact features attached to one dynamic target converged in forward and reversed feature order, preserved shared accumulated target-body velocity and feature-identity impulse association, conserved closed-system momentum, kept unilateral impulses non-negative, and did not create kinetic energy at zero restitution. This is a bounded deterministic solver regression for a shared-target coupling pattern; it does not establish arbitrary contact-graph correctness, friction, positional correction, external-force behavior or empirical gameplay calibration.

- **Phase D9 — PASS (2026-12-23):** the mixed shared/distinct-target network regression passed GCC, Clang and MSVC CI (workflow run [51218158980](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51218158980)). The deterministic three-contact case combines two features on one dynamic target and a third feature on a second target with a different mass. Forward/reversed input order converged with identity-stable outputs; shared-target features reported the same accumulated body velocity; closed-system momentum was conserved; unilateral impulses remained non-negative; and zero restitution did not create kinetic energy. This is a bounded synthetic topology regression, not proof of arbitrary contact-graph correctness or gameplay calibration.

- **Phase D10 — PASS (2026-12-23):** the oblique mixed shared/distinct-target network regression passed GCC, Clang and MSVC CI (workflow run [51218528289](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51218528289)). The deterministic three-contact case uses three non-parallel normals, two features coupled to one dynamic target and a third feature on a second target with a different mass. Forward/reversed feature ordering converged with permutation-invariant ball response and identity-stable target velocities/impulses; shared-target features reported one accumulated body velocity; closed-system momentum was conserved on all axes; unilateral impulses remained non-negative; and zero restitution did not create kinetic energy. This is a bounded synthetic solver regression only; it does not establish arbitrary contact-graph correctness, friction, positional correction, external-force behavior or empirical gameplay calibration.
