# ADR-0001: Lựa chọn game engine

- **Trạng thái:** ĐÃ DUYỆT — Unreal Engine 5.9 cho prototype (DEC-011; phạm vi được hợp nhất vào DEC-026).
- **Ngày cập nhật:** 2026-12-25.
- **Phạm vi:** game bóng đá 3D offline trên PC; quyết định này khóa engine cho giai đoạn prototype, không tự động là nghiệm thu hoặc khóa engine thương mại cuối cùng.

## Quyết định

Dùng **Unreal Engine 5.9** làm engine chính thức để xây dựng prototype kỹ thuật của Dự án Hồi Sinh. Quyết định này đã được người dùng phê duyệt trước đó và được ghi nhận trong sổ đăng ký quyết định tại DEC-011, sau đó hợp nhất phạm vi vào DEC-026. Không còn trạng thái chờ duyệt và không cần yêu cầu người dùng xác nhận lại.

Việc lựa chọn engine cho prototype không thay thế các cổng nghiệm thu về gameplay feel, mô phỏng bóng, animation, AI, hiệu năng và khả năng phát triển/bảo trì. Các cổng này dùng để đánh giá mức độ đáp ứng của prototype và quyết định phạm vi engine sản phẩm cuối cùng; chúng không làm mất hiệu lực quyết định Unreal Engine 5.9 cho prototype.

Unreal Engine 5.9 được Epic công bố ngày 10/12/2026. Unity 6.7 LTS được Unity công bố ngày 09/12/2026; cả hai đều là nhánh phát hành mới tại thời điểm đánh giá. Không phụ thuộc vào các tính năng được đánh dấu Experimental trong prototype nền. (Nguồn: https://www.unrealengine.com/news/unreal-engine-5-9-is-now-available ; https://unity.com/blog/unity-6.7-lts-is-now-available)

## Vì sao ưu tiên Unreal
- Bộ công cụ animation nhân vật gồm Skeletal Mesh, Animation Blueprint, locomotion, Motion Warping và mẫu Motion Matching.
- Chaos Physics hỗ trợ rigid-body dynamics và các dạng tương tác vật lý.
- Behavior Tree/Blackboard và Blueprint cung cấp công cụ trực quan để thử nghiệm, debug hành vi AI.
- Hệ sinh thái 3D thời gian thực phù hợp định hướng PC có chất lượng hình ảnh cao.

Các công nghệ engine này chỉ là nền tảng. Gameplay bóng đá, AI chiến thuật, điều khiển, mô hình trạng thái bóng và luật thi đấu vẫn phải được thiết kế riêng.

## Vì sao Unity vẫn là lựa chọn thay thế về mặt chiến lược
- C# phù hợp với workflow lập trình ứng dụng và gameplay.
- Unity 6.7 LTS có chu kỳ hỗ trợ LTS được công bố hai năm.
- Có hệ sinh thái lớn và công cụ 3D/animation/physics đủ để xây dựng game thể thao.

Unity chỉ là phương án dự phòng chiến lược nếu có quyết định thay đổi engine mới được phê duyệt; không phải lựa chọn đang chờ người dùng quyết định cho prototype hiện tại.

## So sánh và giấy phép
- Unreal: Epic công bố cơ chế royalty cho game; 5% áp dụng trên phần doanh thu vòng đời vượt 1 triệu USD, với các ngoại lệ được nêu trong điều khoản, bao gồm doanh thu qua Epic Games Store.
- Unity Personal: đủ điều kiện khi doanh thu và vốn huy động trong 12 tháng dưới 200.000 USD. Unity cho biết Runtime Fee đã bị hủy.

Các ngưỡng và điều khoản có thể thay đổi; phải kiểm tra lại điều khoản chính thức trước khi phát hành thương mại.
Nguồn: https://www.unrealengine.com/license ; https://unity.com/products/unity-personal ; https://unity.com/blog/unity-is-canceling-the-runtime-fee

## Tiêu chí đánh giá prototype và engine sản phẩm cuối
1. Chuyển động cầu thủ: tăng tốc, giảm tốc, đổi hướng, xoay thân và xử lý bóng.
2. Mô phỏng bóng: chuyền sệt/bổng, sút, nảy, xoáy, ma sát, va chạm.
3. Animation: blend, IK, chuyển trạng thái và đồng bộ với gameplay.
4. AI: chọn vị trí, hỗ trợ, áp sát, giữ cự ly và xử lý theo vai trò.
5. Performance: đo tăng dần tới 22 cầu thủ trên cùng phần cứng.
6. Maintainability: debug, test, code organization và thời gian triển khai.

## Hệ quả
- Unreal Engine 5.9 là engine chính thức của prototype.
- C++ dùng cho mô hình domain/simulation quan trọng; Blueprint dùng cho lắp ráp, thử nghiệm, orchestration và presentation.
- Không bật hoặc phụ thuộc tính năng Experimental để xây nền tảng cốt lõi.
- Không coi engine physics mặc định là mô hình bóng đá hoàn chỉnh.
- Giữ gameplay/data model đủ tách biệt để có thể đánh giá phương án thay thế nếu có bằng chứng kỹ thuật và quyết định mới.
- Việc engine đã được duyệt không đồng nghĩa UBT/UHT, runtime, startup map hoặc packaged build đã được xác minh; từng hạng mục phải có bằng chứng riêng.
