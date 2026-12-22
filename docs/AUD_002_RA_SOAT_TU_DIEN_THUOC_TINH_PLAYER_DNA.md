<!-- DOC-016 | AUD-002 — Rà soát và chuẩn hóa từ điển thuộc tính Player DNA | Phiên bản 0.7.0 | BẢN RÀ SOÁT, CHỜ DUYỆT | 2026-12-22 -->

# DOC-016 — AUD-002: Rà soát và chuẩn hóa từ điển thuộc tính Player DNA

- Mã: DOC-016
- Phiên bản: 0.7.0
- Trạng thái: AUD-002 ĐANG TRIỂN KHAI; NHÓM KỸ THUẬT, THỂ CHẤT, TƯ DUY & TÂM LÝ, TẤN CÔNG, PHÒNG NGỰ VÀ THỦ MÔN CÓ BẢN NHÁP CHỜ DUYỆT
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

## 10. AUD-002 — nhóm Kỹ thuật: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.

Đã lập định nghĩa thao tác riêng cho 19/19 thuộc tính Kỹ thuật trong workbook, kèm ranh giới gần nghĩa, phân lớp, chiều giá trị, subsystem mô phỏng dự kiến và scenario test. Bản đầy đủ nằm trong workbook V1.3, sheet `18_AUD002_KY_THUAT`.

Các ranh giới quan trọng:
- **Kiểm soát bóng** = duy trì quyền sở hữu qua pha dẫn bóng/áp lực; **Chạm bước một** = chất lượng lần chạm đầu sau khi nhận; **Khống chế bóng gần** = duy trì bóng trong vùng thao tác sát cơ thể; **Rê bóng** = thực thi vượt/loại bỏ đối thủ.
- **Tầm nhìn chuyền bóng** = nhận biết/đánh giá phương án; **Chuyền ngắn/dài, Chọc khe, Tạt bóng** = chất lượng thực thi từng dạng đường bóng.
- **Dứt điểm** = thực thi cú sút thông thường; **Sút xa** = nhiệm vụ sút ngoài vòng cấm; **Lực sút** = vận tốc bóng đầu ra; **Vô-lê/Đánh đầu** = dạng tiếp xúc đặc thù.
- **Đá phạt** và **Phạt đền** là tình huống cố định riêng; không suy diễn kết quả từ tỷ lệ ghi bàn thô nếu không hiệu chỉnh bối cảnh.
- **Khả năng dùng chân không thuận** được cảnh báo có thể không phù hợp biểu diễn bằng một scalar; cần đánh giá theo từng nhóm hành động (chuyền/sút/rê).

### 10.1. Các điểm chưa chốt
1. Điểm game 0–99 chỉ là lớp chuẩn hóa dự kiến; chưa có điểm neo hoặc mapping từ dữ liệu thực.
2. Một số thuộc tính cần kiểm tra tương quan và tính phân biệt bằng scenario/telemetry, đặc biệt kiểm soát bóng–khống chế gần–chạm bước một; chuyền–tầm nhìn; dứt điểm–sút xa–lực sút.
3. Đá phạt có thể cần tách đá phạt trực tiếp sút cầu môn và đá phạt treo bóng nếu test cho thấy hai năng lực khác biệt đáng kể.
4. Khả năng dùng chân không thuận có thể cần mô hình hai chân hoặc modifier theo hành động thay vì một điểm duy nhất.
5. Chưa gán trọng số OVR; chưa tạo hiệu ứng cộng điểm trực tiếp vào kết quả trận.

### 10.2. Điều kiện chấp nhận thiết kế
- Hai thuộc tính liền kề phải tạo ra kết quả khác nhau trong ít nhất một scenario được kiểm soát.
- Mỗi thuộc tính phải có tác động xác định lên biến mô phỏng, có giới hạn và không nhân đôi tác động của thuộc tính khác.
- Chất lượng thực thi phải được tách khỏi nhận thức, quyết định, vị trí, chất lượng cơ hội và năng lực đồng đội.
- Kết quả phải kiểm tra được bằng telemetry; không dùng cảm nhận chủ quan làm tiêu chí duy nhất.


## 11. AUD-002 — nhóm Thể chất: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.

Đã lập định nghĩa thao tác riêng cho 11/11 thuộc tính Thể chất trong workbook V1.4, sheet `19_AUD002_THE_CHAT`. Mỗi thuộc tính có ranh giới gần nghĩa, phân lớp dữ liệu, chiều giá trị, subsystem mô phỏng dự kiến, scenario test phân biệt và ghi chú đo lường. Sheet gốc `04_TU_DIEN_THUOC_TINH` được giữ nguyên.

### 11.1. Ranh giới khái niệm trọng yếu

- **Tăng tốc** đo khả năng tăng vận tốc ở đoạn đầu; **Tốc độ tối đa** đo vận tốc đỉnh sau khi có đủ quãng chạy.
- **Sức mạnh** đo khả năng tạo/chống lực; **Sức bùng nổ** đo tốc độ phát triển lực trong thời gian ngắn; **Tăng tốc** là kết quả vận động chạy, không phải phép đo thay thế cho hai năng lực trên.
- **Nhanh nhẹn** tập trung giảm tốc/đổi hướng/tái tăng tốc; **Phối hợp cơ thể** tập trung điều phối thời điểm và quan hệ giữa các phân đoạn cơ thể; **Thăng bằng** tập trung duy trì/khôi phục ổn định tư thế.
- **Sức bật** là năng lực bật và tiếp đất; không đồng nhất với kỹ năng **Đánh đầu**.
- **Thể lực** là khả năng chịu tải và duy trì hiệu suất trong giai đoạn dài; **Khả năng hồi phục** là tốc độ phục hồi sau tải hoặc giữa các đợt gắng sức.
- **Độ linh hoạt** phải đo biên độ vận động chức năng; biên độ lớn hơn không mặc nhiên tốt hơn và có thể cần lưu theo từng khớp/vùng cơ thể.

