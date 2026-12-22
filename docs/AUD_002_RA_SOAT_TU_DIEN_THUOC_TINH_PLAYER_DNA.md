<!-- DOC-016 | AUD-002 — Rà soát và chuẩn hóa từ điển thuộc tính Player DNA | Phiên bản 0.1.0 | BẢN RÀ SOÁT, CHỜ DUYỆT | 2026-12-22 -->

# DOC-016 — AUD-002: Rà soát và chuẩn hóa từ điển thuộc tính Player DNA

- Mã: DOC-016
- Phiên bản: 0.1.0
- Trạng thái: ĐÃ RÀ SOÁT CẤU TRÚC; KIẾN NGHỊ CHUẨN HÓA CHỜ DUYỆT
- Ngày: 2026-12-22
- Đầu vào: workbook V1.1 đã duyệt; DOC-011 v1.0.1; DOC-012 v1.0.1; DOC-014 v1.0.0.
- Phạm vi: 88 thuộc tính trong sheet 04; đối chiếu taxonomy Player DNA chín nhóm; rà ranh giới với kỹ năng, đặc tính, archetype, hành vi AI và trạng thái phong độ.

## 1. Kết luận

Sheet 04 hiện có 88 thuộc tính, mã riêng không trùng trong phạm vi danh mục và được chia thành chín nhóm. Tuy nhiên, 88/88 dòng đang dùng cùng một mẫu định nghĩa đo lường và cùng một mẫu phân biệt thuộc tính gần nghĩa. Vì vậy tên/mã đã tồn tại nhưng chưa có định nghĩa thao tác riêng, chưa đủ điều kiện làm dữ liệu chuẩn, chấm chỉ số cầu thủ hoặc kết nối trực tiếp với mô phỏng.

AUD-002 được chia thành các bước: (1) kiểm kê và phân lớp khái niệm; (2) xác định ranh giới/đề xuất hợp nhất hoặc tách; (3) viết định nghĩa thao tác, thang đo và chiều giá trị; (4) liên kết subsystem và scenario test; (5) cập nhật workbook và tài liệu sau khi các đề xuất thiết kế được duyệt.

## 2. Kiểm kê hiện trạng

| Nhóm trong workbook | Số thuộc tính |
|---|---:|
| Kỹ thuật | 19 |
| Thể chất | 11 |
| Tư duy & tâm lý | 11 |
| Tấn công | 8 |
| Phòng ngự | 9 |
| Thủ môn | 10 |
| Tương tác bóng | 7 |
| Chuyển động | 8 |
| Thể trạng & ổn định | 5 |
| **Tổng** | **88** |

Các trường hiện có: mã nhóm, tên nhóm, mã thuộc tính, tên thuộc tính, định nghĩa đo lường, phân biệt thuộc tính gần nghĩa, thang đo và ghi chú.

## 3. Phát hiện chính

1. **Định nghĩa không đặc thù:** 88/88 dòng lặp một câu định nghĩa chung và một câu phân biệt chung. Chưa mô tả đại lượng đo, điều kiện quan sát, tình huống biên hoặc cách phân biệt.
2. **Thang 0–99 thiếu điểm neo:** chưa định nghĩa ý nghĩa các mức, chiều tốt/xấu, vai trò/vị trí, độ tin cậy và quy tắc chuyển dữ liệu thực sang điểm game.
3. **Taxonomy chưa đồng bộ:** workbook dùng “Thể trạng & ổn định”, trong khi taxonomy chín nhóm được duyệt ở DEC-019/DOC-011 là “Phong độ”. Cần phân lớp lại, không tự ý đổi taxonomy đã duyệt.
4. **Trộn năng lực và trạng thái:** độ ổn định phong độ, độ sắc bén thi đấu, mức nhạy với phong độ và chống chịu mệt mỏi không nhất thiết cùng bản chất với năng lực nền theo mùa.
5. **Thuộc tính rủi ro:** “Nguy cơ chấn thương” có chiều diễn giải ngược (nguy cơ thấp thường tốt hơn) và có thể cần mô hình rủi ro riêng thay vì thang năng lực.
6. **Chồng lấn tiềm năng:** các cụm ở mục 4 cần được định nghĩa/kiểm thử trước khi quyết định giữ riêng, đổi tên, tách hoặc hợp nhất.
7. **Thiếu liên kết mô phỏng:** chưa có subsystem tiêu thụ thuộc tính, điều kiện tác động, yếu tố gây nhiễu, telemetry và scenario test.

