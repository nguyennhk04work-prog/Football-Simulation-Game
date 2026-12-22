# DOC-093 — Đề xuất kiểm chứng số học cho accelerated CCD

- **Mã tài liệu:** DOC-093
- **Phiên bản:** 0.1.0
- **Ngày:** 2026-12-22
- **Trạng thái:** IMPLEMENTATION PHASES 1–3 — CERTIFIED QUERIES + WORLD-STEP FAIL-CLOSED; CROSS-PLATFORM/POST-IMPACT POLICY OPEN
- **Tài liệu liên quan:** DOC-089, DOC-092, DEC-028

## 1. Mục tiêu

Nâng accelerated sphere-plane và sphere-translating-capsule CCD từ bộ giải floating-point đã có regression thành bộ truy vấn có thể:
1. Trả về khoảng thời gian va chạm được bao chặt (TOI interval), không chỉ một số ước lượng.
2. Phân biệt rõ `Hit`, `NoHit`, `Uncertain` và `InvalidInput`.
3. Không biến giới hạn độ chính xác, overflow hoặc ngân sách chia khoảng thành kết quả `NoHit`.
4. Giữ tính xác định và khả năng tái lập trên các cấu hình build được hỗ trợ.

Đây là mục tiêu thiết kế/kiểm chứng, không phải tuyên bố rằng có thể chứng minh mọi phần cứng/compiler nếu chưa khóa môi trường số học.

## 2. Phát hiện từ implementation hiện tại

Review mã `AcceleratedCapsuleCCD.cpp` xác nhận:
- Đa thức được lưu bằng `long double`; nghiệm được phân đoạn qua nghiệm đạo hàm, kiểm tra critical point và bisection.
- `nearZero` dùng ngưỡng 128 epsilon nhân scale đánh giá. Ngưỡng này là heuristic, không phải chứng nhận rằng đa thức có nghiệm.
- `rootsIn` có thể coi critical point gần 0 là nghiệm; do đó tiếp tuyến rất sát nhưng không chạm có nguy cơ thành hit giả. Ở chiều ngược lại, điều kiện phân đoạn/độ chính xác hữu hạn có thể không đủ để chứng minh không có nghiệm.
- API hiện trả `optional<SweptSphereHit>`; không có trạng thái `Uncertain`, không có khoảng TOI và không thể biểu diễn “chưa đủ bằng chứng”.
- Kiểm thử hiện có bao phủ một số trường hợp tiếp tuyến, tiny acceleration và tọa độ dịch lớn; chưa có ma trận adversarial scale, projection transition, near-degenerate capsule và cross-platform numeric contract.

Không kết luận implementation hiện tại chắc chắn sai ở mọi trường hợp; kết luận là nó chưa có bảo đảm số học tương ứng với yêu cầu production.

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

## 8. Quyết định đã được Project Owner duyệt (2026-12-22)

1. Chấp thuận hợp đồng kết quả `Hit / NoHit / Uncertain / InvalidInput` và nguyên tắc fail-closed.
2. Chấp thuận interval arithmetic với outward bounds làm hướng chính; không dùng heuristic epsilon làm bằng chứng `NoHit`.
3. Chấp thuận root isolation bảo thủ: khi tiếp tuyến/near-degenerate không chứng minh được thì trả `Uncertain`, thay vì tự đoán hit/miss.
4. Chấp thuận World-Step xử lý TOI intervals chồng lấn bằng trạng thái uncertain/fail-safe thay vì tie-break trên ước lượng không có chứng nhận.

**Phê duyệt:** Project owner đã xác nhận “Duyệt. Tiếp tục.” ngày 2026-12-22. Quyết định được ghi tại DEC-029. Phê duyệt cho phép triển khai theo các nguyên tắc trên, nhưng không đồng nghĩa nghiệm thu sản phẩm.

## 9. Implementation record — Phase 1

