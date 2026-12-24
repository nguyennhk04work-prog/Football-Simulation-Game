# DOC-095 — Unified Numerical API và kiểm toán tương thích IEEE-754 Binary64

- **Mã tài liệu:** DOC-095
- **Phiên bản:** 0.1.0
- **Ngày:** 2026-12-24
- **Trạng thái:** ENGINEERING AUDIT + API CONTRACT DRAFT — CHƯA DUYỆT; CHƯA PRODUCTION-INTEGRATED
- **Phạm vi:** Exact dyadic arithmetic, wide exponent, signed zero, binary64 decode/encode và ranh giới IEEE status/resource.
- **Tài liệu liên quan:** DOC-075 đến DOC-093, DEC-028.

## 1. Kết luận điều hành

Đã xác định được hướng hợp nhất numerical kernel thành một API có phân lớp rõ ràng, không trộn lẫn:

1. **Giá trị toán học:** finite dyadic chính xác, infinity và NaN.
2. **Thông tin biểu diễn IEEE:** dấu zero, raw binary64 bits, NaN payload và signaling/quiet metadata.
3. **Phép chuyển đổi có làm tròn:** rounding mode, inexact/overflow/underflow status.
4. **Lỗi vận hành:** resource limit, allocation failure, invalid request.
5. **Tích hợp mô phỏng:** các subsystem hiện tại vẫn dùng `double`; numerical kernel là lớp độc lập cho tới khi có gate riêng.

Kết luận quan trọng: prototype trong handoff đã có nền tảng đủ rộng để thiết kế API chung, nhưng chưa đủ căn cứ để tuyên bố IEEE-754 arithmetic hoàn chỉnh hoặc production-ready. Không thay đổi collision, WorldStep, BallMotion hoặc gameplay runtime trong milestone này.

## 2. Bằng chứng và giới hạn xác minh

### 2.1 Bằng chứng prototype được ghi nhận trong handoff ngày 2026-12-24

| Thành phần | Kết quả được ghi nhận | Giới hạn |
|---|---|---|
| Canonical dyadic expansion | 50.000 canonical cases; exact accumulation 325.841 terms; Python Fraction permutation 9.600 PASS | Chưa machine-checked proof |
| Exact multiplication | 100.000 random; Fraction oracle 3.008; commutativity 100.000; associativity 100.000 khi cả hai grouping thành công; ASan/UBSan PASS | Legacy int64 exponent còn là partial operation |
| Wide exponent chain | 50.000 randomized product tests; GCC/Clang/ASan/UBSan PASS | Chưa có independent Fraction oracle |
| Signed zero | Các tổ hợp ±0, 4 rounding modes, cancellation, multiplication XOR, 100.000 randomized; strict warnings và sanitizer PASS | Chưa có unified IEEE exception environment |
| Binary64 decoder | 16.384 boundary; 1.000.000 deterministic raw patterns; 116.384 Fraction/boundary patterns; GCC/Clang và sanitizer PASS | Decoder không tự định nghĩa arithmetic NaN propagation |
| General binary64 encoder | 500.000 finite raw round-trip; 25.728 Fraction oracle cases; 4 rounding modes; tie, underflow, overflow, resource tests; GCC/Clang strict warnings và sanitizer PASS | Chưa có tininess policy đầy đủ, NaN propagation/encoding policy, FMA/division |

Các số liệu trên là **kết quả được ghi trong handoff do người dùng cung cấp**; phiên audit này chưa tái chạy các binary/prototype. Các source path cũ ở `/tmp` không hiện diện trong runtime hiện tại, vì vậy không được tuyên bố đã tái build hoặc xác minh hash của chúng.

### 2.2 Kiểm tra repository

- Repository: `nguyennhk04work-prog/Football-Simulation-Game`.
- Default branch: `main`.
- Main HEAD tại thời điểm kiểm tra: `49773f7f51d3a85d21612cf36a34d1d087d45bf5`.
- PR #35 và PR #52 đều được GitHub xác nhận OPEN, DRAFT, UNMERGED; #52 dựa trên head của #35. Không thay đổi hoặc merge hai PR này.
- Source hiện có trong main công khai các API mô phỏng dựa trên `double`: `Vec3`, `BallMotionState`, `SweptSphereHit`, các collision query trả `std::optional` và `WorldStepResult`. Chưa thấy numerical kernel exact-dyadic được tích hợp vào source main.
- CMake hiện yêu cầu C++20; không được giả định `std::expected` khả dụng như C++23.