### 11.2. Các điểm chưa chốt và rủi ro cần kiểm chứng

1. **Tăng tốc – Sức bùng nổ – Sức mạnh** có quan hệ sinh cơ học và tương quan cao; phải chứng minh giá trị phân biệt qua test, tránh nhân đôi tác động trong mô phỏng.
2. **Nhanh nhẹn – Phối hợp cơ thể – Thăng bằng** cần scenario riêng để xác định biến đầu ra khác nhau; không dùng một điểm tổng quát cho mọi hành vi vận động.
3. **Thể lực – Khả năng hồi phục** phải được kiểm tra bằng bài test tải lặp và khoảng nghỉ chuẩn hóa; không dùng tổng quãng đường chạy làm đại diện duy nhất.
4. **Độ linh hoạt** không nên thưởng tuyến tính theo biên độ cực đại; cần xác định vùng chức năng và ngưỡng phù hợp nhiệm vụ.
5. Các đại lượng vật lý nên giữ đơn vị đo thực (m/s, s, m/s², N, cm, độ...) trước khi cân nhắc ánh xạ sang điểm game. Không giả định mọi thuộc tính có cùng thang đo 0–99.
6. Phân lớp “Năng lực nền theo mùa” là đề xuất cho cả 11 mục; trạng thái mệt mỏi/hồi phục thực tế vẫn phải được mô hình hóa riêng theo thời gian, lịch thi đấu và tải vận động.

### 11.3. Điều kiện chấp nhận thiết kế

- Scenario phải kiểm soát mặt sân, giày, khối lượng cơ thể, tư thế xuất phát, hướng lực, thời gian nghỉ và các yếu tố gây nhiễu liên quan.
- Mỗi thuộc tính phải có phép đo hoặc proxy có thể lặp lại; ghi rõ sai số và điều kiện áp dụng.
- Các cặp thuộc tính có tương quan phải chứng minh được khả năng phân biệt; nếu không, xem xét hợp nhất hoặc đổi cấu trúc biểu diễn sau khi có bằng chứng.
- Trait thể chất chỉ cung cấp năng lực nền; fatigue, recovery state và injury state trong trận là biến trạng thái riêng, không được ghi đè vào hồ sơ mùa.
- Chưa gán trọng số OVR và chưa cộng trực tiếp điểm thuộc tính vào kết quả trận đấu.


## 12. AUD-002 — nhóm Tư duy & tâm lý: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.

Đã lập định nghĩa thao tác cho 11/11 thuộc tính Tư duy & tâm lý trong workbook V1.5, sheet `20_AUD002_TU_DUY_TAM_LY`. Mỗi thuộc tính có ranh giới gần nghĩa, phân lớp dữ liệu, chiều giá trị, subsystem mô phỏng dự kiến, scenario test phân biệt và ghi chú đo lường. Sheet gốc `04_TU_DIEN_THUOC_TINH` được giữ nguyên.

### 12.1. Phân lớp chức năng nhận thức đề xuất

- **Thu nhận tín hiệu:** Nhận thức — phát hiện/nhận diện tín hiệu; Tập trung — duy trì chú ý và lọc nhiễu.
- **Biểu diễn và dự báo:** Nhận thức không gian — biểu diễn vị trí/quan hệ; Phán đoán — ước lượng diễn biến có thể xảy ra.
- **Đánh giá và lựa chọn:** Đánh giá rủi ro — ước lượng xác suất/hậu quả; Ra quyết định — chọn phương án hành động khả thi.
- **Vận dụng chiến thuật và tạo phương án:** Tư duy chiến thuật — hiểu/vận dụng cấu trúc và chỉ dẫn; Sáng tạo — tạo phương án mới nhưng có giá trị.
- **Điều chỉnh và điều tiết:** Thích nghi — cập nhật hành vi khi môi trường thay đổi; Bình tĩnh — duy trì chất lượng dưới áp lực.
- **Ảnh hưởng tập thể:** Lãnh đạo — tác động đến phối hợp đồng đội qua giao tiếp và điều phối; cần mô hình quan hệ, không phải buff toàn đội cố định.

### 12.2. Các điểm chồng lấn/rủi ro cần kiểm chứng

1. **Nhận thức – Tập trung – Nhận thức không gian:** cần tách phát hiện tín hiệu, duy trì chú ý và biểu diễn quan hệ vị trí. Không dùng một biến perception tổng hợp để nhân nhiều lần cùng một lợi thế.
2. **Phán đoán – Đánh giá rủi ro – Ra quyết định:** lần lượt là dự báo diễn biến, ước lượng xác suất/hậu quả và lựa chọn hành động. Phải dùng scenario có thể thay đổi riêng từng khâu.
3. **Bình tĩnh – Tập trung:** áp lực có thể làm phân tán chú ý nhưng hai thuộc tính không đồng nhất; test phải có điều kiện gây áp lực và điều kiện gây nhiễu riêng.
4. **Tư duy chiến thuật – Thích nghi:** một bên là hiểu/vận dụng cấu trúc, bên kia là cập nhật chính sách hành vi khi điều kiện thay đổi.
5. **Sáng tạo – Ra quyết định:** sáng tạo mở rộng tập phương án; quyết định chọn phương án. Cần giữ riêng khâu sinh phương án và khâu chọn.
6. **Lãnh đạo:** là năng lực tương tác xã hội/ảnh hưởng nhóm, phụ thuộc đồng đội và khả năng giao tiếp; không nên biểu diễn bằng bonus thuộc tính cá nhân áp lên toàn đội.
7. **Chiều giá trị:** HIGHER_IS_BETTER chỉ áp dụng cho năng lực được định nghĩa đúng; không có nghĩa mọi hành động mạo hiểm, khác lạ hoặc quyết đoán đều tốt hơn.

