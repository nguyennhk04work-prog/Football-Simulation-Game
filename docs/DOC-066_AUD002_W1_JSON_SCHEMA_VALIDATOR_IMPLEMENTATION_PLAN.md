# DOC-066 — Kế hoạch triển khai JSON Schema và validator W1 (AUD-002)

- **Mã tài liệu:** DOC-066
- **Phiên bản:** 0.1.0
- **Ngày:** 2026-12-22
- **Trạng thái:** IMPLEMENTATION CANDIDATE ĐÃ TRIỂN KHAI VÀ CI PASS; CHỜ DOMAIN/PRODUCTION REVIEW
- **Phụ thuộc:** DOC-061, DOC-062, DOC-063 v0.4.0, DOC-064, DOC-065, DEC-027
- **Phạm vi:** Định nghĩa cách triển khai kiểm tra fixture W1 theo hướng bổ sung, tương thích ngược với W0.

## 1. Mục tiêu

Chuyển DOC-063 v0.4.0 từ thiết kế dữ liệu thành hợp đồng có thể kiểm tra bằng máy, theo từng bước có kiểm soát. W1 phải kiểm tra được:
- cấu trúc envelope và kiểu dữ liệu;
- phiên bản schema và các trạng thái thuộc đúng namespace;
- tính duy nhất ID và tính hợp lệ của tham chiếu chéo;
- tham chiếu vocabulary/event type và measurement dictionary/variable;
- sự nhất quán giữa eligibility, opportunity-level assessment, endpoint assessment và denominator membership có scope;
- các bất biến an toàn đã ghi trong DOC-063 và DEC-027.

Đây là kiểm tra cấu trúc và logic dữ liệu. Nó không chứng minh tính hợp lệ khoa học, realism bóng đá, độ tin cậy, construct validity hay năng lực cầu thủ.

## 2. Bằng chứng hiện trạng và ranh giới

1. W0 hiện có `tools/measurement_contract/validator.py`, unit tests chạy bằng `python -m unittest -v`, registry validator và workflow `.github/workflows/measurement-contract-tests.yml`.
2. W0 được thiết kế standard-library-only. Không thấy `requirements.txt`, `pyproject.toml` hoặc `setup.cfg` ở repository root trong lần kiểm tra này; không được suy luận rằng có thể thêm dependency mà không rà soát quy ước repo.
3. W0 bao phủ sáu hợp đồng pilot và registry/backlog 88 thuộc tính. Nó không kiểm tra fixture W1 theo DOC-063.
4. DOC-065 chỉ ghi nhận ba fixture PHY_03 synthetic đã qua một lần kiểm tra thủ công có giới hạn; không phải JSON Schema run, W1 validator hay W1 CI.
5. V2.2 workbook chưa được kiểm tra độc lập. Mọi source provenance chưa xác minh phải tiếp tục được đánh dấu rõ.

**Bất biến:** Không sửa ngữ nghĩa W0, không đổi validator W0, không làm yếu test hiện hành, không bật runtime binding/OVR/G10 và không biến fixture synthetic thành dữ liệu cầu thủ.

## 3. Kiến trúc đề xuất

Triển khai W1 như một package và entry point riêng, không ghép logic vào validator W0:

```text
tools/measurement_contract/
  validator.py                    # W0 — giữ nguyên
  test_validator.py               # W0 — giữ nguyên
  registry_validator.py           # W0 registry — giữ nguyên
  w1/
    __init__.py
    schema_validator.py            # kiểm tra JSON Schema
    semantic_validator.py          # kiểm tra tham chiếu và bất biến liên bản ghi
    cli.py                         # entry point W1 riêng
    tests/
      test_schema_validator.py
      test_semantic_validator.py
schemas/aud002_w1/
  fixture.schema.json
fixtures/aud002_w1/
  ...                              # fixture và registry synthetic/được duyệt
```

Đường dẫn trên là đề xuất; chỉ chốt sau khi kiểm tra cấu trúc thư mục thực tế và tránh trùng tên hiện có.

### 3.1 Lớp A — JSON Schema

- Dùng JSON Schema Draft 2020-12, khai báo `$schema` và `$id` ổn định.
- Mô tả envelope, object/array, required fields, kiểu dữ liệu, enum, pattern cơ bản và cấu trúc nested.
- Dùng `additionalProperties: false` ở các object đã có hợp đồng ổn định; với `conditions`, extension và các vùng mở rộng được DOC-063 cho phép, dùng cấu trúc mở có kiểm soát thay vì cấm tùy tiện.
- Dùng `oneOf`/conditional schema chỉ khi hai nhánh thực sự loại trừ nhau theo DOC-063.
- Schema chỉ kiểm tra hình dạng. Không dùng JSON Schema để giả lập các truy vấn liên bản ghi, phán đoán domain hoặc công thức thống kê.
- Không đặt ngưỡng tốc độ, thời gian, khoảng cách hay pass/fail hiệu năng vào schema.

