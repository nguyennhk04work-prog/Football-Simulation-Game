# DOC-093 — Đề xuất kiểm chứng số học cho accelerated CCD

- **Mã tài liệu:** DOC-093
- **Phiên bản:** 0.1.4
- **Ngày:** 2026-12-23
- **Trạng thái:** APPROVED FOR IMPLEMENTATION — PHASE 1 UNDER REVIEW; CCD RUNTIME CANDIDATE IN PR #7/#20; NOT PRODUCTION CERTIFIED
- **Tài liệu liên quan:** DOC-089, DOC-092, DEC-028

## 1. Mục tiêu

Nâng accelerated sphere-plane và sphere-translating-capsule CCD từ bộ giải floating-point đã có regression thành bộ truy vấn có thể:
1. Trả về khoảng thời gian va chạm được bao chặt (TOI interval), không chỉ một số ước lượng.
2. Phân biệt rõ `Hit`, `NoHit`, `Uncertain` và `InvalidInput`.
3. Không biến giới hạn độ chính xác, overflow hoặc ngân sách chia khoảng thành kết quả `NoHit`.
4. Giữ tính xác định và khả năng tái lập trên các cấu hình build được hỗ trợ.

Đây là mục tiêu thiết kế/kiểm chứng, không phải tuyên bố rằng có thể chứng minh mọi phần cứng/compiler nếu chưa khóa môi trường số học.

## 2. Baseline implementation tại thời điểm đề xuất (2026-12-22)

Review mã `AcceleratedCapsuleCCD.cpp` xác nhận:
- Đa thức được lưu bằng `long double`; nghiệm được phân đoạn qua nghiệm đạo hàm, kiểm tra critical point và bisection.
- `nearZero` dùng ngưỡng 128 epsilon nhân scale đánh giá. Ngưỡng này là heuristic, không phải chứng nhận rằng đa thức có nghiệm.
- `rootsIn` có thể coi critical point gần 0 là nghiệm; do đó tiếp tuyến rất sát nhưng không chạm có nguy cơ thành hit giả. Ở chiều ngược lại, điều kiện phân đoạn/độ chính xác hữu hạn có thể không đủ để chứng minh không có nghiệm.
- API hiện trả `optional<SweptSphereHit>`; không có trạng thái `Uncertain`, không có khoảng TOI và không thể biểu diễn “chưa đủ bằng chứng”.
- Kiểm thử hiện có bao phủ một số trường hợp tiếp tuyến, tiny acceleration và tọa độ dịch lớn; chưa có ma trận adversarial scale, projection transition, near-degenerate capsule và cross-platform numeric contract.

Không kết luận implementation hiện tại chắc chắn sai ở mọi trường hợp; kết luận là nó chưa có bảo đảm số học tương ứng với yêu cầu production.

### Trạng thái triển khai hiện tại — 2026-12-23

- PR #7 là nhánh implementation DOC-093 nền; PR #20 là stacked fix dựa trên head của PR #7. Cả hai vẫn Draft/chưa merge; `main` không bị thay đổi.
- Runtime candidate hiện có interval arithmetic, root isolation primitives, typed accelerated plane/capsule CCD và World-Step xử lý TOI bracket. Đây là implementation candidate, không còn đúng khi nói runtime CCD "chưa thay đổi".
- CI #477 đã xác minh GCC/Clang/MSVC với 12/12 CTest suites mỗi môi trường; CI #482 xác minh World-Step linear zero-time overlap guard; CI #484 xác minh regression definite initial capsule overlap; CI #485 xác minh fixture accelerated-plane tangential overlap; CI #491 xác minh outward conversion TOI long double → double; CI #495 xác minh closest-point residual trong supporting-plane separation proof của capsule. Cả ba toolchain đều pass 12/12 CTest suites trong các run tương ứng.
- Các cổng chưa đóng: region-wise capsule proof chưa tích hợp đầy đủ; contact geometry/normal của capsule chưa có interval enclosure; tangency/near-degenerate có thể trả Uncertain; resting-contact/manifold chưa hoàn thành; differential oracle độ chính xác cao và empirical gameplay validation còn mở.
- CI pass không thay thế chứng minh số học, đánh giá độc lập hoặc nghiệm thu gameplay. Không coi DOC-093/PR #7/#20 là production-ready.

## 3. Đề xuất hợp đồng kết quả

Thiết kế API kết quả tường minh:
- `Hit`: có `timeLower` và `timeUpper` trong [0,1], độ rộng không vượt tolerance đã công bố; kèm contact geometry được đánh giá tại một thời điểm đại diện trong khoảng.
- `NoHit`: chỉ được trả khi toàn bộ miền [0,1] đã được loại trừ bằng các phép kiểm tra có bao sai số bảo thủ.
- `Uncertain`: solver đã hết precision/budget, gặp interval chứa 0 không thể phân loại, hoặc phép toán không thể bao an toàn; caller phải dừng/fail closed, không được coi là miss.
- `InvalidInput`: dữ liệu đầu vào vi phạm hợp đồng hình học/chuyển động.
- Lỗi số học/overflow không được đổi thành `NoHit`.

Giữ compatibility bằng wrapper cũ chỉ khi wrapper ánh xạ `Uncertain` thành exception rõ ràng; không ánh xạ thành `nullopt`.

## 4. Hướng thuật toán được đề xuất

### 4.1 Chuẩn hóa miền và hệ số
- Dùng normalized time u ∈ [0,1] như hiện tại.
- Chuẩn hóa hệ số đa thức theo một scale hữu hạn trước khi đánh giá để giảm overflow/underflow; lưu scale và không làm mất dấu hoặc quan hệ nghiệm.
- Xử lý riêng đa thức suy biến (degree reduction) và hệ số không hữu hạn.
- Không dùng fixed substep sampling làm bằng chứng `NoHit`.

