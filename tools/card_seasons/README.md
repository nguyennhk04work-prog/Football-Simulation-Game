# DOC-009 — Danh mục tài liệu chuẩn của dự án

- **Mã tài liệu:** DOC-009
- **Phiên bản:** 1.5.46
- **Trạng thái:** ĐÃ XÁC MINH
- **Ngày cập nhật:** 2026-12-24
- **Định nghĩa:** Danh mục tra cứu tài liệu chính thức trong kho dự án.
- **Phạm vi:** Tài liệu quản lý, thiết kế, kỹ thuật và quyết định.

## 1. Tài liệu quản lý

| Mã | Tệp | Tên | Phiên bản | Trạng thái |
|---|---|---|---|---|
| QLDA-001 | QUY_CHE_QUAN_LY_DU_AN.md | Quy chế quản lý dự án | 1.1.0 | ĐÃ DUYỆT |
| QLDA-002 | SO_DANG_KY_QUYET_DINH.md | Sổ đăng ký quyết định | 1.0.2 | ĐÃ DUYỆT |
| QLDA-003 | QUY_CHUAN_MA_VA_PHAN_LOAI.md | Quy chuẩn mã, trạng thái và phiên bản | 1.0.0 | ĐÃ DUYỆT |
| QLDA-004 | BAO_CAO_TRANG_THAI_DU_AN.md | Báo cáo trạng thái dự án | 1.3.7 | ĐÃ XÁC MINH |
| QLDA-005 | NHAT_KY_THAY_DOI.md | Nhật ký thay đổi dự án | 1.8.29 | ĐANG THEO DÕI |

## 2. Tài liệu dự án

| Mã | Tệp | Tên | Phiên bản | Trạng thái |
|---|---|---|---|---|
| DOC-001 | PROJECT_CHARTER.md | Điều lệ dự án | 1.0.1 | ĐỀ XUẤT |
| DOC-002 | GAMEPLAY_SYSTEMS.md | Các hệ thống lối chơi | 1.0.2 | ĐỀ XUẤT |
| DOC-003 | TECHNICAL_ARCHITECTURE.md | Kiến trúc kỹ thuật | 1.0.3 | NGUYÊN TẮC ĐÃ DUYỆT; PROTOTYPE CHỜ KIỂM CHỨNG |
| DOC-004 | DATA_MODEL.md | Mô hình dữ liệu | 1.0.5 | BASELINE KHÁI NIỆM ĐÃ DUYỆT; PLAYER DNA CONSTRAINTS ĐỀ XUẤT; SCHEMA VẬT LÝ CHỜ THIẾT KẾ |
| DOC-005 | ROADMAP.md | Lộ trình phát triển | 1.1.6 | ĐỀ XUẤT — C++ BALL/PLAYER CCD + RESPONSE CI PASS; GAMEPLAY VALIDATION OPEN |
| DOC-006 | ENGINE_COMPARISON.md | So sánh công cụ phát triển game | 1.0.1 | ĐỀ XUẤT |
| DOC-007 | PROTOTYPE_PLAN.md | Kế hoạch bản thử nghiệm kỹ thuật | 1.0.1 | ĐỀ XUẤT |
| DOC-008 | DEVELOPMENT_SETUP.md | Thiết lập môi trường phát triển | 1.0.1 | ĐỀ XUẤT |
| DOC-009 | DANH_MUC_TAI_LIEU.md | Danh mục tài liệu chuẩn của dự án | 1.2.7 | ĐÃ XÁC MINH |
| DOC-010 | BAO_CAO_RA_SOAT_HOP_NHAT.md | Báo cáo rà soát và hợp nhất | 1.1.1 | ĐÃ XÁC MINH |
| DOC-011 | PSCIS_PLAYER_DNA.md | Đặc tả PSCIS và Player DNA | 1.0.1 | KHUNG ĐÃ DUYỆT; CHI TIẾT CHỜ ĐẶC TẢ |
| DOC-012 | AI_NHAN_THUC_CAU_THU.md | Bộ máy AI nhận thức và quyết định cầu thủ | 1.0.1 | NGUYÊN TẮC ĐÃ DUYỆT; THUẬT TOÁN CHỜ PROTOTYPE |
| DOC-013 | KINH_TE_BOX_DRAW.md | Kinh tế cày chay và Box Draw | 1.0.1 | NGUYÊN TẮC ĐÃ DUYỆT; CÂN BẰNG CHỜ MÔ PHỎNG |
| DOC-014 | BAO_CAO_RA_SOAT_WORKBOOK_NEN_TANG_V1.md | Báo cáo rà soát workbook nền tảng dữ liệu V1 | 1.0.0 | ĐÃ XÁC MINH KẾT QUẢ RÀ SOÁT |
| DOC-015 | DE_XUAT_BAN_DO_THUC_THE_DINH_DANH_V0_1.md | Bản đồ thực thể và định danh V0.1 | 0.1.7 | ĐÃ DUYỆT BASELINE KHÁI NIỆM (Q-001 đến Q-007) |
| DOC-016 | AUD_002_RA_SOAT_TU_DIEN_THUOC_TINH_PLAYER_DNA.md | AUD-002 — Rà soát và chuẩn hóa từ điển thuộc tính Player DNA | 1.14.0 | 88/88 BẢN NHÁP; VALIDATOR CI 20/20 PASS; CHỜ COVERAGE REVIEW VÀ KIỂM CHỨNG THỰC NGHIỆM/DB |

## 3. Quyết định kiến trúc

| Mã | Tệp | Nội dung | Trạng thái |
|---|---|---|---|
| ADR-0001 | decisions/ADR-0001-game-engine.md | Lựa chọn công cụ phát triển game | ĐỀ XUẤT; chưa khóa công cụ |

## 4. Nguyên tắc tra cứu

- Sổ QLDA-002 là nguồn quyết định duy nhất có thẩm quyền; tài liệu chuyên môn không tự nâng trạng thái đề xuất thành đã duyệt.
- Phiên bản trong bảng phải được cập nhật cùng tệp tương ứng.
- Tài liệu mới phải được cấp mã trước khi trở thành tài liệu chuẩn.
- Tài liệu bị thay thế vẫn phải giữ lịch sử và liên kết tới tài liệu thay thế.
- Tên tệp có thể giữ thuật ngữ tiếng Anh để tương thích lịch sử/kỹ thuật; nội dung mới ưu tiên tiếng Việt.
- DOC-014 xác nhận kết quả rà soát workbook; các kiến nghị trong báo cáo chưa phải quyết định thiết kế đã duyệt.
- DOC-015 v0.1.7 là baseline khái niệm AUD-001 đã được duyệt; không đồng nghĩa schema vật lý/migration/import đã nghiệm thu.


- DOC-016 v1.4.0 bổ sung ánh xạ logic 88 thuộc tính và truy vết subsystem (workbook V2.1); chưa phải schema vật lý hoặc xác nhận thực nghiệm. File workbook V2.1 chưa commit nhị phân lên GitHub.