### 12.3. Điều kiện chấp nhận thiết kế

- Mỗi thuộc tính phải tác động vào một khâu hoặc biến mô phỏng xác định; không chồng hiệu ứng trên cùng một tín hiệu/đầu ra.
- Test nhận thức phải kiểm soát field of view, che khuất, khoảng cách, tốc độ sự kiện và nguồn thông tin hợp lệ.
- Test dự báo phải chấm độ chính xác và calibration; test quyết định phải đánh giá lựa chọn theo ngữ cảnh, không theo kết quả may rủi cuối pha.
- Test chiến thuật phải giữ riêng chất lượng chỉ dẫn HLV, năng lực đồng đội và khả năng thực thi cá nhân.
- Test thích nghi phải có thay đổi môi trường rõ ràng; test bình tĩnh/tập trung phải phân lập áp lực cảm xúc và nhiễu chú ý.
- Lãnh đạo phải đo cải thiện phối hợp có thể quan sát được so với đối chứng, đồng thời xét mức tín nhiệm và khả năng tiếp nhận tín hiệu của đồng đội.
- Chưa gán trọng số OVR, chưa cộng trực tiếp điểm thuộc tính vào kết quả trận và chưa chốt mô hình tính điểm 0–99.


## 13. AUD-002 — nhóm Tấn công: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.

Đã lập định nghĩa thao tác cho 8/8 thuộc tính Tấn công trong workbook V1.6, sheet `21_AUD002_TAN_CONG`. Mỗi thuộc tính có ranh giới gần nghĩa, phân lớp dữ liệu, chiều giá trị, subsystem mô phỏng dự kiến, scenario test phân biệt và ghi chú đo lường. Sheet gốc `04_TU_DIEN_THUOC_TINH` được giữ nguyên.

### 13.1. Ranh giới khái niệm trọng yếu

- **Chọn vị trí tấn công** mô tả chất lượng vị trí được lựa chọn/duy trì; **Di chuyển không bóng** mô tả hành vi di chuyển khi không có quyền kiểm soát bóng.
- **Di chuyển trong vòng cấm** là năng lực chuyên biệt theo không gian và kiểu cơ hội trong khu vực 16m50; không phải bản sao thu nhỏ của di chuyển không bóng toàn sân.
- **Canh thời điểm chạy chỗ** tập trung vào thời điểm khởi chạy và đồng bộ với người chuyền/tuyến việt vị; **Khai thác khoảng trống** tập trung vào nhận diện và sử dụng vùng không gian có lợi.
- **Thoát áp sát** đo khả năng tạo lại khoảng cách/góc nhận bóng khi bị gây áp lực; cần tách trường hợp có bóng và không bóng, không gộp với rê bóng hay tốc độ chạy.
- **Phối hợp nhóm** là chất lượng đồng bộ giữa các cầu thủ; kết quả phụ thuộc tương tác và khả năng tiếp nhận của đồng đội, không phải buff cá nhân độc lập.
- **Chuyển trạng thái tấn công** là phản ứng sau khi giành lại quyền kiểm soát; lựa chọn giữ bóng/tái tổ chức có thể tốt hơn phản công nhanh tùy trạng thái.

### 13.2. Các điểm chồng lấn/rủi ro cần kiểm chứng

1. **Chọn vị trí – Di chuyển không bóng – Khai thác khoảng trống:** phân biệt trạng thái vị trí, quỹ đạo hành vi và nhận diện/chiếm lĩnh vùng trống; telemetry cần ghi được cả ba khâu.
2. **Di chuyển trong vòng cấm – Canh thời điểm chạy chỗ:** cùng có thể biểu hiện trong một pha chạy, nhưng một bên chuyên biệt theo vùng/nhiệm vụ, bên kia đo thời điểm đồng bộ; test phải thay đổi riêng vị trí vùng và thời điểm.
3. **Khai thác khoảng trống – Nhận thức không gian – Phán đoán:** tránh tính lặp cùng tín hiệu; cần phân biệt biểu diễn không gian tổng quát, dự báo diễn biến và chuyển nhận diện thành hành động khai thác.
4. **Thoát áp sát – Rê bóng – Kiểm soát bóng:** phải tách tạo khoảng cách/góc nhận bóng khỏi kỹ thuật xử lý bóng khi đã bị áp sát.
5. **Phối hợp nhóm – Lãnh đạo – Tư duy chiến thuật:** phối hợp nhóm là chất lượng đồng bộ thực tế; lãnh đạo là ảnh hưởng xã hội; tư duy chiến thuật là hiểu/vận dụng cấu trúc.
6. **Chuyển trạng thái tấn công – Ra quyết định – Tư duy chiến thuật:** cần giữ riêng ngữ cảnh chuyển trạng thái, năng lực lựa chọn chung và chất lượng chỉ dẫn/chiến thuật đội.

### 13.3. Điều kiện chấp nhận thiết kế

- Scenario phải kiểm soát vai trò, sơ đồ, chỉ dẫn HLV, vị trí đồng đội/đối thủ, trạng thái bóng và cửa sổ thời gian; không chấm cầu thủ bằng kết quả bàn thắng đơn lẻ.
- Chất lượng vị trí, hành vi di chuyển, thời điểm chạy, nhận diện khoảng trống và thực thi kỹ thuật phải được ghi nhận thành biến riêng khi có thể.
- Test phối hợp nhóm phải có đối chứng đồng đội/độ quen thuộc; không quy mọi thành công hoặc thất bại của chuỗi phối hợp cho một cầu thủ.
- Test chuyển trạng thái phải bao gồm cả trường hợp phản công nhanh khả thi và trường hợp cần giữ bóng/tái tổ chức.
- Các thuộc tính có tương quan phải chứng minh giá trị phân biệt bằng scenario và telemetry; nếu không, xem xét điều chỉnh biểu diễn sau khi có bằng chứng.
- Chưa hiệu chuẩn điểm 0–99, chưa gán trọng số OVR và chưa cộng trực tiếp điểm thuộc tính vào kết quả trận đấu.


