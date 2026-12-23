# Project-wide audit — 2026-12-23

- **Repository:** `nguyennhk04work-prog/Football-Simulation-Game`
- **Audit baseline:** `main` at the snapshot inspected on 2026-12-23
- **Workstream checkpoint:** DOC-100 Phase D11 / PR #18 (kept separate from `main`)
- **Status:** First audit pass with targeted documentation/CI corrections; not a claim of exhaustive proof or production readiness.

## 1. Corrections applied in this audit branch

1. **Project status report (QLDA-004):** reconciled the approved UE 5.9 prototype decision, the existing portable C++ simulation core, its actual integration limits, and the current AUD-002 coverage counts. Explicitly distinguishes synthetic fixture coverage from empirical validation.
2. **Roadmap:** corrected the stale statement that constant-acceleration and accelerated sphere-plane support had not been integrated into World-Step. DOC-092/DEC-028 accelerated sphere–translating-capsule integration is now described as an implementation candidate with open numerical/gameplay gates.
3. **C++ CI:** changed the default core workflow from one Ubuntu runner to a GCC/Clang/MSVC matrix, using the same three compiler families already exercised successfully on the D11 PR branch.
4. **PR #18 metadata:** updated its validation section to reflect GitHub Actions run #441, which completed successfully on GCC, Clang and MSVC. PR #18 remains Draft and unmerged.
5. **Accelerated capsule CCD fix:** MSVC diagnostics isolated a false t=0 hit when a tiny rounded initial overlap occurred while the bodies were separating. The audit branch now checks relative approach before returning an initial contact and rejects exit roots while preserving later entering roots. Regression coverage includes tiny rounded overlap, later re-contact and the separate unsupported inelastic resting-contact guard. Run #452 passed GCC, Clang and MSVC (7/7 CTest suites on each compiler). The fix is verified by CI on this branch, but remains unmerged pending review.

## 2. Confirmed findings and risks

### High — competing DOC-093 implementation branches

- PR #2 (`feat/doc093-interval-certified-ccd`) and PR #7 (`feature/doc093-interval-primitives`) are independent implementations based on different mainline snapshots and have overlapping CCD/interval/World-Step scope. Rechecked against current `main` SHA `394cff47f5f0b8750df019d7fa02a8a1e9142f22`: PR #2 is 68 commits ahead / 7 behind; PR #7 is 101 ahead / 5 behind. Comparing PR #2 to PR #7 gives 103 ahead / 68 behind from their merge base. Both report non-mergeable; do not update/merge either blindly.
- PR #2 reports a three-compiler CI run, but its base is an older main SHA and its branch is behind the current main snapshot.
- PR #7 is based on the newer main snapshot and reports substantial GCC-only regression coverage; its own description lists cross-platform floating-point behavior, interval-enclosure proof, projection-region proof and resting-contact policy as open.
- The branches must not be merged one after the other without a deliberate comparison/reconciliation. A single implementation path must be selected after API, proof obligations, test coverage and portability are reviewed.

### High — numerical and gameplay acceptance remain open

- The existing accelerated CCD / World-Step code is an implementation candidate, not a formal numerical certification or gameplay-validated solver.
- The current World-Step contract still excludes or leaves open general resting-contact/manifold handling, angular response/spin, rotating/deforming player capsules, finite pitch/goal geometry, animation/rig mapping and empirical calibration.
- A green CI result only verifies the test suite that ran; it cannot establish physical realism or completeness.

### High — MSVC exposed an accelerated-contact regression (resolved on audit branch; review pending)

- Matrix run #442 passed GCC/Clang but failed MSVC in `world_step_tests` with exit code `0xc0000409`; tracing narrowed the first failure to `testAcceleratedBallPlayerContactUsesCurvedTrajectory`.
- Source inspection found an order-of-checks defect: a tiny positive initial penetration caused by rounded TOI placement was returned as an impact before checking whether the ball was already separating after the previous response.
- The fix checks relative approach before returning initial contact, rejects exit roots, and retains later entering roots. New regression cases cover tiny rounded overlap while separating and a later re-contact.
- A second failure was a test-fixture issue: the stable-ID tie-break test used restitution 0 with inward acceleration, intentionally triggering the existing fail-fast guard for unsupported resting contact. The fixture now uses restitution 1, and a separate test explicitly verifies the inelastic resting-contact fail-fast behavior.
- Run #452 completed SUCCESS on GCC, Clang and Windows/MSVC. All 7/7 CTest suites passed on each toolchain. This verifies the current branch against its configured tests; it does not prove general resting-contact support or numerical certification. PR #19 remains Draft/unmerged pending review.

### Medium — mainline CI coverage was narrower than the audit branch

- At the audit baseline, `.github/workflows/cpp-core-tests.yml` on `main` used only `ubuntu-latest`.
- PR #19 changes the workflow to GCC, Clang and MSVC. Run #452 passed all three jobs with all 7/7 CTest suites on each compiler. This matrix is verified on the PR branch but is not yet active on `main` until the PR is reviewed and merged.

### Medium — project status and roadmap drift

- QLDA-004 described the engine as not yet approved and implied no motion/collision prototype existed, contradicting DEC-026 and later code/CI records.
- QLDA-004 contained obsolete AUD-002 coverage figures. DOC-074's current inventory records 50/67 production-v0.4 executable synthetic rows, 17/67 typed-draft rows and 0/67 design-only rows; 17/17 typed-draft rows have draft fixtures. These are not empirical validation counts.
- ROADMAP previously stated accelerated integration had not reached World-Step despite later DOC-092/DEC-028 implementation records.