- DOC-016 v1.5.0 ghi nhận review workbook V2.1: phát hiện blocker taxonomy DEC-019, phân lớp data class, nguồn chuẩn definition registry, composite/foot-specific và measurement contract. Đây là kết quả review/kiến nghị, chưa thay đổi quyết định hoặc bật runtime binding.


- DOC-016 v1.6.0 bổ sung bản ánh xạ taxonomy đề xuất theo DEC-019: 86 thuộc tính nằm trong 9 nhóm và 2 bản ghi đề xuất tách lớp ngoài taxonomy DNA. Đây là kiến nghị chưa duyệt; không sửa taxonomy chính thức hoặc workbook nguồn.


- DOC-016 v1.7.0 bổ sung review Measurement Contract cho 88 thuộc tính: xác định khoảng trống raw measure/unit/direction, denominator/opportunity, protocol version, reliability/uncertainty, provenance, status enum và data-class gates. Đây là kết quả rà soát và đề xuất; chưa sửa workbook nguồn, chưa chốt schema vật lý, chưa bật OVR/G10/runtime binding.


- DOC-016 v1.8.0 bổ sung sáu Measurement Contract mẫu cho Kiểm soát bóng, Tăng tốc, Ra quyết định, Bay người, Nguy cơ chấn thương và Độ sắc bén thi đấu; gồm raw measures, direction, denominator/temporal semantics, protocol controls và acceptance gates. Các contract là bản nháp, chưa được kiểm chứng thực nghiệm; workbook nguồn chưa sửa, OVR/G10/runtime vẫn khóa.


- Bộ mã kiểm tra AUD-002 tại `tools/measurement_contract/`: validator Python standard-library, 18 unit tests dự thảo và README. Chưa xác nhận chạy test thành công; không thay thế CI/DB integration.


- GitHub Actions workflow `.github/workflows/measurement-contract-tests.yml` đã được tạo, trạng thái active; chưa có workflow run nên chưa xác nhận unit tests PASS.


- CI AUD-002: run #1 thất bại ở setup-python do `cache: false` không được hỗ trợ; đã bỏ cấu hình này. Run #2 đang QUEUED khi cập nhật catalog; chưa xác nhận unit tests PASS.


- CI AUD-002 run #2 `50977243872`: compileall SUCCESS, unittest 18/18 PASS trên CPython 3.12.16; run #1 chỉ lỗi setup-python trước test và đã được sửa.


- Validator AUD-002 đã được siết thêm raw-direction mapping theo measure và kiểm tra expected protocol version; bổ sung 2 test. GitHub Actions run #4 `50977414131` đã completed/success: compileall SUCCESS, unittest 20/20 PASS trên CPython 3.12.16. Đây là xác nhận unit-test fixtures, không phải scientific validation/DB integration; bước tiếp theo là Coverage Review cho 88 thuộc tính.


- AUD-002 V2.2 bổ sung hiệu chỉnh ma trận đo cho ATTR_PHY_02 và ATTR_ATTACK_04 theo phê duyệt của project owner; workbook V2.1 được giữ nguyên. DOC-056 ghi nhận phạm vi, bất biến và kiểm tra cấu trúc. Chưa có empirical validation, DB integration hoặc runtime binding.\n\n## 5. Tài liệu AUD-002 bổ sung — review ranh giới thuộc tính

Các tài liệu DOC-017 đến DOC-043 là hồ sơ phân tích/kiểm thử bổ sung cho AUD-002. Chúng không tự thay đổi định nghĩa nguồn, taxonomy, trạng thái phê duyệt, OVR hoặc runtime binding.

| Mã | Tệp | Nội dung | Trạng thái |
|---|---|---|---|
| DOC-043 | DOC-043_AUD002_DEFENSIVE_ANTICIPATION_PERCEPTION_ACTION_BOUNDARIES.md | OVL-008 — ranh giới nhận thức phòng ngự, nhận thức, không gian, phán đoán và hành động phòng ngự | ĐỀ XUẤT — CHỜ DOMAIN REVIEW |\n| DOC-044 | DOC-044_AUD002_TACKLING_AND_BALL_WINNING_BOUNDARIES.md | OVL-009 — ranh giới kỹ thuật xoạc bóng, tắc bóng đứng và thời điểm tranh chấp | ĐỀ XUẤT — CHỜ DOMAIN REVIEW |\n| DOC-045 | DOC-045_AUD002_GOALKEEPER_HIGH_BALL_CONTROL_BOUNDARIES.md | OVL-010 — ranh giới bắt bóng, kiểm soát bóng bổng, đấm bóng và quyết định băng ra | ĐỀ XUẤT — CHỜ DOMAIN REVIEW |
| DOC-046 | DOC-046_AUD002_GOALKEEPER_REACTION_DIVE_ANTICIPATION_1V1_BOUNDARIES.md | OVL-011 — ranh giới phản xạ sau tín hiệu, bay người, phán đoán trước cú sút và xử lý 1v1 | ĐỀ XUẤT — CHỜ DOMAIN REVIEW |
| DOC-047 | DOC-047_AUD002_COGNITIVE_CONSTRUCT_BOUNDARIES.md | OVL-012 — ranh giới bảy cấu trúc nhận thức: nhận thức, không gian, phán đoán, rủi ro, quyết định, tư duy chiến thuật và thích nghi | ĐỀ XUẤT — CHỜ DOMAIN REVIEW |
| DOC-048 | DOC-048_AUD002_ATTACKING_SPACE_MOVEMENT_BOUNDARIES.md | OVL-013 — ranh giới chọn vị trí, di chuyển không bóng, di chuyển vòng cấm, thời điểm chạy và khai thác khoảng trống | ĐỀ XUẤT — CHỜ DOMAIN REVIEW |
| DOC-049 | DOC-049_AUD002_OVL014_CROSS_CLUSTER_FINAL_AUDIT.md | OVL-014 — rà soát nhất quán toàn bộ 88 thuộc tính, phân lớp, đo lường, lưu trữ, OVR và runtime gate | ĐỀ XUẤT — CHỜ DOMAIN ACCEPTANCE |
| DOC-050 | DOC-050_AUD002_DOMAIN_ACCEPTANCE_DECISION_PACK.md | Gói quyết định duyệt domain sau 14 cụm OVL; đề xuất D-01..D-06 và các cổng bằng chứng | CHỜ PROJECT OWNER REVIEW |
| DOC-051 | DOC-051_AUD002_VALIDATOR_COVERAGE_PRIORITIZATION.md | Kiểm kê 88 thuộc tính, phân bổ validator W0–W3 và tiêu chí hoàn thành từng hợp đồng đo | KẾ HOẠCH TRIỂN KHAI — ĐANG THỰC HIỆN |
| DOC-052 | DOC-052_AUD002_W1_TECHNICAL_BALL_MEASUREMENT_CONTRACTS.md | W1-A — hợp đồng đo ứng viên cho 8 thuộc tính kỹ thuật và 3 thuộc tính tương tác bóng | ĐỀ XUẤT — CHỜ REVIEW MEASUREMENT CONTRACT |
| DOC-053 | DOC-053_AUD002_W1_PHYSICAL_ATTACK_DEFENCE_GK_CONTRACTS.md | W1-B — hợp đồng đo ứng viên cho thể chất, hành vi tấn công, phòng ngự và thủ môn | ĐỀ XUẤT — CHỜ REVIEW MEASUREMENT CONTRACT |
| DOC-054 | DOC-054_AUD002_W1_MEASUREMENT_CONSISTENCY_AUDIT.md | Đối chiếu 21 hợp đồng đo W1 với ma trận đo nguồn; phát hiện 16 dòng generic/underspecified và 2 mismatch PHY_02/ATTACK_04 | AUDIT — CORRECTIONS PROPOSED, NOT APPROVED |
| DOC-055 | DOC-055_AUD002_PHY02_ATTACK04_SOURCE_CORRECTION_PROPOSAL.md | Hiệu chỉnh hai mismatch trong ma trận đo PHY_02 và ATTACK_04 | ĐÃ DUYỆT VÀ ÁP DỤNG TRONG WORKBOOK V2.2 |\n| DOC-056 | DOC-056_AUD002_V2_2_SOURCE_MEASUREMENT_CORRECTIONS_APPLIED.md | Hồ sơ áp dụng và kiểm tra hai hiệu chỉnh đo lường PHY_02/ATTACK_04 trong AUD-002 V2.2 | APPLIED — STRUCTURAL CHECKS PASSED; CHƯA VALIDATE THỰC NGHIỆM |\n| DOC-057 | DOC-057_AUD002_W1_MEASUREMENT_GAP_RESOLUTION.md | Operational protocol ứng viên xử lý 14 khoảng trống đo lường W1 còn lại sau DOC-056 | CANDIDATE — CHỜ DOMAIN/MEASUREMENT REVIEW |
| DOC-058 | DOC-058_AUD002_W1_CROSS_CONTRACT_CONSISTENCY_REVIEW.md | Rà soát nhất quán 14 hợp đồng W1 với định nghĩa nguồn; phát hiện overlap TECH_02/BALL_01 và các gap vận hành | AUDIT — CORRECTIONS REQUIRED |
| DOC-059 | DOC-059_AUD002_TECH02_BALL01_OWNER_DECISION_PACK.md | Gói quyết định về overlap TECH_02/BALL_01; Option C đã được project owner duyệt theo DEC-027 | ĐÃ DUYỆT — QUYẾT ĐỊNH TẠM THỜI |

