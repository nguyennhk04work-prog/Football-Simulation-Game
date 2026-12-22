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

## Testability
Tạo kịch bản với input cố định, random seed được ghi nhận, điều kiện bắt đầu xác định và log sự kiện/kết quả để tái hiện lỗi trong cùng build. Chưa cam kết deterministic lockstep đa nền tảng.

## Offline save
Dùng interface lưu cục bộ; có schema_version và migration; ghi an toàn; tách save người chơi khỏi content gốc; không cần xác thực mạng. SQLite/JSON/binary chưa chốt.

## Data pipeline
Cầu thủ, HLV, seasonal profile, CLB, giải, mùa, luật, tactics và asset tham chiếu phải có schema, validation, version. Không dùng tên hiển thị/số áo làm ID.

## Diagnostics
Cần log trận, debug overlay cho AI/bóng, test vật lý, kịch bản chiến thuật, profiling CPU/GPU/frame time/bộ nhớ và test save/load/migration.

## Engine boundary
Unity và Unreal chưa chốt; gameplay/domain giữ engine-agnostic cho đến khi có ADR quyết định.