### 3.2 Lớp B — Semantic validator

Kiểm tra sau khi JSON đã parse và qua lớp schema:
- ID duy nhất trong từng namespace fixture;
- mọi event/opportunity/observation/annotation/assertion reference phải resolve;
- event type và variable ID phải resolve đúng registry/version đã khai báo;
- protocol/source/schema version phải được nhận diện hoặc chuyển trạng thái unsupported/quarantine theo chính sách;
- `expected_execution` và `expected_assessment` không bị trộn;
- `denominator_memberships` phải có scope, rule/version và không dùng lại boolean cũ;
- membership cohort eligibility không bị đánh đồng với endpoint assessability;
- opportunity ELIGIBLE + endpoint CENSORED vẫn được giữ trong eligible-opportunity cohort khi eligibility đã được xác nhận; endpoint bị censor không được tính vào complete-case assessable denominator của endpoint đó;
- endpoint states khác nhau trên cùng opportunity được giữ độc lập;
- unknown eligibility không được đưa vào rate denominator;
- không tạo zero observation cho no-opportunity, missing hoặc censored;
- event dùng chung giữa nhiều attribute phải dùng chung event identity; không nhân đôi event hoặc denominator;
- TECH_02/BALL_01 tuân thủ DEC-027: một reception/opportunity track dùng chung, không phát sinh hai ability score độc lập;
- cognition labels chỉ dựa trên bằng chứng actor-visible đã ghi nhận; không dùng future outcome làm ground truth;
- attribution cá nhân cần bằng chứng/rubric được dẫn chiếu.

Validator chỉ kiểm tra sự hiện diện và tính nhất quán của khai báo. Nó không tự adjudicate catchability, intent, tactical correctness hay domain ground truth.

### 3.3 Lớp C — CLI và kết quả

- W1 có lệnh chạy độc lập, ví dụ `python -m tools.measurement_contract.w1.cli <fixture-or-package-path>`.
- Đầu ra máy đọc được gồm trạng thái tổng thể, fixture ID, lỗi có mã ổn định, đường dẫn JSON và thông điệp ngắn.
- Phân biệt tối thiểu: JSON parse error, schema violation, semantic violation, unsupported version và quarantined/unresolved domain assertion.
- Exit code khác 0 khi có lỗi cấu trúc/semantic hoặc version không hỗ trợ; trạng thái domain UNRESOLVED không được báo cáo thành “đã kiểm chứng”.
- Không xuất score, rating, OVR/G10 hoặc kết luận cầu thủ đạt/không đạt.

## 4. Quyết định dependency và khả năng tương thích

Ưu tiên giữ standard-library-only cho toàn bộ kiểm thử W0. Tuy nhiên, Python standard library không có JSON Schema engine đầy đủ. Do đó:
1. Không tự viết một “JSON Schema validator” giả định hỗ trợ đầy đủ Draft 2020-12.
2. Trước khi triển khai, kiểm tra Python/runtime và chính sách dependency của repository/CI.
3. Nếu chấp nhận dependency, chọn một thư viện JSON Schema tương thích Draft 2020-12, pin phiên bản và khai báo dependency riêng cho W1; xác minh CI cài dependency rõ ràng.
4. Nếu dự án yêu cầu không dependency, chỉ được xây structural validator giới hạn bằng standard library và phải gọi đúng tên là “W1 structural validator”, không tuyên bố JSON Schema compliance.
5. W0 test suite phải chạy nguyên trạng trong cùng workflow sau mọi thay đổi; W1 dependency không được import từ module W0.

**Kết quả triển khai:** Đã chọn phương án dependency riêng cho W1: `jsonschema==4.23.0`, pin trong `requirements-w1.txt`; W0 vẫn standard-library-only. JSON Schema Draft 2020-12, W1 semantic validator, CLI và test đã được triển khai theo DOC-067. Đây là lựa chọn kỹ thuật cho implementation candidate, không phải phê duyệt production dependency policy.

## 5. Ma trận kiểm thử bắt buộc

| Nhóm | Ca hợp lệ | Ca phải bị từ chối/đánh dấu |
|---|---|---|
| Envelope/version | schema 0.4.0 đúng | thiếu field, sai kiểu, version không hỗ trợ |
| Identity | ID duy nhất | duplicate ID trong namespace |
| References | event/opportunity/observation resolve | dangling reference |
| Registries | vocabulary/dictionary đúng version | thiếu ref, ref sai version, unknown critical value |
| Assessment | execution và assessment tách biệt | VALID execution bị hiểu thành ASSESSED |
| Denominator | cohort và endpoint scope riêng | boolean cũ, thiếu scope/rule/version |
| Censoring | opportunity eligible, endpoint censored | censored endpoint bị tính complete-case |
| Partial endpoints | endpoint A assessed, endpoint B censored | opportunity PARTIAL làm mất endpoint A hợp lệ |
| Missingness | NOT_ASSESSED/INVALID/UNAVAILABLE phân biệt | tự đổi thành zero hoặc failure |
| Shared event | cùng event ID được tham chiếu | clone/double-count event |
| DEC-027 | một shared reception track | hai score độc lập TECH_02/BALL_01 |
| Actor visibility | annotation có evidence window | hindsight/future outcome leakage |
| Provenance | source/version khai báo tường minh | tự suy ra V2.2 khi chưa xác minh |
| W0 compatibility | W0 tests giữ nguyên và PASS | W0 behavior/test bị thay đổi |