### 4.2 Interval arithmetic có bao ngoài
- Dùng interval type riêng cho accelerated CCD; mỗi phép cộng/trừ/nhân/chia/sqrt phải tạo bound ngoài (outward-rounded bounds) theo IEEE-754 được hỗ trợ.
- Kiểm tra compile/runtime contract cho floating-point environment; tắt fast-math và contraction không được kiểm soát trong translation unit liên quan.
- Mọi overflow, NaN, interval denominator chứa 0 hoặc môi trường số học không đáp ứng contract phải chuyển thành `Uncertain`/lỗi có kiểu, không được tiếp tục bằng giá trị giả.
- Ưu tiên implementation nhỏ, audit được, có unit tests độc lập cho interval primitives; chỉ cân nhắc thư viện ngoài sau khi kiểm tra dependency, license và hỗ trợ compiler.

### 4.3 Root isolation bảo thủ
- Tạo interval enclosure cho polynomial trên từng khoảng con.
- Nếu enclosure không chứa 0, chứng minh khoảng đó không có nghiệm và loại bỏ.
- Nếu đạo hàm interval không chứa 0, hàm đơn điệu trên khoảng; dùng endpoint enclosures và interval refinement để cô lập nghiệm duy nhất hoặc chứng minh không có nghiệm.
- Nếu đạo hàm chứa 0, chia đôi khoảng và tiếp tục; với nghiệm kép/tiếp tuyến, dùng kiểm tra interval đạo hàm bậc cao/interval Newton hoặc kết thúc `Uncertain` khi không thể chứng nhận.
- Kết quả hit là bracket chứa nghiệm; kết quả no-hit chỉ khi mọi khoảng đã được loại trừ.
- Áp dụng cùng nguyên tắc cho projection boundaries và các miền start-cap/cylinder/end-cap; không chỉ cho polynomial khoảng cách.

### 4.4 Tích hợp World-Step
- World-Step so sánh TOI intervals, không chỉ so sánh các số double độc lập.
- Nếu hai khoảng TOI chồng lấn và thứ tự không thể xác định ở tolerance hiện hành, trả trạng thái step `Uncertain` hoặc dừng an toàn; không tùy tiện chọn thứ tự.
- Giữ nguyên contact iteration budget và fail-fast resting-contact guard.
- Chưa mở rộng sang player acceleration, capsule rotation, manifold hoặc finite pitch.

## 5. Kế hoạch kiểm chứng bắt buộc

1. Unit test interval primitives: outward enclosure, signed zero, subnormal, overflow, division by zero, infinities/NaN, sqrt bounds.
2. Root tests: simple root, two roots rất gần nhau, double/tangent root, near-miss ở hai phía của tolerance, root tại 0/1, polynomial degree giảm, hệ số rất khác scale.
3. Geometry tests: projection = 0/1 transition, capsule gần suy biến, segment rất ngắn/dài, moving capsule, tiny/large duration và tọa độ dịch lớn.
4. Differential/property tests: so sánh với oracle độ chính xác cao độc lập (ví dụ MPFR nếu dependency được chấp thuận) trên seed cố định; oracle không thay thế proof của interval enclosure.
5. Metamorphic tests: đổi đơn vị đồng nhất (scale vị trí, vận tốc, gia tốc và bán kính phù hợp), dịch toàn bộ scene, đổi hướng trục capsule, zero-acceleration equivalence.
6. Cross-platform CI: GCC/Clang/MSVC ở cấu hình strict floating-point được hỗ trợ; nếu chưa có runner thì ghi rõ platform chưa được chứng nhận.
7. World-Step tests: uncertain không bị biến thành miss; TOI overlap không tạo thứ tự giả; elapsed + remaining vẫn được bảo toàn khi trả trạng thái uncertain.

## 6. Tiêu chí chấp nhận

- Mỗi kết quả `NoHit` có cơ sở loại trừ toàn miền theo interval enclosure.
- Mỗi `Hit` có TOI bracket chứa nghiệm theo interval contract và width ≤ tolerance công bố.
- Trường hợp không chứng minh được phải trả `Uncertain`, không false-negative im lặng.
- Unit tests interval và root isolation pass; adversarial/property tests có seed và ngưỡng tái lập.
- Strict build và toàn bộ CTest pass trên mọi toolchain được công bố hỗ trợ.
- DOC-092 được cập nhật với giới hạn/đường nâng cấp; không tuyên bố production-ready cho đến khi các tiêu chí trên và resting-contact gate hoàn tất.

## 7. Phạm vi không thuộc DOC-093

Không triển khai resting-contact/manifold solver, finite pitch/goals, angular response/spin/Magnus, player acceleration, gameplay calibration, Unreal integration, OVR/G10, Player DNA hoặc runtime data binding.

## 8. Quyết định cần Project Owner duyệt

1. Chấp thuận hợp đồng kết quả `Hit / NoHit / Uncertain / InvalidInput` và nguyên tắc fail-closed.
2. Chấp thuận interval arithmetic với outward bounds làm hướng chính; không dùng heuristic epsilon làm bằng chứng `NoHit`.
3. Chấp thuận root isolation bảo thủ: khi tiếp tuyến/near-degenerate không chứng minh được thì trả `Uncertain`, thay vì tự đoán hit/miss.
4. Chấp thuận World-Step xử lý TOI intervals chồng lấn bằng trạng thái uncertain/fail-safe thay vì tie-break trên ước lượng không có chứng nhận.

