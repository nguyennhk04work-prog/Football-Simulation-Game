# Football Simulation Game

**Trạng thái:** Tiền sản xuất (Pre-production)  
**Định hướng:** Game bóng đá 3D trên PC, ưu tiên mô phỏng chân thực và chơi offline.

## Tầm nhìn
Xây dựng game bóng đá có chiều sâu mô phỏng: diễn biến trận đấu xuất phát từ năng lực cầu thủ, thể lực, quyết định AI, chiến thuật tập thể và tương tác vật lý. Dự án theo hướng **offline-first**: phần lõi có thể chơi và lưu tiến trình mà không cần Internet.

## Nguyên tắc đã xác định
- Offline-first; simulation-first; data-driven; modular; phát triển theo prototype.
- Cầu thủ và HLV có định danh dài hạn ổn định; profile/thẻ theo mùa là dữ liệu riêng theo giai đoạn.
- Có mùa thẻ cho cả cầu thủ và HLV.
- Mỗi HLV có một Manager ID ổn định.
- Mỗi mùa giải và mỗi nhiệm kỳ dẫn dắt CLB có Manager Season Profile riêng.
- Profile HLV phản ánh triết lý chiến thuật và cách tổ chức đội bóng ở giai đoạn đó; tác động đến sơ đồ, build-up, pressing, khối phòng ngự và hành vi liên quan.

## Công nghệ đề xuất
- **Prototype engine:** Unreal Engine 5.9.
- **Ngôn ngữ gameplay cốt lõi:** C++.
- **Visual scripting / trình diễn:** Unreal Blueprints.
- **Version control:** GitHub.
- **Thiết kế UI và sơ đồ:** Figma.

Engine được đề xuất cho prototype; quyết định khóa engine cuối cùng phụ thuộc kết quả kiểm thử chuyển động, bóng, AI và hiệu năng. Xem [Engine Comparison](docs/ENGINE_COMPARISON.md) và [ADR-0001](docs/decisions/ADR-0001-game-engine.md).

## Quản lý và nguồn thông tin chính thức
- [Quy chế quản lý dự án](docs/QUY_CHE_QUAN_LY_DU_AN.md)
- [Project Working Protocol — quy tắc triển khai đang có hiệu lực](docs/PROJECT_WORKING_PROTOCOL_9_WORKSTREAMS.md)
- [Master Handoff — trạng thái và điểm tiếp tục mới nhất](docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md)
- [Sổ đăng ký quyết định](docs/SO_DANG_KY_QUYET_DINH.md)
- [Quy chuẩn mã định danh, trạng thái và phiên bản](docs/QUY_CHUAN_MA_VA_PHAN_LOAI.md)
- [Nhật ký thay đổi](docs/NHAT_KY_THAY_DOI.md)
- [Danh mục tài liệu chuẩn](docs/DANH_MUC_TAI_LIEU.md)
- [Báo cáo rà soát và hợp nhất dữ liệu](docs/BAO_CAO_RA_SOAT_HOP_NHAT.md)
- [Quy trình khởi động phiên mới và câu lệnh tiếp quản — DOC-094](docs/DOC-094_QUY_TRINH_KHOI_DONG_PHIEN_MOI_VA_PROMPT_TIEP_QUAN.md)
- [Đặc tả PSCIS và Player DNA](docs/PSCIS_PLAYER_DNA.md)
- [Bộ máy AI nhận thức cầu thủ](docs/AI_NHAN_THUC_CAU_THU.md)
- [Kinh tế cày chay và Box Draw](docs/KINH_TE_BOX_DRAW.md)

- [Unified Numerical API Compatibility Audit — DOC-129](docs/DOC-129_UNIFIED_NUMERICAL_API_COMPATIBILITY_AUDIT.md)
- [AUD-002 V2.2 Workbook Integrity Check — DOC-130](docs/DOC-130_AUD002_V2_2_WORKBOOK_INTEGRITY_CHECK.md)

## Prototype kỹ thuật

- C++ simulation core độc lập engine: `Source/FootballSimCore/`.
- Build/test nhanh bằng CMake: `cmake -S . -B build`, `cmake --build build`, `ctest --test-dir build --output-on-failure`.
- CI build/test: [C++ Simulation Core](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/workflows/cpp-core-tests.yml).
- Slice hiện tại có tích phân chuyển động, heading/turn-rate, braking, ball free-flight/ground impact, rolling resistance, sphere/capsule contact, swept CCD với capsule tịnh tiến, kick/pass/trap contact gate và swept ball-player normal/friction response. Đây vẫn là các primitive độc lập; chưa phải world collision manager, Unreal project hoặc gameplay hoàn chỉnh. Xem DOC-075 đến DOC-086 trong danh mục tài liệu.