Bộ test ban đầu nên dùng ba fixture PHY_03 synthetic hiện có làm regression seed, sau đó mở rộng sang fixture âm/dương có chủ đích cho từng rule. Ba fixture này không đại diện cho 67 scenario hoặc 14 attribute IDs.

## 6. Quy trình triển khai theo cổng

**Gate 0 — Repository/dependency inspection**
- Xác nhận cấu trúc thư mục, Python version, cách chạy test và dependency policy.
- Chưa thay đổi code.

**Gate 1 — Schema draft**
- Viết JSON Schema tương ứng DOC-063 v0.4.0.
- Thêm test schema positive/negative.
- Kiểm tra schema chỉ mô tả data contract, không chứa ngưỡng khoa học.

**Gate 2 — Semantic validator**
- Viết validator W1 độc lập.
- Thêm mã lỗi ổn định và test từng bất biến.
- Chạy ba fixture PHY_03 và fixture test bổ sung.

**Gate 3 — Compatibility**
- Chạy toàn bộ W0 unit tests, registry validator và W1 suite.
- Xác minh workflow không thay đổi kết quả W0.
- Chỉ sau khi pass mới đề xuất bổ sung W1 vào CI theo hướng additive.

**Gate 4 — Domain/source approval**
- Domain reviewer duyệt eligibility, endpoint completeness, attribution, vocabulary/dictionary và denominator policy.
- Source owner xác minh V2.2 và provenance.
- Chuyên gia measurement/statistics duyệt estimand và phương pháp censoring-aware nếu có. Validator không tự chọn phương pháp này.

## 7. Các quyết định chưa được tự ý chốt

- Chưa quyết định complete-case denominator có phù hợp cho mọi estimand hay không.
- Chưa chọn censoring-aware estimator, giả định, weighting hay imputation.
- Chưa duyệt production event vocabulary/measurement dictionary.
- Chưa xác minh workbook V2.2.
- Chưa duyệt DOC-061/062 thành measurement contracts chính thức.
- Chưa tạo measure ID, threshold, 0–99 score, weight, OVR/G10 hoặc runtime binding.

## 8. Tiêu chí hoàn thành DOC-066

DOC-066 hoàn thành vai trò kế hoạch khi:
- ranh giới W0/W1 rõ ràng;
- tách JSON Schema khỏi semantic validation;
- dependency strategy được quyết định trước khi viết validator;
- ma trận test bao phủ các bất biến DOC-063 v0.4.0 và DEC-027;
- có các gate độc lập cho kỹ thuật, tương thích và domain approval.

**Kết luận:** Đây là kế hoạch triển khai, không phải bằng chứng validator đã tồn tại hoặc chạy thành công. Bước tiếp theo là hoàn tất Gate 0 và quyết định dependency policy; chỉ sau đó mới tạo schema/mã W1.


## 9. Kết quả thực thi sau DOC-066 — DOC-067

- Đã triển khai W1 package độc lập, JSON Schema Draft 2020-12, semantic validator, CLI và W1 unit tests; xem DOC-067.
- GitHub Actions run 51004438026 hoàn tất SUCCESS, gồm W0 unit tests, registry validator, W1 schema/semantic tests và CLI trên ba fixture PHY_03 synthetic.
- W0 module/test không bị sửa; dependency JSON Schema được cô lập ở W1.
- Workflow đã bổ sung trigger khi schema, dependency, W1 package hoặc fixture W1 thay đổi.
- Kết quả chỉ chứng minh kiểm tra cấu trúc/logic dữ liệu trong phạm vi hiện tại; không phải domain approval, empirical validation hoặc production readiness.
- DOC-063 vẫn là candidate; schema implementation cần review đầy đủ với DOC-063 và mở rộng test coverage trước khi dùng cho các fixture/attribute khác.
- Các gate chưa hoàn thành: domain/measurement approval; production vocabulary/dictionary; estimand/censoring policy; xác minh V2.2; DB integration/migration; không mở OVR/G10/runtime.

**Kết luận cập nhật:** DOC-066 đã chuyển từ implementation plan sang implementation candidate có CI pass trong phạm vi PHY_03 synthetic slice. DOC-067 là hồ sơ kết quả kỹ thuật; mọi giới hạn và non-decisions tại DOC-063/064/065 vẫn có hiệu lực.