### Low — D11 PR description was stale

- PR #18's body said GCC/Clang/MSVC CI was pending. Run #441 is completed successfully on all three compiler jobs; the PR body is now corrected.
- PR #18 adds a focused synthetic regression for restitution 0.35. It does not validate friction, positional correction, external forces, arbitrary contact graphs or gameplay calibration.

## 3. Additional documentation and workbook consistency findings

- **DOC-016 version mismatch:** the HTML metadata/header identified version 1.14.0, while the body metadata said 1.13.0. Corrected the body metadata to 1.14.0 on the audit branch; the document content remains a draft and its empirical/DB gates remain open.
- **DOC-074 catalogue drift:** the catalogue listed version 0.2.2 and old 10/67 coverage, while the document itself is version 0.3.0 and records 50/67 production-v0.4 executable synthetic rows plus 17/17 typed-draft fixture-backed rows (not production coverage). Corrected the catalogue row on the audit branch.
- **DOC-093/decision/roadmap drift:** `main` still carried a stale `PROPOSAL — awaiting owner approval` status, although the project owner had approved the direction and DEC-029 was recorded on PR #2's branch. Updated DOC-093, ROADMAP, DOC-009 and QLDA-004 on this audit branch to show approval for implementation while explicitly keeping PR #2/#7 reconciliation and numerical acceptance open. DEC-029 is not claimed to be present on PR #7 or on `main`.
- **PR #7 strict-FP build-contract defect:** the interval/CCD test executables had strict floating-point flags, but the `football_sim_core` library containing the interval arithmetic and CCD implementation did not. This could invalidate the outward-rounding assumptions under compiler contraction/reassociation. Added `-fno-fast-math -ffp-contract=off` / `/fp:strict` to the library target on PR #7 branch (`1e4442b`), then documented the requirement and copied the GCC/Clang/MSVC matrix workflow from the audit branch (`6da9e97`). No new CI run has appeared for the updated PR #7 head yet; the strict-library-flags correction and three-compiler matrix remain pending verification. PR #7 stays Draft.
- **Build-artifact ignore gap:** the README's documented CMake command generates a root `build/` directory, but `.gitignore` did not exclude CMake build output. Added root `/build/`, `cmake-build-*`, `/out/`, CMake cache/files, `Testing/`, `compile_commands.json` and `*.o` exclusions on PR #19 branch. Kept global `*.obj` unignored because `.gitattributes` intentionally tracks 3D `.obj` assets through LFS; root build directories are the safe boundary. This prevents routine build output from polluting commits without hiding source assets.
- **AUD-002 workbook revision traceability:** the uploaded filename says V2.1, but the internal guide/review sheets still identify AUD-002 as V1.8 and the guide only records additions through V2.0; there is no explicit V2.1 change entry. This is a release/version-traceability gap, not evidence that the 88 mappings are wrong. Do not silently relabel the workbook or treat filename as authoritative until its change history is reconciled.
- **AUD-002 source-vs-draft semantics:** source sheet 04 contains generic template definitions; sheet 36 contains 88 attribute-specific operational definitions, all marked draft/proposed. This is consistent with the documented draft status, but must not be described as 88 fully approved operational definitions.
- **AUD-002 acceptance gates:** workbook sheet 38 records G01 structural ID coverage as PASS; G02–G09 remain pending or unrun, G10 is locked. Sheet 38 reports 0/88 empirically validated, no physical DDL/DB integration, and runtime binding off. The 88/88 mapping/trace count is a structural check only.
- **AUD-002 repeated-template risk:** all 88 rows in sheet 27 are populated, and the 88 scenario descriptions are distinct, but several measurement fields have only 11 distinct templates across 88 attributes; source/evidence, reliability, sample-size guidance, calibration approach and acceptance wording are each repeated identically across all 88 rows. This is an intentional draft scaffold only if later specialized; it is not 88 independently validated measurement protocols. Sheet 36 has 88 distinct operational-definition drafts, but source/reliability/OVR policy/status fields are mostly common policy text. Keep all 88 in draft until attribute-specific protocol/provenance and domain review are completed.
- **AUD-002 workbook version history:** the filename identifies V2.1, but the workbook's own guide/review metadata contains V1.1/V1.8 and additions through V2.0 only; it does not identify V2.1 or describe the addition of sheets 36–38. The uploaded file was not altered in this audit tranche because this needs a controlled version-history update, not a cosmetic rename.

## 4. Verified positive checks

- The AUD-002 workbook previously inspected in this project has 88 unique source IDs, 88 unique logical mappings and 88 unique subsystem trace rows, with exact set correspondence. All mappings remain draft/proposed; no empirical validation or runtime binding is authorized by that workbook.
- PR #18 head SHA: `8a535bf5f1d389db1e9e5b985b9a671bcdaae2c6`; run #441 succeeded on GCC, Clang and MSVC.
- PR #18 is still OPEN / DRAFT / UNMERGED.
- PR #17 is the D10 base of PR #18; the D11 branch remains a separate stacked workstream, not a change already present on `main`.
- CMake defines separate CTest executables for PlayerMotion, BallMotion, Collision, BallPlayerContact, BallInteraction, BallFootAction and WorldStep. The core test inventory is therefore not limited to the first executable listed in CMake.

## 5. Not yet verified / next audit gates