## 3. Audit ranh giới API hiện tại

### 3.1 Những gì source simulation đang cung cấp

Kiểm tra các header trên main cho thấy:

- `BallMotion.h`: vector 3D và trạng thái bóng dùng `double`; các phép tích phân và step là API simulation.
- `Collision.h`: collider/contact geometry dùng `double`; các sweep query biểu diễn hit bằng `std::optional<SweptSphereHit>`.
- `CollisionResponse.h`: impulse, inverse mass, restitution và friction dùng `double`.
- `WorldStep.h`: input/result và event time dùng `double`; status hiện có `Completed` và `ContactIterationLimitReached`.

### 3.2 Khoảng trống cần giữ tách biệt

| Vấn đề | API simulation hiện tại | Numerical API cần có |
|---|---|---|
| Exact finite value | Không có type exact chung | Canonical dyadic với significand/exponent rộng |
| Signed zero | Có thể tồn tại ngầm trong IEEE double | Metadata dấu zero tường minh |
| Infinity/NaN | Chưa có value classification chung | Phân loại finite / infinity / NaN |
| Raw bits/NaN payload | Chưa có contract ở subsystem | Decoder/representation bảo toàn raw bits |
| Rounding | Do host floating-point operations | Encoder software-defined với 4 rounding modes |
| IEEE status | Không có status flags chung | Flags tách khỏi operational errors |
| Resource exhaustion | Không có numerical resource contract chung | Resource failure riêng, không đổi thành overflow hoặc kết quả số |
| Determinism | Chịu ảnh hưởng compiler/FP environment của subsystem | Exact core deterministic; conversion semantics tường minh |

Không thay đổi semantics của API simulation hiện tại trong DOC-095. Không thay `std::optional` của collision thành numerical result type; đây là hai tầng trách nhiệm khác nhau.

## 4. Kiến trúc Unified Numerical API

### 4.1 Các lớp dữ liệu

**A. Exact finite core**

Giá trị finite được biểu diễn:

`x = N × 2^e`

- `N`: `boost::multiprecision::cpp_int`, chuẩn hóa trailing binary zeros.
- `e`: wide integer (`cpp_int`) trong canonical core.
- Zero có canonical significand; dấu zero là metadata riêng.
- Không đưa giới hạn `int64_t` legacy vào canonical core.

Đề xuất conceptual type:

```cpp
struct ExactDyadic {
    cpp_int significand;   // normalized; zero is canonical
    cpp_int exponent2;     // x = significand * 2^exponent2
};

struct SignedZero {
    bool negative;
};
```

`ExactDyadic` không tự chứa infinity/NaN. Việc tách miền giúp mọi phép toán finite có invariant rõ ràng.

**B. IEEE special-value layer**

Đề xuất một tagged value:

```cpp
enum class NumberClass { Finite, Infinity, NaN };

struct Binary64NaN {
    bool negative;
    std::uint64_t fractionBits; // preserve all fraction bits
    bool signaling;
    std::uint64_t rawBits;
};
```

Thiết kế cuối phải bảo toàn raw binary64 bits cho decode/encode round-trip, bao gồm sign, quiet/signaling bit và payload. Không tự chuẩn hóa payload hoặc biến signaling NaN thành quiet NaN trong decoder. Quy tắc propagation khi arithmetic có NaN là policy riêng, chưa được chốt ở DOC-095.

**C. Binary64 representation boundary**

- Decode nhận raw `uint64_t` bits; phân loại bằng integer bit operations.
- Normal/subnormal được chuyển thành exact dyadic.
- +0/-0 được giữ dấu.
- ±Infinity, NaN payload và signaling/quiet metadata được giữ trong tagged representation.
- Encode finite exact dyadic thành binary64 theo rounding mode được yêu cầu.
- Raw special-value round-trip và kết quả arithmetic tạo NaN phải là hai contract khác nhau.

### 4.2 Phân lớp kết quả và lỗi

Không dùng một enum duy nhất để trộn IEEE exception với resource failure.

Đề xuất conceptual result:

```cpp
enum class NumericalError {
    None,
    ResourceLimitExceeded,
    AllocationFailure,
    InvalidRequest,
    UnsupportedOperation
};

struct IEEEStatus {
    bool invalid;
    bool divideByZero;
    bool overflow;
    bool underflow;
    bool inexact;
};

template<class T>
struct NumericalResult {
    T value;
    NumericalError error;
    IEEEStatus status;
};
```

Đây là API contract draft, chưa phải source code. Vì project đang ở C++20, implementation có thể dùng tagged struct/variant và helper thay vì phụ thuộc `std::expected`.

Bất biến:
- `NumericalError != None` nghĩa là không có kết quả hợp lệ để caller sử dụng; không đọc `value`.
- IEEE flags chỉ mô tả kết quả của phép toán được thực hiện thành công.
- Resource failure không phải IEEE overflow.
- IEEE overflow không phải resource failure.
- `inexact` không đồng nghĩa lỗi.
- Không âm thầm trả zero, infinity, max-finite hoặc NaN để thay cho resource failure.

### 4.3 Rounding contract

Bốn rounding modes của encoder:

- `nearest_even`
- `toward_zero`
- `toward_positive`
- `toward_negative`

Các invariant:
- Tất cả quyết định rounding dùng integer quotient/remainder; không dùng host floating-point arithmetic để quyết định bit kết quả.
- Tie-to-even dựa vào parity của retained significand.
- Carry sau rounding phải renormalize trước khi phân loại overflow.
- Subnormal quantize theo đơn vị (2^{-1074}).
- Nếu subnormal rounding đạt (2^{52}), kết quả là smallest normal.
- Underflow-to-zero giữ đúng sign theo rounding và sign của exact input.
- Overflow trả infinity hoặc max finite đúng theo sign và rounding mode.
- `inexact` bật khi và chỉ khi giá trị được làm tròn khác exact input.

**Policy còn phải khóa trước implementation API cuối:**
- Tininess được phát hiện trước hay sau rounding. Đề xuất mặc định sau rounding để phù hợp hướng IEEE phổ biến, nhưng phải ghi rõ thành policy và test boundary.
- Underflow flag có bật khi tiny nhưng exact hay chỉ tiny-and-inexact. Phải chốt chính xác, không suy ra từ encoder hiện tại.
- Có cho phép caller chọn tininess policy hay chỉ một policy cố định.

### 4.4 IEEE status và floating-point environment

Numerical kernel ban đầu là software arithmetic thuần:
- Không thay đổi host `fenv`.
- Không raise host hardware exceptions như side effect.
- Trả `IEEEStatus` trong result.
- Không phụ thuộc ambient rounding mode của thread/process.

Một adapter ánh xạ status sang `feclearexcept/feraiseexcept` (nếu cần) phải là module riêng, có test và policy độc lập; không đưa vào core mặc định.

### 4.5 Resource và allocation contract

Resource alignment đã có trong handoff:
- Giới hạn materialized shift/quotient: 1.000.000 bit.
- Nếu có thể phân loại hoặc tính kết quả mà không materialize intermediate lớn thì vẫn được xử lý.
- Nếu bắt buộc materialize vượt ngưỡng thì trả `ResourceLimitExceeded`.
- Giới hạn này là giới hạn tài nguyên triển khai, không phải giới hạn toán học.

Bổ sung yêu cầu:
- Phân biệt resource cap có chủ đích với `std::bad_alloc`.
- Allocation failure phải được chuyển thành operational error tại boundary an toàn; không tiếp tục với object dở dang.
- Các phép toán phải có strong exception guarantee: đầu vào bất biến, không partial mutation.
- Giới hạn significand width (nếu có) phải được cấu hình và ghi riêng; không suy ra từ cap materialized shift.
- Wide exponent được phép lớn hơn int64; các phép phân loại phải so sánh exponent với ngưỡng trước khi dịch/allocate.
- Không tạo shift count từ cpp_int nếu chưa chứng minh nó nằm trong miền representable và trong resource budget.

## 5. Hợp đồng theo nhóm operation