## 14. AUD-002 — nhóm Phòng ngự: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.

Đã lập định nghĩa thao tác cho 9/9 thuộc tính Phòng ngự trong DOC-016, mục 14; workbook nguồn chưa được chỉnh sửa trong lượt này. Mỗi thuộc tính có ranh giới gần nghĩa, phân lớp dữ liệu, chiều giá trị, subsystem mô phỏng dự kiến, scenario test phân biệt và ghi chú đo lường. Sheet gốc `04_TU_DIEN_THUOC_TINH` được giữ nguyên.

### 14.1. Định nghĩa thao tác và ranh giới

| Mã | Thuộc tính | Định nghĩa thao tác đề xuất | Phân biệt với thuộc tính gần nghĩa | Chiều giá trị | Subsystem chính |
|---|---|---|---|---|---|
| ATTR_DEF_01 | Nhận thức phòng ngự | Khả năng phát hiện, nhận diện và cập nhật tín hiệu đe dọa phòng ngự có liên quan: người chạy, hướng bóng, khoảng trống nguy hiểm và thay đổi quyền kiểm soát. Đo bằng độ chính xác và độ trễ nhận biết trong tình huống có tín hiệu rõ/ẩn. | Là khâu thu nhận tín hiệu; không đồng nhất với dự báo đường chuyền, lựa chọn kèm người hay thực thi tắc/cắt bóng. | HIGHER_IS_BETTER | Perception / Situation Assessment |
| ATTR_DEF_02 | Cắt đường chuyền | Khả năng chọn thời điểm, góc và quỹ đạo di chuyển để đưa cơ thể/chân vào tuyến bóng trước khi bóng tới mục tiêu. Đo bằng tỷ lệ cắt thành công có điều kiện theo chất lượng đường chuyền, vị trí xuất phát và cơ hội tiếp cận. | Đo hành động chặn tuyến bóng; khác nhận thức (biết nguy cơ), giữ vị trí (duy trì cấu trúc) và tắc bóng (tranh chấp người đang giữ bóng). | HIGHER_IS_BETTER | Defensive Action Execution |
| ATTR_DEF_03 | Kèm người | Khả năng duy trì quan hệ kiểm soát không gian với đối thủ được giao/được ưu tiên, điều chỉnh cự ly và góc thân người để hạn chế hướng nhận bóng hoặc xoay trở. | Không đồng nhất với theo bóng bất kể nhiệm vụ; chất lượng phụ thuộc chỉ dẫn kèm người, khu vực và hỗ trợ đồng đội. | HIGHER_IS_BETTER | Marking / Team Coordination |
| ATTR_DEF_04 | Xoạc bóng | Khả năng thực hiện động tác tranh chấp dưới thấp để chạm bóng hoặc cản đường bóng hợp lệ trong khi kiểm soát rủi ro phạm lỗi/mất thăng bằng. Đo chất lượng tiếp xúc bóng, tỷ lệ đoạt bóng và chi phí phạm lỗi trong các tình huống đủ điều kiện. | Là kỹ thuật hành động cụ thể; khác tắc bóng đứng về tư thế/động tác, khác quyết định có nên lao vào (Decision) và không được thưởng chỉ vì số lần xoạc. | HIGHER_IS_BETTER | Defensive Action Execution |
| ATTR_DEF_05 | Tắc bóng đứng | Khả năng dùng chân/thân ở tư thế đứng để lấy bóng khỏi đối thủ đang kiểm soát hoặc làm gián đoạn quyền kiểm soát mà vẫn giữ được trạng thái thân thể có lợi. | Khác xoạc bóng ở tư thế và cơ chế tiếp xúc; khác cắt đường chuyền vì mục tiêu là người đang giữ bóng, không phải tuyến chuyền. | HIGHER_IS_BETTER | Defensive Action Execution |
| ATTR_DEF_06 | Bọc lót | Khả năng chọn vị trí hỗ trợ phía sau/bên cạnh đồng đội đang gây áp lực hoặc bị vượt qua, nhằm bảo vệ vùng nguy hiểm và duy trì khả năng can thiệp kế tiếp. Đo bằng độ đúng vị trí hỗ trợ và mức giảm nguy cơ sau khi đồng đội bị loại khỏi pha bóng. | Là hành vi phối hợp phụ thuộc vị trí/nhiệm vụ của đồng đội; không phải năng lực giữ vị trí cá nhân tổng quát hoặc chỉ dẫn chiến thuật của HLV. | HIGHER_IS_BETTER | Team Coordination |
| ATTR_DEF_07 | Giữ vị trí phòng ngự | Khả năng duy trì cự ly, chiều sâu, chiều rộng và quan hệ với tuyến/đồng đội theo cấu trúc phòng ngự được giao khi bóng và đối thủ di chuyển. | Đo độ ổn định cấu trúc cá nhân; khác bọc lót (dịch chuyển hỗ trợ tình huống cụ thể), kèm người (quan hệ với đối thủ cụ thể) và tư duy áp sát (quyết định gây áp lực). | HIGHER_IS_BETTER | Team Coordination / Positioning |
| ATTR_DEF_08 | Tư duy áp sát | Khả năng nhận diện thời điểm và chọn cách tiếp cận người cầm bóng để gây áp lực có kiểm soát: hướng ép, tốc độ áp sát, che hướng chuyền và phối hợp với đồng đội. | Là chất lượng lựa chọn và định hướng hành vi áp sát; khác tốc độ chạy/khả năng tăng tốc (năng lực thể chất) và khác thực thi tranh chấp khi đã tiếp cận. | HIGHER_IS_BETTER | Decision / Team Coordination |
| ATTR_DEF_09 | Canh thời điểm tranh chấp | Khả năng chọn đúng thời điểm can thiệp vào pha tranh chấp để tối đa hóa cơ hội chạm bóng/đoạt bóng và giảm nguy cơ bị vượt qua hoặc phạm lỗi. Đo bằng sai số thời điểm can thiệp so với cửa sổ cơ hội trong tình huống chuẩn hóa. | Là thời điểm/quyết định can thiệp; khác kỹ thuật xoạc/tắc bóng, khác phán đoán diễn biến dài hơn và không đồng nhất với số lần tranh chấp thành công thô. | HIGHER_IS_BETTER | Decision / Defensive Action Execution |