**Ghi nhận phê duyệt:** Project Owner đã duyệt cả bốn nguyên tắc tại Mục 8 trong hội thoại ngày 2026-12-23. Phê duyệt cho phép triển khai theo lát, có kiểm thử và fail-closed; không đồng nghĩa solver đã được chứng nhận hoặc cho phép bỏ qua các tiêu chí nghiệm thu.

## 9. Nhật ký triển khai sau phê duyệt

### Phase 1 — interval arithmetic primitives (PR #7)

- Tạo `NumericInterval` và các phép cộng, trừ, nhân, chia, căn bậc hai với mở rộng bound ra ngoài bằng `std::nextafter`.
- Phép chia từ chối mẫu số chứa 0; căn bậc hai từ chối miền âm; overflow, NaN/infinity và outward bound không hữu hạn trả `nullopt` để caller xử lý như uncertainty, không được hiểu là NoHit.
- Guard runtime yêu cầu `long double` được platform quảng bá là IEC 60559 và rounding mode hiện tại là `FE_TONEAREST`; tất cả phép toán trả unsupported nếu môi trường không đáp ứng.
- Thêm strict floating-point build options: GCC/Clang `-fno-fast-math -ffp-contract=off`; MSVC `/fp:strict`.
- Thêm test cho sign combinations, signed zero, subnormal, overflow, NaN/infinity, denominator chứa zero và rounding mode không hỗ trợ.
- **CI:** GitHub Actions run #351 SUCCESS — Configure, Build và Test PASS trên ubuntu-latest. Các commit tài liệu liên quan cũng có workflow SUCCESS.
- **Giới hạn:** đây là primitive đầu tiên, chưa phải chứng nhận số học đa nền tảng. Cần xác nhận compiler/libm behavior, rounding guarantees và CI matrix; không dùng nó trong runtime CCD cho đến khi root isolation và API uncertainty hoàn tất.
- PR #7 đang mở ở trạng thái draft; GitHub Actions cho nhánh này chưa có run/check result được xác nhận tại thời điểm ghi nhận.

### Phase 2 — polynomial interval enclosure (đang triển khai)

- Đã thêm Horner interval evaluation cho polynomial degree ≤ 4, với hệ số theo thứ tự lũy thừa tăng dần.
- Đã thêm interval derivative coefficients và fail-closed propagation khi phép toán không được hỗ trợ hoặc overflow.
- Đã thêm unit tests cho polynomial quadratic trên domain, derivative enclosure, constant/degree-reduced polynomial, overflow và unsupported rounding mode.
- **CI:** GitHub Actions run #355 SUCCESS — Configure, Build và Test PASS trên ubuntu-latest.
- Còn lại: subdivision/domain worklist và budget exhaustion trả Uncertain; sau đó mới triển khai root exclusion và root isolation. Polynomial enclosure hiện tại có thể overestimate do interval dependency; không được dùng sampling làm bằng chứng NoHit.

### Phase 3 — conservative root isolation (implementation candidate; CI pass)

- Đã thêm left-first interval subdivision cho polynomial degree ≤ 4; interval enclosure loại miền không thể chứa root.
- Đã thêm derivative interval test: khi derivative không chứa 0 và hai endpoint cùng dấu được chứng nhận, miền được loại bỏ.
- Đã thêm kết quả `NoRoot / RootBracket / Uncertain / InvalidInput`; subdivision budget, depth limit, arithmetic failure và unresolved tangency trả `Uncertain`.
- RootBracket yêu cầu hai endpoint có dấu trái ngược và bracket width đạt tolerance; exact root tại normalized time 0 được xử lý riêng khi hệ số hằng là interval zero chính xác.
- Test cover simple crossing root, strictly-positive no-root, tangent root trả Uncertain, budget exhaustion và invalid config.
- **CI:** GitHub Actions run #361 SUCCESS — Configure, Build và Test PASS trên ubuntu-latest.
- **Giới hạn còn mở:** endpoint root ngoài u=0, crossing root trùng chính xác subdivision boundary và nghiệm kép/tangent vẫn có thể trả Uncertain; chưa có proof cross-platform hoặc adversarial/differential matrix. Đây là fail-closed behavior, không phải false NoRoot.

### Phase 4 — geometry/World-Step integration (plane slice implemented; CI pass)

- Đã thêm typed result `Hit / NoHit / Uncertain / InvalidInput` và API `queryCertifiedAcceleratedSphereAgainstPlane`.
- Plane query xây dựng hệ số polynomial bằng interval arithmetic, dùng conservative root isolation và trả TOI bracket; initial overlap chắc chắn trả Hit tại t=0.
- Tangency, initial touching/near-touching, arithmetic uncertainty và unsupported floating-point environment fail-closed thành Uncertain.
- Đã thêm test cho accelerated plane hit, no-hit, initial overlap, tangent, initial touch, invalid normal và zero-duration.
- **CI:** GitHub Actions run #367 SUCCESS — Configure, Build và Test PASS trên ubuntu-latest.
- **Chưa tích hợp World-Step:** API mới chưa thay thế API optional cũ và chưa tham gia scheduler; runtime behavior hiện tại giữ nguyên.
- Còn lại: accelerated sphere–capsule piecewise geometry, projection-boundary isolation, typed World-Step scheduling/TOI overlap handling và time conservation khi Uncertain.
- Chỉ xóa resting-contact guard hiện tại khi resting-contact policy có kiểm chứng riêng.

**Boundary hiện tại:** không thay đổi `AcceleratedCapsuleCCD.cpp`, public collision API hoặc World-Step behavior trong Phase 1.