| Operation | Input domain | Output contract | IEEE flags | Trạng thái |
|---|---|---|---|---|
| Normalize | finite dyadic | canonical exact finite | none | Prototype đã có |
| Add/subtract | finite dyadic + signed-zero metadata | exact dyadic; resource-bounded | none ở exact layer | Cần unified API |
| Multiply | finite dyadic | exact dyadic; wide exponent | none ở exact layer | Prototype đã có, cần unify |
| Decode binary64 | raw uint64 | tagged value + raw metadata | none | Prototype đã có |
| Encode binary64 | finite exact dyadic + rounding | raw uint64 + inexact/overflow/underflow | theo policy | Prototype đã có |
| Infinity classification | tagged value | exact class/sign | none | Cần API |
| NaN raw round-trip | raw bits / NaN metadata | bit-preserving | none | Decoder support được ghi nhận; encoder policy cần audit |
| NaN arithmetic propagation | NaN operands | chưa chốt | invalid tùy signaling/policy | OUT OF SCOPE |
| Division | finite/special operands | chưa có | divideByZero/invalid | OUT OF SCOPE |
| FMA | operands | chưa có | full IEEE fused semantics | OUT OF SCOPE |

Exact finite arithmetic không tự sinh IEEE flags. Flags thuộc các operation có semantics IEEE (đặc biệt conversion/rounded operation) hoặc một future rounded arithmetic layer.

## 6. Cross-operation consistency — các invariant bắt buộc

1. **Canonical uniqueness:** cùng một finite value có đúng một canonical significand/exponent pair; zero có canonical numeric representation và sign metadata riêng.
2. **Decode/encode finite round-trip:** mọi finite binary64 raw pattern decode rồi encode với nearest-even phải khôi phục nguyên raw bits.
3. **Special raw round-trip:** +0/-0, ±Infinity và mọi NaN bit pattern phải được bảo toàn khi round-trip thuần representation.
4. **Exact reconstruction:** canonical expansion tái tạo chính xác dyadic input.
5. **Multiplication consistency:** sign, significand normalization và wide exponent phải nhất quán; phép nhân giao hoán về giá trị toán học.
6. **Associativity scope:** exact arithmetic có tính kết hợp về mặt toán học khi cả hai execution path hoàn tất; resource-bounded API không được hứa mọi grouping đều thành công như nhau.
7. **Signed-zero consistency:** multiplication dùng XOR sign; exact cancellation và zero-addition tuân theo signed-zero policy được chốt; không để numeric zero tự quyết định sign.
8. **Rounding monotonicity:** với cùng rounding mode và cùng exact order relation, encoder không đảo thứ tự các giá trị finite.
9. **Directed rounding:** toward-positive không nhỏ hơn exact input; toward-negative không lớn hơn exact input; toward-zero tiến về zero theo sign.
10. **Status consistency:** `inexact` phản ánh mất chính xác; overflow/underflow chỉ phát sinh theo định nghĩa IEEE đã khóa; resource failure không set IEEE flags.
11. **No host-FP dependency:** cùng raw input + mode + limits cho cùng output/status trên compiler/platform được hỗ trợ.
12. **Failure atomicity:** operation thất bại không làm thay đổi operand hoặc trạng thái caller.

## 7. Kiểm toán compatibility và policy còn mở

| ID | Hạng mục | Kết luận hiện tại | Gate |
|---|---|---|---|
| NUM-01 | Finite representation | Exact dyadic đã có prototype | Hợp nhất type/API |
| NUM-02 | Exponent width | Wide exponent prototype dùng cpp_int | Audit allocation/limits |
| NUM-03 | Signed zero | Prototype semantics đã test | Khóa addition/cancellation policy |
| NUM-04 | Binary64 decode | Boundary/raw-pattern/oracle tests được ghi nhận | Kiểm tra source/hash và đưa vào repo |
| NUM-05 | Binary64 encode | Four rounding modes được ghi nhận | Khóa tininess/underflow flag policy |
| NUM-06 | NaN payload | Decoder giữ payload và signaling/quiet metadata | Khóa raw round-trip và arithmetic propagation tách biệt |
| NUM-07 | IEEE flags | Chưa có full exception environment | Thiết kế status contract |
| NUM-08 | Resource failure | 1.000.000-bit cap được ghi nhận | Chuẩn hóa errors + allocation failure |
| NUM-09 | Division/FMA | Chưa có | Không thuộc milestone |
| NUM-10 | Proof | Python Fraction và randomized tests, chưa proof assistant | Không tuyên bố formal proof |
| NUM-11 | Cross-platform | GCC/Clang đã ghi nhận; MSVC chưa có bằng chứng trong handoff của kernel | Chạy matrix sau khi đưa code vào repo |
| NUM-12 | Production integration | Chưa tích hợp | Chờ API review + CI + compatibility gate |