### 14.2. Các ranh giới trọng yếu

- **Nhận thức phòng ngự → tư duy áp sát → thực thi tranh chấp:** nhận thức phát hiện tín hiệu; tư duy áp sát chọn hướng/thời điểm gây áp lực; xoạc bóng hoặc tắc bóng đứng thực hiện động tác. Ba lớp không được cùng cộng điểm cho một kết quả nếu không tách được đóng góp.
- **Cắt đường chuyền ≠ kèm người:** cắt đường chuyền tác động vào quỹ đạo bóng; kèm người quản lý cự ly/góc với đối thủ. Một pha cắt bóng có thể xảy ra mà không có nhiệm vụ kèm trực tiếp.
- **Giữ vị trí ≠ bọc lót:** giữ vị trí duy trì cấu trúc nền; bọc lót là điều chỉnh hỗ trợ có điều kiện khi đồng đội gây áp lực, bị kéo khỏi vị trí hoặc bị vượt qua.
- **Xoạc bóng ≠ tắc bóng đứng:** khác tư thế, cửa sổ tiếp xúc, mức cam kết cơ thể và chi phí nếu thất bại. Không lấy tổng số pha tắc bóng để suy ra riêng từng thuộc tính.
- **Canh thời điểm tranh chấp ≠ phán đoán:** phán đoán dự báo diễn biến; canh thời điểm tranh chấp chọn cửa sổ can thiệp cụ thể. Phải có test mà dự báo đúng nhưng can thiệp sai thời điểm và ngược lại.

### 14.3. Scenario test phân biệt tối thiểu

1. **Nhận thức phòng ngự:** giữ nguyên vị trí và tốc độ cầu thủ; thay đổi tín hiệu chạy chỗ/đường chuyền có che khuất. Ghi thời điểm phát hiện, nhận diện đúng mối đe dọa và cập nhật mục tiêu.
2. **Cắt đường chuyền:** giữ nguyên người chuyền và mục tiêu; thay đổi góc/độ mạnh/độ cong đường chuyền. Ghi cơ hội tiếp cận tuyến, thời điểm bước vào tuyến và kết quả chạm bóng.
3. **Kèm người:** cố định nhiệm vụ man-mark; thay đổi hướng chạy, tốc độ và động tác giả của đối thủ. Ghi cự ly, góc thân người, khả năng ngăn nhận bóng/quay mặt lên phía trước.
4. **Xoạc bóng:** tạo các tình huống có/không có cửa sổ xoạc hợp lệ; giữ tương đương tốc độ và góc tiếp cận. Ghi chất lượng chạm bóng, lỗi, mất thăng bằng và khả năng tiếp tục phòng ngự.
5. **Tắc bóng đứng:** giữ nguyên đối thủ cầm bóng; thay đổi hướng che bóng và thời điểm chạm. Ghi tỷ lệ chạm bóng/đoạt bóng, phạm lỗi và trạng thái sau can thiệp.
6. **Bọc lót:** cho đồng đội trung tâm lần lượt bị vượt qua, bị kéo lệch hoặc giữ được vị trí. Ghi vị trí hỗ trợ của cầu thủ và mức giảm nguy cơ ở vùng sau lưng.
7. **Giữ vị trí phòng ngự:** cố định sơ đồ/chỉ dẫn; dịch chuyển bóng qua các hành lang và thay đổi vị trí tuyến đối phương. Ghi sai lệch vị trí/cự ly so với cấu trúc mục tiêu.
8. **Tư duy áp sát:** thay đổi chân thuận của người cầm bóng, hướng thoát và phương án chuyền; giữ tốc độ chạy của hậu vệ tương đương. Ghi hướng ép, góc đóng tuyến chuyền và thời điểm khởi áp sát.
9. **Canh thời điểm tranh chấp:** tạo cửa sổ can thiệp sớm/đúng/muộn với cùng kỹ thuật và điều kiện thể chất. Ghi sai số thời điểm, tỷ lệ can thiệp có lợi, phạm lỗi và bị vượt qua.

### 14.4. Phân lớp, chiều giá trị và lưu ý hiệu chuẩn

- Cả 9 mục được đề xuất là **năng lực nền theo mùa**; trạng thái thể lực, mệt mỏi, chấn thương, chỉ dẫn chiến thuật và nhiệm vụ phòng ngự trong trận là dữ liệu riêng.
- Chiều giá trị đề xuất là `HIGHER_IS_BETTER` cho cả 9 thuộc tính khi điểm đo biểu diễn **chất lượng năng lực** (không phải số lần hành động hoặc tỷ lệ thô chưa hiệu chỉnh). Nếu dữ liệu nguồn là sai số, số lỗi hoặc thời gian phản ứng thì phải đảo/chuẩn hóa trước khi ánh xạ.
- Không dùng số lần xoạc/tắc bóng, số lần cắt bóng hoặc số lần áp sát làm proxy trực tiếp: tần suất cao có thể phản ánh đội bị ép sân hoặc lựa chọn phòng ngự kém.
- Phải hiệu chỉnh theo vị trí, vai trò, chỉ dẫn HLV, cấu trúc đội, chất lượng đồng đội, sức mạnh đối thủ, vùng sân và cơ hội thực sự có thể can thiệp.
- Các thuộc tính phối hợp (kèm người, bọc lót, giữ vị trí, tư duy áp sát) cần tách chất lượng cá nhân khỏi hiệu quả hệ thống; test phải có đối chứng chỉ dẫn/đồng đội.

