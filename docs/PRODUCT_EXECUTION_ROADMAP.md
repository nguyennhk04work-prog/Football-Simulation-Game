# QLDA-007 — Lộ trình thực thi sản phẩm và tiêu chí nghiệm thu

- **Mã tài liệu:** QLDA-007
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐỀ XUẤT TRIỂN KHAI — không thay thế roadmap/decision đã duyệt
- **Ngày lập:** 2026-12-23
- **Mục đích:** Chuyển tầm nhìn game thành các deliverable có thể build, chạy, chơi và nghiệm thu.

## 1. Chiến lược

Không phát triển bằng cách hoàn thiện hàng trăm primitive rời rạc rồi mới ghép game. Xây dựng theo vertical slice: mỗi giai đoạn tạo ra một phần sản phẩm đầu-cuối có thể quan sát, kiểm thử và mở rộng.

Thứ tự ưu tiên:
1. Có một trận bóng đá nhỏ nhưng thực sự vận hành được.
2. Mở rộng trận đấu thành gameplay 11v11 có luật và chiến thuật.
3. Kết nối dữ liệu cầu thủ/HLV/CLB và thế giới mùa giải.
4. Tạo vòng lặp quản lý/sự nghiệp, thẻ và nội dung.
5. Hoàn thiện presentation, hiệu năng, UX và phát hành.

Đây là thứ tự thực thi; không phải thu hẹp phạm vi cuối cùng.

## 2. Phase 0 — Repository và nền tảng tích hợp

**Mục tiêu:** có một đường tích hợp ổn định, giảm phân mảnh branch/PR và xác định chính xác baseline.

Deliverables:
- Kiểm kê branch/PR; phân loại merged, draft, blocked, obsolete, duplicate và dependency.
- Chọn integration branch và quy tắc PR rõ ràng.
- Xác minh clean clone, CMake build, CTest, compiler matrix và CI.
- Chốt module boundaries giữa domain, simulation, application, engine adapter và presentation.
- Lập backlog theo blocker/critical path thay vì tiếp tục mở audit không giới hạn.

Acceptance:
- Có baseline commit/branch rõ ràng.
- Build/test có thể lặp lại từ clean checkout.
- Không có PR chain không được hiểu rõ dependency.
- Mỗi workstream có owner, đầu ra và tiêu chí kết thúc.

## 3. Phase 1 — First playable match (vertical slice)

**Mục tiêu:** tạo trận đấu bóng đá hoàn chỉnh quy mô nhỏ, chạy được từ kickoff tới kết thúc, làm nền cho game 3D.

Deliverables theo thứ tự:
1. Domain model: Player, Team, Ball, MatchState, MatchClock, Score, MatchEvent.
2. Match orchestrator: fixed-step update, lifecycle, kickoff, halftime/full-time.
3. Player control: di chuyển, tăng/giảm tốc, quay hướng, nhận lệnh điều khiển.
4. Ball gameplay: possession/loose ball, receive, pass, shot, trap, deflection.
5. Goal/field: sân, biên, khung thành, ghi bàn, reset sau bàn.
6. Minimal opponent AI: tìm vị trí, áp sát, hỗ trợ, chọn chuyền/sút.
7. Match rules tối thiểu: bàn thắng, bóng ngoài sân, kickoff, thời gian.
8. Debug/spectator presentation để quan sát trận đấu; sau đó tích hợp engine presentation.
9. Deterministic scenario tests và end-to-end match test.

Phạm vi ban đầu có thể dùng 3v3/5v5 để kiểm chứng vòng lặp; nhưng phải giữ mô hình mở rộng 11v11 và không coi trận quy mô nhỏ là hoàn tất game.

Acceptance:
- Có thể bắt đầu, chơi và kết thúc một trận.
- Có thể di chuyển cầu thủ và tương tác bóng.
- Có chuyền, sút, nhận bóng, tranh chấp và bàn thắng.
- AI đối thủ thực hiện được hành vi có mục đích, không chỉ chạy ngẫu nhiên.
- Score, clock, possession và match events nhất quán.
- Có end-to-end tests cho ít nhất một trận hoàn chỉnh và các tình huống bàn thắng.
- Có bản chạy được; ghi rõ môi trường, cách chạy và giới hạn.
- Không tuyên bố 3D playable nếu mới chỉ có CLI/headless simulation.

## 4. Phase 2 — Full football match

Deliverables:
- 11 cầu thủ mỗi đội và vị trí/vai trò.
- Player decision AI, perception, memory, situation assessment, action execution.
- Team tactical AI: formation, width/depth, line height, pressing, build-up, transition, defensive block.
- Goalkeeper AI và hành vi chuyên biệt.
- Player-player/ball-player interactions và collision management.
- Luật bóng đá cần thiết: offside, fouls, cards, free kicks, penalties, corners, throw-ins, substitutions, referee.
- Stamina, fatigue, injury, recovery, match statistics.
- Match replay/log/debug và scenario suite.