| DOC-060 | DOC-060_AUD002_W1_CANDIDATE_PROTOCOL_REFINEMENT_PLAN.md | Checklist chỉnh lý protocol W1 theo DOC-058; giữ nguyên source baseline và các cổng kiểm chứng | ĐỀ XUẤT — CHƯA PHÊ DUYỆT MEASUREMENT CONTRACTS |
| DOC-061 | DOC-061_AUD002_W1_CONSOLIDATED_CANDIDATE_PROTOCOLS.md | Hợp nhất 14 protocol W1 sau DOC-058/060 và DEC-027; thay DOC-057 ở phần candidate wording | CANDIDATE — CHỜ DOMAIN/MEASUREMENT APPROVAL |
| DOC-062 | DOC-062_AUD002_W1_TEST_FIXTURE_SPECIFICATION.md | Đặc tả fixture kiểm thử cấu trúc cho 14 thuộc tính W1, gồm expected classification và xử lý missingness/denominator; v0.2.0 bổ sung BALL_03 | TEST DESIGN — CHƯA PHẢI VALIDATOR/SCIENTIFIC TEST |
| DOC-063 | DOC-063_AUD002_W1_FIXTURE_DATA_SCHEMA.md | Schema fixture W1 v0.4.0: tách expected execution/assessment, cohort denominator và endpoint assessability; bổ sung endpoint-level partial/censoring semantics; chưa phải production schema/validator | SCHEMA DESIGN v0.4.0 — CHỜ REVIEW |

| DOC-064 | DOC-064_AUD002_W1_FIXTURE_SCHEMA_MAPPING_AUDIT.md | Đối chiếu 67 kịch bản thuộc 14 attribute IDs với schema DOC-063; ghi nhận thiếu dữ liệu cấu trúc và extension theo thuộc tính; không phải bộ JSON/test chạy được | MAPPING AUDIT — CHỜ REVIEW |
| DOC-065 | DOC-065_AUD002_W1_PHY03_SYNTHETIC_FIXTURE_SLICE_REVIEW.md | Rà soát thủ công 3 fixture JSON tổng hợp PHY_03 PREPLANNED theo schema v0.4.0; 3/3 parse và qua kiểm tra cấu trúc + scoped denominator consistency; không phải W1 validator/CI hoặc domain approval | MANUAL STRUCTURAL REVIEW — CHƯA PHÊ DUYỆT ĐO LƯỜNG |

| DOC-066 | DOC-066_AUD002_W1_JSON_SCHEMA_VALIDATOR_IMPLEMENTATION_PLAN.md | Kế hoạch triển khai JSON Schema và validator W1 theo DOC-063 v0.4.0; kiến trúc additive tách schema/semantic checks, bảo toàn W0 và đặt cổng dependency/domain approval | IMPLEMENTATION PLAN — CHỜ REVIEW; CHƯA CÓ W1 VALIDATOR |


| DOC-067 | DOC-067_AUD002_W1_VALIDATOR_IMPLEMENTATION_AND_CI_RESULT.md | Hồ sơ triển khai JSON Schema Draft 2020-12, W1 semantic validator/CLI/tests và kết quả GitHub Actions run 51004438026; phạm vi ba fixture PHY_03 synthetic, không phải domain/empirical/production approval | IMPLEMENTATION CANDIDATE — TECHNICAL CI PASS; CHỜ DOMAIN/PRODUCTION REVIEW |

| DOC-068 | DOC-068_AUD002_W1_IMPLEMENTATION_GAP_AUDIT.md | Audit 10 điểm chênh giữa DOC-063 v0.4.0 và W1 validator; ghi nhận UTC/chronology guards cùng CI pass, liệt kê các gate còn thiếu | ENGINEERING GAP AUDIT — CI PASS; CHỜ DOMAIN/MEASUREMENT REVIEW |


| DOC-069 | DOC-069_AUD002_W1_COGNITION_VISIBILITY_AND_SHARED_FIRST_TOUCH_CONTRACT_AUDIT.md | Audit khả năng thực thi hai bất biến actor-visible cognition và DEC-027 shared first-touch; xác định các field/enum/extension shape còn thiếu trước khi viết validator chuyên biệt | ENGINEERING CONTRACT AUDIT — IMPLEMENTATION MAPPING REQUIRED |