### Phase 5 — accelerated sphere–translating-capsule query (implementation candidate; validation pending)

- Added queryCertifiedAcceleratedSphereAgainstTranslatingCapsule as a parallel typed API; the legacy capsule query and World-Step scheduler remain unchanged.
- The capsule segment vector, relative starting position, relative velocity, segment squared length, and combined radius are now constructed through interval operations. This avoids treating rounded intermediate double subtraction/addition as exact geometric inputs.
- Clearance is enclosed across the full normalized time interval, including a conservative interval for closest-point projection clamped to the capsule segment. A non-degenerate segment whose squared-length enclosure cannot be proven positive returns Uncertain.
- Added regression coverage for cylinder body, both end-cap boundaries, capsule translation, no-hit, tangency/initial touch, exact point capsule, near-degenerate segment and translated-scene invariance.
- An earlier CI run exposed four failing capsule tests; the fixtures were adjusted to avoid roots exactly on subdivision boundaries, which intentionally produce Uncertain under the current root isolator. Run #376 then passed all 12 CTest suites.
- After that pass, an arithmetic audit identified that input geometry differences and segment squared length had initially been computed outside interval arithmetic. These intermediate operations have now been moved into interval enclosures and additional projection-boundary/scale regressions have been added. The latest CI runs for these audit changes are pending; do not record Phase 5 as passed until they complete.
- Remaining limitations: projection-boundary intervals can be broad and cause Uncertain; tangent and exact subdivision-boundary roots remain fail-closed; contact geometry is evaluated at the bracket midpoint and is not itself an interval enclosure. No World-Step scheduling, uncertainty propagation, TOI interval ordering or time conservation integration has been done yet.
- PR #7 remains draft. Do not merge or describe this query as production-certified until adversarial validation and the remaining DOC-093 acceptance gates pass.


## 9. Approval record — 2026-12-23

Project Owner đã duyệt cả bốn nguyên tắc tại mục 8:
1. Chấp thuận hợp đồng kết quả `Hit / NoHit / Uncertain / InvalidInput` và fail-closed.
2. Chấp thuận interval arithmetic với outward bounds; heuristic epsilon không được dùng làm bằng chứng `NoHit`.
3. Chấp thuận root isolation bảo thủ; trường hợp tiếp tuyến/near-degenerate không chứng minh được phải trả `Uncertain`.
4. Chấp thuận World-Step không tự tie-break khi TOI intervals chồng lấn và không thể xác định thứ tự.

Phạm vi duyệt cho phép tiếp tục implementation, regression và sửa lỗi trên nhánh DOC-093; không đồng nghĩa chấp thuận merge PR, thay đổi gameplay ngoài scope hoặc tuyên bố production-certified.


## 10. Cập nhật triển khai sau phê duyệt — 2026-12-23

- Project Owner đã duyệt bốn nguyên tắc ở mục 8; xem Approval record tại mục 9.
- PR #7 hiện có interval arithmetic, polynomial enclosure, root isolation candidate, typed accelerated sphere-plane và sphere-translating-capsule query.
- Kiểm tra mã nguồn xác nhận World-Step đã gọi typed accelerated sphere-capsule query khi bóng có gia tốc; do đó mô tả cũ ở mục implementation về scheduler chưa tích hợp cần được hiểu là trạng thái trước lần tích hợp này. World-Step chuyển `Uncertain`/`InvalidInput` thành `UncertainCCD` và giữ phần thời gian chưa tiêu thụ.
- CI run #389: Configure/Build PASS, 11/12 CTest PASS; hai assertion ở world_step_tests do nhận diện vận tốc tương đối bằng 0 sau phép trừ interval outward.
- Đã sửa điều kiện zero-relative-velocity dựa trên equality của các input double gốc ở commit `db3b70c`; DOC-093 approval và changelog đã ghi nhận ở commit `591375c` / `7c8e485`.
- CI run #391 cho head `7c8e485096678f148ffabcb752f18afd43e877a3` đang chạy; chưa được ghi PASS cho đến khi toàn bộ CTest hoàn tất.
- Phạm vi chưa đạt: chứng nhận interval trên các compiler/CPU được hỗ trợ, adversarial/projection-boundary/property tests rộng hơn, tie/overlap TOI ordering ở scheduler, contact geometry enclosure, và resting-contact policy. Không merge PR và không tuyên bố production-certified ở giai đoạn này.


### CI confirmation — run #391 (2026-12-23)

- Head `7c8e485096678f148ffabcb752f18afd43e877a3`: Configure PASS, warning-as-error Build PASS, CTest 12/12 PASS.
- Regression `world_step_tests` now passes, including the ball-touching-player / acceleration-away case that failed in run #389.
- This confirms the targeted regression fix on Ubuntu/GCC only. It does not close cross-platform, adversarial numeric, TOI interval ordering or resting-contact acceptance gates.


### Phase 5 validation update — near-tangent regression blocked (2026-12-23)

### Diagnostic confirmation — CI run #51205579909 (2026-12-23)

- Head `b0c6d00b15aba9e4e30ce2d3b29ed300e34b1347`: Configure PASS and warning-as-error Build PASS. CTest remains 11/12 PASS; only `certified_capsule_ccd_tests` fails the same two near-tangent assertions.
- The diagnostic output confirms both calls return enum value `2` (`CCDQueryStatus::Uncertain`) with no hit payload. Therefore neither case is being misclassified as `NoHit` or `Hit`; the query is failing closed as designed, but it cannot yet prove the required result.
- The compiler issue in the temporary diagnostic print (`'\\\\n'` interpreted as a multi-character literal) was corrected in commit `b0c6d00`. The subsequent CI completed compilation successfully and reached all 12 tests.
- The diagnostic does not expose the internal reason for `Uncertain` (subdivision-budget exhaustion versus interval/projection-boundary uncertainty), so that distinction remains unproven. Do not state that budget exhaustion is the confirmed root cause.
- Next implementation work must improve the capsule-specific enclosure, preferably by isolating endpoint and cylinder-body projection regions and using polynomial interval bounds with explicit region-validity proofs. Any returned root must preserve earliest-TOI ordering. Keep the current fail-closed result until that stronger proof is implemented and adversarially tested.
- Phase 5 remains blocked; PR #7 remains Draft and must not be merged.


