# ADR-0001: Lựa chọn game engine

- **Trạng thái:** Proposed — Unreal Engine 5.9 cho prototype; chưa khóa engine cuối cùng.
- **Ngày cập nhật:** 2026-12-22.
- **Phạm vi:** game bóng đá 3D offline trên PC.

## Quyết định đề xuất
Dùng **Unreal Engine 5.9** để xây dựng prototype kỹ thuật đầu tiên. Chỉ khóa engine sau khi prototype đạt tiêu chí về gameplay feel, mô phỏng bóng, animation, AI, hiệu năng và khả năng phát triển/bảo trì.

Unreal Engine 5.9 được Epic công bố ngày 10/12/2026. Unity 6.7 LTS được Unity công bố ngày 09/12/2026; cả hai đều là nhánh phát hành mới tại thời điểm đánh giá. Không phụ thuộc vào các tính năng được đánh dấu Experimental trong prototype nền. (Nguồn: https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available ; https://unity.com/blog/unity-6.7-lts-is-now-available)

## Vì sao ưu tiên Unreal
- Bộ công cụ animation nhân vật gồm Skeletal Mesh, Animation Blueprint, locomotion, Motion Warping và mẫu Motion Matching.
- Chaos Physics hỗ trợ rigid-body dynamics và các dạng tương tác vật lý.
- Behavior Tree/Blackboard và Blueprint cung cấp công cụ trực quan để thử nghiệm, debug hành vi AI.
- Hệ sinh thái 3D thời gian thực phù hợp định hướng PC có chất lượng hình ảnh cao.

Các công nghệ engine này chỉ là nền tảng. Gameplay bóng đá, AI chiến thuật, điều khiển, mô hình trạng thái bóng và luật thi đấu vẫn phải được thiết kế riêng.

## Vì sao Unity vẫn là lựa chọn thay thế
- C# phù hợp với workflow lập trình ứng dụng và gameplay.
- Unity 6.7 LTS có chu kỳ hỗ trợ LTS được công bố hai năm.
- Có hệ sinh thái lớn và công cụ 3D/animation/physics đủ để xây dựng game thể thao.

Nếu Unreal không đáp ứng mục tiêu hiệu năng, cảm giác điều khiển, workflow hoặc khả năng duy trì dự án, Unity vẫn là phương án thay thế hợp lệ.

## So sánh và giấy phép
- Unreal: Epic công bố cơ chế royalty cho game; 5% áp dụng trên phần doanh thu vòng đời vượt 1 triệu USD, với các ngoại lệ được nêu trong điều khoản, bao gồm doanh thu qua Epic Games Store.
- Unity Personal: đủ điều kiện khi doanh thu và vốn huy động trong 12 tháng dưới 200.000 USD. Unity cho biết Runtime Fee đã bị hủy.

Các ngưỡng và điều khoản có thể thay đổi; phải kiểm tra lại điều khoản chính thức trước khi phát hành thương mại.
Nguồn: https://www.unrealengine.com/license ; https://unity.com/products/unity-personal ; https://unity.com/blog/unity-is-canceling-the-runtime-fee

## Tiêu chí khóa engine
1. Chuyển động cầu thủ: tăng tốc, giảm tốc, đổi hướng, xoay thân và xử lý bóng.
2. Mô phỏng bóng: chuyền sệt/bổng, sút, nảy, xoáy, ma sát, va chạm.
3. Animation: blend, IK, chuyển trạng thái và đồng bộ với gameplay.
4. AI: chọn vị trí, hỗ trợ, áp sát, giữ cự ly và xử lý theo vai trò.
5. Performance: đo tăng dần tới 22 cầu thủ trên cùng phần cứng.
6. Maintainability: debug, test, code organization và thời gian triển khai.

## Hệ quả tạm thời
- Prototype bắt đầu bằng Unreal Engine 5.9.
- C++ dùng cho mô hình domain/simulation quan trọng; Blueprint dùng cho thử nghiệm, orchestration và presentation.
- Không bật hoặc phụ thuộc tính năng Experimental để xây nền tảng cốt lõi.
- Không coi engine physics mặc định là mô hình bóng đá hoàn chỉnh.
- Giữ gameplay/data model đủ tách biệt để có thể thay engine nếu prototype thất bại.