1. Review PR #19's exact diff and CI run #452; it passed GCC/Clang/MSVC, but remains Draft/unmerged.
2. Perform a line-by-line comparison of PR #2 and PR #7, including interval arithmetic assumptions, root isolation, capsule projection regions, API semantics, TOI ordering, and tests. Do not merge either automatically.
3. Expand adversarial/property/differential tests for CCD and World-Step, especially tangencies, endpoint/projection transitions, scale/conditioning, overflow, initial overlap/touch, repeated contact, simultaneous contacts, and energy/momentum invariants.
4. Audit all 88 AUD-002 rows against source definitions, measurement contracts, validators and domain decisions; workbook structural correspondence is not proof that every definition is correct.
5. Continue reconciling DOC-016/DOC-074 catalogue metadata, AUD-002 workbook revision history, DOC-100 branch records, decision register, roadmap and QLDA-004; the two version/catalogue corrections are now on the audit branch.
6. Establish a clean clone/build reproducibility check and later an Unreal 5.9 prototype integration/build gate.
7. Only after numerical and gameplay gates pass, proceed to empirical calibration. Do not unlock OVR/G10 or runtime binding as part of this audit.

## 6. Safety of changes

- The audit branch changes accelerated sphere/capsule CCD contact selection and adds regression tests; CI run #452 passes all three compiler jobs, but the runtime fix is still unmerged and awaiting review.
- No player ratings, OVR/G10, AUD-002 scoring, production schema, database DDL, runtime attribute binding or engine lock decision was changed.
- `main` was not modified, no PR was merged and no branch was force-updated.
- All edits are isolated on this audit branch for review.


## 7. Follow-up review after PR #7 strict-floating-point correction — 2026-12-23

### Current branch topology (rechecked against main SHA `49773f7f51d3a85d21612cf36a34d1d087d45bf5`)
- PR #2 head `b97bc0c3a0257d54a2d404b1310ebd7162fdf45e`: 68 commits ahead / 16 behind current main; merge state dirty.
- PR #7 head `4034719fb46173277d6c6d19a13d0c08334cdef5`: 104 commits ahead / 14 behind current main; merge state dirty.
- PR #19 head `0c917d9f82a64f700cad6d474f23f0636b07ba89`: 34 commits ahead / 9 behind current main; merge state dirty.
- Comparing PR #7 against PR #2 shows 106 commits ahead / 68 behind from their merge base. They remain competing implementations; neither can be merged blindly.
- Downstream dependency chain: PR #3 is based on #2; #4 on #3; #5 on #4; #6 on #5. PRs #8 and #9 are sibling branches based on #6; PR #10 is based on #9, followed sequentially by #11–#18. PR #7 is independent on main. Selecting PR #7 therefore requires an explicit reconciliation plan for the DOC-094/DOC-098/DOC-099/DOC-100 work, not merely choosing one CCD PR.

### Additional source findings and isolated corrections on PR #7
- World-Step could ignore a zero-time initial plane overlap when the ball was separating but inward acceleration could bring it back through the plane. Added a fail-closed `UncertainCCD` guard and regression `testAcceleratedOverlappingPlaneSeparatingThenReturningFailsClosed`.
- Certified plane initial-overlap contact geometry returned the sphere's bottom point rather than a point on the plane. Changed it to project onto the plane equation and added `testInitialOverlapContactPointLiesOnPlane`.
- The zero-time no-impulse path could also silently advance through persistent tangential/stationary overlaps. Tightened both plane and capsule handling to require strictly outward normal velocity and non-inward normal acceleration before ignoring the overlap; otherwise return `UncertainCCD`. Added plane and capsule tangential-overlap regressions.
- These changes are on PR #7 only; `main` is unchanged. Latest PR #7 head is `4034719fb46173277d6c6d19a13d0c08334cdef5`.
- **Validation pending:** GitHub Actions currently has no run associated with this latest head. The new fixes/tests are not CI-verified and must not be marked PASS.


- Comparative source check of PR #2 found the same two plane-specific risks in its separate implementation: initial-overlap contact geometry uses the sphere-bottom point rather than projection onto the plane, and World-Step has no matching fail-closed guard before suppressing a zero-time plane contact with no impulse. These corrections have **not** been applied to PR #2. If PR #2 is selected, port the behavioral fix and regression coverage against its API; do not copy PR #7 implementation files wholesale.

### Updated disposition
- Keep PR #2, PR #7, and PR #19 Draft and unmerged.
- Do not start integrating the DOC-100 stacked chain into a selected DOC-093 implementation until the owner-approved reconciliation decision is documented and the latest code/tests have passed CI.
- Retain the fail-closed behavior as the safe interim contract; no production numerical certification or gameplay validation is claimed.


## 8. Phiên tiếp tục kiểm toán — xác minh GitHub ngày 2026-12-23

### Snapshot PR và CI
- PR #7: OPEN/DRAFT, base `main`, head `feature/doc093-interval-primitives`, SHA `4034719fb46173277d6c6d19a13d0c08334cdef5`; merge state dirty. So sánh hiện tại với `main`: 108 commits ahead / 14 behind. Truy vấn workflow runs theo cả `pull_request` và `push` cho đúng SHA đều không trả run; strict-FP CMake trên nhánh PR #7 đã được đọc lại và xác nhận áp dụng cho target `football_sim_core`, nhưng chưa có CI xác minh head này.
- PR #20: OPEN/DRAFT, base đúng PR #7 head `4034719fb46173277d6c6d19a13d0c08334cdef5`, head `fix/doc093-initial-overlap-proof` SHA `b36334d403ca1a18c03b58fc1a81ba1b438a9483`; mergeable theo metadata hiện tại. GitHub Actions run #501 (run ID `51237750867`) COMPLETED/SUCCESS trên đúng head; GCC, Clang và Windows/MSVC đều Configure/Build/Test SUCCESS. Ba job đều hoàn tất thành công. PR #20 vẫn Draft/unmerged.
- PR #18: OPEN/DRAFT, head `aaf93b5a5391dd939e7e96ebfb774212fe09ef60`; run #471 (run ID `51226198449`) SUCCESS trên đúng head với GCC/Clang/MSVC.
- PR #19: OPEN/DRAFT, base `main`, head `audit/project-wide-review-2026-12-23` SHA `5c75a2b1bad27765753546e38ab40c0ff4fd1427`; merge state dirty. So sánh hiện tại với `main`: 37 commits ahead / 9 behind. Không có workflow run truy vấn được cho đúng head SHA. Run #452 được PR description ghi nhận là PASS trên code snapshot `fd78bcfab323b426332ae978746e5e843a5cee2e`; các commit sau đó được mô tả là docs-only, nhưng không được đồng nhất bằng chứng đó với CI chạy trên head mới nhất.
- Repository mặc định vẫn là `main`; không có thay đổi nào được thực hiện trên `main`, không PR nào được merge hoặc đóng.