- GitHub Actions run #51142722539 for PR #7 head `79b47e0a55d31f8599eee53c34b84e69911861bf`: Configure PASS; warning-as-error Build PASS; CTest 11/12 PASS.
- The only failing suite is `certified_capsule_ccd_tests`, with two failed assertions: (1) near-tangent positive-clearance miss expected `NoHit`; (2) near-tangent secant expected `Hit` with an enclosing earliest-root bracket. All other 11 suites, including World-Step regressions, pass.
- The source currently evaluates capsule clearance using a natural interval extension of the moving point, clamped segment projection, residual and squared distance, with a fixed 16,384-subdivision budget. Near a shallow minimum this enclosure can be too wide to establish a small positive clearance or isolate a narrow sign change within the budget. This is the leading numerical-conditioning hypothesis; the current tests do not print the returned status or processed subdivision count, so budget exhaustion versus a projection-boundary uncertainty has not yet been distinguished.
- Do not weaken either assertion to accept `Uncertain`, increase the budget blindly, loosen the TOI tolerance, or map uncertainty to `NoHit`. First add diagnostics/test observability for returned status and processed interval count, then implement a tighter conservative enclosure or projection-region-specific root isolation. Preserve earliest-root ordering and the fail-closed contract.
- Phase 5 remains validation-pending. No claim of certified near-tangent Hit/NoHit is permitted until both regressions and all 12 CTest suites pass on the new head.


### Phase 5 scale-invariance regression — CI run #409 (2026-12-23)

- Added a metamorphic scale test for the certified sphere–translating-capsule query. The same analytic impact scenario is evaluated at uniform spatial scales `1e-150`, `1` and `1e150`, scaling position, velocity and radii consistently.
- Each case must return typed `Hit` and a TOI bracket enclosing the same analytic normalized impact time. This probes finite-range underflow/overflow sensitivity without changing the expected dimensionless event time.
- GitHub Actions run #409 (run ID `51207158736`) on head `0e899b042c33a7ab092448930a8e0d00ba57bc36`: Configure PASS, warning-as-error Build PASS, CTest 12/12 PASS.
- This is a successful regression on Ubuntu/GCC only. It does not establish a general proof for all representable magnitudes, compilers or floating-point libraries. Differential/property testing, endpoint/tangency handling, projection-region proof, contact-geometry enclosure and resting-contact policy remain open.
- PR #7 remains Draft; do not merge or claim production certification from this single CI environment.


### Phase 5 axis-permutation and endpoint-reversal regression — CI run #411 (2026-12-23)

- Added metamorphic tests that rotate the capsule segment axis from Z to Y while preserving the same relative impact geometry, and reverse the capsule endpoint order.
- Both transformations must preserve the certified `Hit` classification and return a TOI bracket enclosing the same analytic normalized impact time.
- GitHub Actions run #411 (run ID `51207372605`) on head `a969b989c5d99606c14190eacbbb1db8ab22d28f`: Configure PASS, warning-as-error Build PASS, CTest 12/12 PASS.
- Together with run #409, scale invariance is now covered at `1e-150`, `1`, and `1e150`; axis permutation and endpoint reversal also pass on Ubuntu/GCC.
- These are targeted metamorphic regressions, not proof across all floating-point implementations. Differential/property tests, exact endpoint/tangency treatment, projection-region proof, interval enclosure of contact geometry and resting-contact policy remain open.
- PR #7 remains Draft and is not production-certified.


### Exact endpoint and subdivision-boundary fail-closed regression — CI run #413 (2026-12-23)

- Added two explicit capsule CCD regressions for contact exactly at normalized time `u=1` and at the current root-isolation midpoint/subdivision boundary `u=0.5`.
- Both cases are required to return `Uncertain` with no hit payload, rather than silently guessing `Hit` or `NoHit`. This records the current conservative limitation and protects the fail-closed contract.
- GitHub Actions run #413 (run ID `51207543524`) on head `79cc23fce52a3cd46e58e5794182dbbb3c5ebb00`: Configure PASS, warning-as-error Build PASS, CTest 12/12 PASS.
- The tests do not resolve endpoint roots; they explicitly document that exact endpoint/subdivision-boundary contacts remain unresolved. A future root-isolation enhancement must prove those cases before changing their expected result.
- PR #7 remains Draft. Cross-platform floating-point certification, differential/property tests, projection-region proof, contact-geometry enclosure and resting-contact policy remain open.


### Near-tangent miss scale-invariance regression — CI run #415 (2026-12-23)

- Added a positive-clearance near-tangent miss fixture at the same three uniform spatial scales: `1e-150`, `1` and `1e150`. Position, velocity, acceleration and radii are scaled consistently so the dimensionless trajectory is unchanged.
- Every scale must return certified `NoHit` with no hit payload; returning `Uncertain` is not accepted for this fixture because the clearance is strictly positive and the current solver is expected to prove separation.
- GitHub Actions run #415 (run ID `51207706103`) on head `98c6fec620957ce4ff7db326d3c2d8dc73679bfe`: Configure PASS, warning-as-error Build PASS, CTest 12/12 PASS.
- This complements the scaled positive-hit test and probes both sides of the classification boundary. It remains a finite, targeted test set on Ubuntu/GCC, not a proof for every magnitude or floating-point platform.
- Endpoint/subdivision-boundary contacts remain explicitly Uncertain; differential/property testing, projection-region proof, contact-geometry enclosure, cross-platform validation and resting-contact policy remain open.


