# Development Roadmap

Lộ trình đề xuất, chưa cam kết mốc thời gian.

## Phase 0 — Pre-production
- [x] Repository riêng tư và tài liệu nền.
- [x] Ghi nhận game PC offline, mùa thẻ cầu thủ/HLV, Manager ID và Manager Season Profile.
- [ ] Chốt engine qua prototype.
- [ ] Chốt cấu hình PC, performance budget, camera/điều khiển và vertical slice.

**Exit:** ADR engine được quyết định và có kế hoạch prototype.

## Phase 1 — Technical Prototype
Sân và camera; vận động cầu thủ; bóng lăn/bay/nảy; chuyền/nhận/sút; AI tối thiểu; profiling với số nhân vật mục tiêu.

**Exit:** vòng lặp gameplay ngắn chơi và kiểm thử lặp lại được.

## Phase 2 — Playable Match
Hai đội; điều khiển trực tiếp và AI; vai trò có/không bóng; phòng ngự, tranh chấp, thủ môn; luật cơ bản; tỷ số/đồng hồ; debug overlay.

**Exit:** hoàn thành trận offline ổn định.

## Phase 3 — Tactical Simulation
Sơ đồ, vai trò, build-up, pressing, defensive block, chuyển trạng thái, cự ly tuyến; Manager Season Profile tác động hành vi đội.

**Exit:** test chứng minh thay đổi chiến thuật làm thay đổi hành vi.

## Phase 4 — Seasonal Data
Player ID/Profile; Manager ID/Profile; Manager Tenure; versioning; import/validation.

**Exit:** truy vấn lịch sử HLV qua nhiều mùa/nhiệm kỳ mà không mất dữ liệu.

## Phase 5 — Offline Management/Career
Save/load; mùa và lịch; đội hình, vai trò, chiến thuật; kết quả/bảng xếp hạng; tiến triển nhân sự.

**Exit:** tiến trình offline đi qua nhiều trận và mùa.

## Phase 6 — Content & Polish
Animation nâng cao, âm thanh sân, UI, tình huống đa dạng, tối ưu PC, kiểm thử save corruption/migration.

## Ưu tiên
Không mở rộng Career trước khi match loop ổn định; không sản xuất lượng lớn content trước khi schema/pipeline được kiểm chứng; không tối ưu đồ họa trước khi có performance budget; mỗi phase cần build hoặc bằng chứng test.