| DOC-070 | DOC-070_AUD002_W1_TYPED_EXTENSION_CONTRACT_PROPOSAL.md | Đề xuất hợp đồng extension có kiểu cho actor visibility/cognition và shared first-touch DEC-027; field/state đều là candidate, cần domain review trước khi triển khai schema/validator | ENGINEERING CONTRACT PROPOSAL — DOMAIN REVIEW REQUIRED |

| DOC-071 | DOC-071_AUD002_W1_TYPED_EXTENSION_TRACEABILITY_REVIEW.md | Đối chiếu field DOC-070 với DOC-061/062/063; xác nhận 67 scenario rows/13 fixture groups/14 attribute IDs, mapping cognition và DEC-027, ghi rõ field gaps và phạm vi chưa bao phủ | ENGINEERING TRACEABILITY REVIEW — CONTRACT NOT FROZEN |

| DOC-072 | DOC-072_AUD002_W1_TYPED_EXTENSION_DECISION_REGISTER.md | Bảng quyết định field-level cho cognition ATTACK_05/DEF_01 và shared first-touch DEC-027; phân biệt structural rules, representation recommendations, domain decisions và architecture decisions | ENGINEERING DECISION REGISTER — DOMAIN SEMANTICS OPEN |

| DOC-073 | DOC-073_AUD002_W1_SCHEMA_V0_5_0_TYPED_EXTENSION_DRAFT.md | Mô tả schema JSON v0.5.0 draft cho cognition ATTACK_05/DEF_01 và shared first-touch; v0.1.8; có meta-schema, structural tests và draft-only semantic reference/chronology + first-touch identity/denominator/reachability/dedup-assertion + namespaced source-event idempotency guards, chưa nối production CLI | ADDITIVE DRAFT — STRUCTURAL + SEMANTIC TESTS IN CI; NOT DOMAIN APPROVED |


| DOC-074 | DOC-074_AUD002_W1_SCENARIO_COVERAGE_MATRIX_AND_GAP_AUDIT.md | Ma trận coverage 67 scenario rows/13 fixture groups/14 attribute IDs; companion CSV tại data/measurement_contract/w1/coverage_matrix.csv; CC-05 CI #128 và coverage 10/67 executable; CC-01..CC-05 fully fixture-covered | 0.2.2 | ENGINEERING COVERAGE AUDIT — CHƯA DOMAIN/MEASUREMENT APPROVED |

| DOC-075 | DOC-075_CPP_SIMULATION_CORE_M0.md | Mô tả C++ simulation core độc lập engine: tích phân 2D, heading/turn-rate, braking/deceleration có giới hạn; CMake/CTest #1–#3 SUCCESS | 0.3.0 | ENGINE-INDEPENDENT PROTOTYPE BASELINE — CHỜ TÍCH HỢP UNREAL |

| DOC-076 | DOC-076_BALL_MOTION_KERNEL_M0.md | Prototype C++ mô phỏng bóng 3D: free-flight, gravity, va chạm mặt sân, restitution, ma sát lăn và contact-event output; CMake/CTest #5–#7 SUCCESS | 0.4.0 | ENGINE-INDEPENDENT PROTOTYPE BASELINE — CÓ CONTACT GEOMETRY VÀ GENERIC IMPULSE API; CHỜ VALIDATION |

| DOC-077 | DOC-077_PORTABLE_COLLISION_QUERY_PRIMITIVES.md | Primitive collision query engine-independent: mutual category/mask filtering, sphere/sphere và sphere/capsule contact geometry; chỉ query, chưa response/CCD/world manager | 0.1.0 | IMPLEMENTED CANDIDATE — CI VALIDATION PENDING |

| DOC-078 | DOC-078_SWEPT_SPHERE_CCD.md | Continuous collision query swept sphere vs stationary sphere/capsule: earliest TOI, contact normal/point, initial overlap, tangency; CCD query only, chưa resolve/world integration | 0.1.0 | ENGINEERING SLICE — CI #17/#21 SUCCESS; WORLD INTEGRATION PENDING |

| DOC-079 | DOC-079_COLLISION_RESPONSE_AND_POSITIONAL_CORRECTION.md | Single-contact normal impulse theo inverse mass/restitution và positional correction có slop; không friction/angular/multi-contact solver | 0.1.0 | ENGINEERING SLICE — CI #27 SUCCESS; GAMEPLAY VALIDATION PENDING |

| DOC-080 | DOC-080_COULOMB_FRICTION_IMPULSE.md | Single-contact tangential friction impulse theo Coulomb clamp; không static/dynamic split, spin hoặc multi-contact solver | 0.1.0 | ENGINEERING SLICE — CI #34 SUCCESS; MATERIAL CALIBRATION PENDING |
| DOC-081 | DOC-081_BALL_PLAYER_CAPSULE_CONTACT_RESPONSE.md | Orchestration bóng-sphere với cầu thủ-capsule: contact query, normal impulse, friction impulse và positional correction | 0.1.0 | ENGINEERING SLICE — CI #39 SUCCESS; GAMEPLAY VALIDATION OPEN |

| DOC-082 | DOC-082_KICK_PASS_TRAP_ACTION_PRIMITIVES.md | Kick/pass impulse chung và trap theo vận tốc tương đối; tham số do caller cung cấp | 0.1.0 | ENGINEERING SLICE — CI #43 SUCCESS; GAMEPLAY VALIDATION OPEN |

| DOC-083 | DOC-083_CONTACT_GATED_BALL_FOOT_ACTIONS.md | Gate kick/pass/trap bằng ball-sphere/capsule foot proxy contact; chỉ áp dụng action khi overlap hoặc exact touch | 0.1.0 | ENGINEERING SLICE — CI #51 SUCCESS; FOOT GEOMETRY/CALIBRATION OPEN |
| DOC-084 | DOC-084_SWEPT_BALL_FOOT_CONTACT_ACTIONS.md | CCD quét bóng sphere theo đường tuyến tính qua capsule chân; gate action tại time-of-impact sớm nhất | 0.1.0 | ENGINEERING SLICE — CI #52/#53 SUCCESS; MOVING FOOT/PHYSICS VALIDATION OPEN |
| DOC-085 | DOC-085_TRANSLATING_CAPSULE_CONTINUOUS_COLLISION_DETECTION.md | CCD sphere so với capsule tịnh tiến tuyến tính; chuyển động tương đối và contact point world-space tại TOI | 0.1.0 | ENGINEERING SLICE — CI #54/#55/#56 SUCCESS; ROTATION/CALIBRATION OPEN |
| DOC-086 | DOC-086_SWEPT_BALL_PLAYER_CONTACT_RESPONSE.md | Kết hợp swept sphere–capsule TOI với normal impulse và Coulomb friction; xử lý va chạm bóng/cầu thủ chuyển động tuyến tính | 0.1.0 | ENGINEERING SLICE — CI #57–#60 SUCCESS; MULTI-CONTACT/ROTATION/CALIBRATION OPEN |
| DOC-087 | DOC-087_WORLD_STEP_CONTACT_SCHEDULING_PROPOSAL.md | Ranh giới kiến trúc world-step coordinator: earliest TOI, sequencing, response, remainder integration và contact event ordering | 0.1.0 | ĐƯỢC NGƯỜI DÙNG DUYỆT — IMPLEMENTATION THEO DOC-088 |