## 4. Các cụm cần phân biệt

| Cụm | Ranh giới cần làm rõ |
|---|---|
| Kiểm soát bóng / Chạm bước một / Khống chế bóng gần | Năng lực điều khiển tổng quát, chất lượng lần chạm đầu và khả năng giữ bóng trong vùng gần có phải các đại lượng riêng? |
| Bình tĩnh / Phán đoán / Ra quyết định / Nhận thức / Nhận thức không gian | Tách nhận biết thông tin, ước lượng tình huống, lựa chọn hành động và ổn định dưới áp lực. |
| Tăng tốc / Sức bùng nổ / Tốc độ bước đầu | Phân biệt gia tốc vật lý, khả năng tạo lực nhanh và hiệu quả bước đầu; tránh đo cùng một hiện tượng nhiều lần. |
| Chọn vị trí tấn công / Di chuyển không bóng / Canh thời điểm chạy chỗ / Khai thác khoảng trống | Phân biệt chất lượng vị trí, hành vi di chuyển, thời điểm khởi chạy và nhận diện khoảng trống. |
| Độ ổn định phong độ / Độ sắc bén thi đấu / Mức nhạy với phong độ | Phân biệt độ biến động, trạng thái sẵn sàng/nhịp thi đấu và mức phản ứng với biến động phong độ. |
| Nhận thức phòng ngự / Cắt đường chuyền / Giữ vị trí / Tư duy áp sát | Phân biệt nhận biết nguy cơ, hành động cắt tuyến, duy trì cấu trúc và quyết định gây áp lực. |
| Phản xạ thủ môn / Phán đoán thủ môn / Chọn vị trí thủ môn / Đối mặt | Phân biệt phản ứng sau khi bóng được sút, dự đoán trước cú sút, vị trí ban đầu và xử lý tình huống một đối một. |

Không kết luận các mục trên là trùng nhau chỉ dựa vào tên. Quyết định hợp nhất/tách cần căn cứ định nghĩa thao tác và test có khả năng phân biệt.

## 5. Quy tắc chuẩn hóa đề xuất

Mỗi thuộc tính cần có tối thiểu:
- ID ổn định, tên chuẩn tiếng Việt và alias/thuật ngữ tiếng Anh nếu cần.
- Nhóm DNA đã duyệt và loại khái niệm: năng lực nền, trạng thái, rủi ro hoặc mô tả.
- Định nghĩa thao tác: đại lượng nào, trong tình huống nào, quan sát/đo bằng cách nào.
- Chiều giá trị: HIGHER_IS_BETTER, LOWER_IS_BETTER, STATE_VALUE hoặc DESCRIPTIVE.
- Thang/đơn vị và điểm neo; không mặc định mọi đại lượng dùng 0–99.
- Điều kiện đo, yếu tố gây nhiễu, giới hạn và cách phân biệt với thuộc tính gần nghĩa.
- Nguồn dữ liệu, độ tin cậy, thời điểm/mùa áp dụng và trạng thái xác minh.
- Subsystem mô phỏng sử dụng, cơ chế tác động và scenario test.

### 5.1. Phân lớp dữ liệu