### 14.5. Điều kiện chấp nhận thiết kế

- Mỗi thuộc tính phải có ít nhất một scenario mà thay đổi thuộc tính đó tạo khác biệt quan sát được trong khi các yếu tố gần nghĩa được giữ ổn định.
- Telemetry tối thiểu phải lưu: trạng thái bóng, vị trí và vận tốc các cầu thủ liên quan, vai trò/chỉ dẫn, đối thủ mục tiêu, cơ hội can thiệp, thời điểm quyết định, loại hành động, kết quả và chi phí (phạm lỗi/mất vị trí/bị vượt qua).
- Hệ thống AI không được coi mọi hành vi phòng ngự sai là do thuộc tính thấp; phải phân biệt lỗi nhận thức, lựa chọn, thực thi, chiến thuật và trạng thái thể chất.
- Chưa hiệu chuẩn điểm 0–99, chưa gán trọng số OVR, chưa quyết định hợp nhất/tách thuộc tính và chưa cộng trực tiếp điểm thuộc tính vào kết quả trận đấu.


## 15. AUD-002 — nhóm Thủ môn: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.

Đã lập định nghĩa thao tác cho 10/10 thuộc tính Thủ môn trong workbook nguồn V1.6, dự kiến sheet tiếp theo `23_AUD002_THU_MON`. Phần đặc tả dưới đây được ghi nhận trong DOC-016; workbook Excel nguồn chưa được chỉnh sửa trong lượt này. Sheet gốc `04_TU_DIEN_THUOC_TINH` tiếp tục được bảo toàn.

### 15.1. Định nghĩa thao tác và ranh giới