### 7.1 NaN policy phải tách thành quyết định độc lập

Không gộp các hành vi sau:
- **Decode preservation:** bảo toàn raw bits của NaN.
- **Copy/serialization preservation:** bảo toàn sign/payload/quiet bit.
- **Arithmetic propagation:** chọn operand NaN nào khi có nhiều NaN; quiet signaling NaN như thế nào; có set invalid flag hay không.
- **Generated NaN:** payload/sign mặc định cho invalid operation.

DOC-095 chỉ đề xuất giữ bit-pattern cho representation boundary. Arithmetic propagation chưa được chốt và không được ngầm triển khai theo hành vi compiler/CPU.

### 7.2 Tininess/underflow policy

Cần một quyết định rõ cho:
- tininess-before-rounding hay tininess-after-rounding;
- underflow = tiny AND inexact hay một policy khác;
- trường hợp subnormal exact;
- normal/subnormal boundary khi rounding carry;
- directed rounding ở vùng dưới smallest subnormal;
- signed zero khi underflow.

Mọi nhánh phải có test oracle độc lập, không chỉ test raw round-trip.

## 8. Test plan cho Unified Numerical API

### 8.1 Unit suites

- Canonical normalize: zero, ±1, powers of two, trailing zeros, very wide significand.
- Wide exponent: near int64 boundaries, beyond int64, huge positive/negative exponent classification, zero pre-scan.
- Signed zero: toàn bộ tổ hợp ±0; cancellation theo từng rounding mode; zero × finite; finite × zero; exact zero và underflow zero.
- Decoder: mọi exponent field classes, fraction boundaries, subnormal boundaries, signaling/quiet NaNs, payload extremes, raw bits.
- Encoder: normal, subnormal, smallest/largest finite, overflow, underflow, ties, carry renormalization, directed rounding.
- Status: exact vs inexact; tiny exact vs tiny inexact; overflow to infinity vs max finite; error status không set IEEE flags.
- Resource: shift ngay dưới/ngay trên cap, có thể classify không shift, zero pre-scan, allocation failure injection nếu khả thi.

### 8.2 Differential/property tests

- Python `Fraction` oracle cho exact dyadic operations và finite conversion.
- Exhaustive enumeration ở các miền bit nhỏ; random deterministic raw patterns cho binary64.
- Tối thiểu giữ lại các sample count đã ghi trong handoff làm regression baseline; tăng seed coverage thay vì thay thế sample cũ.
- Cross-check encoder/decoder theo raw bits và oracle độc lập; không dùng chính implementation encode làm oracle cho decode.
- GCC/Clang strict warnings, ASan/UBSan; bổ sung MSVC khi runner/repository workflow hỗ trợ.
- Tạo artifact ghi seed, case count, compiler version và exact command.

### 8.3 Metamorphic tests

- Permutation invariance của exact sum.
- Multiplication commutativity và grouping khi cả hai grouping thành công.
- Scale invariance: (N × 2^e) và ((N × 2^k) × 2^{e-k}) cho cùng canonical value.
- Decode raw finite -> encode nearest-even -> identical bits.
- Rounding monotonicity và directed-rounding bounds.
- Signed-zero sign laws.
- Resource limit variation: tăng budget không được làm thay đổi kết quả đã thành công ở budget thấp hơn; chỉ thay đổi success/resource-failure boundary.

## 9. Kế hoạch implementation sau khi contract được duyệt

**Stage A — Source recovery & provenance**
1. Khôi phục prototype source từ artifact/repository; xác minh SHA-256 theo handoff.
2. Không tái tạo file bằng cách suy đoán nếu hash/source không khớp.
3. Tạo test harness và independent oracle có thể chạy CI.

**Stage B — Type consolidation**
1. Hợp nhất canonical finite dyadic và wide exponent.
2. Đưa signed-zero metadata vào finite representation boundary.
3. Tạo tagged finite/infinity/NaN representation.
4. Giữ decoder/encoder làm module riêng, không phụ thuộc simulation Vec3.

**Stage C — Status/resource API**
1. Chuẩn hóa `NumericalResult<T>`, `NumericalError`, `IEEEStatus`.
2. Chốt tininess/underflow và NaN representation policy.
3. Bổ sung allocation/resource tests và failure atomicity.

