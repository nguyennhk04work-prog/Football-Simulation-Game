| DOC-106 | DOC-106_UNIFIED_MATCH_RUNTIME_M0.md | Runtime fixed-step 11-v-11, tích hợp chuyển động cầu thủ, bóng và contact timeline | IMPLEMENTED — CI PR #61 PASS |
| DOC-107 | DOC-107_BALL_POSSESSION_FIRST_TOUCH.md | Quyền kiểm soát bóng, acquisition/retention/release và first-touch response | IMPLEMENTED — CI PR #61 PASS |
| DOC-108 | DOC-108_BALL_DRIBBLING_CARRYING_M2.md | Timed touch, forward/lateral anchor, ball carrying và loss-of-control gates | IMPLEMENTED — CI PR #61 PASS (14/14, code commit a1de48a) |
| DOC-109 | DOC-109_BALL_PASSING_M3.md | Chuyền sệt/bổng, hướng và vận tốc chuyền, mục tiêu đồng đội, giải phóng quyền kiểm soát | IMPLEMENTED — CI PR #61 PASS (14/14, code commit a1de48a) |

| DOC-110 | DOC-110_BALL_SHOOTING_M4.md | Sút sệt/bổng, hướng ngắm, lực sút, sai số yaw và phát hiện bóng qua khung thành | IMPLEMENTED — CI PASS (15/15, commit 0e9c4c8) |

| DOC-111 | DOC-111_BALL_TACKLING_INTERCEPTION_M5.md | Tắc bóng đứng/trượt, tranh chấp quyền bóng, lỗi va chạm tốc độ cao và đánh chặn đối phương | IMPLEMENTED — CI PASS (17/17, commit c0f6f0a) |
| DOC-112 | DOC-112_GOALKEEPER_MATCH_RESULT_M6.md | Thủ môn bắt/đẩy bóng, tỷ số, hai hiệp, nghỉ giữa hiệp và kết quả trận đấu | IMPLEMENTED — CI PASS (18/18, commit f0fe2f4) |
| DOC-113 | DOC-113_TACTICAL_AI_M7.md | Đội hình 4-3-3, di chuyển hỗ trợ, pressing, chọn chuyền/sút/rê bóng và sinh lệnh chiến thuật | IMPLEMENTED — CI PASS (19/19, commit 2777970) |
| DOC-114 | DOC-114_MATCH_RULES_REFEREE_M8.md | Bóng ngoài sân, ném biên, phạt góc, phát bóng lên, phạm lỗi, đá phạt, thẻ phạt, luật lợi thế và việt vị cơ bản | IMPLEMENTED CANDIDATE — FINAL HEAD CI PENDING |


## 6. Tài liệu hoàn thiện dữ liệu mùa thẻ — 2026-12-24

| Mã | Tệp | Nội dung | Trạng thái |
|---|---|---|---|
| DOC-119 | DOC-119_SEASON_DATA_AUTHORITY_AND_READINESS_AUDIT.md | Audit thẩm quyền, trạng thái sẵn sàng dữ liệu mùa thẻ, AUD-002 và độ phủ kỹ thuật W1; xác nhận phạm vi ưu tiên DEC-024/025 | AUDIT REPOSITORY — DOMAIN ACCEPTANCE STILL REQUIRED |
| DOC-120 | DOC-120_INITIAL_SEASON_DATA_SCOPE_REGISTER_V1.md | Đăng ký phạm vi dữ liệu đợt đầu 2026/27: 5 giải quốc gia, mùa SS 26/27, phạm vi CLB/cầu thủ/HLV, loại trừ và quy tắc nguồn | IMPLEMENTATION SCOPE DRAFT — ELIGIBILITY DETAILS OPEN |
| DOC-121 | DOC-121_OFFICIAL_SOURCE_REGISTER_2026_27.md | Danh mục nguồn chính thức khởi đầu cho 5 giải mùa 2026/27; quy định phạm vi chứng minh, cảnh báo nguồn động và bước thu thập tiếp theo | SOURCE DISCOVERY REGISTER — NOT A VERIFIED DATASET |

Tài liệu điều phối:
- `docs/card_seasons/SEASON_DATA_COMPLETION_MASTER_PLAN_V1.md` — kế hoạch hoàn thiện dữ liệu theo DEC-024/025; chưa phải tuyên bố dữ liệu đã được populate hoặc nghiệm thu.
| DOC-122 | DOC-122_PLAYER_REGISTRATION_AND_MANAGER_TENURE_INTAKE.md | Hợp đồng nhập dữ liệu roster/đăng ký cầu thủ và nhiệm kỳ HLV; quy tắc bằng chứng, ngày tháng, trạng thái và crosswalk | CANDIDATE INTAKE CONTRACT — ELIGIBILITY OPEN |\n| DOC-123 | DOC-123_2026_27_PLAYER_ROSTER_SOURCE_DISCOVERY_AUDIT.md | Audit phát hiện nguồn roster cầu thủ chính thức cho 5 giải 2026/27; phân biệt nguồn hoàn chỉnh, nguồn từng CLB và nguồn trận đấu | SOURCE DISCOVERY PARTIAL — NO BULK PLAYER INGESTION |

| DOC-124 | DOC-124_2026_27_SQUAD_SOURCE_QUALITY_ANOMALY_REVIEW.md | Audit chất lượng nguồn roster Serie A 2026/27; phát hiện tín hiệu bất nhất trên trang Roma và đặt hold trước khi nhập player candidates | SOURCE-QUALITY HOLD — INDEPENDENT CORROBORATION REQUIRED |

| DOC-125 | DOC-125_PREMIER_LEAGUE_FIRST_TEAM_SQUAD_CANDIDATE_PILOT.md | Pilot nhập 22 tên cầu thủ từ mục Arsenal first-team trong danh sách squad PL 2026/27; giữ trạng thái candidate, không xác nhận đăng ký hoặc canonical ID | CANDIDATE INTAKE — CROSSWALK AND ELIGIBILITY REVIEW PENDING |

| DOC-126 | DOC-126_ARSENAL_PLAYER_IDENTITY_CROSSWALK_CANDIDATE_REVIEW.md | Đối chiếu 22 tên Arsenal với squad page, squad-number article và player profile IDs của Premier League; giữ provider IDs ở trạng thái candidate, chưa canonical | PROVIDER-NATIVE CROSSWALK CANDIDATES — INDEPENDENT CLUB REVIEW OPEN |

| DOC-127 | DOC-127_PARALLEL_BULK_INGESTION_AND_EXCEPTION_REVIEW_PIPELINE_V1.md | Kiến trúc thu thập song song 5 giải, snapshot bất biến, chuẩn hóa/dò trùng theo lô, phân luồng ngoại lệ, checkpoint và báo cáo độ phủ; không tự động canonicalize | PIPELINE DESIGN + DETERMINISTIC CANDIDATE TRIAGE — LIVE SOURCE ADAPTERS NOT YET IMPLEMENTED |

| DOC-128 | DOC-128_PLAYER_IDENTITY_CROSSWALK_CANDIDATE_VALIDATION_V1.md | Validator + CI guard cho 22 candidate crosswalk Arsenal/PL: provider ID, URL, scope, trùng lặp và cấm tự gán canonical ID | IMPLEMENTATION CANDIDATE — CI VALIDATION REQUIRED; NOT CANONICAL APPROVAL |