## Gameplay-first debug viewer

- Mở tools/match_viewer/index.html bằng trình duyệt và nạp JSON snapshot/replay theo hợp đồng trong tools/match_viewer/README.md.
- Tạo controlled 1v1 MatchRuntime debug replay bằng target match_viewer_demo; xem hướng dẫn trong tools/match_viewer/README.md.
- Tạo observer-limited AI 1v1 replay bằng target match_ai_viewer_demo: `cmake --build build --target match_ai_viewer_demo`, sau đó chạy `./build/match_ai_viewer_demo match_ai_viewer_demo.json` và nạp JSON vào viewer.
- AI demo nối perception/memory -> candidate -> command adapter -> MatchRuntime; bật kinematic carry anchor bằng offset fixture do caller cấp, sau đó tắt anchor và chạy một scripted Kick tổng hợp qua moving foot proxy để kiểm tra swept contact. Kick này là fixture điều khiển, không phải AI tự chọn sút; chưa phải dribble vật lý/foot animation, contact calibration hoặc product acceptance.
- [DOC-113 — MatchRuntime Player-Local Ball Carry Anchor](docs/DOC-113_MATCHRUNTIME_PLAYER_LOCAL_BALL_CARRY_ANCHOR.md) ghi rõ hợp đồng và giới hạn của cơ chế follow bóng thử nghiệm.
- Có thể bật `MatchRuntimeConfig::ballFootProxy` để suy ra capsule foot/ankle chuyển động từ vị trí và hướng cầu thủ; swept contact được kiểm tra trên từng đoạn quỹ đạo `WorldStep`, sau đó fixed-step được tách tại TOI để cú Kick/Pass chỉ tác động từ thời điểm chạm trở đi. Kích thước/offset proxy do caller cung cấp, không có thông số sản xuất mặc định.
- [DOC-114 — Moving Foot Proxy and Piecewise Ball TOI](docs/DOC-114_MATCHRUNTIME_MOVING_FOOT_PROXY.md) ghi rõ hợp đồng, thứ tự sự kiện và giới hạn.
- [DOC-115 — Synthetic AI Viewer Moving-Foot Kick Fixture](docs/DOC-115_SYNTHETIC_AI_VIEWER_MOVING_FOOT_KICK_FIXTURE.md) ghi rõ cách replay kiểm tra kick và giới hạn dữ liệu tổng hợp.
- Cả hai replay demo dùng điều kiện khởi tạo tổng hợp; không phải một trận bóng đá hoàn chỉnh hoặc bằng chứng browser validation.

## Tài liệu
- [Project Charter](docs/PROJECT_CHARTER.md)
- [Gameplay Systems](docs/GAMEPLAY_SYSTEMS.md)
- [Technical Architecture](docs/TECHNICAL_ARCHITECTURE.md)
- [Data Model](docs/DATA_MODEL.md)
- [Roadmap](docs/ROADMAP.md)
- [Engine Comparison](docs/ENGINE_COMPARISON.md)
- [Prototype Plan](docs/PROTOTYPE_PLAN.md)
- [Development Setup](docs/DEVELOPMENT_SETUP.md)
- [ADR-0001: Game Engine](docs/decisions/ADR-0001-game-engine.md)

## Quy tắc
1. Mọi tính năng phải phục vụ mô phỏng bóng đá.
2. Không gom mọi khác biệt cầu thủ/HLV vào một chỉ số tổng quát.
3. Không dùng dữ liệu mùa để thay thế ID ổn định.
4. Save schema phải có version và migration.
5. Yêu cầu chưa xác nhận phải ghi rõ là đề xuất hoặc quyết định còn mở.
6. Không tự ý thay đổi quyết định đã duyệt.
7. Đề xuất không phải quyết định cho đến khi người dùng xác nhận.
8. Mọi tài liệu/danh mục/bản ghi chính thức phải có mã, định nghĩa, phiên bản và trạng thái.
9. Không báo cáo cập nhật hoặc kiểm thử nếu chưa thực hiện và kiểm tra.
10. Tiếng Việt là ngôn ngữ chính của dự án.
