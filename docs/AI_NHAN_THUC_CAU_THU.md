<!-- DOC-012 | Đặc tả AI nhận thức và quyết định cầu thủ | Phiên bản 1.0.1 | NGUYÊN TẮC ĐÃ DUYỆT | 2026-12-22 -->

# DOC-012 — Bộ máy AI nhận thức và quyết định cầu thủ

- Mã: DOC-012
- Phiên bản: 1.0.1
- Trạng thái: NGUYÊN TẮC AI ĐÃ DUYỆT; THUẬT TOÁN VÀ THAM SỐ CHỜ PROTOTYPE
- Ưu tiên thiết kế: Cao
- Liên quan: DOC-002, DOC-003, DOC-011.

## Trạng thái quyết định
Người dùng đã duyệt nguyên tắc AI nhận thức giới hạn, scan sân, quyết định từ chiến thuật HLV + Player DNA + tình huống và sai số có nguyên nhân (DEC-021) ngày 2026-12-22. Các ngưỡng, công thức, tần suất scan, kích thước vùng quan sát, thuật toán và benchmark vẫn chờ prototype.

## 1. Nguyên tắc

AI chỉ được quyết định dựa trên thông tin mà cầu thủ có thể nhận biết hợp lý. Không dùng toàn tri về vị trí đối thủ/đồng đội hoặc trạng thái ẩn. Cầu thủ có thể quan sát thiếu, đánh giá sai, xử lý chậm và mắc lỗi.

## 2. Vòng lặp nhận thức

1. **Quan sát:** tạo vùng quan sát theo hướng nhìn, góc nhìn, khoảng cách, vật cản, tốc độ quay đầu, trạng thái cơ thể và mức tập trung.
2. **Quét sân:** thực hiện scan trước khi nhận bóng khi có thời gian/cơ hội; scan cập nhật bộ nhớ tình huống chứ không tự động biết mọi thứ.
3. **Ước lượng:** duy trì belief/state estimate về vị trí, tốc độ, hướng di chuyển và nguy cơ của các đối tượng đã quan sát.
4. **Diễn giải:** xác định vai trò, chiến thuật HLV, pha bóng, áp lực, phương án chuyền/chạy/giữ bóng.
5. **Ra quyết định:** đánh giá hành động theo DNA cá nhân, kỹ năng, chân thuận, thể lực, trạng thái tâm lý/áp lực nếu được mô hình hóa và mục tiêu chiến thuật.
6. **Thực thi:** chuyển hành động thành lệnh vận động/kỹ thuật; kết quả phụ thuộc năng lực và điều kiện vật lý.
7. **Đánh giá lại:** cập nhật nhận thức sau khi tình huống thay đổi.

## 3. Ba nguồn quyết định

- **Chiến thuật HLV:** vai trò, cấu trúc đội, cự ly, pressing, hướng triển khai và ưu tiên.
- **Player DNA:** khả năng nhận biết, kỹ năng, xu hướng, sở trường và giới hạn thể chất/kỹ thuật.
- **Tình huống sân:** bóng, đồng đội/đối thủ đã quan sát, không gian, thời gian, áp lực và luật.

Không để một nguồn duy nhất quyết định tuyệt đối.

## 4. Mô hình sai số

Sai số nên phát sinh từ các thành phần riêng, không phải random vô nghĩa:
- Sai số nhận thức: đối tượng chưa được quan sát hoặc ước lượng sai.
- Sai số dự đoán: đọc sai hướng/tốc độ tiếp theo.
- Sai số lựa chọn: ưu tiên phương án không tối ưu.
- Sai số thực thi: chuyền/sút/chạm bóng lệch do kỹ năng, tư thế, áp lực và chân thuận.
- Độ trễ: thời gian nhận biết, quyết định và chuyển động.

Các yếu tố điều chỉnh có thể gồm thuộc tính tư duy/kỹ thuật, kinh nghiệm, thể lực, áp lực đối thủ, góc cơ thể và chất lượng đường nhìn. Phải ghi seed/log để tái hiện tình huống kiểm thử.

## 5. Contextual Advantage

Sở trường/đặc tính chỉ kích hoạt khi điều kiện thực tế thỏa mãn. Ví dụ: xoay trở trong không gian hẹp, che chắn khi tranh chấp vai, đọc đường chuyền. Cần đo tác động bằng scenario tests và không cộng thẳng vào mọi hành động.

## 6. Kiến trúc subsystem

- Perception: visibility, scan, memory, belief state.
- Situation Assessment: threat, space, passing lanes, support options.
- Decision: utility/consideration scoring theo role và tactical intent.
- Action Execution: locomotion, ball control, pass, shot, tackle.
- Team Coordination: assignment, cover, line compactness, pressing trigger.
- Debug/Telemetry: lý do chọn hành động, thông tin đã thấy, độ tin cậy, sai số và kết quả.

## 7. Kiểm thử tối thiểu

- Cầu thủ không phản ứng với đối thủ ngoài vùng nhận biết nếu không có thông tin truyền từ đồng đội/hệ thống hợp lệ.
- Scan làm tăng chất lượng ước lượng trong các tình huống có thời gian quan sát.
- Áp lực, góc cơ thể và chân thuận ảnh hưởng thực thi theo cách đo được.
- Cầu thủ có thể mắc lỗi nhưng không mắc lỗi ngẫu nhiên vô cớ.
- Thay đổi Player DNA và chiến thuật HLV tạo ra khác biệt có thể giải thích.
- Cùng seed và cùng điều kiện test phải tái hiện đủ tốt để debug; chưa cam kết deterministic lockstep đa nền tảng.

## 8. Nhóm cầu thủ thử nghiệm

Các archetype/tên cầu thủ Messi, Modrić, Haaland, De Bruyne và Van Dijk được người dùng nêu làm nhóm mục tiêu. Trước khi dùng dữ liệu hoặc hình ảnh likeness trong sản phẩm, phải xác minh danh tính, mùa, nguồn và quyền sử dụng. Không tự gán chỉ số khi chưa xác minh dữ liệu.

## 9. Trạng thái

Nguyên tắc thiết kế đã được duyệt theo DEC-021. Đặc tả thuật toán, ngưỡng, tần suất scan, kích thước vùng quan sát và tiêu chí benchmark vẫn CHỜ PROTOTYPE; chưa được coi là implementation hoàn tất.