Acceptance:
- Một trận 11v11 có thể chạy từ đầu đến cuối.
- Các luật thuộc phạm vi đã triển khai có test dương/âm.
- Thay đổi chiến thuật làm thay đổi hành vi quan sát được và có test.
- AI không đọc ground-truth ngoài khả năng nhận thức hợp lệ.
- Benchmark 22 cầu thủ và bóng trên phần cứng mục tiêu; không đặt ngưỡng FPS trước khi cấu hình mục tiêu được duyệt/đo.

## 5. Phase 3 — Identity, data và football world

Deliverables:
- Stable Player ID, Manager ID, Club ID, Competition ID, Season ID.
- Player Season Profile, Card Variant, Manager Season Profile và tenure.
- Data schema, validation, import pipeline, provenance và versioning.
- Đội hình, vai trò, chiến thuật, giải đấu, lịch thi đấu, bảng xếp hạng.
- Tách dữ liệu gốc, dữ liệu mùa, inventory và save của người chơi.
- Xác minh quyền sử dụng dữ liệu/tên/ảnh/biểu trưng trước khi phát hành.

Acceptance:
- Không dùng tên/số áo/card làm primary identity.
- Dữ liệu sai quan hệ hoặc sai version bị từ chối có giải thích.
- Import có tính idempotent phù hợp; có audit nguồn.
- Có bộ dữ liệu thử nghiệm rõ ràng, không nhầm với dữ liệu production.

## 6. Phase 4 — Career, management và persistence

Deliverables:
- Offline save/load có schema version, migration, backup/recovery.
- Club/manager career, season progression, fixtures, results và table.
- Squad management, player development, transfers và contracts theo phạm vi thiết kế.
- Lịch thi đấu và mô phỏng trận không điều khiển trực tiếp.
- Lưu/load giữa các phiên chơi và nâng cấp save an toàn.

Acceptance:
- Người chơi tạo và tiếp tục career offline.
- Save/load round-trip bảo toàn trạng thái.
- Migration có test từ version cũ; lỗi ghi không làm hỏng save gốc.
- Có season loop hoàn chỉnh tối thiểu.

## 7. Phase 5 — Card seasons, modes và economy

Deliverables:
- Player card seasons và Manager card seasons.
- Box Draw và economy/free-to-play theo tài liệu kinh tế đã duyệt.
- Event, quest, reward, progression và các mode đã xác định.
- Inventory, acquisition history, duplicate handling và balancing telemetry.
- Không thêm pay-to-win hoặc cơ chế online bắt buộc trái định hướng offline-first.

Acceptance:
- Economy có nguồn sink/source minh bạch và mô phỏng cân bằng.
- Tỷ lệ/chi phí/reward được kiểm thử bằng simulation.
- Nội dung có version và có thể cập nhật không phá save.
- Các mode có flow bắt đầu/chơi/kết thúc/reward rõ ràng.

## 8. Phase 6 — 3D presentation và UX

Deliverables:
- Engine prototype được chọn qua ADR và prototype evidence.
- Sân vận động, camera, cầu thủ, bóng, animation, UI/HUD, menu.
- Đồng bộ animation với simulation state; presentation không điều khiển kết quả.
- Audio, crowd, commentary và localization tiếng Việt.
- Accessibility, input remapping và UX flow.

Acceptance:
- Build PC chạy được trên cấu hình mục tiêu.
- Người chơi có thể vào trận, điều khiển, xem HUD, tạm dừng và kết thúc.
- Animation không tạo ra state gameplay mâu thuẫn.
- Performance profiling có số liệu thật trên cấu hình mục tiêu.

## 9. Phase 7 — Alpha, beta và release

Deliverables:
- Automated tests, regression suite, soak tests, save corruption/recovery tests.
- Performance, memory, loading, crash telemetry và bug triage.
- Installer/package, versioning, update/rollback và clean-machine validation.
- QA checklist, known issues, release notes, licensing/attribution và data rights.
- Backup repository/assets và quy trình phát hành.

Acceptance:
- Clean install → launch → play → save → exit → relaunch → load hoạt động.
- Không còn blocker severity cao đã biết.
- Build/release artifact được hash/version và lưu trữ.
- Có checklist phát hành và rollback.

## 10. Luật điều hành roadmap

- Mỗi phase có milestone, deliverable, owner, branch/PR và acceptance.
- Không chuyển phase chỉ vì tài liệu đã viết; phải có artifact và evidence.
- Có thể phát triển song song nếu dependency rõ; integration thường xuyên.
- Mọi test phải ghi phạm vi: unit, integration, scenario, end-to-end, performance hoặc manual.
- Một tính năng chỉ được gọi là **playable** khi có runtime evidence.
- Không để audit numerical/measurement kéo dài vô hạn nếu không chặn gameplay; nhưng lỗi correctness nghiêm trọng vẫn phải xử lý.
- Mỗi lần đổi ưu tiên phải ghi lý do và ảnh hưởng lên critical path.
