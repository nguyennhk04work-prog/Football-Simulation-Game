<!-- DOC-008 | Thiết lập môi trường phát triển | Phiên bản 1.0.1 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# Windows Development Setup

## 1. Trước khi cài
Epic công bố mức phần cứng khuyến nghị cho phát triển Unreal Engine gồm Windows 11, CPU Intel/AMD quad-core 2.5 GHz trở lên, RAM 32 GB và GPU DirectX 12 với VRAM từ 8 GB. Đây là mức tham khảo của engine, không phải cam kết cấu hình đủ cho mọi project.

Nguồn: https://dev.epicgames.com/documentation/unreal-engine/hardware-and-software-specifications-for-unreal-engine

Người dùng đã chọn PC cấu hình cao, nhưng cần lấy thông số thật (CPU, GPU, RAM, dung lượng SSD) trước khi chốt scalability và performance target.

## 2. Phần mềm cần chuẩn bị
1. Epic Games Launcher — cài Unreal Engine 5.9.
2. Toolchain C++ trên Windows tương thích với UE 5.9; chọn workload Desktop development with C++ và Game development with C++ theo hướng dẫn chính thức của Epic/Visual Studio.
3. Git for Windows.
4. Git LFS — dùng cho asset nhị phân lớn của Unreal.
5. Figma — để thiết kế UI sau khi luồng gameplay cơ bản được xác minh.

Không cần cài tất cả plugin marketplace lúc đầu. Giữ project càng gọn càng tốt.

## 3. Tạo project
Dùng thiết lập ở docs/PROTOTYPE_PLAN.md: Games → Blank → C++ → Desktop → High → Starter Content Off → Ray Tracing Off cho prototype gameplay.

Tên project đề xuất: FootballSim.

## 4. Git hygiene
Không commit các thư mục/generated files như:
- Binaries/
- Intermediate/
- Saved/
- DerivedDataCache/
- .vs/

Commit các thành phần project cần thiết:
- Config/
- Content/ (qua Git LFS khi có binary assets phù hợp)
- Source/
- Plugins/ nếu là plugin do dự án quản lý
- .uproject
- .gitignore và docs/

Không lưu token, password, API key hoặc thông tin cá nhân trong repository.

## 5. First build checklist
- [ ] Unreal Editor mở được project.
- [ ] C++ project compile thành công.
- [ ] Empty map chạy được.
- [ ] Đóng Editor, mở lại và build lại được.
- [ ] Git status không liệt kê thư mục generated/khổng lồ.
- [ ] Clone repository sạch và xác minh project mở lại được.

## 6. Thông tin cần ghi nhận cho tuning
- CPU model.
- GPU model và VRAM.
- RAM capacity.
- SSD free space.
- Display resolution/refresh rate.
- Windows version.

Không bật Lumen/Nanite/ray tracing chỉ vì PC mạnh. Chỉ bật các tính năng presentation khi đã xác định chúng cần thiết và đo được chi phí hiệu năng.
