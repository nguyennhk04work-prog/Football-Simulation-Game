# DOC-017 — AUD-002 Coverage Audit: 88 thuộc tính

- **Mã tài liệu:** DOC-017
- **Phiên bản:** 1.0.0
- **Ngày:** 2026-12-22
- **Trạng thái:** ĐÃ KIỂM TRA CẤU TRÚC; CHỜ MỞ RỘNG CONTRACT VÀ REVIEW NGHIỆP VỤ
- **Phạm vi:** Đối chiếu workbook AUD-002 V2.1 với validator Python hiện có trên nhánh main.
- **Nguyên tắc:** Kiểm tra cấu trúc/coverage không phải kiểm chứng khoa học, kiểm định dữ liệu cầu thủ, hay nghiệm thu DB.

## 1. Kết quả kiểm tra cấu trúc

| Kiểm tra | Kết quả |
|---|---:|
| Thuộc tính trong từ điển nguồn (sheet 04) | 88 |
| Dòng đo lường (sheet 27) | 88 |
| Dòng logical mapping (sheet 36) | 88 |
| Dòng trace subsystem (sheet 37) | 88 |
| ID thiếu / ID thừa ở mỗi bảng | 0 / 0 |
| ID trùng ở mỗi bảng | 0 |
| Sai khác tên thuộc tính giữa từ điển, measurement, mapping và trace | 0 |
| Ô trống trong các trường của 3 bảng measurement/mapping/trace | 0 |

**Kết luận cấu trúc:** 88/88 ID có mặt nhất quán trong ba bảng measurement, logical mapping và subsystem trace. Các ô không trống không đồng nghĩa nội dung đã đủ căn cứ hoặc được xác minh.

## 2. Coverage của validator hiện tại

Validator `tools/measurement_contract/validator.py` hiện chỉ chấp nhận sáu attribute ID:
- `ATTR_TECH_01`
- `ATTR_PHY_01`
- `ATTR_MENTAL_03`
- `ATTR_GK_02`
- `ATTR_COND_03`
- `ATTR_COND_04`

Do đó:
- Có validator logic cho 6/88 thuộc tính (6,82%).
- 82/88 thuộc tính còn lại chưa được validator nhận diện; hiện sẽ nhận `UNKNOWN_ATTRIBUTE`.
- Code khai báo 20 measure ID và rule unit/direction cho các measure pilot; workbook chưa cung cấp một registry machine-readable chuẩn hóa đầy đủ 88 thuộc tính → measure ID → component → unit → protocol → validation rule.
- 20/20 unit tests PASS chỉ là kết quả fixture cho phần pilot, không phải 88/88 coverage.

## 3. Phân biệt các tầng hoàn thành

| Tầng | Trạng thái |
|---|---|
| Từ điển 88 thuộc tính | Có |
| Measurement proposal 88 thuộc tính | Có |
| Logical storage mapping 88 thuộc tính | Có |
| Subsystem trace đề xuất 88 thuộc tính | Có |
| Machine-readable measurement registry 88 thuộc tính | Chưa có |
| Validator rule coverage 88 thuộc tính | Chưa có; pilot 6 thuộc tính |
| Dataset/ground truth và hiệu chuẩn thực nghiệm | Chưa có; workbook ghi 0/88 |
| DB DDL / DB integration / migration production | Chưa triển khai |

## 4. Phát hiện và rủi ro

1. **Coverage gap rõ ràng:** báo cáo “88/88 mapping” không được diễn giải thành “88/88 validator coverage”.
2. **Thiếu registry chuẩn hóa:** chuỗi mô tả phép đo trong workbook chưa đủ làm hợp đồng máy đọc ổn định. Cần tách measure thành ID, component, unit, numerator/denominator, protocol, status, direction, provenance, uncertainty và version.
3. **Không áp một bộ rule cho mọi loại thuộc tính:** cần phân loại scalar, rate, vector/compound, categorical, event-derived, temporal/state, risk và goalkeeper/perception để tránh ép sai kiểu dữ liệu.
4. **Không tự đặt điểm neo 0–99:** workbook đang ghi chưa có cohort tham chiếu/anchor; giữ nguyên khóa OVR/gameplay.
5. **Không tự bật runtime binding:** trace 88 dòng đều ở trạng thái đề xuất, không cấp quyền consumer runtime.

## 5. Kế hoạch xử lý đề xuất

- **AUD-002-A:** tạo registry machine-readable cho 88 thuộc tính, giữ nguyên attribute ID; phân rã phép đo thành các measure component có ID ổn định.
- **AUD-002-B:** phân loại từng component và gán schema/rule phù hợp; ghi rõ unsupported/TBD thay vì đoán.
- **AUD-002-C:** mở rộng validator theo registry, có positive/negative tests cho từng loại component; giữ nguyên 6 pilot contract hiện tại làm regression tests.
- **AUD-002-D:** chạy coverage report tự động trong CI; đặt điều kiện không cho merge khi registry thiếu ID, duplicate, unit/direction mismatch hoặc test coverage chưa đạt.
- **AUD-002-E:** chỉ sau review registry mới chuyển sang physical schema, DDL và DB integration.

## 6. Giới hạn và quyết định cần bảo toàn

Audit này không sửa định nghĩa 88 thuộc tính, không thay đổi Q-001/Q-002 hay quyết định đã duyệt, không mở OVR/G10, không cấp runtime binding và không khẳng định scientific validity. Bước kế tiếp là chuẩn hóa registry, chưa phải viết DB migration.

## 7. Tệp và nguồn đã đối chiếu

- Workbook Project: `Bo_danh_muc_nen_tang_game_bong_da_v2_1_AUD002_anh_xa_88_thuoc_tinh.xlsx`, sheets 04, 27, 36, 37.
- GitHub: `tools/measurement_contract/validator.py`
- GitHub: `tools/measurement_contract/test_validator.py`
- GitHub Actions: `.github/workflows/measurement-contract-tests.yml`