### Near-tangent secant impact scale-invariance regression — CI run #417 (2026-12-23)

- Added a genuine near-tangent capsule impact fixture with two close roots, uniformly scaled by `1e-150`, `1` and `1e150`.
- Each scale must return `Hit`, enclose the earlier analytic root in its normalized TOI bracket, and keep the bracket width at or below `1e-12`.
- GitHub Actions run #417 (run ID `51208071839`) on test commit `3d08f2f165bce84439f38c4ef3974e37bc7c0ca4`: Configure PASS, warning-as-error Build PASS, CTest 12/12 PASS.
- This complements the near-tangent positive-clearance miss regression in run #415. Both sides of a narrow collision threshold now have targeted scale-invariance coverage on Ubuntu/GCC.
- Exact endpoint/subdivision-boundary roots and tangencies remain unresolved and deliberately fail closed; projection-region proof, interval-enclosed contact geometry, resting-contact policy, broader differential/property testing and cross-platform validation remain open. PR #7 remains Draft and is not production-certified.


### Capsule CCD region-wise proof plan — audit update (2026-12-23)

A source audit confirmed that `IntervalRootIsolation.h` is currently tested as a standalone utility but is not yet used by `CertifiedCapsuleCCD.cpp`. The capsule query still uses one interval enclosure for the clamped segment projection and squared clearance. This is conservative, but projection intervals that straddle a region boundary can be wider than necessary. The existing near-tangent tests passing does not remove the endpoint/tangency limitation.

For a translating, non-rotating capsule, define the relative center trajectory from the first segment endpoint as

`q(u) = r0 + (vBall - vCapsule) T u + 0.5 a T^2 u^2`, `d = segmentEnd - segmentStart`, `L2 = dot(d,d)`, and combined radius `R = rBall + rCapsule`.

The exact closest-point regions and their clearance polynomials are:

- First endpoint: `F_A(u) = dot(q,q) - R^2`, valid only where `s(u)=dot(q,d) <= 0`.
- Cylinder body: `F_C(u) = dot(q,q) - s(u)^2/L2 - R^2`, valid only where `0 <= s(u) <= L2`.
- Second endpoint: `F_B(u) = dot(q-d,q-d) - R^2`, valid only where `s(u) >= L2`.

Because q is quadratic, each clearance expression is a polynomial of degree at most four; s(u) is degree at most two. A safe implementation must not simply isolate the first root of all three unrestricted polynomials: roots outside a region's validity domain are not capsule contacts and can hide a later valid root.

Proposed proof sequence:
1. Isolate all relevant projection-boundary roots of `s(u)=0` and `s(u)-L2=0`, including even-multiplicity/tangent boundary roots, and partition [0,1] into cells where the closest-point region is proven constant.
2. On each cell, select exactly one of `F_A`, `F_C`, or `F_B` using an interval proof of the region inequalities.
3. Prove strictly positive clearance over earlier cells before accepting any later contact. Isolate the earliest valid clearance root in the first cell where zero cannot be excluded.
4. Treat cell boundaries, exact endpoint roots, tangencies and unresolved multiple roots as `Uncertain` until a sound root-count/existence proof is available. Preserve the existing fail-closed behavior.
5. Return contact geometry only with an explicit policy for its relation to the certified TOI bracket; a midpoint-derived normal is not itself an interval-certified contact normal.

Acceptance tests before replacing the current solver:
- Each of the three closest-point regions has independent hit, miss, and region-boundary fixtures.
- The same geometric impact is tested under endpoint reversal, axis permutation, translation, and wide uniform scaling.
- A root outside a region's validity domain must never be reported as a capsule hit.
- Two roots in one region must return the earliest valid root, including a near-tangent secant.
- Exact endpoint, tangency and projection-boundary cases must either be proved correctly or remain explicitly `Uncertain`.
- Differential/property tests compare against a high-precision reference; disagreement is never silently converted to `NoHit`.

This is a design/audit update, not an implementation claim. The existing solver remains active; no root-isolation integration or certification gate is claimed complete.


## CHG-107 — Prevent unresolved initial capsule overlap from becoming NoHit

- Source audit found that the initial-touch branch could return NoHit when the initial clearance interval contained zero, without first proving its lower bound was non-negative. A slightly penetrating initial configuration could therefore be confused with a rounded touching state when outward acceleration pointed away from the capsule.
- Tightened the supporting-plane shortcut: it is now eligible only when initial.lower >= 0, in addition to exact zero relative velocity and a strictly positive lower bound for radial acceleration. An interval that may include penetration remains Uncertain unless the existing strict-overlap test proves Hit.
- Added a regression using a point capsule whose radius is 2^-65; the represented geometry is initially penetrating, while the clearance enclosure can straddle zero on common IEEE-754 implementations. The test forbids NoHit and requires Hit at time zero or fail-closed Uncertain.
- Validation: GitHub Actions run #477 (run ID `51231387930`) completed SUCCESS on GCC, Clang and Windows/MSVC; Build and all 12/12 CTest suites passed on each toolchain for code/test head `2504d23a9748fb7b86b2ca59d5aee76ed264d0cb`. Later documentation-only updates do not change the tested source or tests. This is CI evidence, not a proof of full numerical certification.