- Added `Interval.h`: closed interval primitives for finite double bounds; addition, subtraction, multiplication, division, unary negation and square root widen results outward by one representable value using `std::nextafter`.
- Every arithmetic result fails closed when it overflows, becomes non-finite, divides by an interval containing zero, or executes outside IEC 60559 / round-to-nearest environment. The interval-enabled C++ targets compile with fast-math disabled and floating-point contraction disabled; MSVC uses `/fp:strict`.
- Added `IntervalPolynomial.h`: Horner interval evaluation with interval-valued coefficients and derivative coefficient construction.
- Added `IntervalRootIsolation.h`: conservative recursive subdivision. It returns `NoRoot` only when interval range excludes zero on every visited region; simple roots with sign-definite endpoints and monotone derivative return a bounded `RootBracket`; tangencies, endpoint ambiguity, invalid arithmetic or exhausted subdivision return `Uncertain`.
- Added dedicated CTest target `interval_tests`, covering interval operations, overflow, unsupported rounding mode, polynomial enclosure, simple root, near-miss, closely spaced roots, tangency and boundary-root uncertainty.
- CI #119 and #120 SUCCESS: Configure, warning-as-error Build and 8/8 CTest PASS. CI #120 covers near-miss proof, closely spaced simple roots, boundary-root uncertainty and the expanded root-isolation suite.
- **Phase 2 — certified query API:** Added `CertifiedCollision.h/.cpp` with `CcdQueryStatus {Hit, NoHit, Uncertain, InvalidInput}`, a normalized TOI interval and representative contact geometry. Added accelerated sphere-plane and accelerated sphere/translating-capsule queries. Geometry coefficients and capsule distance/projection enclosures are constructed with interval arithmetic. Definite misses are returned only when the enclosure excludes contact; sign-changing contacts return a bounded bracket; tangencies, ambiguous initial touch and arithmetic uncertainty return `Uncertain`.
- CI #134 and #135 SUCCESS: Configure, warning-as-error Build and 9/9 CTest PASS. Tests cover accelerated plane/capsule hit, miss, tangency, moving/degenerate capsule, initial overlap/touch, invalid input and overflow.
- **Phase 3 — World-Step integration:** Accelerated World-Step now uses the certified query APIs, compares TOI intervals rather than point estimates, and returns `WorldStepStatus::NumericalUncertainty` when candidate intervals overlap or a query cannot classify the contact. Accelerated contact events expose an absolute `timeSecondsBracket`; non-accelerated events keep the legacy point-time path.
- CI #143 SUCCESS: Configure, warning-as-error Build and 9/9 CTest PASS. CI #145 SUCCESS: GCC and Clang matrix, each warning-as-error Build and 9/9 CTest PASS. CI #148 SUCCESS: GCC, Clang and MSVC matrix, each warning-as-error Build and 9/9 CTest PASS. Regression coverage includes ambiguous equal-time players, fail-closed post-impact handling, elapsed/remaining conservation and event TOI brackets.
- **Known functional limit:** after an accelerated impact, the next step can begin at an ambiguous touching configuration. World-Step currently returns `NumericalUncertainty` and preserves the unprocessed time instead of guessing a resting/separating-contact outcome. This means repeated accelerated rebounds are not yet fully simulated. A certified post-impact/resting-contact policy and contact manifold remain open.
- **Numerical/platform limit:** interval primitives widen with `std::nextafter` under IEC 60559 round-to-nearest and strict FP compiler flags. CI evidence is currently Ubuntu/GCC only; Clang/MSVC cross-platform behavior, formal proof of all compiler/runtime assumptions, and extreme-scale adversarial testing remain open. Contact geometry is a representative estimate at the TOI bracket midpoint; the time bracket, not the geometry coordinates, is the certified output.
- DOC-092 legacy APIs remain available for compatibility. New certified APIs are additive; accelerated World-Step uses them. No production physics or gameplay realism certification is claimed.