### Kiểm tra lại các khoảng trống DOC-093 trên PR #20
- `IntervalArithmetic.h`: có outward expansion bằng `nextafter`, kiểm tra IEC 60559 và FE_TONEAREST; tài liệu/code vẫn tự giới hạn đây là engineering primitive, chưa phải chứng minh cross-platform cho mọi compiler/libm. Các phép toán không hữu hạn trả về trạng thái không có interval để caller fail-closed.
- `IntervalRootIsolation.h`: có left-first subdivision, budget/depth guard và trả Uncertain cho tangency/endpoint/điều kiện chưa phân định. Đây là primitive riêng; không được nhầm là đã tích hợp vào chứng minh capsule theo vùng.
- `CertifiedCapsuleCCD.cpp`: chưa tích hợp region-wise endpoint A / cylinder body / endpoint B root isolation đầy đủ; contact geometry/normal chưa có interval enclosure qua toàn bộ TOI bracket.
- `WorldStep.cpp`: vẫn dùng midpoint của TOI bracket để lấy impact state và tính impulse/contact response. Collision ordering giữa các bracket chồng lấn đã fail-closed, nhưng điều đó không chứng nhận sai số vật lý của downstream response.
- `CertifiedPlaneCCD.cpp`: initial touching/near-touching có thể trả Uncertain theo chính sách bảo thủ; đây là giới hạn có chủ đích, không được chuyển thành NoHit bằng suy đoán.
- Không đặt tolerance vật lý tùy tiện. Cần chốt contract absolute/relative tolerance, đơn vị, miền áp dụng và oracle độc lập trước khi triển khai acceptance gate downstream.

### Disposition
- Giữ nguyên trạng thái Draft/unmerged của PR #7/#20/#18/#19.
- Không rebase, merge, force-push hoặc thay đổi dependency graph.
- Tiếp tục ưu tiên: (1) xác minh/khắc phục CI cho head PR #7; (2) thiết kế chứng minh physical TOI → impact/contact/impulse/post-impact state; (3) hoàn thiện region-wise capsule proof và contact geometry enclosure; (4) kiểm tra adversarial/property/differential coverage.
- Kết quả này là cập nhật kiểm toán trên nhánh audit, không phải tuyên bố đã hoàn tất audit toàn repository hoặc numerical certification.


## 9. So sánh sơ bộ hai implementation DOC-093 độc lập — PR #2 và PR #7

### Snapshot và CI
- PR #2: OPEN/DRAFT, head `b97bc0c3a0257d54a2d404b1310ebd7162fdf45e`, base `main` SHA `899c5faa1d9cc9848c6f43d7b1cfc406d1f0ba33`; hiện 68 commits ahead / 16 behind `main`, merge state dirty. Run #152 (ID `51069066431`) SUCCESS trên đúng head theo truy vấn workflow `pull_request`.
- PR #7: OPEN/DRAFT, head `4034719fb46173277d6c6d19a13d0c08334cdef5`; hiện 108 commits ahead / 14 behind `main`, merge state dirty. Không có run theo đúng head trong truy vấn `pull_request` hoặc `push`.
- So sánh PR #2 → PR #7: 110 commits ahead / 68 behind từ merge base; đây là hai code line phân kỳ, không phải hai PR có thể ghép tuần tự an toàn.