| DOC-088 | DOC-088_WORLD_STEP_CONTACT_COORDINATOR_V1.md | Hợp đồng điều phối một bóng và N capsule cầu thủ: earliest TOI, response, remainder step, stable ID và iteration budget | 0.1.0 | IMPLEMENTED CANDIDATE — CI #73–#76 SUCCESS; GAMEPLAY VALIDATION OPEN |

| DOC-092 | DOC-092_ACCELERATED_SPHERE_TRANSLATING_CAPSULE_CCD_PROPOSAL.md | CCD bóng gia tốc không đổi vs capsule tịnh tiến; piecewise quartic root isolation, query + World-Step integration và giới hạn numerical/resting-contact | 0.1.0 | IMPLEMENTED CANDIDATE — CI #111/#114/#115/#117/#118 SUCCESS; NUMERICAL/RESTING-CONTACT VALIDATION OPEN |
| DOC-093 | DOC-093_ACCELERATED_CCD_NUMERICAL_CERTIFICATION_PROPOSAL.md | Đề xuất interval arithmetic outward-rounded, TOI bracket và trạng thái Hit/NoHit/Uncertain/InvalidInput cho accelerated CCD; chưa thay đổi runtime | 0.1.0 | PROPOSAL — CHỜ PROJECT OWNER DUYỆT |
| DOC-094 | DOC-094_QUY_TRINH_KHOI_DONG_PHIEN_MOI_VA_PROMPT_TIEP_QUAN.md | Quy trình khởi động phiên mới, xác minh điểm tiếp tục, rà soát có truy vết và câu lệnh tiếp quản | 1.0.0 | ĐỀ XUẤT QUY TRÌNH SỬ DỤNG |


## 5. Tiêu chuẩn artwork và hình ảnh Card Seasons

| Mã | Tệp | Nội dung | Trạng thái |
|---|---|---|---|
| DOC-095 | DOC-095_PLAYER_IMAGE_SELECTION_STANDARD.md | Thứ tự ưu tiên lựa chọn ảnh thật cầu thủ cho Card Seasons: đúng cầu thủ/khoảnh khắc; biểu tượng nhất; pose đẹp nhất; chất lượng thẩm mỹ tổng thể | ĐÃ ĐƯỢC PROJECT OWNER XÁC NHẬN — BASELINE TIÊU CHÍ LỰA CHỌN ẢNH |

| DOC-096 | DOC-096_CARD_DETAIL_AND_SEASON_COLLECTION_UI.md | Đặc tả Card Detail và Season Collection UI: collection grid, filter/sort, ownership states, player/manager detail, comparison, offline/accessibility và ranh giới PSCIS | UX/UI BASELINE — CHƯA PHẢI IMPLEMENTATION |

| DOC-097 | DOC-097_PRODUCTION_CARD_DESIGN_SYSTEM.md | Production Card Design System V1: card geometry, semantic design tokens, Player/Manager templates, series themes, artwork workflow, motion, accessibility và quality gates | PRODUCTION DESIGN BASELINE — TOKEN VALUES ĐỀ XUẤT, CHỜ VISUAL QA/ENGINE VALIDATION |

| DOC-098 | DOC-098_CARD_COMPONENT_ARCHITECTURE.md | Kiến trúc component Card Seasons: layer boundaries, Player/Manager composition, view-model contracts, ownership/asset states, query-command flow và testing strategy | IMPLEMENTATION ARCHITECTURE BASELINE — CHƯA PHẢI UNREAL IMPLEMENTATION |

| DOC-099 | DOC-099_ARTWORK_ASSET_METADATA_AND_VALIDATION_PIPELINE.md | Hợp đồng metadata artwork và pipeline kiểm tra ảnh: asset identity, source notes, focal point/crop, hai composition modes isolated_cutout/contextual_group, validation, renditions, asset states và import flow | PROTOTYPE IMPLEMENTATION CONTRACT — CHƯA CÓ PIPELINE RUNTIME |


- Card Seasons Artwork Pipeline foundation: JSON Schema tại `schemas/card_seasons/artwork_asset.schema.json`; validator Python standard-library tại `tools/card_seasons/validate_artwork_asset.py`; unit tests tại `tools/card_seasons/tests/`; hướng dẫn tại `tools/card_seasons/README.md`. Đây là implementation slice đầu tiên; chưa có CI workflow, image authenticity/perceptual duplicate, rendition generator hoặc Unreal import adapter.


- Card Seasons Artwork Validation CI được nâng cấp: cài dependency JSON Schema cố định, kiểm tra schema Draft 2020-12 và bổ sung test metadata hợp lệ/unknown-property rejection. Semantic/file validator vẫn độc lập; CI chưa xác nhận image decoding đầy đủ, duplicate detection, rendition generation hoặc Unreal import.


- Artwork validator mở rộng bằng Pillow để decode đầy đủ PNG/JPEG/WebP/TIFF, đối chiếu binary format và dimensions, kiểm tra integrity, alpha/transparency, ICC profile presence và SHA-256. Bổ sung test ảnh JPEG, corrupt, mislabelled, dimension mismatch và alpha. Đây chưa phải perceptual duplicate detection hoặc rendition generation.


- Thêm artwork duplicate scanner: SHA-256 exact duplicate grouping và 64-bit dHash perceptual candidate detection, báo cáo JSON, không tự xóa hoặc sửa ảnh. Có threshold và chế độ fail tùy chọn; perceptual match cần người duyệt.


- Artwork Discovery V1: công cụ tìm ảnh tự động qua Wikimedia Commons và Openverse (OAuth credentials tùy chọn), xếp hạng metadata heuristic, tải ứng viên vào inbox, kiểm tra HTTPS/host/MIME/size/full decode, SHA-256 và ghi metadata theo artwork schema. Mọi kết quả giữ status=candidate và review flags=false; không tự xác nhận đúng cầu thủ/khoảnh khắc.


- Artwork Discovery V1 được bổ sung vào pipeline: tìm ảnh ứng viên từ Wikimedia Commons và Openverse, xếp hạng metadata heuristic, tải ảnh vào inbox, giải mã và ghi metadata candidate. Schema mở rộng trường discovery; JPEG metadata được chuẩn hóa; host tải ảnh được allowlist và có thể mở rộng có kiểm soát. Không tự duyệt identity/khoảnh khắc.