## CHG-110 — Cross-platform precision-aware near-tangent outcomes

- Cross-platform CI exposed that MSVC implements `long double` with the same precision as `double`, while the tested GCC/Clang runners provide wider `long double`. The interval root brackets for selected shallow near-tangent secants can therefore be certified as narrow `Hit` on wider-precision targets but remain unresolved on MSVC.
- Preserve the safety contract rather than weakening interval bounds: the double-width platform must return `Uncertain`, never `NoHit`, for these cases. Regression tests now assert `Hit` only when `long double` has more precision than `double`, and assert fail-closed `Uncertain` otherwise. Scale-invariance tests retain the same platform-specific status contract.
- The MSVC behavior is a supported conservative limitation, not equivalent feature coverage. Improving narrow near-tangent certification on double-width `long double` remains an optimization/research gate; do not silently promote `Uncertain` to `Hit` or `NoHit`.
- GitHub Actions run #477 passed GCC, Clang and MSVC Build plus 12/12 CTest suites per toolchain on code/test head `2504d23a9748fb7b86b2ca59d5aee76ed264d0cb`.


## CHG-111 — World-Step fails closed on linear zero-time tangential capsule overlap

- Source audit of the linear (zero-acceleration) World-Step path found that an initial capsule overlap with no normal/friction impulse was added to the ignore set without proving separation. A tangential or stationary pair could therefore be ignored and the simulation advanced through an unresolved persistent overlap.
- Added a zero-time linear capsule guard: when no impulse is applied, relative normal speed must be strictly positive before the contact can be ignored. Otherwise World-Step returns `UncertainCCD` without consuming time. The accelerated capsule path retains its stricter velocity/acceleration guard; the static-plane path already had the corresponding zero-time guard.
- Added explicit World-Step regressions for linear capsule and linear plane tangential overlap, alongside accelerated capsule/plane cases. Updated unrelated impact/remainder/iteration fixtures to use elastic separation so those tests do not depend on unsupported resting-contact behavior.
- GitHub Actions run #482 (run ID `51232136218`) completed SUCCESS on GCC, Clang and Windows/MSVC; Build and all 12/12 CTest suites passed per toolchain for source/test head `f4d5fcf260849d448c337db07821d31adf843ed2`.
- This closes the identified zero-time linear capsule ignore path, not general resting-contact support. Persistent resting contact/manifold solving remains a separate open DOC-094 gate.


## CHG-112 — Xác nhận definite initial capsule penetration và accelerated plane test path

- Added a direct capsule CCD regression proving that definite initial penetration returns `Hit` at time zero with positive penetration, even when velocity and acceleration point outward. This complements the unresolved sub-ULP penetration regression, which must never become `NoHit`.
- Corrected the accelerated plane tangential-overlap test fixture to use non-zero tangential acceleration; the linear plane test remains separate. This ensures both paths are actually exercised rather than relying on a test name.
- GitHub Actions run #485 (run ID `51232473264`) completed SUCCESS on GCC, Clang and Windows/MSVC; all 12/12 CTest suites passed on each toolchain for source/test head `da14fd05ae7e918ac029e8ddf90833a011e56e5d`.


## CHG-113 — Bảo toàn TOI enclosure khi chuyển từ long double sang double

- Root isolation returns TOI endpoints in `long double`, while the public CCD result stores `double`. A plain `static_cast<double>` uses round-to-nearest and can move a lower endpoint upward or an upper endpoint downward, shrinking the certified bracket.
- Added `roundDownToDouble` / `roundUpToDouble` to the interval arithmetic primitives. The helpers adjust only when the nearest double lies inward and fail closed when a finite outward representation is unavailable.
- Applied directed endpoint conversion in both `CertifiedPlaneCCD.cpp` and `CertifiedCapsuleCCD.cpp`; added unit tests for positive/negative values between double representables, exact double-width `long double`, NaN/infinity and range limits.
- GitHub Actions run #491 (run ID `51233043365`) completed SUCCESS on GCC, Clang and Windows/MSVC; all 12/12 CTest suites passed per toolchain for source/test head `04aaf67935266c989147d7f5e9514f288cc27eee`.


## CHG-114 — Dùng closest-point residual trong supporting-plane proof của capsule

- The initial separating-acceleration shortcut previously dotted acceleration with `relativeStart` measured from capsule segment start. For a sphere whose closest point lies inside the cylinder body, that vector includes an axial component and is not the capsule radial normal; axial acceleration could incorrectly dominate an inward radial component.
- Factored the interval projection clamp and closest-point residual calculation into shared helpers used by both clearance evaluation and the initial supporting-plane proof. The proof now uses the residual from the closest point on the segment, with outward interval bounds.
- Added a regression with initial cylinder-body touch, positive axial acceleration and inward radial acceleration; it must remain `Uncertain`, never `NoHit`.
- GitHub Actions run #495 (run ID `51233665861`) completed SUCCESS on GCC, Clang and Windows/MSVC; all 12/12 CTest suites passed per toolchain for source/test head `b9bb1e1b499cf442de0e7e84202c1c59a6c3559e`.


## CHG-115 — Correct near-unit plane-normal geometry (2026-12-23)