### Khác biệt kỹ thuật đã xác nhận khi đọc source
- **Interval representation:** PR #2 dùng `double` trong `footballsim::numeric::Interval`; PR #7 dùng `long double` trong `footballsim::detail::NumericInterval`. Cả hai đều outward-expand bằng `nextafter`, guard IEC 60559/FE_TONEAREST và yêu cầu strict floating-point compiler options trên library target. PR #2 dựa vào precision double; PR #7 dựa vào long double nhưng MSVC có thể có precision tương đương double, vì vậy behavior/certifiability khác nhau theo nền tảng.
- **Root isolation:** PR #2 có recursive interval subdivision và monotonic bisection trong `IntervalRootIsolation.h`; PR #7 có left-first worklist/subdivision, depth/subdivision budgets và trả Uncertain khi endpoint/tangency/width chưa chứng minh. PR #7 root-isolation primitive hiện chưa được tích hợp thành proof region-wise cho capsule; không được suy ra primitive riêng đồng nghĩa capsule proof đã hoàn tất.
- **Plane initial-overlap geometry trên PR #2:** `CertifiedCollision.cpp` tạo contact point bằng `startCenter - plane.normal * movingRadius`. Đây là điểm support của sphere theo pháp tuyến, không phải phép chiếu tâm lên mặt phẳng; khi đã xuyên lấn, điểm đại diện có thể không nằm trên mặt phẳng. Penetration dùng midpoint của clearance interval nên cũng chỉ là giá trị đại diện, không phải bound đã chứng nhận.
- **Plane normal scale trên PR #2:** query chấp nhận normal có độ dài lệch tối đa (10^{-6}) khỏi 1, nhưng clearance trừ `movingRadius` thay vì `movingRadius * |normal|`. Với normal chỉ gần unit, signed support distance bị lệch theo độ dài normal. PR #7 đã tính enclosure cho `|normal|` và chiếu contact point lên plane equation; cần giữ các regression đó nếu PR #7 được chọn.
- **World-Step downstream:** cả hai implementation dùng representative/midpoint TOI để tính impact state/response. Cả hai đều chưa đóng physical-error propagation từ bracket tới contact geometry, impulse và post-impact state. Việc PR #7 lưu lower/upper và fail-closed khi ordering bracket overlap là điểm tốt hơn về ordering, nhưng chưa phải downstream certification.
- **Initial overlap / resting contact:** PR #7/#20 có các fail-closed regression mới hơn cho unresolved capsule overlap, definite initial capsule penetration và zero-time tangential/stationary contact. PR #2 cần được đánh giá và port behavioral gates tương ứng nếu được chọn; không copy nguyên source file giữa hai kiến trúc.

### Kết luận kỹ thuật tạm thời
- Chưa chọn implementation thắng cuộc chỉ dựa vào số lượng commit hoặc CI xanh.
- PR #2 có CI đúng head và API/interval design riêng, nhưng đã xác định ít nhất hai vấn đề cụ thể ở plane initial-overlap contact geometry/normal scaling.
- PR #7/#20 có các sửa chữa và test bổ sung đáng kể, nhưng PR #7 head chưa có CI; PR #20 CI xanh không thay thế việc giải quyết downstream midpoint và capsule region-wise proof.
- Cần review đầy đủ API compatibility, tests, numerical assumptions, contact semantics, World-Step behavior và dependency chain trước khi đề xuất một nhánh canonical. Không merge hoặc rebase nhánh nào trong bước này.


## 10. Deep source review — capsule CCD, root isolation and world-step (PR #20 head)

Đã đọc lại toàn bộ các file trọng yếu sau trên ref `fix/doc093-initial-overlap-proof`:
- `IntervalArithmetic.h` blob `aa8164e1e89eb3651d525b4f6243935af83f7c40`
- `IntervalPolynomial.h` blob `075a60a3671016c4bc140642566d6247ff4da130`
- `IntervalRootIsolation.h` blob `bf0c2915ea09aeb42401a26f24f650364c76188f`
- `CertifiedCapsuleCCD.cpp` blob `ece546dbdb45d92688eda9a59821758aae1ef699`
- `CertifiedPlaneCCD.cpp` blob `9d2c5612bb0f66da177590b00a725e8beb43db7f`
- `WorldStep.cpp` blob `b5dd2836f39ef2a7a27976fa5c9eb660e903ec71`
- `IntervalArithmeticTests.cpp`, `IntervalRootIsolationTests.cpp`, `CertifiedCapsuleCCDTests.cpp`, `CertifiedPlaneCCDTests.cpp`, `WorldStepTests.cpp` (test sources đã đọc).

### Finding CCD-PR20-01 — Capsule Hit geometry chưa được chứng nhận (HIGH, đã xác nhận từ source)
Trong nhánh capsule, sau khi tìm được một time bracket đủ hẹp, code:
1. Chọn midpoint của bracket.
2. Tính ball center, capsule segment và projection bằng phép tính scalar `long double`.
3. Tạo contact normal và contact point bằng `sqrt`, phép chia và cast về `double`.
4. Trả bracket TOI outward-rounded cùng contact geometry scalar đó; không trả interval enclosure/error bound cho normal hoặc contact point.
5. Với initial overlap, gọi `querySphereCapsuleContact` để tạo contact geometry từ routine không phải interval enclosure.

Do đó, bracket thời gian có thể là conservative nhưng chưa chứng nhận contact geometry tương ứng. Đây là một gap cụ thể, độc lập với việc chọn width 1e-12. Cần enclosure của toàn bộ moving center và closest-point projection trên bracket; phải xử lý projection region switching, endpoint/body boundaries, normal degeneracy và propagation qua cast về double. Initial overlap cần cùng tiêu chuẩn geometry.

### Finding CCD-PR20-02 — Capsule root proof là subdivision clearance, không phải region-wise root isolation (HIGH, đã xác nhận từ source)
`CertifiedCapsuleCCD.cpp` hiện dùng worklist subdivision trên clearance của closest-point-to-segment; projection được interval-clamp trong mỗi interval. Chưa thấy tách riêng và chứng minh các miền endpoint A, cylindrical body, endpoint B, cũng chưa có proof artifact ghi region nào đã loại trừ/được chứng minh. Cách làm conservative có thể trả Uncertain khi projection interval rộng, nhưng chưa đủ để tuyên bố hoàn tất region-wise certification. Không thay thuật toán trước khi có adversarial/differential evidence.

### Finding CCD-PR20-03 — WorldStep tiêu thụ đại diện midpoint (HIGH, đã xác nhận từ source)
Trong accelerated plane path, WorldStep lấy midpoint của `timeLowerFraction/timeUpperFraction`, tích phân impact state tại thời điểm đại diện này rồi tính normal/friction impulse. Trong capsule path, code nhận contact geometry scalar từ CCD và tích phân/response trên đại diện thời gian. Không có error propagation gate tại call site cho impact position/velocity, contact point/normal, impulse hoặc post-impact state. Ordering fail-closed khi time brackets overlap là hữu ích nhưng không đóng gap này.