- Discovery downloader được harden: từ chối host không nằm trong allowlist ngay trước request mạng (không chỉ kiểm tra sau redirect); bổ sung regression test bảo đảm host ngoài bị chặn trước khi tải.

| DOC-100 | DOC-100_ARTWORK_RENDITION_GENERATION_CONTRACT.md | Hợp đồng sinh thumbnail/card/hero không phá hủy master, crop theo focalPoint/cropRect, deterministic output và manifest checksum | IMPLEMENTED CANDIDATE — CI VALIDATION REQUIRED |

- Artwork Rendition Generator V1: `tools/card_seasons/generate_artwork_renditions.py`; sinh thumbnail/card/hero, giữ master nguyên vẹn, không upscale, crop theo focal point, manifest SHA-256. Tests tại `tools/card_seasons/tests/test_generate_artwork_renditions.py`.

| DOC-101 | DOC-101_BATCH_ARTWORK_DISCOVERY_AND_CATALOG.md | Batch discovery cho Player/Manager Card Targets, catalog PSCIS read-model và exact-match resolver; không substitute sai identity/variant | IMPLEMENTED CANDIDATE — CI VALIDATION REQUIRED |
| DOC-102 | DOC-102_SINGLE_SUBJECT_CUTOUT_ARTWORK_POLICY.md | Quy định bắt buộc artwork chỉ có một chủ thể và phải tách nền trong suốt; không dùng ảnh raw làm card | REQUIRED POLICY — APPROVED BY PROJECT OWNER |

- Artwork Library automation V1: batch discovery JSON cho Player/Manager, read-only asset catalog, exact subject/profile/variant resolver, chỉ resolve asset approved/imported có file thực; candidate không tự được dùng. Chưa nối PSCIS database hoặc Unreal runtime.


- Artwork Rendition Generator V1: CI run #28 PASS, 25/25 tests. Batch Discovery + Artwork Catalog V1: CI run #35 PASS, 31/31 tests. Batch discovery import regression fixed; catalog exact-match resolver verified to reject candidates, missing files and unrelated subject mappings.


- DOC-095 bổ sung quy tắc bắt buộc: artwork thành phẩm chỉ giữ đúng một cầu thủ/HLV, xóa hoàn toàn người khác và xóa nền thành cutout alpha; ảnh không thể tách sạch phải loại.
- DOC-102 v1.2.0 phân biệt isolated_cutout và contextual_group: artwork nhóm biểu tượng (tham chiếu FC Barcelona MSN Big Time của eFootball) được phép giữ đồng đội/người khác và bối cảnh khi crop tập trung rõ vào cầu thủ mục tiêu; không bắt buộc tách từng người.
- DOC-095 cập nhật tiêu chí ảnh nhóm: chủ thể thẻ phải nổi bật, người khác chỉ hỗ trợ khoảnh khắc/câu chuyện; QA bố cục và tính chân thực trước khi duyệt.
- Artwork metadata validator hỗ trợ composition.mode isolated_cutout/contextual_group; contextual_group cần xác nhận thủ công về độ nổi bật của chủ thể và mức độ liên quan của người hỗ trợ trước khi approved/imported. Tests bổ sung cho các gate này.


## Artwork processing V1.1 — offline deterministic derivatives

`process_artwork.py` provides two explicit modes:

- `contextual_group`: crop a source photograph using normalized X/Y/width/height. All people and the photographic context inside the crop are preserved; no background removal is attempted.
- `isolated_cutout`: requires an operator-supplied, human-reviewed grayscale mask matching the master dimensions. The script applies that mask as alpha and exports PNG. It does not infer which person is the intended player.

Examples:

```bash
python tools/card_seasons/process_artwork.py --asset-root ./assets contextual_group --source masters/msn.jpg --output derivatives/msn.png --crop 0.12 0.04 0.76 0.90
python tools/card_seasons/process_artwork.py --asset-root ./assets isolated_cutout --source masters/player.jpg --mask masks/player-reviewed.png --output derivatives/player-cutout.png
```

The processor preserves the source master, prevents paths escaping the asset root, validates mask dimensions, emits SHA-256 values and marks every output as requiring human review. It never claims player identity verification or reconstructs occluded anatomy. A future local segmentation model may propose a mask, but model output must remain a proposal until reviewed; no cloud image upload is used by this processor.

For an asset to reach `approved_for_prototype` or `imported` in `isolated_cutout` mode, the metadata validator now requires one target, zero remaining non-target people, background removal, true transparent alpha, QA approval, tool/mask provenance, and matching master/derivative checksums. Contextual groups retain their separate visual-dominance/relevance review gates.


## Optional local segmentation mask proposal

Install `requirements-artwork-ai.txt` only when local mask proposals are needed. Run `propose_artwork_mask.py` with the default `u2net_human_seg` model or another allowlisted local ONNX model. The source image is processed locally; model weights may download once and then be cached. The output is a grayscale mask proposal only, never an approved cutout. Human selection/refinement and the existing isolated-cutout validator gates remain mandatory. Do not use this tool to identify a player or erase teammates from a contextual-group composition.


## Interactive subject-mask review V1

Open `subject_mask_review.html` locally in a modern browser. Load the real source photograph and optionally a grayscale proposal from `propose_artwork_mask.py`. Use the target box as a visual guide only, then paint foreground and background strokes, undo as needed, and export a reviewed grayscale mask at the original source dimensions plus a JSON review audit. The tool is local-only and never uploads the photo, identifies a player, reconstructs anatomy or approves an asset.

The edge-softness control feathers the exported mask; inspect hair, limbs, kit edges, shadows and overlaps at full resolution. For difficult edges, continue with manual specialist refinement rather than treating the browser tool as an automatic matte guarantee.

## Candidate metadata sidecars

After generating a derivative, create its conservative metadata sidecar:

```bash
python tools/card_seasons/write_artwork_sidecar.py --asset-root ./assets --image derivatives/player.png --asset-id player-season-001 --subject-type player --subject-id player-001 --mode isolated_cutout
```

The sidecar records decoded dimensions, file format and SHA-256, but always sets `status=candidate` and all human review flags to false. It does not approve assets. Validate with `validate_artwork_schema.py` and `validate_artwork_asset.py` before catalog use.


## Artwork Automation V2 verification

GitHub Actions run #60 completed successfully: compileall passed, the Draft 2020-12 schema check passed, and all 47 artwork unit tests passed. The sidecar generator is tested against the project schema for both composition modes. This is software/regression validation only; real-photo segmentation quality and human artwork review remain outstanding.

## Artwork Discovery Quality V3

Discovery now expands each target into action/full-body, celebration/stadium, iconic-photo, and team-moment queries. Candidate triage uses DOC-095-aware subject/moment text matching, resolution, framing, pose/action and lighting keywords. Explicit portrait/headshot, avatar/non-photographic terms, and undersized images are excluded from the staged set. The ranking remains heuristic and does not verify identity or the historical moment.

