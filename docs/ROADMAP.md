<!-- DOC-005 | Lộ trình phát triển | Phiên bản 1.0.1 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# Development Roadmap

Lộ trình đề xuất theo thứ tự phụ thuộc kỹ thuật. Mốc thời gian chưa cam kết.

## Phase 0 — Pre-production
- [x] Repository riêng tư và tài liệu nền.
- [x] Ghi nhận game PC offline, mùa thẻ cầu thủ/HLV, Manager ID và Manager Season Profile.
- [x] So sánh Unity và Unreal.
- [x] Đề xuất Unreal Engine 5.9 làm engine prototype.
- [ ] Xác nhận cấu hình PC chính xác.
- [ ] Cài engine/toolchain và tạo project C++ đầu tiên.
- [ ] Hoàn thành prototype đo chuyển động, bóng, animation, AI và hiệu năng.
- [ ] Khóa engine bằng ADR sau khi xem kết quả prototype.

**Exit:** project mở và build được trên PC; prototype có kết quả đo; engine được chấp nhận hoặc có lý do rõ ràng để đổi.

## Phase 1 — Technical Prototype
- Sân thử nghiệm và camera.
- Cầu thủ di chuyển, tăng tốc, giảm tốc và đổi hướng.
- Bóng lăn, bay, nảy và tương tác với cầu thủ.
- Chuyền, nhận bóng và sút cơ bản.
- AI tối thiểu cho di chuyển/hỗ trợ/áp sát.
- Đo hiệu năng với số lượng nhân vật tăng dần: 1, 2, 5, 11 và 22 cầu thủ.

**Exit:** vòng lặp gameplay ngắn chơi và kiểm thử lặp lại được.

## Phase 2 — Playable Match
Hai đội; điều khiển trực tiếp và AI; vai trò khi có/không bóng; phòng ngự, tranh chấp, thủ môn; luật cơ bản; tỷ số/đồng hồ; debug overlay.

**Exit:** hoàn thành trận offline ổn định.

## Phase 3 — Tactical Simulation
Sơ đồ, vai trò, build-up, pressing, defensive block, chuyển trạng thái, cự ly tuyến; Manager Season Profile tác động hành vi đội.

**Exit:** test chứng minh thay đổi chiến thuật làm thay đổi hành vi quan sát được.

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