### Root-isolation observations (chưa kết luận là defect)
- Polynomial primitive sử dụng Horner interval evaluation, left-first subdivision, endpoint sign test, derivative enclosure và explicit Uncertain cho tangency/budget exhaustion.
- Test hiện có bao gồm simple root, no-root, tangency, budget exhaustion, close roots và exact normalized-time-zero endpoint.
- Chưa thấy test riêng cho exact root tại upper domain endpoint, multiple odd roots nằm trong cùng một bracket, hoặc chứng minh uniqueness/root-count trong bracket trả về. Đây là coverage/certification gaps cần đánh giá; chưa đủ căn cứ gọi là false result.
- Root isolation primitive hiện được Plane CCD dùng trực tiếp; Capsule CCD dùng subdivision riêng trên clearance.

### Test coverage limitations
- Các test nguồn đọc được chủ yếu là deterministic hand-authored scenarios và assertion theo expected geometry/time.
- Chưa thấy trong các file đã đọc một independent high-precision oracle, randomized/property-based corpus, metamorphic test suite hoặc cross-platform serialized golden corpus chứng minh enclosure.
- Điều này không khẳng định các phương pháp trên không tồn tại ở nơi khác trong repository; phải kiểm tra toàn bộ tree/test inventory trước khi kết luận.

### Action plan được ưu tiên
1. Thiết kế một impact-state interval contract: bracket → position/velocity enclosure.
2. Thiết kế contact geometry enclosure cho plane và capsule, bao gồm initial overlap.
3. Thiết kế impulse/post-impact enclosure và tolerance acceptance contract; không tự đặt ngưỡng.
4. Bổ sung adversarial tests cho capsule projection switching, endpoint/body transitions, degenerate normals, exact upper-endpoint roots và nhiều roots gần nhau.
5. Tạo independent oracle có độ chính xác cao hơn và differential corpus trước khi sửa solver.


## 11. Mainline product-scope and CI audit — main @ 2026-12-23

### Repository inventory (recursive Git tree, main)
Đã kiểm kê tree trên `main`, không chỉ dựa vào README:
- `Source/FootballSimCore/`: engine-independent C++ simulation core; các module PlayerMotion, BallMotion, Collision, AcceleratedCapsuleCCD, CollisionResponse, BallPlayerContact, BallInteraction, BallFootAction, WorldStep.
- `Tests/FootballSimCore/`: 7 test executables được khai báo trong CMake (PlayerMotion, BallMotion, Collision, BallPlayerContact, BallInteraction, BallFootAction, WorldStep).
- `.github/workflows/`: 2 workflow (C++ core; measurement-contract).
- Không thấy `.uproject`, Unreal `Config/`, `Content/`, hoặc project game Unreal trong recursive tree của main.
- README nói rõ các primitive C++ chưa phải world collision manager, Unreal project hoặc gameplay hoàn chỉnh. Vì vậy cần phân biệt: **đã có C++ simulation-core prototype/slice**, nhưng **chưa có game executable/Unreal playable prototype được xác minh**. Không mô tả repository là hoàn toàn không có prototype kỹ thuật.

### Finding CI-MAIN-01 — Main C++ CI chỉ chạy Ubuntu (MEDIUM, confirmed)
Workflow `.github/workflows/cpp-core-tests.yml` trên main chỉ khai báo `runs-on: ubuntu-latest`, một configure/build/CTest job. Không có matrix Clang, Windows/MSVC trong workflow main hiện hành. CMake warning-as-error được bật nhưng không thấy strict floating-point flags ở target library trên main. PR #19 mô tả đề xuất matrix GCC/Clang/MSVC; đó chưa phải trạng thái main. Vì vậy CI xanh trên main (nếu có) chỉ xác nhận cấu hình runner được workflow chạy, không phải portability trên MSVC/Clang.

### Finding SCOPE-MAIN-01 — Trạng thái tài sản sản phẩm phải mô tả chính xác (MEDIUM, confirmed)
README và recursive tree nhất quán rằng C++ simulation core đã tồn tại nhưng chưa phải game hoàn chỉnh/Unreal project. QLDA-004 mục 4 ghi chưa có project Unreal, build game hoặc prototype chơi được. Đây không phải mâu thuẫn nếu dùng đúng định nghĩa, nhưng cách diễn đạt “chưa có prototype” chung chung sẽ gây hiểu sai vì đã có C++ prototype slice. Báo cáo trạng thái cần phân tách rõ:
1. C++ engine-independent simulation slice: có trong repo.
2. Unreal Engine project: chưa thấy trong main tree.
3. Playable match/game build: chưa có bằng chứng xác minh.
4. AI chiến thuật, thủ môn, luật trận đấu, career/save-load: thiết kế/tài liệu hoặc roadmap, chưa thấy triển khai đầy đủ trong C++ slice hiện tại.

### Mainline runtime risk requiring dedicated follow-up (not yet defect verdict)
`AcceleratedCapsuleCCD.cpp` trên main là solver scalar dùng `long double`, polynomial coefficient arithmetic và `nearZero` threshold dựa trên machine epsilon. Khác với nhánh PR #20 dùng interval arithmetic và typed `Hit/NoHit/Uncertain/InvalidInput`. Cần review kỹ cách solver phân hoạch endpoint/cylinder, xác minh nghiệm, scale-conditioning và các false-positive/false-negative adversarial cases. Việc dùng `long double`/epsilon heuristic tự thân chưa đủ để kết luận bug, nhưng không được gọi đây là certified CCD.
`WorldStep.cpp` trên main tiêu thụ scalar `timeFraction` và scalar contact geometry, rồi tính impact state/impulse trực tiếp. Do đó các rủi ro numerical response đã nêu ở các mục trước tồn tại rõ trong đường chạy mainline hiện tại, không chỉ trong PR candidate.