| Mã | Thuộc tính | Định nghĩa thao tác đề xuất | Ranh giới với thuộc tính gần nghĩa | Chiều giá trị | Subsystem chính |
|---|---|---|---|---|---|
| ATTR_GK_01 | Phản xạ thủ môn | Khả năng khởi phát phản ứng vận động và đưa bộ phận cơ thể vào đường bóng sau khi tín hiệu sút/chạm bóng đã xuất hiện. Đo độ trễ phản ứng và tỷ lệ chạm/cản được bóng trong cửa sổ phản ứng ngắn, với hướng và vận tốc bóng được kiểm soát. | Đo phản ứng sau tín hiệu; không bao gồm dự đoán trước cú sút (Phán đoán), vị trí chuẩn bị trước cú sút (Chọn vị trí) hoặc kỹ thuật bay người (Bay người). | HIGHER_IS_BETTER | Perception-to-Action / GK Reaction |
| ATTR_GK_02 | Bay người | Khả năng thực thi động tác đổ người/nhảy ngang hoặc vươn người để tiếp cận bóng ngoài vùng với tới từ tư thế hiện tại; gồm phối hợp lực đẩy, quỹ đạo cơ thể, tầm với và kiểm soát tiếp đất. | Đo chất lượng động tác và khả năng mở rộng vùng tiếp cận; không phải tốc độ nhận biết tín hiệu (Phản xạ), khả năng bắt dính (Bắt bóng) hay vị trí xuất phát (Chọn vị trí). | HIGHER_IS_BETTER | GK Action Execution / Locomotion |
| ATTR_GK_03 | Bắt bóng | Khả năng tiếp xúc, hấp thụ lực và giữ quyền kiểm soát bóng thay vì để bóng bật ra hoặc tuột khỏi tay trong các tình huống có thể bắt. Đo tỷ lệ bắt dính có điều kiện theo lực, độ xoáy, độ ẩm, hướng và mức bị cản trở. | Tập trung vào kết quả kiểm soát sau tiếp xúc; khác Đấm bóng (chủ động đẩy bóng ra), Kiểm soát bóng bổng (đọc/chiếm lĩnh bóng trên không) và Phản xạ (đưa tay/cơ thể tới bóng). | HIGHER_IS_BETTER | GK Ball Handling |
| ATTR_GK_04 | Chọn vị trí thủ môn | Khả năng chọn và điều chỉnh vị trí nền tương quan với bóng, khung thành, góc sút, người tấn công và tuyến phòng ngự để tối ưu vùng cầu môn có thể bảo vệ trước hành động tiếp theo. | Là chất lượng vị trí trước hành động; không phải dự đoán loại/hướng hành động (Phán đoán), quyết định rời khung thành (Quyết định băng ra) hay phản ứng sau khi bóng rời chân. | HIGHER_IS_BETTER | GK Positioning |
| ATTR_GK_05 | Phán đoán thủ môn | Khả năng dự báo loại hành động và hướng/điểm đến có khả năng xảy ra dựa trên tư thế, hướng nhìn, chân trụ, khoảng cách, góc tiếp cận và ngữ cảnh của người tấn công. Đo độ chính xác dự báo trước khi bóng rời chân hoặc trước khi hành động được xác định. | Đo dự báo xác suất, không đo tốc độ phản ứng sau tín hiệu (Phản xạ), vị trí tối ưu (Chọn vị trí) hay lựa chọn rời khung thành (Quyết định băng ra). | HIGHER_IS_BETTER | Perception / Situation Assessment |
| ATTR_GK_06 | Đối mặt | Khả năng xử lý tổng thể tình huống một đối một trong phạm vi thủ môn có thể tác động: giữ tư thế, thu hẹp góc, điều chỉnh khoảng cách, trì hoãn hoặc can thiệp đúng thời điểm. Đo chất lượng quyết định-vị trí-hành động trong kịch bản đối mặt chuẩn hóa, không dùng tỷ lệ cứu thua thô. | Là năng lực tổng hợp theo tình huống chuyên biệt; không được cộng lại toàn bộ tác động của Phản xạ, Phán đoán, Chọn vị trí và Quyết định băng ra. Có nguy cơ trùng lặp cao, cần ablation test trước khi dùng làm biến độc lập trong gameplay/OVR. | HIGHER_IS_BETTER | GK 1v1 Situation Policy |
| ATTR_GK_07 | Kiểm soát bóng bổng | Khả năng đọc quỹ đạo bóng trên không, chọn điểm rơi, di chuyển chiếm lĩnh vùng tiếp xúc và kiểm soát tình huống bóng bổng trong khu vực thủ môn có thể can thiệp. Đo sai số dự báo điểm rơi, thời điểm/điểm tiếp xúc và kết quả giữ hoặc giải nguy. | Là năng lực xử lý tình huống bóng trên không; khác Bắt bóng (giữ bóng sau tiếp xúc) và Đấm bóng (kỹ thuật giải nguy chủ động). Bao gồm định vị và ra quyết định trong bóng bổng nhưng không thay thế hai kỹ thuật kết thúc. | HIGHER_IS_BETTER | GK Aerial Claim / Positioning |
| ATTR_GK_08 | Đấm bóng | Khả năng chủ động dùng một hoặc hai tay đẩy bóng khỏi vùng nguy hiểm khi bắt dính không an toàn hoặc không khả thi; đo chất lượng tiếp xúc, hướng/độ xa giải nguy và chi phí tạo ra bóng hai. | Là kỹ thuật đẩy bóng có chủ đích; khác Bắt bóng (giữ quyền kiểm soát) và Kiểm soát bóng bổng (đọc, chọn điểm, quyết định xử lý bóng trên không). Không đánh giá tốt chỉ bằng khoảng cách đấm xa nếu bóng tới vị trí đối thủ. | HIGHER_IS_BETTER | GK Ball Handling / Clearance |
| ATTR_GK_09 | Phát bóng | Khả năng đưa bóng vào cuộc có chủ đích bằng ném, lăn hoặc đá từ tay/đất theo yêu cầu chiến thuật; đo độ chính xác, tốc độ triển khai, khả năng chọn đúng mục tiêu và tính ổn định theo cự ly/phương thức. | Là thực thi phân phối bóng sau khi thủ môn kiểm soát bóng; khác Chuyền dài/ngắn tổng quát ở bối cảnh, luật và tư thế phát bóng; khác Phán đoán thủ môn ở lựa chọn phương án. Nếu dữ liệu cho thấy khác biệt lớn, cần tách ném và đá phát bóng ở cấp kỹ thuật. | HIGHER_IS_BETTER | GK Distribution |
| ATTR_GK_10 | Quyết định băng ra | Khả năng quyết định có rời vùng khung thành hay không, thời điểm khởi hành, đường tiếp cận và điểm dừng/can thiệp trong tình huống bóng sau lưng hàng thủ hoặc bóng có thể tranh chấp. Đo chất lượng quyết định theo cửa sổ cơ hội, nguy cơ bị lốp bóng và khả năng hậu vệ bọc lót. | Là quyết định hành động rời vị trí; khác Chọn vị trí thủ môn (vị trí nền), Phán đoán (dự báo) và Tốc độ/Tăng tốc (khả năng thể chất để thực thi sau quyết định). | HIGHER_IS_BETTER | Decision / GK Sweeper Policy |

### 15.2. Ranh giới khái niệm và nguy cơ chồng lấn

- **Phán đoán → Chọn vị trí → Phản xạ/Bay người:** dự báo điều gì có thể xảy ra; chuẩn bị vị trí trước hành động; phản ứng/thực thi sau khi tín hiệu xuất hiện. Không để một pha cứu thua được tính trọn vẹn vào cả ba thuộc tính nếu không phân tách telemetry.
- **Bắt bóng ↔ Đấm bóng:** hai kết quả xử lý khác nhau sau tiếp xúc. Chọn bắt hay đấm còn phụ thuộc quyết định, độ khó bóng, áp lực đối phương và rủi ro; thuộc tính kỹ thuật không tự ép AI luôn chọn một cách xử lý.
- **Kiểm soát bóng bổng ↔ Bắt bóng/Đấm bóng:** kiểm soát bóng bổng mô tả năng lực xử lý toàn bộ pha bóng trên không; bắt/đấm là phương thức kết thúc. Có nguy cơ bao hàm lẫn nhau; cần thử nghiệm loại bỏ từng biến (ablation) để xác nhận giá trị độc lập.
- **Đối mặt ↔ Phản xạ/Phán đoán/Chọn vị trí/Quyết định băng ra:** Đối mặt là năng lực theo kịch bản 1v1, có nguy cơ trở thành biến tổng hợp lặp lại các thành phần. Đề xuất giữ ID trong danh mục để kiểm chứng, nhưng chưa cho phép dùng làm modifier gameplay/OVR độc lập cho đến khi chứng minh phần phương sai riêng.
- **Bay người ↔ Tăng tốc/Sức bật/Thăng bằng:** Bay người là kỹ thuật chuyên biệt của thủ môn; năng lực thể chất tạo giới hạn vận động nhưng không được cộng trùng như cùng một phép đo.
- **Phát bóng ↔ Chuyền bóng:** khác bối cảnh khởi phát, luật và phương thức. Dữ liệu cần ghi rõ ném, lăn, đá từ tay hay đá bóng chết; không gộp thành một tỷ lệ chính xác chung thiếu điều kiện.

