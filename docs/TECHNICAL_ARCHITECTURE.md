<!-- DOC-003 | Kiến trúc kỹ thuật | Phiên bản 1.0.3 | NGUYÊN TẮC ĐÃ DUYỆT; PROTOTYPE CHỜ KIỂM CHỨNG | Cập nhật 2026-12-22. Các nguyên tắc kiến trúc và hướng prototype được duyệt theo QLDA-002 ngày 2026-12-22; engine cuối cùng và hiệu năng chờ prototype. -->

# Technical Architecture — Baseline

## Mục tiêu
Giữ logic bóng đá độc lập tương đối với engine; kiểm thử simulation không cần UI; tách identity khỏi seasonal profile; save offline có version; nâng cấp từng subsystem được.

## Các lớp
- **Domain:** Player, Manager, Club, Competition, Season, PlayerSeasonProfile, ManagerSeasonProfile, MatchState, TeamTactics, rules và match events.
- **Simulation:** Match Orchestrator, Ball Simulation, Player Movement, Player Decision AI, Team Tactical AI, Goalkeeper AI, Collision/Interaction, Rules/Referee.
- **Application:** khởi tạo/kết thúc trận, đội hình/chiến thuật, tiến triển mùa, quản lý CLB, save/load.
- **Infrastructure:** local storage, asset loading, input, audio, filesystem, logging, diagnostics.
- **Presentation:** camera, animation, HUD/menu, sân vận động và âm thanh.

## Quy tắc phụ thuộc
Domain không phụ thuộc Presentation; Simulation không đọc UI; Presentation không quyết định kết quả; save không serialize tùy tiện object runtime; engine integration nằm ở adapter.

## Unreal Engine prototype — đã duyệt phạm vi thử nghiệm
Người dùng duyệt thử nghiệm Unreal Engine 5 (C++/Blueprint/Motion Matching), Unity dự phòng (DEC-026; hợp nhất phạm vi DEC-011). Đây là quyết định chọn hướng prototype, chưa khóa engine sản phẩm cuối cùng.

- **C++:** domain model, dữ liệu trận đấu, luật, xử lý bóng cốt lõi, điều phối AI và các subsystem cần kiểm thử.
- **Blueprints:** lắp ráp actor, thử nghiệm tương tác, prototype UI/camera, debug và tinh chỉnh nội dung.
- **Animation Blueprint / Motion Matching:** dùng để trình diễn locomotion và blend animation; không để animation tự quyết định kết quả mô phỏng.
- **Chaos:** dùng làm nền vật lý/collision thử nghiệm. Mô hình bóng cần được hiệu chỉnh riêng; không giả định cấu hình vật lý mặc định sẽ tự tạo ra bóng đá chân thực.
- **AI:** thử nghiệm bằng state/utility logic và các công cụ AI của Unreal. Team tactics là domain logic riêng; Behavior Tree không thay thế mô hình chiến thuật bóng đá.

## Thiết kế mô phỏng bóng
Prototype sẽ so sánh hai hướng:
1. Physics-driven: bóng mô phỏng rigid body, lực, ma sát và va chạm.
2. Hybrid: mô hình trạng thái bóng với tích phân/fixed timestep có kiểm soát, dùng collision query/physics để xử lý tương tác môi trường.

Chọn hướng dựa trên khả năng tái lập, độ ổn định, cảm giác điều khiển và hiệu năng. Chưa chọn một hướng trước khi thử.

## Testability
Tạo kịch bản với input cố định, random seed được ghi nhận, điều kiện bắt đầu xác định và log sự kiện/kết quả để tái hiện lỗi trong cùng build. Chưa cam kết deterministic lockstep đa nền tảng.

## Offline save
Dùng interface lưu cục bộ; có schema_version và migration; ghi an toàn; tách save người chơi khỏi content gốc; không cần xác thực mạng. SQLite/JSON/binary chưa chốt.

## Data pipeline
Cầu thủ, HLV, seasonal profile, CLB, giải, mùa, luật, tactics và asset tham chiếu phải có schema, validation, version. Không dùng tên hiển thị/số áo làm ID.

## Diagnostics
Cần log trận, debug overlay cho AI/bóng, test vật lý, kịch bản chiến thuật, profiling CPU/GPU/frame time/bộ nhớ và test save/load/migration.

## Engine boundary
Unreal Engine 5 là nền tảng prototype đã duyệt; Unity là phương án dự phòng. Chỉ khóa engine sản phẩm sau khi có bằng chứng về gameplay, hiệu năng, workflow, build và khả năng triển khai.


## Perception-first AI architecture
Bổ sung các module theo DOC-012: Perception (visibility/scan/memory/belief state), Situation Assessment, Decision, Action Execution, Team Coordination và Debug/Telemetry. AI không được truy cập trực tiếp ground-truth của toàn sân nếu cầu thủ không có cơ chế quan sát/truyền tin hợp lệ. Tách sai số nhận thức, dự đoán, lựa chọn, thực thi và độ trễ. Cần fixed timestep/log seed/scenario tests để tái hiện lỗi.

## PSCIS data pipeline
Pipeline cần kiểm tra quan hệ Player → Player Season Profile → Card Variant → Card Inventory, ID bất biến, schema version, nguồn dữ liệu và audit. Tham chiếu DOC-011. Không nhập 25 cầu thủ mục tiêu hoặc dữ liệu mùa 2026/27 thành dữ liệu chuẩn cho đến khi xác minh danh tính, mùa, câu lạc bộ và nguồn.


## Các nguyên tắc kiến trúc đã duyệt ngày 2026-12-22
- Simulation-first: Simulation là nguồn sự thật; animation/UI chỉ trình bày, không quyết định kết quả.
- Engine-independent boundary: domain/simulation tách tương đối khỏi engine; engine integration qua adapter.
- Data governance: schema/data version, validation, source/evidence và migration là yêu cầu bắt buộc.
- Offline-first: gameplay lõi và save/load hoạt động offline; online đấu bạn bè là mở rộng, không phải điều kiện bắt buộc.
- C++ giữ domain/simulation cốt lõi; Blueprint phục vụ lắp ráp, prototype, debug và trình diễn.

## Còn chờ prototype
- Xác nhận UE5 có đạt tiêu chí và có cần chuyển Unity hay không.
- So sánh Physics-driven và Hybrid cho bóng; kiểm thử Chaos/collision.
- Benchmark Motion Matching, locomotion, CPU/GPU/memory/frame time.
- Chốt camera, điều khiển, đồ họa, FPS và cấu hình tối thiểu theo DEC-013 sau khi có prototype và cấu hình PC cụ thể.
- Chọn SQLite/JSON/binary và UUIDv7/ULID theo benchmark/requirements; chưa khóa ở giai đoạn này.