### Build/test evidence boundary
Đã đọc CMake và workflow YAML trên main, xác nhận 7 test executables được đăng ký trong CMake. Trong lượt này chưa chạy clean clone/build/CTest trong container và chưa lấy run cụ thể trên SHA main hiện tại; do đó không ghi nhận một kết quả test mới. Các báo cáo CI của PR #19 hoặc PR #20 không được chuyển thành bằng chứng cho main.

### Next review tranche
1. Review đầy đủ scalar accelerated capsule CCD trên main: root isolation, endpoint/cylinder regions, polynomial degeneracy, scale handling, tangency, earliest root.
2. Review all WorldStep scheduling semantics: contact iteration budget, zero-time contacts, deterministic ordering, remaining-time accounting, simultaneous contacts.
3. Review collision response: momentum/energy invariants, friction cone, static/dynamic body combinations, positional correction and penetration.
4. Review ball ground model and player movement integration for timestep sensitivity and unit/parameter contracts.
5. Review measurement validator/data pipeline separately from gameplay core; do not conflate CI for AUD-002 with game runtime readiness.


## 12. Deep review tranche — mainline scalar Capsule CCD (2026-12-23)

### Finding CCD-MAIN-02 — Scale-dependent near-zero root acceptance (HIGH, source-level counterexample identified; executable regression pending)

**Evidence (main @ `49773f7f51d3a85d21612cf36a34d1d087d45bf5`):**
- `Source/FootballSimCore/src/AcceleratedCapsuleCCD.cpp`: `evalScale()` returns `max(1, sum(abs(c_i) |x|^i)`; `nearZero()` compares the polynomial residual against `128 * numeric_limits<long double>::epsilon() * evalScale()`.
- `rootsIn()` accepts every cut point (domain endpoints and derivative critical points) as a root when `nearZero()` returns true.
- The floor of 1 makes the acceptance threshold absolute for polynomials whose natural coefficient scale is much smaller than 1. It is not scale invariant.
- Existing `Tests/FootballSimCore/CollisionTests.cpp` has accelerated-plane tests, but the checked portion of the suite does not establish scale-invariance of the scalar accelerated capsule solver across very small world scales.

**Concrete adversarial construction for regression:**
- Degenerate capsule segment: A = B = (0, 0, 0), capsule radius = 1e-10.
- Moving sphere radius = 1e-10, start center = (1e-9, -0.5e-10, 0), velocity = (0, 1e-10, 0), acceleration = (0, 0, 0), duration = 1 second.
- Combined radius is 2e-10. The closest center-to-capsule distance over the entire sweep is 1e-9, so the true clearance is strictly positive; there is no collision.
- The squared-clearance polynomial has a natural magnitude around 1e-18, while the current near-zero threshold is at least 128 times long-double epsilon because evalScale is floored at 1. On common extended-precision platforms, this threshold is larger than the positive clearance residual.
- Since rootsIn() checks the domain cut points with nearZero(), the solver can admit a separated endpoint as a root and return a false impact. This is a source-derived counterexample and numerical magnitude analysis; the C++ executable has not yet been run, so keep the verification state explicit.

**Expected / actual risk:**
- Expected: no hit for a sphere that remains separated at all times.
- Risk: false-positive hit at a domain endpoint or derivative critical point when geometry is uniformly small.
- Severity: HIGH because this can generate phantom player-ball collisions and alter WorldStep response.

**Fix strategy (not yet applied):**
1. Replace the absolute scale floor in the residual test with a genuinely relative polynomial evaluation scale, handling the identically-zero polynomial explicitly.
2. Review underflow/overflow and cancellation behavior before claiming the relative test is sufficient; if a robust bound cannot be established, use an explicit uncertain/fail-closed result rather than treating a heuristic near-zero value as a certified root.
3. Add metamorphic tests that scale all positions, radii, velocities and accelerations consistently over multiple orders of magnitude while preserving normalized trajectory geometry.
4. Add the exact separated degenerate-capsule case above and require no hit; add corresponding true-hit/tangency controls so the fix does not suppress legitimate roots.
5. Run the regression and complete CTest on the exact fix SHA, then verify GCC, Clang and MSVC. Do not change physical tolerances or weaken existing tests.

**Status:** OPEN — source-level defect candidate with a concrete adversarial construction; executable reproduction and fix not yet verified. No runtime source was changed in this tranche.

### Mainline WorldStep and Collision Response — additional review notes

- `WorldStep.cpp` currently selects one earliest scalar hit per iteration. It resolves a candidate's impulse before comparing all candidates, and exact equal-time tie-breaking is by player ID (with the plane handled as the initial candidate). There is no simultaneous-contact manifold solve in this path. This is a known scope/physics limitation; whether it is a defect depends on the intended simultaneous-contact contract.
- The zero-time path can mark a plane/player ignored for the current time and continue the loop without consuming time. A separate proof is required that every such ignored contact is strictly separating and cannot re-enter under acceleration; inspect all plane/capsule branches and mixed simultaneous contacts before calling this safe.
- Contact iteration exhaustion returns `ContactIterationLimitReached` with remaining time. This is explicit rather than an infinite loop, but callers must treat the partial-step status correctly.
- The selected impact response is computed using the candidate's scalar contact geometry and impact velocity before the world state is advanced. No positional correction is applied by `stepWorld`; the standalone correction helper is not evidence that WorldStep uses it.
- `CollisionResponse.cpp` validates that the normal is within 1e-6 of unit length, but then uses it without normalization. Friction also uses a fixed tangential-speed cutoff of 1e-12, which is an absolute velocity threshold and can change behavior under velocity-scale transformations. These require targeted tests and a documented unit/scale contract before any correction is chosen.