### 15.3. Scenario test phân biệt tối thiểu

1. **Phản xạ:** thủ môn xuất phát cùng tư thế/vị trí; phát bóng ở các hướng và vận tốc khác nhau sau tín hiệu bất ngờ. Ghi độ trễ khởi phát, thời điểm chạm và tỷ lệ cản trong cửa sổ phản ứng.
2. **Bay người:** cho bóng đi ngoài tầm với khi đứng yên; thay đổi khoảng cách, độ cao và góc. Giữ tương đương tín hiệu/độ trễ; ghi lực đẩy, quãng vươn, điểm chạm, kiểm soát tiếp đất.
3. **Bắt bóng:** đưa bóng tới trong vùng có thể bắt với biến thể lực, xoáy, độ ẩm và va chạm; ghi bắt dính, bật ra, tuột bóng và tình trạng kiểm soát sau tiếp xúc.
4. **Chọn vị trí:** cố định loại cú sút và thời điểm; thay đổi vị trí bóng, góc sút, tuyến che khuất. Ghi sai số vị trí tối ưu và tỷ lệ góc cầu môn bị mở.
5. **Phán đoán:** trình chiếu/giả lập động tác tiền sút có biến thể chân trụ, hướng thân người và động tác giả; ghi dự báo trước khi bóng rời chân, không chấm bằng kết quả cứu thua.
6. **Đối mặt:** thiết kế các tình huống 1v1 có lựa chọn giữ vị trí, lao ra, khép góc hoặc trì hoãn; đo hiệu quả tổng thể và chạy ablation để xác định phần đóng góp không được giải thích bởi thuộc tính thành phần.
7. **Kiểm soát bóng bổng:** thay đổi điểm rơi, độ xoáy, quỹ đạo, mật độ cầu thủ và va chạm; ghi sai số dự báo điểm rơi, thời điểm tiếp xúc, khả năng kiểm soát vùng và kết quả pha bóng.
8. **Đấm bóng:** chỉ tạo tình huống bắt không an toàn/không khả thi; ghi chất lượng tiếp xúc, hướng giải nguy, vị trí bóng hai và nguy cơ bóng quay lại vùng nguy hiểm.
9. **Phát bóng:** chuẩn hóa tư thế và phương thức; thay đổi cự ly, mục tiêu, áp lực đối thủ và phương án chuyền. Ghi độ chính xác, thời gian đưa bóng vào cuộc và chất lượng lựa chọn mục tiêu.
10. **Quyết định băng ra:** thay đổi tốc độ bóng sau lưng hàng thủ, khoảng cách tiền đạo, vị trí hậu vệ bọc lót và nguy cơ lốp bóng. Ghi quyết định đi/ở, thời điểm khởi hành, điểm can thiệp và hậu quả nếu thất bại.

### 15.4. Phân lớp, chiều giá trị và lưu ý hiệu chuẩn

- Cả 10 thuộc tính được đề xuất là **năng lực nền theo mùa**; trạng thái mệt mỏi, chấn thương, tự tin/phong độ, chỉ dẫn HLV và tình huống trận đấu là biến riêng theo thời gian.
- Chiều giá trị đề xuất là `HIGHER_IS_BETTER` khi dữ liệu biểu diễn chất lượng năng lực đã chuẩn hóa. Sai số dự báo, độ trễ phản ứng hoặc tỷ lệ lỗi phải được chuyển đổi có kiểm soát; không đảo chiều dữ liệu thô một cách tùy tiện.
- Không dùng tỷ lệ cứu thua, số lần bắt bóng, số lần đấm bóng hoặc số pha băng ra thô làm điểm thuộc tính. Phải hiệu chỉnh theo chất lượng cú sút, góc sút, cự ly, độ che khuất, áp lực, chất lượng hàng thủ, loại tình huống và cơ hội can thiệp.
- Tách chất lượng cá nhân khỏi chất lượng hệ thống phòng ngự, vị trí xuất phát do chiến thuật, điều kiện sân/bóng và sai số mô phỏng.
- Thuộc tính **Đối mặt** và **Kiểm soát bóng bổng** cần kiểm chứng nguy cơ bao hàm/tổng hợp trước khi đưa vào công thức gameplay hoặc OVR.
- Chưa hiệu chuẩn điểm 0–99, chưa gán trọng số OVR, chưa quyết định hợp nhất/tách thuộc tính và chưa cộng trực tiếp điểm thuộc tính vào kết quả trận đấu.

### 15.5. Điều kiện chấp nhận thiết kế

- Telemetry tối thiểu phải lưu: vị trí/tư thế thủ môn; vị trí và vận tốc bóng; trạng thái cú sút/đường bóng; góc và cự ly; vật cản; cầu thủ tấn công/phòng ngự liên quan; quyết định; thời điểm khởi phát; loại kỹ thuật; điểm tiếp xúc; kết quả và chi phí (bóng bật ra, bóng hai, phạm lỗi, bị lốp).
- Mỗi thuộc tính phải có ít nhất một scenario tạo khác biệt khi thay đổi riêng nó và giữ các biến gần nghĩa ổn định.
- AI phải phân biệt lỗi dự báo, lỗi chọn vị trí, lỗi quyết định, lỗi phản ứng và lỗi thực thi. Không quy mọi bàn thua cho phản xạ thấp.
- Trước khi dùng thuộc tính tổng hợp, phải chứng minh giá trị dự báo tăng thêm so với các thuộc tính thành phần bằng kiểm thử ablation và telemetry.
- Chưa chốt điểm neo 0–99, OVR, trọng số hoặc công thức gameplay.