Build a local contact sheet after discovery:

```bash
python tools/card_seasons/build_artwork_contact_sheet.py --asset-root ./artwork_assets --output ./artwork_assets/review/contact-sheet.jpg
```

The command also writes a JSON manifest with source page URLs. It does not modify candidate metadata or approve any asset. Contextual-group photographs remain eligible; supporting people are not automatically removed. Human review under DOC-095 and the composition gates in DOC-102 remain mandatory.

## Real-Photo Mask Benchmark V4

Create a local JSONL manifest with `assetId`, `predictedMask`, `referenceMask`, and `category` fields, then run:

```bash
python tools/card_seasons/benchmark_artwork_masks.py --asset-root ./artwork_assets/benchmark --manifest manifest.jsonl --output benchmark-report.json --boundary-tolerance 2
```

The report includes pixel IoU/precision/recall/F1, boundary F1, foreground-area ratio, and per-category summaries. Reference mattes must be independently human-reviewed. The benchmark does not approve artwork, verify identity or moments, or certify real-photo quality until a representative dataset is populated and visually audited.

## Automated Candidate Library V5

Prepare a JSON target file, for example:

```json
[
  {
    "subjectName": "Lionel Messi",
    "subjectId": "player-lionel-messi",
    "subjectType": "player",
    "moment": "2015 UEFA Champions League final Barcelona",
    "seasonLabel": "Big Time",
    "seasonProfileId": "player-season-profile-id",
    "cardVariantId": "card-variant-id"
  }
]
```

Run the end-to-end candidate discovery workflow:

```bash
python tools/card_seasons/run_artwork_pipeline.py --targets ./artwork_targets.json --asset-root ./artwork_assets --limit 20
```

Wikimedia Commons is used by default. Openverse is included when both `OPENVERSE_CLIENT_ID` and `OPENVERSE_CLIENT_SECRET` are configured, or can be explicitly selected with `--providers commons openverse`. For Openverse image hosts outside the built-in download allowlist, set `CARD_SEASONS_ALLOWED_IMAGE_HOSTS` to a comma-separated list of trusted HTTPS image hosts after reviewing the provider domains.

Outputs include per-target discovery reports, candidate metadata and images, a review contact sheet, an artwork catalog, and a pipeline report. All records remain candidates; the runner does not approve, segment, or generate final renditions.

## Artwork Automation V6 — Quality Diagnostics and Alpha-Safe Production

Run deterministic photographic diagnostics on a candidate sidecar:

```bash
python tools/card_seasons/analyze_artwork_quality.py \
  --metadata ./artwork_assets/inbox/example/metadata.json \
  --asset-root ./artwork_assets \
  --output ./artwork_assets/review/example-quality.json
```

The report includes resolution, brightness, contrast, edge-strength, saturation, clipping and alpha-coverage observations. Warnings are review prompts only; the tool does not recognize players, verify moments, assess anatomy or approve artwork.

Generate renditions using the manually reviewed crop rectangle and focal point:

```bash
python tools/card_seasons/generate_artwork_renditions.py \
  --metadata ./artwork_assets/inbox/example/metadata.json \
  --asset-root ./artwork_assets
```

- `isolated_cutout`: requires a source with transparent alpha and emits PNG renditions preserving transparency.
- `contextual_group`: emits opaque JPEG renditions and preserves teammates/context in the approved crop.
- Both preserve the master and write checksummed rendition manifests.

## Artwork Automation V7 — Resumable Library Population

Run a rate-limited, resumable player/manager batch:

```bash
python tools/card_seasons/discover_artwork_batch.py \
  --targets ./artwork_targets.json \
  --asset-root ./artwork_assets \
  --providers commons \
  --limit 20 \
  --delay-seconds 2 \
  --resume
```

The batch writes a checkpoint report after each processed target. On a later run, `--resume` skips targets that completed successfully and retries failed targets. A successful zero-result search is still a completed target; remove or edit its checkpoint entry if a deliberate re-search is needed.

Build a source/provenance register:

```bash
python tools/card_seasons/build_artwork_source_register.py \
  --asset-root ./artwork_assets \
  --output ./artwork_assets/source_register.json
```

The register captures provider, source page, photographer, license label when supplied, local checksum, PSCIS mapping, composition mode and review status. Missing source details are reported, not fabricated and not used as an automatic approval blocker.

CI uses mocked providers and fixture images. It does not populate a real-photo dataset or certify player identity/moment; human review against DOC-095 remains required.


## Artwork Automation — Persistent Registry and Worker Queue

Initialize a local persistent registry:

```bash
python tools/card_seasons/artwork_pipeline_registry.py --db ./artwork_assets/registry.sqlite3 init
python tools/card_seasons/artwork_pipeline_registry.py --db ./artwork_assets/registry.sqlite3 status
```

The SQLite registry uses WAL mode, full synchronous durability, a unique source SHA-256 index, deterministic job IDs, and a transactional worker claim with expiring leases. It supports idempotent enqueue, retry/backoff, stale-lease recovery, attempt limits, and per-stage input fingerprints. Use a fingerprint that includes the immutable source checksum plus every processor/model/template version that can affect the output.

The registry is an orchestration primitive; it does not itself download images, verify identity, run segmentation, or render cards. Workers must call `register_asset`, `enqueue_job`, `claim_job`, and `finish_job` around those existing stages. Keep human review and DOC-095 approval separate: registry asset status starts as `candidate` and no queue transition grants approval.

This first implementation is a single-host SQLite backend. Before multi-host production scale, benchmark concurrent writers/readers and migrate the same job/asset contracts to a server database or durable queue if SQLite becomes the bottleneck. Do not claim 100k throughput until measured.


## Register candidates discovered by the resumable batch

After `discover_artwork_batch.py` finishes, import its report into the durable registry:

```bash
python tools/card_seasons/register_discovered_candidates.py \
  --asset-root ./artwork_assets \
  --db ./artwork_assets/registry.sqlite3 \
  --report ./artwork_assets/batch_discovery_report.json
```

The adapter re-reads each candidate sidecar, enforces asset-root path containment, recomputes the source binary SHA-256, rejects mismatches and refuses non-candidate statuses. It idempotently registers the source master and enqueues candidate-intake validation, quality diagnostics and manual identity/event review. It deliberately does not enqueue production rendering or approve assets. Downstream processing must be gated on explicit identity/event and DOC-095 review evidence.


## Run bounded registry workers

Run one technical-intake or manual-review routing job:

```bash
python tools/card_seasons/run_artwork_registry_worker.py \
  --db ./artwork_assets/registry.sqlite3 \
  --asset-root ./artwork_assets \
  --worker-id local-worker-01 \
  --max-jobs 1
```

Run a bounded polling worker for up to 100 jobs:

```bash
python tools/card_seasons/run_artwork_registry_worker.py \
  --db ./artwork_assets/registry.sqlite3 \
  --asset-root ./artwork_assets \
  --worker-id local-worker-01 \
  --max-jobs 100 \
  --idle-sleep 2
```