- **Năng lực nền theo mùa:** tương đối ổn định, thuộc Player Season Profile.
- **Trạng thái ngắn hạn:** phong độ, độ sắc bén, mệt mỏi và trạng thái theo trận/giai đoạn; phải có thời điểm và cơ chế suy giảm/phục hồi.
- **Rủi ro:** nguy cơ chấn thương hoặc rủi ro khác; mô hình riêng, có chiều và xác suất/điều kiện rõ.
- **Kỹ năng:** hành động/động tác cầu thủ có thể thực hiện; không đồng nhất với năng lực nền.
- **Đặc tính/sở trường:** xu hướng nổi bật kích hoạt theo bối cảnh; không phải buff vô điều kiện.
- **Archetype/xu hướng hành vi:** lớp mô tả phong cách; không thay thế thuộc tính và không được suy diễn từ hình thể.
- **Hành vi AI/chiến thuật:** quyết định hoặc nhiệm vụ trong tình huống; không biến thành thuộc tính cầu thủ nếu bản chất là logic hệ thống.

## 6. Nguyên tắc thang đo

Thang 0–99 hiện tại chỉ được xem là thang game dự kiến, chưa có điểm neo và không phải đơn vị vật lý. Không dùng một thang chung cho đại lượng có bản chất khác nhau. Thuộc tính vật lý có thể cần đơn vị SI hoặc đại lượng đo được; năng lực mô phỏng có thể dùng điểm chuẩn hóa; trạng thái dùng giá trị có thời gian; rủi ro cần chiều và xác suất phù hợp. Chuyển đổi sang điểm game chỉ thực hiện sau khi xác định nguồn, độ tin cậy và hiệu chuẩn.

## 7. Liên kết với AI và Simulation

Theo DOC-012, thuộc tính chỉ được tác động qua subsystem hợp lệ:
- Perception/Situation Assessment: nhận thức, quan sát, phán đoán và ước lượng.
- Decision: lựa chọn hành động theo vai trò, chiến thuật, DNA và tình huống.
- Action Execution: chất lượng thực thi chuyền, sút, rê, tranh chấp, thủ môn và vận động.
- Team Coordination: giữ vị trí, bọc lót, pressing và phối hợp; phải phân biệt năng lực cá nhân với chỉ dẫn HLV.
- State/Condition: mệt mỏi, độ sắc bén, phong độ và hồi phục theo thời gian.

Mỗi liên kết phải nêu được thuộc tính ảnh hưởng biến nào, trong điều kiện nào, không ảnh hưởng biến nào, và test nào chứng minh khác biệt. Không cộng trực tiếp điểm thuộc tính vào kết quả hành động nếu chưa có mô hình nhân quả/kiểm thử.

## 8. Trạng thái quyết định

- ĐÃ DUYỆT: taxonomy chín nhóm Player DNA (DEC-019), nguyên tắc PSCIS bốn tầng và AI nhận thức giới hạn (DEC-021).
- CHƯA ĐƯỢC DUYỆT: thay đổi tên/ranh giới nhóm, danh sách thuộc tính cuối cùng, hợp nhất/tách/loại bỏ thuộc tính, điểm neo 0–99, trọng số OVR và công thức tác động.
- CHỜ KIỂM CHỨNG: nguồn dữ liệu cầu thủ, phép đo, hiệu chuẩn, subsystem, scenario test và cân bằng.
- Workbook V1.2 kèm theo chỉ bổ sung trang ghi nhận AUD-002; không thay thế sheet 04 và không phải từ điển đã nghiệm thu.

## 9. Bước tiếp theo

1. Lập bảng phân loại toàn bộ 88 thuộc tính theo lớp năng lực/trạng thái/rủi ro/kỹ năng/hành vi.
2. Đề xuất từ điển chuẩn theo từng nhóm, bắt đầu từ Kỹ thuật, Thể chất và Tư duy.
3. Viết định nghĩa thao tác và ranh giới cho các cụm chồng lấn.
4. Thiết kế thang đo/điểm neo và ánh xạ nguồn.
5. Liên kết với subsystem và scenario test; chỉ sau đó mới đề xuất OVR.
