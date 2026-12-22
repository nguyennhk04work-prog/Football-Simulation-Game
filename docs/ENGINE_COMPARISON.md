<!-- DOC-006 | So sánh công cụ phát triển game | Phiên bản 1.0.1 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# Engine Comparison — Unity vs Unreal Engine

- **Đánh giá ngày:** 2026-12-22
- **Bối cảnh:** game bóng đá 3D mô phỏng, offline-first, PC, ưu tiên chất lượng chuyển động/AI/vật lý.
- **Đề xuất:** Unreal Engine 5.9 cho prototype; không khóa vĩnh viễn trước khi đo thử.

## Phiên bản tại thời điểm đánh giá
- Unreal Engine 5.9 được Epic công bố ngày 10/12/2026.
- Unity 6.7 LTS được Unity công bố ngày 09/12/2026; Unity nêu thời gian hỗ trợ LTS hai năm.
- Vì cả hai nhánh vừa có bản phát hành mới, prototype phải tránh phụ thuộc tính năng Experimental và lưu lại phiên bản engine chính xác trong dự án.

Nguồn:
- https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available
- https://unity.com/blog/unity-6.7-lts-is-now-available
- https://unity.com/releases/unity-6

## So sánh theo nhu cầu thực tế

| Hạng mục | Unreal Engine | Unity | Tác động với game |
|---|---|---|---|
| 3D PC chất lượng cao | Bộ công cụ 3D thời gian thực rất mạnh | Đủ khả năng cho 3D chất lượng cao | Cả hai đều làm được; Unreal là ưu tiên hình ảnh |
| Animation nhân vật | Skeletal Mesh, Animation Blueprint, locomotion, Motion Warping; có Game Animation Sample dùng Motion Matching | Mecanim, Animation Rigging và hệ thống package | Unreal có lợi thế về bộ công cụ animation tích hợp và sample tham khảo |
| Vật lý | Chaos Physics, rigid-body dynamics, collision và debug | Physics/PhysX và Unity Physics tùy pipeline | Cả hai cần hiệu chỉnh riêng cho bóng đá |
| AI | Behavior Tree, Blackboard, Blueprint và công cụ AI khác | NavMesh, package AI và C# custom logic | Unreal có lợi thế công cụ trực quan; tactical football vẫn phải tự xây |
| Code | C++ + Blueprint | C# | Unity dễ tiếp cận hơn; Unreal cho phép đưa phần lõi hiệu năng vào C++ |
| Workflow | Editor và Blueprint có nhiều khái niệm, độ dốc học tập cao | C# workflow thường dễ học hơn | Unity dễ bắt đầu; Unreal phù hợp hơn với mục tiêu 3D/animation đã đặt |
| PC cấu hình cao | Khai thác tốt phần cứng hiện đại, nhưng cần profiling | Có thể tối ưu tốt và linh hoạt | Không có engine nào tự bảo đảm FPS; phải đo trên máy thật |
| Offline | Có thể đóng gói game PC và lưu cục bộ | Có thể đóng gói game PC và lưu cục bộ | Cả hai đáp ứng yêu cầu offline |

## Đánh giá ưu/nhược

### Unreal Engine — ưu tiên
**Ưu điểm**
- Animation Blueprint, Motion Matching sample, locomotion, IK/Motion Warping giúp thử nghiệm chuyển động nhân vật.
- Chaos cung cấp bộ công cụ vật lý tích hợp.
- Blueprint và Behavior Tree hỗ trợ prototype/debug trực quan.
- Phù hợp định hướng PC 3D có chất lượng hình ảnh cao.

**Đổi lại**
- C++ và Unreal Editor có độ dốc học tập đáng kể.
- Build, shader compilation và editor có thể tiêu thụ nhiều RAM/CPU/GPU.
- Cần thiết kế kiến trúc cẩn thận để simulation 22 cầu thủ không biến thành hàng loạt Blueprint Tick khó quản lý.
- Không nên bật mọi tính năng đồ họa ngay từ prototype gameplay.

### Unity — phương án thay thế
**Ưu điểm**
- C# dễ tiếp cận và tốc độ vòng lặp code nhanh.
- Unity 6.7 LTS có hỗ trợ LTS được công bố hai năm.
- Hệ sinh thái package và cộng đồng rộng.

**Đổi lại**
- Cần tự tích hợp/chọn nhiều phần trong animation, AI và công cụ mô phỏng.
- Có thể làm game bóng đá chất lượng cao, nhưng không có lợi thế rõ ràng hơn Unreal đối với mục tiêu animation/3D PC của dự án này.

## Giấy phép — cần biết trước khi thương mại hóa
- **Unreal Engine:** trang licensing của Epic nêu game chịu royalty 5% trên phần doanh thu vòng đời vượt 1 triệu USD, cùng các điều kiện và ngoại lệ hiện hành; doanh thu Epic Games Store được nêu là royalty-free.
- **Unity Personal:** dành cho cá nhân/tổ chức nhỏ có doanh thu và vốn huy động dưới 200.000 USD trong 12 tháng gần nhất. Unity thông báo Runtime Fee đã bị hủy.

Nguồn chính thức:
- https://www.unrealengine.com/license
- https://unity.com/products/unity-personal
- https://unity.com/blog/unity-is-canceling-the-runtime-fee

Các điều khoản có thể thay đổi; phải kiểm tra lại trước khi phát hành thương mại.

## Kết luận
**Unreal Engine 5.9 là lựa chọn được đề xuất cho prototype.** Lý do chính là độ phù hợp của bộ công cụ 3D, animation và AI trực quan với một game bóng đá PC mô phỏng.

Unity vẫn là phương án dự phòng nếu prototype cho thấy Unreal quá nặng, quá khó duy trì hoặc không đạt cảm giác điều khiển/hiệu năng yêu cầu.

Quyết định cuối cùng chỉ được khóa sau khi prototype đo:
1. Player movement và animation.
2. Ball physics và ball interaction.
3. AI cơ bản.
4. 22 cầu thủ trên sân.
5. Frame time, CPU, GPU và bộ nhớ trên PC mục tiêu.