**Stage D — Compatibility audit**
1. Cross-operation invariants.
2. Differential/property/metamorphic tests.
3. Compiler/platform matrix.
4. Review API surface, exception guarantees, ABI/header dependency và performance.

**Stage E — Production decision**
- Chỉ mở PR tích hợp production sau khi Stage A–D pass và contract được project owner duyệt.
- Không thay thế collision system, không chuyển toàn bộ simulation `double` sang exact arithmetic trong cùng PR.
- Việc dùng exact kernel trong CCD là quyết định kiến trúc riêng, cần benchmark và proof obligations riêng.

## 10. Tiêu chí hoàn tất milestone DOC-095

Milestone audit/API-design chỉ được coi là hoàn tất khi:
- Có inventory rõ prototype, source provenance và khoảng trống hiện tại.
- Có unified type model và tách bạch value/status/error.
- Có rounding, signed-zero, NaN, resource, allocation và host-fenv contracts.
- Có cross-operation invariants và test matrix.
- Có danh sách policy cần owner decision.
- Có branch/PR draft chứa tài liệu, không sửa runtime.
- Không tuyên bố prototype PASS là production readiness.

**DOC-095 đáp ứng mục tiêu thiết kế/audit trên ở mức draft.** Nó không chứng nhận code đã được khôi phục, compile, chạy test hoặc tích hợp. Các gate implementation và owner approval vẫn mở.

## 11. Quyết định cần Project Owner xem xét

1. Chấp thuận phân lớp `ExactDyadic` / IEEE tagged values / binary64 codec / status-resource boundary.
2. Chấp thuận không thay đổi host `fenv` trong core; status trả tường minh.
3. Chốt tininess-after-rounding và underflow flag policy (hoặc yêu cầu policy khác).
4. Chốt NaN raw-bit preservation riêng với arithmetic propagation; arithmetic propagation để ngoài scope cho tới khi có proposal.
5. Chấp thuận resource failure và allocation failure là operational errors, không phải IEEE overflow.
6. Chấp thuận chỉ production-integrate sau khi source provenance, CI matrix và cross-operation audit hoàn tất.

Cho tới khi được duyệt, DOC-095 là engineering contract draft; không thay đổi DEC-028, API simulation, CCD/WorldStep behavior hoặc runtime.


## 12. Implementation checkpoint — numerical foundation v0.1

A separate implementation PR has been opened from `main`:

- **PR #54:** https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/54
- **Branch:** `feat/unified-numerical-kernel-foundation`
- **Head:** `1546d2909b06bd196370b0a1a3d6d70fd99f0a4c`
- **Status:** OPEN / DRAFT / UNMERGED.

Implemented in that PR:

1. `Binary64.h`: integer-only binary64 decoder. It retains raw bits, signed zero, finite significand/exponent, infinity, NaN fraction payload, and signaling/quiet classification.
2. `ExactDyadic.h`: canonical arbitrary-precision dyadic representation with arbitrary-precision exponent, normalization, exact addition and multiplication, and signed-zero metadata.
3. `NumericalError` / `NumericalResult<T>`: initial separation of resource-limit/allocation failures from successful exact results.
4. Resource controls for materialized alignment shifts and significand width.
5. Dedicated CTest executables for binary64 representation and exact dyadic operations.
6. Explicit Boost 1.74+ header dependency and Ubuntu CI installation step.

**Validation:** GitHub Actions run #729 completed SUCCESS, including Configure, Build, and CTest:
https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51512423640

The binary64 test performs 1,000,000 deterministic raw-pattern decode/representation-round-trip checks plus explicit normal/subnormal, signed-zero, infinity, and NaN boundary cases. Exact-dyadic tests cover normalization, addition, cancellation, signed-zero behavior, multiplication, and resource rejection.

**Known limitations / next gates:**

- The decoder is a representation decoder; it is not a rounded arithmetic encoder.
- ExactDyadic currently provides add and multiply only.
- NaN arithmetic propagation, generated NaN policy, IEEE status flags, tininess/underflow, division, FMA, and host fenv adapter remain unimplemented.
- Boost packaging is configured for Ubuntu CI; Windows/MSVC dependency provisioning remains open.
- No simulation runtime, CCD, Collision, or WorldStep integration has occurred.
- PR #54 remains draft and unmerged; this checkpoint is not production certification.