- Audit found that the typed accelerated plane query accepted normals within a `1e-6` length tolerance but computed sphere clearance as `n·x - d - r`, omitting the actual `|n|` factor. For accepted non-unit normals this could misclassify a shallow initial penetration as `NoHit` and return a non-unit contact normal.
- Updated the certified plane query to enclose `|n|` with interval arithmetic and evaluate clearance as `n·x - d - r|n|`. Initial penetration is converted back to physical distance conservatively; contact normals are normalized and contact points are projected using the original plane equation.
- Updated World-Step's accelerated resting-contact precheck to use physical signed distance rather than the unnormalized plane equation, preventing a near-unit normal from inventing an initial resting contact.
- Added regressions for a near-unit normal hiding a real initial penetration and for World-Step falsely rejecting a separated ball.
- Validation is pending for the new source/test head. This change does not close plane-normal contract, contact-geometry enclosure, capsule region-proof, or resting-contact certification gates.


## 2026-12-23 Audit Addendum — Physical TOI and response-error propagation

### Status

This addendum records a required certification gate. The normalized TOI bracket-width limit is not a physical position- or velocity-error guarantee. World-Step currently consumes the bracket midpoint for impact-state integration and response evaluation. A certified root bracket alone does not certify those downstream quantities.

### Physical-time and trajectory enclosure

For a normalized TOI bracket `[u_-,u_+]` over a remaining physical duration `T > 0`, define

- `t_- = T u_-`, `t_+ = T u_+`;
- `t_m = (t_- + t_+)/2`;
- `h = (t_+ - t_-)/2 = T (u_+ - u_-)/2`.

For constant acceleration, with velocity `v_m` at `t_m`, every point on the trajectory within the bracket differs from the midpoint trajectory position by at most

```
B_position = ||v_m|| h + 0.5 ||a|| h^2
B_velocity = ||a|| h
```

These are mathematical bounds on the variation caused by TOI uncertainty only. A certifying implementation must enclose the norms and products with outward-rounded arithmetic, reject overflow/non-finite results, and separately account for input representation and trajectory-evaluation rounding. For a translating capsule, use relative velocity `v_ball(t_m) - v_capsule` and relative acceleration `a_ball`; for a static plane, use the ball trajectory.

The bound must be evaluated in physical units. It must not be replaced by a fixed normalized-width threshold. Extreme velocity, acceleration, duration, or coordinate scale can make a narrow normalized bracket physically inadequate.

### Downstream contact and response obligations

1. **Impact state:** enclose position and velocity over the entire physical TOI bracket, not only at its midpoint.
2. **Plane contact:** enclose the contact point from the impact-position enclosure and the plane support geometry. The plane normal may be fixed, but this does not remove position uncertainty.
3. **Capsule contact:** enclose closest-point projection and radial residual. Prove the active endpoint-A, cylinder-body, or endpoint-B region throughout the bracket; if the region can switch, return `UncertainCCD` until a sound piecewise enclosure is available. A midpoint normal is not a certified normal.
4. **Impulse:** propagate interval enclosures for impact velocities, contact normal, inverse masses, restitution, and friction through the normal and friction response formulas. If a denominator, clamp branch, or friction regime cannot be proven, return `UncertainCCD`.
5. **Post-impact integration:** propagate the post-impact velocity enclosure through the unconsumed physical time. Do not claim a certified post-impact state from a point-valued impulse.
6. **Collision ordering:** retain the existing disjoint-bracket ordering rule. Overlapping non-identical brackets remain unordered and must fail closed; midpoint sorting is prohibited.

### Acceptance policy still required

A physical tolerance policy must be specified before a finite physical bound can be accepted by World-Step. The policy must state, with units and scope, allowable position, velocity, contact-geometry, and response uncertainty, including whether limits are absolute, relative to body scale, or both. No arbitrary tolerance is introduced by this audit addendum. Until such a policy and the corresponding interval propagation are implemented and tested, a narrow normalized TOI bracket must not be described as full impact-state or response certification.

### Required adversarial verification

- Hold geometry and normalized bracket width fixed while scaling velocity and duration so physical position uncertainty changes by many orders of magnitude.
- Vary acceleration independently to exercise the quadratic term in `B_position` and the velocity term in `B_velocity`.
- Compare interval enclosures against an independent high-precision trajectory/contact oracle.
- Verify that every oracle impact state lies inside the reported position/velocity enclosure.
- Verify that unresolved physical tolerances, overflow, region switching, and response-branch ambiguity produce `UncertainCCD`, never `NoHit` or an unqualified point response.
- Preserve deterministic results and the existing fail-closed collision-ordering contract across GCC, Clang, and MSVC.

**Classification:** open certification gap, not a reproduced regression defect. This addendum is documentation of proof obligations only; it does not claim that physical TOI bounds, interval contact geometry, interval impulse response, or post-impact error propagation have been implemented.

### Phase 6 — physical TOI uncertainty-bound primitive (2026-12-23; CI #565 PASS)

- Added `PhysicalToiErrorBounds` and interval norm helpers in `IntervalKinematics.h`. The position-magnitude enclosure follows `||v_m|| h + 0.5 ||a|| h²`; the velocity-magnitude enclosure follows `||a|| h`, where `h` is the non-negative half-width of the TOI bracket.
- All intermediate magnitude and bound calculations use interval operations with outward bounds. Invalid/non-finite time widths, unsupported floating-point environments and arithmetic failures fail closed (no bound is reported).
- Added analytic and interval-sign regression tests, including rejection of negative and non-finite half-widths.
- GitHub Actions run #565 SUCCESS on exact HEAD `3eba560e0acbdc35a8eafaebf82a6b6df5c0710e`: GCC, Clang and Windows/MSVC all passed Configure, Build and Test.
- **Critical limitation:** this is a tested enclosure primitive only. It is not yet wired into WorldStep event scheduling, impact-state integration, contact geometry or CollisionResponse. Existing midpoint-based runtime evaluation therefore remains an open correctness gap. Do not claim physical TOI uncertainty propagation is complete or production-certified.