The current worker executes only `candidate_intake_validation` (path, checksum, full image decode and dimensions) and routes `identity_event_manual_review` to the manual-review queue. It never verifies identity/event or approves an asset. Unsupported stages fail closed. Long-running future handlers must renew their worker lease with `renew_lease`; expired leases are recovered and retried.


The bounded registry worker also executes `quality_diagnostics` using the existing
`analyze_artwork_quality.py` module. This stage recomputes the source checksum,
runs deterministic photographic diagnostics, and stores the report in the job
output. It always keeps `reviewRequired=true`, `identityVerified=false`,
`momentVerified=false`, and `approvalGranted=false`. It is a technical
diagnostic only; it does not select a crop, segment a player, or approve art.
Discovery intake enqueues this diagnostic alongside the manual identity/event
review job.


## Auditable human review and production gate

The registry schema now stores append-only review decision records with reviewer,
review timestamp, evidence references, a typed DOC-095 checklist, decision,
rationale and policy version. Use
`artwork_pipeline_registry.submit_review(...)` to record a human decision and
`review_history(...)` to retrieve the audit trail.

An `approved` decision is rejected unless all required checks are explicitly
true: player identity, club/national team, match/event, exact moment,
DOC-095 visual quality and source integrity. A complete approval changes the
asset review state to `approved_for_prototype`. Rejection and needs-changes
decisions remain recorded and do not unlock production.

The registry blocks enqueue and worker claim for
`rendition_generation`, `production_card_render` and `final_visual_qa`
unless the asset currently has `approved_for_prototype`. The claim-time check
also prevents already-queued work from running after an approval is reopened.
This gate is an engineering guardrail; a reviewer must still verify genuine
evidence and DOC-095 compliance. Do not fabricate reviewer identities or
evidence references.


## Approval-gated rendition worker

An explicit successful human review automatically queues a deterministic
`rendition_generation` job. The worker rechecks current approval and the source
SHA-256, then calls `generate_artwork_renditions.py` to create thumbnail,
card and hero outputs with a checksum manifest. The source master remains
unchanged. Isolated cutouts require real alpha transparency; the worker does
not synthesize missing masks. This stage does not render card UI or perform
final visual QA.


## Registry worker — optional local mask proposals (DOC-104)

Mask proposals are opt-in and are not added to every discovery run. After installing the optional local AI dependencies, enqueue one proposal for a registered candidate:

```bash
python tools/card_seasons/enqueue_artwork_mask_proposal.py \
  --db ./artwork_assets/registry.sqlite3 \
  --asset-id player-photo-001
python tools/card_seasons/run_artwork_registry_worker.py \
  --db ./artwork_assets/registry.sqlite3 \
  --asset-root ./artwork_assets \
  --worker-id mask-worker-01
```

The queue fingerprint binds the source SHA-256, the pinned `u2net_human_seg` model, processor version and DOC-104 policy. The worker writes a grayscale proposal under `mask_proposals/<asset-id>/` and ends the job in `manual_review`. The proposal output records source/mask checksums and explicitly states that identity is unverified, the target player is not selected, and approval is false. It never modifies the master or creates an alpha cutout. If the optional rembg/ONNX dependency is unavailable, the job is retried rather than silently skipped. A human must select/refine the subject mask using the local review tool before `process_artwork.py isolated_cutout` can be used.


## Approval-gated production card render and final QA (DOC-115)

The registry worker now connects approval -> renditions -> production card render -> final automated QA. Production rendering requires audited `approved_for_prototype` status and verified `presentation.playerName` plus `presentation.seriesLabel` in the artwork metadata. These values must come from reviewed source-of-truth evidence; the worker will not substitute IDs or invent a season label.

Optional presentation fields are `clubLabel`, `subtitle`, `eventLabel`, `dateLabel`, `layout`, and `palette`. The JSON Schema restricts layout and palette to supported renderer enums.

Run the worker repeatedly to process the deterministic chain:

```bash
python tools/card_seasons/run_artwork_registry_worker.py --db ./artwork_assets/registry.sqlite3 --asset-root ./artwork_assets --worker-id card-worker-01 --max-jobs 100
```

The card is written to `cards/<asset-id>/player-card.png`. Final QA verifies decode and exact 1200x1800 RGB PNG profile, then records checksum and image diagnostics. Automated QA completion does not approve identity, moment, or visual composition: `humanVisualReviewRequired=true`, `approvalGranted=false`. Human review remains mandatory.


## Ten-real-player preview batch gate

Before rendering the requested ten-card user test, validate the batch manifest:

```bash
python tools/card_seasons/validate_player_card_batch.py \
  --manifest artwork/batches/player-card-batch-001/batch_manifest.json \
  --repository-root .
```

The gate requires exactly ten distinct player IDs, ten distinct acquired artwork binaries, source-backed season profile IDs/labels, HTTPS season/photo/event evidence, matching SHA-256 values, decodable image files, and approved identity, exact-moment and DOC-095 review states. It rejects missing entries, placeholder-only layouts, duplicate players/sources, unapproved records, path traversal, checksum mismatch and invalid image files.

The current manifest intentionally has an empty `entries` list and a blocked status. The repository has presentation series tokens, but no authoritative player/season catalog suitable for selecting ten random valid combinations. Do not treat design tokens or DOC-096 UX labels as season taxonomy. The validator is a readiness gate, not a substitute for acquiring and verifying ten actual assets.


## PSCIS player-season catalog adapter and reproducible preview selection

PSCIS's approved conceptual model is Player → Player Season Profile → Card Variant → Card Inventory (DOC-011). It defines the entity boundaries, but the repository currently has no populated, source-backed player/profile/variant export. The following adapter accepts such an export without fabricating records:

```bash
python tools/card_seasons/select_pscis_preview_targets.py \
  --input path/to/pscis_player_season_export.json \
  --output artwork/batches/player-card-batch-001/selected_targets.json \
  --count 10 --seed 20261224
```

Input contract: `schemas/card_seasons/pscis_player_season_export.schema.json`. The validator checks unique IDs, foreign-key integrity, verified player/profile/variant states and HTTPS evidence. The selector chooses one verified Card Variant for each of ten distinct players, using a reproducible seed. It does not infer a player's season from a series token, generate season data, or claim that a taxonomy label means a variant was actually issued.

After selection, the generated targets can be passed to `discover_artwork_batch.py`. Discovered photos remain candidates and still require identity, exact-moment and DOC-095 human approval before the ten-card manifest can pass.


### Exact-moment evidence is mandatory

Every Card Variant must include a specific `artworkMomentBrief` and at least one HTTPS `momentEvidence` URL. The selector rejects a missing/generic moment instead of inventing a representative event from the player's name and season label. Selected target records carry the moment evidence through to artwork discovery and subsequent human review.