**Verification boundary:** Source files were read from `main` at SHA `49773f7f51d3a85d21612cf36a34d1d087d45bf5`. No clean build, CTest, sanitizer run, or executable counterexample was run in this tranche. This audit update does not claim a runtime fix or numerical certification.


## 13. CCD-MAIN-02 remediation candidate submitted (2026-12-23)

**Fix branch:** `fix/ccd-scale-invariant-root-test`  
**Draft PR:** [#21](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/21)  
**Head SHA:** `94362d12400b69fb35342746e76046699f2065e7`  
**Base:** `main` at `49773f7f51d3a85d21612cf36a34d1d087d45bf5`.

### Changes
- `AcceleratedCapsuleCCD.cpp`: normalize polynomial coefficients by their maximum absolute coefficient before degree detection, derivative construction, cut-point residual checks, and interval sign/refinement evaluations. The all-zero polynomial returns no isolated discrete roots. The linear root calculation also uses normalized coefficients.
- `CollisionTests.cpp`: add the exact small-scale separated degenerate-capsule case as a no-hit regression, plus a genuine small-scale impact control with expected TOI 0.4.

### Verification boundary and status
- Both changed files were fetched again from the fix branch and their blob SHAs verified.
- No local CMake build or CTest execution was available/performed in this session.
- No GitHub Actions push run was returned for head SHA `94362d12400b69fb35342746e76046699f2065e7` at the time checked.
- This is a remediation candidate, **not a verified fix**. The new regression has not yet been executed; no claims are made about passing tests, tangency preservation, or numerical certification.
- PR #21 remains Draft/Open and is not merged. Main remains unchanged.
- Further required review: tangencies, exact interval endpoints, repeated roots, coefficient underflow during polynomial construction, extreme dynamic range, and complete CTest on the exact PR head.


### Follow-up refinement to the CCD candidate (2026-12-23)
After reviewing the first patch, the candidate was tightened further: `evalScale()` now returns the local sum of absolute polynomial terms at the queried x **without a floor of 1**, and `nearZero()` explicitly handles a zero evaluation scale. This matters because coefficient normalization alone does not prevent an endpoint residual from being small relative to the local value scale when higher-order terms vanish at that endpoint. The branch now combines coefficient normalization with a local, floor-free evaluation scale. This remains unverified until the exact latest PR head is built and its full tests are executed.


### CI state refresh — PR #21 (2026-12-23)
A pull-request workflow was subsequently discovered for the latest fix head `d9dae4a37af174f7f76e386c13dc48038964cebe`: run `51241197447`, workflow **C++ Simulation Core**, job `build-and-test`. At the time of this update, setup/checkout/configure had completed successfully, the **Build** step was still in progress, and **Test** had not started. This supersedes the earlier observation that no run was returned; no pass/fail conclusion is available yet.


### PR #21 CI failure and correction (2026-12-23)
The first PR workflow run `51241197447` checked out the PR merge commit `ddda87a2e9c1f6004aca376a3d1b1c5120855955`. CMake configure succeeded and the simulation library compiled, but the build failed in `CollisionTests.cpp:734`: the test invocation contained a literal backslash-n sequence, causing a stray-character compiler error and leaving the new test function unused. This was introduced by the patch authoring operation, not by an existing project defect.
- Corrected the invocation to use a real source newline.
- Correction commit: `cafa554b3e857dd3acb893f371ba3ad9fcb9ace3`.
- The failed run did **not** execute CTest; no regression result is available.
- A fresh PR workflow for the corrected head must complete Build and Test before the candidate can be considered verified.


### Corrected-head CI status (2026-12-23)
After correction commit `cafa554b3e857dd3acb893f371ba3ad9fcb9ace3`, a fresh pull-request run `51241301014` (run number 504) was created for PR #21. It has entered `in_progress`; at the latest poll, the job was still in setup and had not yet reported Build or Test results. Treat this as pending, not passing.


### PR #21 corrected-head CI passed (2026-12-23)
Fresh run `51241301014` (run #504), job `build-and-test`, completed with conclusion **success**. It checked out the PR merge ref at merge commit `93a923f6dd3092b4dfd95b17ad4be68bc9c317f8`, combining PR head `cafa554b3e857dd3acb893f371ba3ad9fcb9ace3` with base main `49773f7f51d3a85d21612cf36a34d1d087d45bf5`.
- CMake configure: passed.
- Full build: passed (GNU C++ 15.2.0, Release).
- CTest: **7/7 passed**, including `collision_tests` and `world_step_tests`.
- The new small-scale separated-case regression and genuine-impact control were compiled and executed as part of `collision_tests`.
- This verifies the PR merge snapshot on the Linux/GNU CI environment only. It does not establish Clang/MSVC/Windows coverage, sanitizer cleanliness, formal numerical certification, or correctness across all extreme-scale/tangency cases.
- PR #21 remains Draft/Open and unmerged. Main has not been changed. Keep the PR unmerged pending deeper adversarial CCD review and the broader WorldStep/CollisionResponse audit.
