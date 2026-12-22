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
