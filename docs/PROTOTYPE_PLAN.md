<!-- DOC-007 | Kế hoạch bản thử nghiệm kỹ thuật | Phiên bản 1.0.1 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# First Unreal Prototype Plan

## 1. Mục tiêu
Tạo một prototype kỹ thuật nhỏ để xác minh Unreal Engine 5.9 có phù hợp với game bóng đá mô phỏng hay không. Prototype không phải bản game hoàn chỉnh và chưa cần Career, mùa giải, chuyển nhượng, thẻ cầu thủ hoặc UI đẹp.

## 2. Công cụ nền
- Unreal Engine 5.9.
- C++ cho domain/simulation quan trọng.
- Blueprint cho lắp ráp actor, camera, debug và thử nghiệm.
- Git + GitHub để quản lý mã nguồn.
- Git LFS cho asset nhị phân lớn khi project engine được tạo.

## 3. Loại project khởi đầu đề xuất
Trong Unreal Project Browser:
- Category: Games.
- Template: Blank.
- Project Type: C++.
- Target: Desktop.
- Quality Preset: High (có thể điều chỉnh sau khi benchmark).
- Starter Content: Off để repository không chứa asset mẫu không cần thiết.
- Ray Tracing: Off trong prototype gameplay ban đầu; đánh giá lại ở giai đoạn presentation.
- Project name: FootballSim.

Giữ file .uproject tại root repository nếu cấu trúc sinh ra của Unreal cho phép; không di chuyển/tái cấu trúc file generated mà chưa kiểm tra references.

## 4. Cấu trúc dự kiến

### Source
- Core — ID, data types, enums, configuration.
- Match — match state, clock, event orchestration.
- Ball — ball state, trajectory, contacts, kick/receive.
- Player — movement, possession, interaction.
- AI — individual decision logic.
- Tactics — team shape, roles, pressing, build-up.
- Rules — goals, out-of-play và luật cơ bản.
- Debug — telemetry, overlays và test scenarios.

### Content
- Football/Characters
- Football/Animations
- Football/Ball
- Football/Pitch
- Football/Camera
- Football/UI
- Football/Data
- Football/Audio
- Football/Debug

Tên folder chỉ là quy ước tổ chức; có thể điều chỉnh theo project thực tế.

## 5. Prototype milestones

### M0 — Project opens and builds
- Tạo project C++.
- Mở Editor.
- Compile Development Editor build.
- Chạy empty test map.
- Commit project skeleton và .gitignore.

**Pass:** project mở và build được sau khi clone trên cùng máy.

### M1 — Pitch, camera and one controllable player
- Sân phẳng có kích thước/đường biên tham chiếu.
- Camera góc broadcast/test camera.
- Một cầu thủ placeholder.
- Di chuyển, tăng tốc, giảm tốc, đổi hướng.
- Debug hiển thị velocity và acceleration.

**Pass:** điều khiển mượt, không trượt/giật bất thường; thông số có thể tinh chỉnh.

### M2 — Ball behavior
- Bóng có vị trí, vận tốc và spin state.
- Test lăn, nảy, ma sát, va chạm.
- Các cú chạm bóng có thể tái lập.
- Test chuyền sệt, chuyền bổng và sút.
- So sánh physics-driven với hybrid ball model.

**Pass:** bóng có quỹ đạo nhất quán, kiểm soát được và không xuyên sân/cầu thủ trong các test cơ bản.

### M3 — Player-ball interaction
- Đỡ bóng.
- Chuyền.
- Sút.
- Chạm bước một.
- Chuyển quyền kiểm soát bóng.

**Pass:** input và kết quả xử lý bóng liên hệ rõ ràng; animation không tự quyết định quyền sở hữu bóng.

### M4 — Small AI scenario
- Một đồng đội chạy vào khoảng trống/hỗ trợ.
- Một đối thủ áp sát và tranh chấp.
- Có debug trạng thái/ý định AI.
- Có thể thay đổi một chỉ đạo để quan sát hành vi khác.

**Pass:** quyết định có thể giải thích và không dao động vô hạn giữa các hành động.

### M5 — Scale test
Tăng số lượng cầu thủ theo từng nấc: 1, 2, 5, 11 và 22. Đo:
- Average frame time và 1% low.
- Game thread / render thread / GPU time.
- CPU, GPU và memory use.
- Số AI update mỗi giây.
- Collision/physics cost.

**Pass:** 22 cầu thủ hoạt động trong cảnh test và đạt performance target được xác nhận sau khi biết cấu hình PC cụ thể.

## 6. Thiết kế kỹ thuật cần giữ
- Simulation state là nguồn dữ liệu có thẩm quyền; animation chỉ thể hiện.
- Không đặt toàn bộ quyết định AI trong Event Tick của từng Blueprint.
- Team tactics và player skill là hai lớp khác nhau.
- Ball physics phải được test riêng; không mặc định Chaos defaults là football-ready.
- Dùng fixed-step hoặc accumulator cho các phần simulation cần ổn định; render có thể chạy theo frame.
- Random seed và tình huống test phải ghi nhận để tái hiện bug.

## 7. Điều chưa làm trong prototype
Career Mode, season calendar, transfer market, online features, final player database, full stadium crowd, commentary, broadcast polish và licensed content.

## 8. Asset policy
- Bắt đầu với placeholder meshes và vật liệu đơn giản.
- Không đưa asset lấy từ game thương mại khác vào repository.
- Dùng asset tự tạo hoặc asset có giấy phép rõ ràng.
- Khi thêm Unreal binary assets (.uasset/.umap), cấu hình Git LFS và kiểm tra clone/pull trước khi tăng khối lượng asset.

## 9. Completion checklist
- [ ] Project C++ mở và build.
- [ ] Pitch + player + camera.
- [ ] Chuyển động cầu thủ.
- [ ] Bóng lăn/nảy/bay.
- [ ] Chuyền/nhận/sút.
- [ ] Một đồng đội AI và một đối thủ AI.
- [ ] Debug overlay và repeatable test cases.
- [ ] Benchmark 22 cầu thủ.
- [ ] Review ADR engine dựa trên kết quả.
