<!-- DOC-016 | AUD-002 — Rà soát và chuẩn hóa từ điển thuộc tính Player DNA | Phiên bản 1.14.0 | BẢN NHÁP ĐỊNH NGHĨA/ĐO LƯỜNG/SCHEMA/ÁNH XẠ; CHỜ KIỂM CHỨNG | 2026-12-22 -->

# DOC-016 — AUD-002: Rà soát và chuẩn hóa từ điển thuộc tính Player DNA

- Mã: DOC-016
- Phiên bản: 1.13.0
- Trạng thái: 88/88 BẢN NHÁP; ĐÃ REVIEW MEASUREMENT CONTRACT; ĐÃ CÓ VALIDATOR/CI 20 TEST PASS; CHỜ COVERAGE REVIEW 88 THUỘC TÍNH VÀ KIỂM CHỨNG THỰC NGHIỆM/DB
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


## 16. AUD-002 — nhóm Tương tác bóng: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.  
**Nguồn:** 7 mã ATTR_BALL_01–07 trong sheet 04_TU_DIEN_THUOC_TINH của workbook V1.6.

Nhóm này mô tả cách cầu thủ tiếp xúc, điều khiển và duy trì quan hệ cơ thể–bóng trong các tình huống có bóng. Không thay thế thư viện kỹ năng, thuộc tính kỹ thuật chuyền/sút/rê bóng, vật lý bóng hoặc năng lực thể chất. Kết quả thực tế chịu ảnh hưởng của tốc độ/hướng/xoáy bóng, mặt sân, áp lực đối thủ, tư thế và trạng thái cơ thể.

### 16.1. Định nghĩa thao tác và ranh giới

| Mã | Thuộc tính | Định nghĩa thao tác đề xuất | Ranh giới với thuộc tính gần nghĩa | Phân lớp / chiều giá trị | Subsystem |
|---|---|---|---|---|---|
| ATTR_BALL_01 | Chất lượng tiếp xúc bóng đầu tiên | Khả năng tạo lần chạm đầu tiên có kiểm soát sau khi nhận bóng, đưa bóng tới trạng thái thuận lợi cho hành động kế tiếp. Đo sai số giữa trạng thái bóng sau chạm và trạng thái mục tiêu, đồng thời xét khả năng tiếp tục hành động. | Đánh giá chất lượng kết quả của lần chạm đầu tiên; không đồng nhất với Hướng đỡ bóng (chủ đích định hướng), Độ ổn định khi chạm bóng (độ lặp lại), Khống chế bóng bổng (miền bóng trên không) hay một kỹ năng đỡ bước một cụ thể. | Năng lực nền theo mùa; HIGHER_IS_BETTER | Ball Interaction / First Contact |
| ATTR_BALL_02 | Hướng đỡ bóng | Khả năng chủ động lựa chọn và tạo hướng thoát bóng ngay ở lần chạm nhận bóng, đưa bóng về phía không gian/mục tiêu có lợi. Đo sai lệch hướng và mức phù hợp với lựa chọn tình huống trong các góc nhận bóng chuẩn hóa. | Đo hướng và ý đồ định hướng, không đo độ sạch của tiếp xúc (01), độ lặp lại (04) hay khả năng thoát pressing tổng thể vốn còn phụ thuộc nhận thức và quyết định. | Năng lực nền theo mùa; HIGHER_IS_BETTER | Ball Interaction / First-Touch Direction |
| ATTR_BALL_03 | Bảo vệ bóng | Khả năng duy trì quyền kiểm soát khi đối thủ áp sát bằng cách đặt cơ thể, che bóng, điều chỉnh khoảng cách bóng và chọn thời điểm xoay/nhả bóng. Đo thời gian giữ quyền kiểm soát và tỷ lệ giữ bóng có điều kiện theo cường độ/kiểu áp lực. | Không phải Sức mạnh thuần túy, Thăng bằng, Kèm người hay Rê bóng qua đối thủ. Tách chất lượng sử dụng cơ thể khỏi thể hình, sức mạnh, trọng tài, hỗ trợ đồng đội và quyết định chuyền. | Năng lực nền theo mùa; HIGHER_IS_BETTER | Ball Interaction / Shielding |
| ATTR_BALL_04 | Độ ổn định khi chạm bóng | Mức độ nhất quán của chất lượng tiếp xúc qua nhiều lần lặp lại trong điều kiện tương đương nhưng có biến thiên nhỏ về tốc độ, hướng, tư thế và áp lực. Đo độ phân tán kết quả sau khi kiểm soát độ khó đầu vào. | Là độ ổn định/ít biến thiên, không phải mức tốt nhất của một lần chạm (01), hướng đỡ bóng (02) hoặc độ ổn định phong độ toàn trận/toàn mùa. Phải kiểm tra không trùng ATTR_COND_01. | Năng lực nền về độ nhất quán; HIGHER_IS_BETTER trên điểm ổn định đã chuẩn hóa | Ball Interaction / Contact Consistency |
| ATTR_BALL_05 | Tiếp xúc bóng bằng chân không thuận | Khả năng thực hiện tiếp xúc có kiểm soát bằng chân không thuận trong các hành động nhận, chạm, giữ và điều chỉnh bóng được định nghĩa. Đo chất lượng tuyệt đối của chân không thuận và chênh lệch với chân thuận trong cùng điều kiện. | Không phải thuộc tính chân thuận chung hay chỉ là độ chính xác sút/chuyền chân không thuận. Phải xác định phạm vi hành động; không suy ra năng lực từ tần suất chọn chân. Có thể cần profile theo từng chân/hành động. | Năng lực nền theo mùa, có thể profile theo chân; HIGHER_IS_BETTER | Ball Interaction / Footedness |
| ATTR_BALL_06 | Khống chế bóng bổng | Khả năng kiểm soát bóng đến từ quỹ đạo trên không bằng bề mặt tiếp xúc phù hợp, đưa bóng về trạng thái có thể chơi tiếp. Đo sai số bóng sau chạm, tỷ lệ giữ quyền kiểm soát và chất lượng hành động kế tiếp theo loại quỹ đạo. | Khác Kiểm soát bóng bổng của thủ môn, Đánh đầu có chủ đích, tiếp xúc bóng sệt và khả năng bật nhảy. Phạm vi là khống chế bóng bổng của cầu thủ ngoài thủ môn. | Năng lực nền theo mùa; HIGHER_IS_BETTER | Ball Interaction / Aerial Ball Control |
| ATTR_BALL_07 | Phối hợp thân người với bóng | Khả năng đồng bộ tư thế, trọng tâm, hướng hông/thân, chân trụ và khoảng cách bóng khi tiếp xúc hoặc chuyển tiếp giữa các lần chạm. Đo sai số tư thế–bóng, trạng thái sẵn sàng và tỷ lệ tiếp xúc đúng trong chuyển động có bóng. | Là phối hợp cơ thể trong quan hệ trực tiếp với bóng; khác Điều phối chuyển động (phối hợp vận động tổng quát), Thăng bằng, Hướng thân người và kỹ thuật rê bóng cụ thể. | Năng lực nền theo mùa; HIGHER_IS_BETTER | Ball Interaction / Body-Ball Coordination |

### 16.2. Scenario test phân biệt tối thiểu

1. **Chất lượng tiếp xúc đầu tiên:** phát bóng sệt với biến thể tốc độ, góc và xoáy; đo sai số trạng thái bóng sau chạm, khoảng cách bóng và khả năng thực hiện hành động kế tiếp.
2. **Hướng đỡ bóng:** giữ độ khó đường bóng tương đương, thay đổi vị trí đối thủ/không gian thoát; đo hướng bóng sau chạm so với hướng có lợi, không chấm bằng kết quả chuyền sau đó.
3. **Bảo vệ bóng:** đối thủ tiếp cận từ trước, bên và sau với áp lực định lượng; đo che bóng, khoảng cách bóng, thời gian giữ quyền kiểm soát và lỗi mất bóng; có đối chứng thể hình/sức mạnh.
4. **Độ ổn định khi chạm bóng:** lặp lại bộ tình huống nhiều lần với nhiễu nhỏ có kiểm soát; so sánh độ phân tán, không chỉ điểm trung bình; kiểm tra riêng với ATTR_COND_01.
5. **Chân không thuận:** thực hiện cùng bộ tiếp xúc bằng hai chân ở tư thế/độ khó tương đương; ghi chất lượng tuyệt đối từng chân và chênh lệch; không dùng tần suất chọn chân.
6. **Khống chế bóng bổng:** thay đổi độ cao, tốc độ, xoáy, điểm rơi và tư thế; ghi sai số bóng sau chạm, khả năng giữ bóng và chất lượng pha kế tiếp; tách đánh đầu có chủ đích.
7. **Phối hợp thân người với bóng:** nhận/chạm bóng khi đứng, xoay, chạy và chịu áp lực nhẹ; ghi đồng bộ thân–hông–chân trụ–bóng và khả năng duy trì hành động kế tiếp.

### 16.3. Phân lớp, hiệu chuẩn và điều kiện chấp nhận

- Cả 7 mục là đề xuất năng lực nền theo mùa; ATTR_BALL_05 có thể cần profile theo chân nếu dữ liệu chứng minh cần thiết.
- HIGHER_IS_BETTER chỉ áp dụng cho điểm năng lực đã chuẩn hóa. Sai số khoảng cách/góc/độ phân tán là đại lượng đo gốc, phải biến đổi có kiểm soát.
- Không dùng tỷ lệ mất bóng, số lần chạm, số lần dùng chân không thuận hoặc thời gian giữ bóng thô làm proxy trực tiếp; hiệu chỉnh theo số cơ hội, độ khó đường bóng, áp lực, vị trí sân và lựa chọn chiến thuật.
- Telemetry tối thiểu: trạng thái bóng trước/sau chạm, vận tốc/hướng/xoáy, bộ phận tiếp xúc, chân sử dụng, tư thế/vận tốc cầu thủ, đối thủ gây áp lực, mục tiêu hành động, độ khó, kết quả chạm và hành động kế tiếp.
- Chạy ablation giữa 01/02/04/07; giữa 03 với sức mạnh/thăng bằng; giữa 07 với điều phối chuyển động. Không để nhiều thuộc tính cùng điều khiển một biến vật lý nếu chưa chứng minh đóng góp độc lập.
- Chưa chốt điểm neo 0–99, trọng số OVR hoặc tác động trực tiếp gameplay.

## 17. AUD-002 — nhóm Chuyển động: bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.  
**Nguồn:** 8 mã ATTR_MOVE_01–08 trong sheet 04_TU_DIEN_THUOC_TINH của workbook V1.6.

Nhóm này mô tả khả năng điều khiển và tổ chức chuyển động cơ thể trong không gian. Phải phân biệt năng lực vận động với kết quả do hoạt ảnh, bộ điều khiển locomotion, tốc độ tối đa, gia tốc, thể hình, bề mặt sân và trạng thái thể lực. Không dùng thuộc tính để thay thế Motion Matching hoặc làm thông số hoạt ảnh trực tiếp khi chưa kiểm chứng.

### 17.1. Định nghĩa thao tác và ranh giới

| Mã | Thuộc tính | Định nghĩa thao tác đề xuất | Ranh giới với thuộc tính gần nghĩa | Phân lớp / chiều giá trị | Subsystem |
|---|---|---|---|---|---|
| ATTR_MOVE_01 | Bán kính xoay người | Khả năng đổi hướng quỹ đạo khi đang di chuyển, thể hiện qua bán kính/quãng đường cần thiết để hoàn thành góc quay mục tiêu ở vận tốc đầu vào xác định. Điểm năng lực cao biểu thị khả năng quay gọn hơn trong cùng điều kiện. | Khác tốc độ đổi hướng tức thời (03), giảm tốc trước khi quay (02), độ linh hoạt khớp và tốc độ tối đa. Đại lượng bán kính vật lý nhỏ hơn có thể tốt hơn nên phải đảo/chuẩn hóa khi tạo điểm năng lực. | Năng lực nền; HIGHER_IS_BETTER trên điểm đã đảo từ bán kính | Locomotion / Turning |
| ATTR_MOVE_02 | Giảm tốc | Khả năng hãm vận tốc và ổn định cơ thể khi chuyển từ chạy sang chậm/dừng hoặc chuẩn bị hành động kế tiếp. Đo quãng đường/thời gian hãm và sai số điểm dừng ở vận tốc đầu vào chuẩn hóa. | Khác Tăng tốc, Tốc độ tối đa, Đổi hướng (03) và Thăng bằng. Không coi giảm tốc càng mạnh vô hạn càng tốt; đánh giá hãm có kiểm soát, không mất tư thế. | Năng lực nền; HIGHER_IS_BETTER trên chất lượng hãm đã chuẩn hóa | Locomotion / Deceleration |
| ATTR_MOVE_03 | Đổi hướng | Khả năng thay đổi vector vận tốc sang hướng mới trong thời gian xác định, xét góc đổi, vận tốc duy trì và chi phí quãng đường. Đo độ trễ, thời gian hoàn thành và sai số theo góc/vận tốc đầu vào. | Khác Bán kính xoay người (độ gọn hình học), Giảm tốc (hãm vận tốc), Tốc độ bước đầu. Phải quy định rõ tình huống có bóng/không bóng. | Năng lực nền; HIGHER_IS_BETTER trên chất lượng đổi hướng | Locomotion / Change of Direction |
| ATTR_MOVE_04 | Tốc độ bước đầu | Khả năng tạo dịch chuyển hiệu quả trong vài bước đầu sau khi bắt đầu chạy hoặc khởi động lại từ trạng thái gần đứng yên. Đo thời gian đạt các mốc vận tốc/quãng đường ngắn trong tư thế xuất phát chuẩn hóa. | Khác Tăng tốc tổng thể trên quãng dài, Tốc độ tối đa và Sức bật. Cố định tư thế, chân xuất phát, độ trượt và lực cản. | Năng lực nền; HIGHER_IS_BETTER | Locomotion / Initial Steps |
| ATTR_MOVE_05 | Độ dài sải chân | Đặc trưng chiều dài dịch chuyển trung bình mỗi chu kỳ bước ở dải tốc độ/điều kiện xác định, xét cùng tần số bước và tỷ lệ cơ thể. | Không đồng nghĩa tốc độ chạy: tốc độ còn phụ thuộc tần số bước và khả năng tạo lực. Sải dài không mặc định tốt; có thể làm giảm hiệu quả hoặc mất kiểm soát. | DESCRIPTIVE; lưu đặc trưng động học, chưa ánh xạ tốt/xấu trực tiếp | Locomotion / Gait Profile |
| ATTR_MOVE_06 | Hiệu quả chạy | Mức hiệu quả chuyển nỗ lực thành dịch chuyển trong điều kiện tốc độ, quãng đường và tải chuẩn hóa; xem xét chi phí năng lượng/mức mệt trên đơn vị công việc cùng chất lượng cơ học chạy. | Khác Tốc độ tối đa, Sức bền, Chống chịu mệt mỏi. Không suy ra từ quãng đường chạy thô hoặc số lần bứt tốc; tránh tính trùng biến tiêu hao thể lực của hệ thống stamina. | Năng lực nền; HIGHER_IS_BETTER trên hiệu suất/chi phí đã chuẩn hóa | Locomotion / Running Economy |
| ATTR_MOVE_07 | Hướng thân người | Khả năng định hướng thân/hông theo hướng di chuyển, bóng, đối thủ hoặc mục tiêu quan sát mà vẫn duy trì tư thế sẵn sàng. Đo sai số hướng thân so với mục tiêu và chi phí chuyển tư thế. | Khác Nhận thức không gian, Điều phối chuyển động, Bán kính xoay người và Phối hợp thân người với bóng. Không mặc định thân người luôn phải hướng theo vector chạy; tư thế mở/chéo có thể tối ưu. | Năng lực nền; HIGHER_IS_BETTER trên mức phù hợp với mục tiêu tình huống | Locomotion / Body Orientation |
| ATTR_MOVE_08 | Điều phối chuyển động | Khả năng đồng bộ chuỗi vận động nhiều khớp/chi trong các hành động liên tục hoặc chuyển tiếp giữa chạy, dừng, xoay, nhảy và tiếp đất. Đo độ đồng bộ, sai số quỹ đạo và tỷ lệ thực hiện ổn định. | Khác Thăng bằng đơn lẻ, nhanh nhẹn/đổi hướng, kỹ thuật động tác có bóng và đồng bộ hoạt ảnh. Có nguy cơ bao hàm nhiều thuộc tính; chỉ giữ độc lập nếu chứng minh giá trị dự báo tăng thêm. | Năng lực nền; HIGHER_IS_BETTER trên chất lượng phối hợp đã chuẩn hóa | Locomotion / Motor Coordination |

### 17.2. Scenario test phân biệt tối thiểu

1. **Bán kính xoay người:** chạy ở vận tốc đầu vào cố định rồi quay theo góc mục tiêu; đo bán kính/quãng đường, vận tốc còn lại và sai số hướng cuối.
2. **Giảm tốc:** chạy từ các mức vận tốc chuẩn hóa rồi dừng tại điểm mục tiêu; đo thời gian/quãng đường hãm, sai số điểm dừng và mức mất tư thế.
3. **Đổi hướng:** chạy qua điểm kích hoạt với tín hiệu đổi hướng; thay đổi góc và vận tốc đầu vào; đo độ trễ, thời gian hoàn thành, sai số và vận tốc sau đổi hướng.
4. **Tốc độ bước đầu:** xuất phát từ đứng yên và các tư thế chuẩn hóa; đo thời gian/quãng đường ở vài bước đầu, không kéo dài tới vùng tốc độ tối đa.
5. **Độ dài sải chân:** ghi chuyển động ở nhiều dải tốc độ trên bề mặt chuẩn; đo chiều dài và tần số bước, hiệu chỉnh chiều cao/chân; kiểm tra quan hệ phi tuyến với hiệu quả chạy.
6. **Hiệu quả chạy:** hoàn thành khối lượng chạy chuẩn hóa ở nhiều dải tốc độ; đo chi phí năng lượng/mức suy giảm và chất lượng cơ học, có đối chứng thể trạng/môi trường.
7. **Hướng thân người:** di chuyển trong khi theo dõi bóng/đối thủ ở nhiều hướng; đo độ phù hợp hướng thân, thời gian chuyển tư thế và khả năng tiếp tục hành động.
8. **Điều phối chuyển động:** chuỗi chạy–dừng–xoay–nhảy–tiếp đất với độ khó tăng dần; đo đồng bộ, sai số quỹ đạo và độ lặp lại; ablation với thuộc tính thể chất/kỹ thuật gần nghĩa.

### 17.3. Phân lớp, hiệu chuẩn và điều kiện chấp nhận

- ATTR_MOVE_01–04, 06–08 là đề xuất năng lực nền theo mùa. ATTR_MOVE_05 nên giữ như đặc trưng động học mô tả đến khi chứng minh có quan hệ tác động riêng và điểm neo hợp lệ.
- Các mục năng lực dùng HIGHER_IS_BETTER sau chuẩn hóa; ATTR_MOVE_05 dùng DESCRIPTIVE. Không nhầm chiều của đại lượng đo gốc với chiều điểm năng lực.
- Không để Bán kính xoay người và Đổi hướng cùng tác động hai lần lên một phép tính; không để Giảm tốc và Đổi hướng cùng tính một chi phí hãm; không để Điều phối chuyển động lặp lại tác động của cả nhóm.
- Telemetry tối thiểu: pose/kinematic state, vị trí/vận tốc, vector hướng, góc quay, gia tốc/giảm tốc, bước chân, bề mặt, độ bám nếu mô phỏng, tải thể lực và trạng thái bóng.
- Hiệu chuẩn theo chiều cao, tỷ lệ chi dưới, vai trò, mặt sân, giày và mệt mỏi. Không dùng chỉ số chạy trong trận chưa điều chỉnh vai trò làm năng lực thuần.
- Motion Matching/animation controller nhận dữ liệu năng lực qua lớp điều khiển đã hiệu chuẩn; không scale hoạt ảnh trực tiếp theo điểm thuộc tính.
- Chưa chốt điểm neo 0–99, trọng số OVR hoặc tác động trực tiếp gameplay.

## 18. AUD-002 — nhóm Phong độ (tên nguồn: Thể trạng & ổn định): bản chuẩn hóa đề xuất

**Trạng thái:** BẢN NHÁP THIẾT KẾ; CHƯA ĐƯỢC DUYỆT/CHƯA HIỆU CHUẨN.  
**Nguồn:** 5 mã ATTR_COND_01–05; tên nhóm trong workbook V1.6 là “Thể trạng & ổn định”. Nhóm này được ánh xạ về “Phong độ” trong taxonomy Player DNA chín nhóm nhưng chưa đổi tên/mã ở sheet nguồn.

Nhóm này không đồng nhất với kỹ năng/khả năng thực hiện một hành động. Nó chứa năng lực ổn định, khả năng chịu tải, hồ sơ rủi ro và trạng thái thi đấu. Bắt buộc tách dữ liệu nền theo mùa khỏi trạng thái cập nhật theo trận/ngày; không cộng trực tiếp mọi giá trị vào OVR.

### 18.1. Định nghĩa thao tác và ranh giới

| Mã | Thuộc tính | Định nghĩa thao tác đề xuất | Ranh giới với thuộc tính gần nghĩa | Phân lớp / chiều giá trị | Subsystem |
|---|---|---|---|---|---|
| ATTR_COND_01 | Độ ổn định phong độ | Mức duy trì chất lượng thực hiện tương đối nhất quán qua nhiều trận/tình huống sau khi kiểm soát vai trò, độ khó, cơ hội, đối thủ và thể lực. Đo độ biến thiên phần dư của hiệu suất đã điều chỉnh trong cửa sổ đủ dài. | Không phải mức phong độ trung bình, Độ sắc bén thi đấu tức thời, Tâm lý vững vàng hay độ ổn định khi chạm bóng. Loại biến thiên do chiến thuật, số phút, chấn thương và lịch thi đấu. | Đặc trưng nền theo mùa; HIGHER_IS_BETTER trên điểm ổn định đã đảo từ độ biến thiên | Player Form / Consistency |
| ATTR_COND_02 | Chống chịu mệt mỏi | Khả năng duy trì chất lượng vận động/kỹ thuật khi tải tích lũy tăng, thể hiện qua tốc độ suy giảm hiệu suất chậm hơn ở cùng tải và điều kiện hồi phục. | Khác Thể lực/Stamina (khả năng duy trì hoạt động), Hồi phục (tốc độ trở về nền), Hiệu quả chạy và trạng thái mệt mỏi hiện tại. | Năng lực nền theo mùa; HIGHER_IS_BETTER trên khả năng chống suy giảm đã chuẩn hóa | Physiology / Fatigue Response |
| ATTR_COND_03 | Nguy cơ chấn thương | Mức rủi ro nền hoặc xác suất chấn thương trong khoảng phơi nhiễm xác định, ước lượng từ lịch sử, hồ sơ cơ thể, tải, tuổi, loại hoạt động và yếu tố nguy cơ đã kiểm chứng. Giá trị gắn rõ cửa sổ thời gian và loại chấn thương. | Không phải chấn thương hiện tại, độ bền thể chất, mức đau hoặc số trận nghỉ thô. Rủi ro quan sát phụ thuộc thời gian phơi nhiễm, tải, y tế, mặt sân và cơ chế chấn thương. | Hồ sơ rủi ro; LOWER_IS_BETTER nếu biểu diễn rủi ro đã hiệu chỉnh; lưu xác suất/risk band riêng | Medical / Availability & Risk |
| ATTR_COND_04 | Độ sắc bén thi đấu | Trạng thái sẵn sàng thực thi ở mức thi đấu tại một thời điểm, phản ánh nhịp thi đấu, cảm giác bóng, thời gian kể từ lần thi đấu/tập luyện phù hợp và mức duy trì cường độ thực chiến. Là biến trạng thái có thể tăng/giảm theo thời gian. | Không phải kỹ năng nền, phong độ dài hạn, thể lực, y tế hoặc độ ổn định phong độ. Tách thiếu nhịp thi đấu khỏi mệt mỏi/chấn thương. | STATE_VALUE; cần điểm trạng thái có giới hạn và quy tắc suy giảm/hồi phục | Match Readiness / Sharpness |
| ATTR_COND_05 | Mức nhạy với phong độ | Mức độ hiệu suất ngắn hạn thay đổi khi trạng thái tâm lý/thi đấu biến động tích cực hoặc tiêu cực, sau khi kiểm soát năng lực nền, vai trò và độ khó. Đo độ dốc/độ nhạy của phản ứng hiệu suất với biến động trạng thái, không đo trạng thái hiện tại. | Khác Độ ổn định phong độ (biến thiên tổng thể), Tâm lý vững vàng, Độ sắc bén (trạng thái hiện tại) và tính khí. Nhạy cao không mặc định tốt/xấu: có thể khuếch đại cả trạng thái tích cực lẫn tiêu cực. | DESCRIPTIVE hoặc tham số phản ứng trạng thái; chưa ánh xạ tuyến tính vào 0–99/OVR | Player Form / State Sensitivity |

### 18.2. Scenario test phân biệt tối thiểu

1. **Độ ổn định phong độ:** dùng chuỗi trận có vai trò/độ khó đa dạng; ước lượng biến thiên hiệu suất phần dư sau điều chỉnh cơ hội, phút thi đấu, đối thủ, chiến thuật, chấn thương và mệt mỏi. So sánh với hiệu suất trung bình để chứng minh hai đại lượng độc lập.
2. **Chống chịu mệt mỏi:** thực hiện chuỗi tải tăng dần trong cùng điều kiện; đo tốc độ suy giảm vận tốc, chất lượng hành động và cường độ. Tách mức tiêu hao ban đầu khỏi tốc độ hồi phục sau bài test.
3. **Nguy cơ chấn thương:** mô hình xác suất theo loại chấn thương và thời gian phơi nhiễm; kiểm tra calibration, precision/recall và sai lệch nhóm. Không dùng số lần chấn thương hoặc ngày nghỉ thô khi thiếu mẫu số phơi nhiễm.
4. **Độ sắc bén thi đấu:** so sánh cùng cầu thủ sau các khoảng không thi đấu khác nhau, kiểm soát tải tập, thể lực, chấn thương và đối thủ; theo dõi trạng thái và tốc độ trở lại ngưỡng nền.
5. **Mức nhạy với phong độ:** tạo biến động trạng thái tích cực/tiêu cực trong môi trường kiểm thử; đo độ dốc thay đổi hiệu suất theo trạng thái, không dùng điểm trạng thái hiện tại làm điểm nhạy. Kiểm tra phản ứng thuận lợi và bất lợi riêng biệt.

### 18.3. Phân lớp, hiệu chuẩn và điều kiện chấp nhận

- Tách ba lớp dữ liệu: năng lực/đặc trưng nền theo mùa (01, 02), hồ sơ rủi ro (03), trạng thái theo thời gian (04) và tham số phản ứng trạng thái (05). Nếu schema chỉ cho phép một kiểu giá trị, phải sửa schema thay vì ép tất cả thành thang năng lực.
- ATTR_COND_01: điểm cao biểu thị biến thiên hiệu suất đã điều chỉnh thấp; 02: suy giảm chậm; 03: rủi ro thấp là tốt nhưng phải giữ xác suất/cửa sổ gốc; 04 là state value có quy tắc tăng/giảm; 05 không có chiều tốt/xấu phổ quát.
- Không cho ATTR_COND_03 trực tiếp gây chấn thương theo xác suất đơn lẻ thiếu phơi nhiễm; hệ thống y tế mô hình hóa rủi ro có điều kiện, tải và yếu tố ngẫu nhiên được kiểm soát.
- Không để ATTR_COND_04 cộng/trừ vĩnh viễn vào profile mùa hoặc thẻ cầu thủ; trạng thái thuộc lớp SaveProfile/MatchState hoặc lớp runtime phù hợp.
- Không để ATTR_COND_05 nhân tuyến tính mọi thuộc tính. Chỉ áp dụng cho phản ứng trạng thái có bằng chứng, có giới hạn và được kiểm tra ablation.
- Telemetry tối thiểu: lịch thi đấu/tập luyện, phút thi đấu, tải vận động, hồi phục, y tế, loại/thời gian chấn thương, trạng thái sắc bén, biến trạng thái tâm lý/thi đấu, hiệu suất theo hành động, vai trò và độ khó.
- Chưa chốt mô hình y tế, ngưỡng chấn thương, công thức hồi phục, điểm neo 0–99, OVR hoặc modifier gameplay.

### 18.4. Quy tắc dữ liệu bắt buộc

- Profile mùa chỉ lưu tham số nền/ước lượng ổn định có kỳ tham chiếu; trạng thái trận/ngày lưu ở lớp runtime/lịch sử trạng thái, không ghi đè hồ sơ mùa.
- Mọi xác suất rủi ro lưu loại sự kiện, cửa sổ dự báo, đơn vị phơi nhiễm, phiên bản mô hình và độ tin cậy.
- Mọi state value có timestamp, nguồn cập nhật, quy tắc decay/recovery và giới hạn hợp lệ.
- Tham số nhạy trạng thái phải hiệu chuẩn trên dữ liệu dọc theo thời gian, không suy ra từ một mùa hoặc vài trận.

## 19. Tổng kết AUD-002 sau khi hoàn tất bản nháp 9 nhóm

| Nhóm | Số thuộc tính | Trạng thái bản nháp |
|---|---:|---|
| Kỹ thuật | 19 | Có bản nháp |
| Thể chất | 11 | Có bản nháp |
| Tư duy & tâm lý | 11 | Có bản nháp |
| Tấn công | 8 | Có bản nháp |
| Phòng ngự | 9 | Có bản nháp |
| Thủ môn | 10 | Có bản nháp |
| Tương tác bóng | 7 | Có bản nháp |
| Chuyển động | 8 | Có bản nháp |
| Phong độ (tên nguồn: Thể trạng & ổn định) | 5 | Có bản nháp |
| **Tổng** | **88** | **88/88 có bản nháp định nghĩa** |

**Kết luận trạng thái:** hoàn tất giai đoạn viết bản nháp định nghĩa cho 88/88 thuộc tính. Chưa đồng nghĩa AUD-002 đã nghiệm thu cuối: còn bước duyệt đề xuất, kiểm tra độc lập/ablation, chốt phân lớp và điểm neo đo lường, cập nhật workbook chính thức, hiệu chuẩn dữ liệu và tích hợp OVR/gameplay. Không tự động đổi tên, gộp hoặc xóa thuộc tính trong danh mục gốc.


## 20. Đồng bộ workbook và kiểm tra toàn vẹn — bản V1.7

**Trạng thái:** ĐÃ TẠO BẢN WORKBOOK V1.7 VÀ KIỂM TRA CẤU TRÚC; FILE EXCEL CHƯA ĐƯỢC ĐỒNG BỘ LÊN REPOSITORY.  
**Tên bản xuất:** `Bo_danh_muc_nen_tang_game_bong_da_v1_7_AUD002_day_du_9_nhom.xlsx`.

### 20.1. Phạm vi đồng bộ

- Giữ nguyên sheet gốc `04_TU_DIEN_THUOC_TINH` và toàn bộ 88 mã thuộc tính.
- Giữ các sheet đặc tả đã có cho Kỹ thuật, Thể chất, Tư duy & tâm lý, Tấn công.
- Bổ sung sheet đặc tả cho Phòng ngự (9), Thủ môn (10), Tương tác bóng (7), Chuyển động (8) và Phong độ/Thể trạng & ổn định (5).
- Sheet 17 được cập nhật trạng thái, enum phân lớp/chiều giá trị và các cổng nghiệm thu tiếp theo.
- Không thay đổi ID, không xóa/gộp thuộc tính, không sửa công thức OVR hoặc thông số gameplay.

### 20.2. Kết quả kiểm tra tự động

| Kiểm tra | Kết quả |
|---|---:|
| Số mã ở từ điển gốc | 88 |
| Số mã ở các sheet đặc tả 18–26 | 88 |
| Mã duy nhất ở sheet đặc tả | 88 |
| Mã thiếu hoặc thừa so với sheet gốc | 0 |
| Mã trùng | 0 |

Phân bố chiều giá trị trong 88 bản ghi: 84 `HIGHER_IS_BETTER`, 1 `LOWER_IS_BETTER`, 1 `STATE_VALUE`, 2 `DESCRIPTIVE`. Đây là phân loại đề xuất trong bản nháp, chưa phải quyết định hiệu chuẩn cuối.

### 20.3. Enum phân lớp chuẩn hóa

- `BASELINE_ABILITY`: năng lực nền theo mùa.
- `BASELINE_PROFILE`: đặc trưng hồ sơ nền, không mặc định tốt/xấu.
- `BASELINE_COMPOSITE_PENDING_ABLATION`: thuộc tính tổng hợp phải qua ablation trước khi dùng độc lập.
- `BASELINE_ABILITY_PROFILED_BY_FOOT`: năng lực nền có khả năng cần profile theo chân.
- `RISK_PROFILE`: hồ sơ rủi ro, không phải năng lực.
- `STATE_VALUE`: trạng thái có timestamp và quy tắc cập nhật/decay/recovery.
- `STATE_RESPONSE_PARAMETER`: tham số mô tả độ nhạy/phản ứng với trạng thái.
- `DESCRIPTIVE`: đặc trưng mô tả, không ánh xạ mặc định thành điểm tốt/xấu.

Trong bản V1.7, phân bố lớp là: 80 `BASELINE_ABILITY`, 2 `BASELINE_COMPOSITE_PENDING_ABLATION`, 1 `BASELINE_ABILITY_PROFILED_BY_FOOT`, 1 `BASELINE_PROFILE`, 1 `RISK_PROFILE`, 1 `STATE_VALUE`, 1 `STATE_RESPONSE_PARAMETER`, 1 `DESCRIPTIVE`.

### 20.4. Giới hạn và cổng tiếp theo

- Kiểm tra toàn vẹn ID không thay thế rà soát chất lượng định nghĩa, nguồn dữ liệu, độ tin cậy hoặc hiệu lực đo lường.
- Một số thuộc tính nền vẫn có thể chồng lấn về mặt nhân quả; cần ablation, kiểm tra độ tin cậy và giá trị dự báo tăng thêm.
- Chưa có điểm neo định lượng 0–99; chưa hiệu chuẩn theo dữ liệu cầu thủ; chưa phê duyệt OVR, modifier gameplay hay import production.
- Bản Excel V1.7 hiện được tạo trong phiên làm việc; cần đưa file nhị phân vào thư mục repository sau khi có đường đồng bộ tệp phù hợp. Không ghi nhận rằng file đã được commit.


## 21. Ma trận chồng lấn liên nhóm và kế hoạch ablation

**Trạng thái:** RÀ SOÁT RỦI RO KHÁI NIỆM; CHƯA KẾT LUẬN GỘP/XÓA.  
Mục tiêu là chỉ ra các cặp/nhóm có nguy cơ cùng giải thích một kết quả gameplay. Có quan hệ tương quan hoặc cùng xuất hiện trong một pha bóng không đủ chứng minh trùng lặp. Mỗi cặp phải được kiểm tra bằng scenario giữ biến gần nghĩa ổn định, đo giá trị dự báo tăng thêm và thử tắt từng biến.

| Ưu tiên | Cặp/nhóm cần kiểm tra | Nguy cơ tính trùng | Cách tách bằng test/telemetry | Điều kiện quyết định |
|---|---|---|---|---|
| P0 | ATTR_TECH_01 Kiểm soát bóng / TECH_02 Chạm bước một / TECH_03 Khống chế bóng gần / BALL_01 Tiếp xúc đầu tiên / BALL_04 Ổn định chạm bóng | Cùng ảnh hưởng khoảng cách bóng, lỗi chạm và giữ quyền kiểm soát; có thể lặp kết quả một lần chạm thành nhiều modifier. | Gắn sự kiện theo từng touch: first-touch vs touch sequence; tách chất lượng lần chạm, khoảng cách thao tác liên tục, quyền kiểm soát qua chuỗi và độ phân tán qua nhiều lần lặp. | Mỗi thuộc tính phải dự báo một chỉ tiêu khác nhau hoặc chứng minh phần phương sai riêng; nếu không thì không cho cùng tác động một biến vật lý. |
| P0 | PHY_01 Tăng tốc / PHY_08 Sức bùng nổ / MOVE_04 Tốc độ bước đầu | Cùng ảnh hưởng gia tốc ngắn và thời gian vài mét đầu. | Test xuất phát chạy thẳng, test phát lực nhanh không chạy, test vài bước đầu; ghi lực/đường cong vận tốc và thời gian mốc. | Sức bùng nổ chỉ giữ độc lập nếu dự báo được nhiều hành động phát lực ngoài chạy; MOVE_04 phải có giá trị riêng ngoài PHY_01. |
| P0 | PHY_03 Nhanh nhẹn / MOVE_01 Bán kính xoay / MOVE_02 Giảm tốc / MOVE_03 Đổi hướng | Một thao tác đổi hướng có thể bị tính bốn lần. | Tách quỹ đạo hình học, năng lực hãm, thay đổi vector vận tốc và bài tổng hợp phản ứng tín hiệu; ghi vận tốc đầu/cuối, góc, quãng hãm, bán kính. | Thuộc tính tổng hợp Nhanh nhẹn không được cộng lại toàn bộ thành phần nếu chưa chứng minh giá trị dự báo độc lập. |
| P0 | PHY_07 Thể lực / PHY_11 Khả năng hồi phục / COND_02 Chống chịu mệt mỏi / MOVE_06 Hiệu quả chạy | Cùng tác động suy giảm hiệu suất, chi phí vận động và khả năng trở lại trạng thái nền. | Đo tải ban đầu, độ dốc suy giảm theo tải, chi phí trên đơn vị công việc và đường cong hồi phục sau tải ở các phiên riêng. | Tách nguồn dự trữ/duy trì hoạt động, khả năng chống suy giảm, hiệu quả kinh tế vận động và tốc độ hồi phục; không dùng một biến stamina runtime cho cả bốn. |
| P0 | MENTAL_05 Nhận thức / MENTAL_06 Nhận thức không gian / MENTAL_02 Phán đoán / MENTAL_03 Ra quyết định / MENTAL_07 Tư duy chiến thuật | Chuỗi nhận tín hiệu–biểu diễn không gian–dự báo–chọn hành động có thể bị nhập vào một điểm quyết định tổng hợp. | Dùng bài test theo từng mốc thời gian: phát hiện tín hiệu, tái tạo vị trí, dự báo sự kiện, chọn phương án; lưu cả độ chính xác và thời điểm. | Mỗi biến chỉ tác động đúng giai đoạn pipeline; không dùng kết quả cuối pha làm proxy cho tất cả giai đoạn. |
| P0 | ATTACK_01 Chọn vị trí / ATTACK_02 Di chuyển không bóng / ATTACK_03 Di chuyển trong vòng cấm / ATTACK_04 Canh thời điểm chạy / ATTACK_05 Khai thác khoảng trống | Kết quả tạo cơ hội hoặc nhận bóng có thể bị tính cho vị trí, quỹ đạo, thời điểm và nhận diện khoảng trống cùng lúc. | Lưu trajectory, vị trí tại từng thời điểm, thời điểm khởi chạy, vùng trống có sẵn, tuyến chuyền khả thi và vai trò/chỉ dẫn. | Tách trạng thái vị trí, chất lượng quỹ đạo, đồng bộ thời gian và nhận diện/chiếm lĩnh khoảng trống; kiểm tra theo vai trò. |
| P0 | DEF_01 Nhận thức phòng ngự / DEF_02 Cắt đường chuyền / DEF_07 Giữ vị trí / DEF_08 Tư duy áp sát / DEF_09 Canh thời điểm tranh chấp | Cùng có thể giải thích việc phòng ngự thành công hoặc chặn pha bóng. | Ghi nhận biết tín hiệu, vị trí trước hành động, quyết định hướng ép, thời điểm can thiệp và kỹ thuật thực thi thành các event riêng. | Không dùng tỷ lệ cắt bóng/tắc bóng cuối cùng làm điểm cho cả nhận thức, định vị, quyết định và timing. |
| P0 | GK_01 Phản xạ / GK_02 Bay người / GK_04 Chọn vị trí / GK_05 Phán đoán / GK_06 Đối mặt | Cùng ảnh hưởng xác suất cứu thua; Đối mặt có thể là composite bao hàm toàn bộ thành phần. | Ghi dự báo trước sút, vị trí trước sút, độ trễ phản ứng, khả năng vươn tới và quyết định 1v1; chạy ablation bỏ GK_06 trước. | GK_06 chỉ được dùng độc lập nếu tăng giá trị dự báo ngoài bốn thành phần và không nhân đôi tác động gameplay. |
| P0 | GK_07 Kiểm soát bóng bổng / GK_03 Bắt bóng / GK_08 Đấm bóng / BALL_06 Khống chế bóng bổng | Cùng xuất hiện trong bóng bổng nhưng khác vai trò, bối cảnh và cách kết thúc pha bóng. | Phân biệt thủ môn/cầu thủ sân; tách đọc điểm rơi, chiếm lĩnh vùng, bắt dính và đấm giải nguy theo sự kiện. | Không dùng chung một chỉ số “aerial control” cho thủ môn và cầu thủ sân; tách kỹ thuật kết thúc khỏi năng lực xử lý tình huống. |
| P1 | BALL_02 Hướng đỡ bóng / MOVE_07 Hướng thân người / BALL_07 Phối hợp thân người với bóng / MOVE_08 Điều phối chuyển động | Cùng chịu ảnh hưởng tư thế và đồng bộ cơ thể trong tình huống nhận bóng/chuyển động. | Ghi hướng bóng sau chạm, hướng thân/hông, sai số tư thế–bóng và đồng bộ toàn thân trong bài test có/không bóng. | BALL_07 chỉ giữ phần phối hợp đặc thù cơ thể–bóng; MOVE_08 chỉ giữ phối hợp vận động tổng quát. |
| P1 | COND_01 Độ ổn định phong độ / BALL_04 Độ ổn định khi chạm bóng / MENTAL_01 Bình tĩnh | Các dạng “ổn định” khác cấp độ: nhiều trận, nhiều lần chạm và phản ứng dưới áp lực. | Dùng ba cửa sổ đo độc lập: chuỗi trận đã điều chỉnh, lặp touch trong điều kiện tương đương, chênh lệch hiệu suất áp lực/đối chứng. | Không tái sử dụng cùng variance score; phải nêu rõ đơn vị phân tích và khoảng thời gian. |
| P1 | COND_04 Độ sắc bén / COND_05 Mức nhạy với phong độ / COND_01 Độ ổn định phong độ | Có thể nhầm trạng thái hiện tại, độ dốc phản ứng với trạng thái và biến thiên hiệu suất dài hạn. | Dữ liệu dọc theo thời gian: state value tại từng mốc, phản ứng hiệu suất với thay đổi state, variance dài hạn sau điều chỉnh. | COND_04 là state; COND_05 là tham số phản ứng; COND_01 là độ ổn định phần dư. Không nhập chung. |
| P1 | BALL_03 Bảo vệ bóng / PHY_05 Sức mạnh / PHY_04 Thăng bằng / TECH_05 Che chắn bóng | Cùng có thể giải thích khả năng giữ bóng khi tranh chấp. | Tách lực/khối lượng, ổn định trọng tâm, kỹ năng che bóng và kết quả giữ quyền kiểm soát trong điều kiện áp lực tương đương. | Bảo vệ bóng không được trở thành modifier cộng dồn toàn bộ sức mạnh, thăng bằng và kỹ năng che chắn. |

### 21.1. Quy trình ablation bắt buộc

1. Xây dựng baseline chỉ dùng bối cảnh, vai trò, trạng thái và biến vật lý không thuộc tính.
2. Thêm từng thuộc tính đơn lẻ; đo mức cải thiện dự báo/điều khiển trên tập tình huống giữ riêng.
3. Thêm theo cặp/nhóm; đo tương tác và phần phương sai tăng thêm.
4. Tắt từng thuộc tính trong nhóm; so sánh thay đổi chất lượng quyết định, hành động và kết quả có điều kiện.
5. Kiểm tra theo vị trí, vai trò, mức năng lực, độ khó và nhóm dữ liệu để phát hiện thiên lệch.
6. Chỉ cho phép hai thuộc tính cùng tác động một đầu ra nếu có cơ chế tách biệt, telemetry phân giải được và kết quả ablation chứng minh đóng góp độc lập.
7. Lưu phiên bản dữ liệu, seed, cấu hình mô phỏng, metric, confidence interval và kết quả kiểm thử để tái lập.

### 21.2. Cổng quyết định

- **Giữ độc lập:** có định nghĩa khác nhau, phép đo riêng, độ tin cậy đủ và giá trị dự báo tăng thêm.
- **Giữ nhưng chỉ dùng mô tả/state:** dữ liệu chưa chứng minh chiều tốt/xấu hoặc quan hệ nhân quả với gameplay.
- **Tạm khóa tác động gameplay:** thuộc tính tổng hợp/bao hàm hoặc chưa có ablation.
- **Đề xuất gộp/loại:** chỉ sau khi kiểm thử chứng minh không có giá trị riêng; phải lập quyết định mới, không tự động sửa 88 mã.


## 22. Ma trận đo lường và telemetry cho 88 thuộc tính

**Workbook đích:** `Bo_danh_muc_nen_tang_game_bong_da_v1_8_AUD002_do_luong_hieu_chuan.xlsx`.  
**Trạng thái:** ĐÃ TẠO MA TRẬN ĐỀ XUẤT 88/88; CHƯA THỬ NGHIỆM THỰC TẾ, CHƯA CÓ DATASET/ANCHOR ĐÃ XÁC MINH.

Sheet `27_AUD002_DO_LUONG` ánh xạ từng ID sang: đại lượng đo gốc/đơn vị đề xuất, chỉ số quan sát, chiều đại lượng gốc, scenario, biến kiểm soát, phân tích/hiệu chỉnh, nguồn dữ liệu ưu tiên, trạng thái độ tin cậy, mẫu khởi tạo prototype, tình trạng điểm neo và cổng nghiệm thu.

### 22.1. Nguyên tắc phép đo

- Tách đại lượng đo gốc khỏi điểm năng lực game. Ví dụ: thời gian, sai số góc, sai số vị trí, tỷ lệ thành công có điều kiện, độ dốc suy giảm, xác suất rủi ro và state value là các loại biến khác nhau.
- Chiều của đại lượng gốc có thể ngược chiều với điểm năng lực. Chỉ chuyển thành HIGHER_IS_BETTER sau bước biến đổi/hiệu chỉnh có định nghĩa.
- Tỷ lệ hành động phải có mẫu số cơ hội và độ khó; không dùng số lần thô làm điểm thuộc tính.
- Điều chỉnh theo vai trò, vị trí, độ khó, đối thủ, số cơ hội, chân sử dụng, tư thế, trạng thái thể lực, bề mặt và điều kiện môi trường khi có liên quan.
- Nguồn ưu tiên: telemetry/event có ground truth và provenance; tracking/pose/motion capture; dữ liệu trận có nguồn, quyền sử dụng và metadata. Không coi rating cộng đồng hay tổng thống kê thô là ground truth.
- Độ tin cậy hiện tại của cả 88 thuộc tính ghi là CHƯA ĐÁNH GIÁ vì chưa có dataset/protocol thực nghiệm và kiểm định độc lập. Mẫu prototype ghi trong workbook chỉ là gợi ý khởi tạo, không phải cỡ mẫu nghiên cứu cuối.

### 22.2. Điểm neo 0–99

Chưa gán điểm neo số cho bất kỳ thuộc tính nào. Khi có cohort hợp lệ, quy trình đề xuất là: hiệu chỉnh độ khó/cơ hội bằng mô hình phù hợp; kiểm tra test–retest và sai số đo; tạo phân bố tham chiếu theo vai trò/bối cảnh; ánh xạ đơn điệu theo chiều đã định nghĩa; mô tả anchor hành vi cho từng vùng điểm; giữ confidence/uncertainty và version mapping. Không mặc định 50 là trung bình, 99 là cực đại thực tế hoặc dùng cùng mapping cho mọi thuộc tính.

## 23. Quy trình hiệu chuẩn và cổng nghiệm thu

Workbook V1.8 bổ sung:
- `28_AUD002_HIEU_CHUAN`: 9 giai đoạn từ đặc tả cấu trúc, xây test, thu cohort, hiệu chỉnh bối cảnh, reliability, calibration 0–99, fairness/drift, ablation/gameplay đến phê duyệt vận hành.
- `29_AUD002_NGHIEM_THU`: 10 cổng G01–G10. G01 đạt ở mức kiểm tra cấu trúc; G02–G09 chưa có đủ bằng chứng; G10 (OVR/gameplay integration) đang khóa.

### 23.1. Điều kiện mở cổng

- G01: 88/88 ID khớp giữa từ điển gốc và ma trận đo lường, không thiếu/thừa/trùng — đã kiểm tra tự động.
- G02–G03: cần review định nghĩa, ranh giới và schema/persistence để tách baseline, profile, risk, state, response và descriptive.
- G04–G05: cần test protocol chạy được, telemetry, nguồn, license, provenance và lineage.
- G06–G08: cần reliability, calibration, uncertainty, fairness và holdout/drift reports; ngưỡng phải được duyệt trước khi xem kết quả.
- G09: cần ablation chứng minh đóng góp tăng thêm và không double counting.
- G10: chỉ mở sau các cổng trước và phê duyệt liên ngành; chưa tính OVR hay modifier gameplay.

**Giới hạn:** Workbook V1.8 là artifact đã tạo và kiểm tra cấu trúc trong phiên làm việc. File nhị phân chưa được commit lên repository; không coi việc cập nhật tài liệu Markdown là đã đồng bộ workbook lên GitHub.

## 24. Mô hình lưu trữ và vòng đời dữ liệu Player DNA

**Phiên bản thiết kế:** 0.1 — đề xuất khái niệm, chưa phải schema vật lý.  
**Workbook:** V1.9, sheet 30–32.  
**Trạng thái:** ĐÃ LẬP BẢN NHÁP; CHỜ REVIEW/NGHIỆM THU SCHEMA VÀ KIỂM THỬ PROTOTYPE.

### 24.1. Phân lớp lưu trữ

Không lưu 88 thuộc tính thành một khối phẳng duy nhất trên Player. Phân tách theo owner, scope và vòng đời:

1. **Player identity:** chỉ giữ định danh dài hạn; không chứa năng lực mùa hoặc trạng thái trận.
2. **PlayerSeasonProfile:** hồ sơ nền cho một Player trong một Season. Đây là nguồn chuẩn cho năng lực theo mùa, theo Q-001.
3. **PlayerCompetitionProfile:** chỉ tạo khi có khác biệt thực sự theo kỳ giải; tham chiếu PlayerSeasonProfile và lưu sparse delta/override. Khi không có override, đọc giá trị từ profile mùa; không sao chép toàn bộ profile.
4. **PlayerAttributeValue:** lưu từng giá trị thuộc tính cùng definition version, raw/normalized value, trạng thái dữ liệu, đơn vị, độ tin cậy/độ bất định và provenance. Giá trị thiếu không được hiểu là 0.
5. **MatchState:** lưu trạng thái biến đổi trong trận như fatigue, sharpness/form runtime hoặc state khác đã được định nghĩa. Có timestamp, match clock và version; không ghi ngược trạng thái ngắn hạn vào PlayerSeasonProfile.
6. **InjuryRiskProfile:** lưu dự báo rủi ro theo loại rủi ro và forecast horizon, có as-of time, exposure denominator, model version, confidence/calibration. Phân biệt xác suất chấn thương tương lai với tình trạng chấn thương hiện tại.
7. **PlayerFootAbilityOverride:** chỉ lưu khác biệt theo chân/hành động khi có bằng chứng; sparse override với fallback về giá trị chung. Không nhân đôi toàn bộ 88 thuộc tính cho chân trái và phải.
8. **PlayerBodyProfile:** lưu dữ liệu mô tả/hình thể có nguồn, đơn vị và thời gian hiệu lực; không suy diễn archetype/kỹ năng và không vào OVR mặc định.
9. **AttributeEvidence/SourceRecord:** giữ nguồn, phương pháp, license, thời điểm thu thập và lineage để truy nguyên giá trị.
10. **AttributeGameplayBinding:** cấu hình versioned nối thuộc tính với subsystem/đầu ra mô phỏng. Thuộc tính composite hoặc chưa qua ablation mặc định gameplay_enabled=false.

### 24.2. Ranh giới thời gian và persistence

| Dữ liệu | Phạm vi | Persistence | Quy tắc cập nhật |
|---|---|---|---|
| Player identity | Dài hạn | Bền vững | Sửa bằng audit; không đổi ID |
| PlayerSeasonProfile | Một Player × một Season | Giữ lịch sử mùa | Revision có kiểm soát; không ghi đè mùa cũ |
| PlayerCompetitionProfile | Một Player × CompetitionSeason | Chỉ tồn tại khi cần | Sparse delta; fallback về profile mùa |
| PlayerAttributeValue | Một thuộc tính × profile/version | Bền vững theo revision | Raw value tách normalized value; lưu trạng thái missing/estimated |
| MatchState | Một Player × Match × thời điểm | Runtime; snapshot/event tùy replay policy | Tick/event có timestamp; decay/recovery trong simulation |
| InjuryRiskProfile | Một risk type × forecast horizon | Lưu snapshot dự báo để audit | Tính lại theo exposure/context/model version |
| PlayerFootAbilityOverride | Một chân × action type × attribute | Bền vững theo mùa khi có bằng chứng | Chỉ ghi override khác default |
| PlayerBodyProfile | Một phiên bản mô tả theo thời gian | Bền vững theo revision | Cập nhật theo nguồn mới/đính chính |
| AttributeEvidence | Một nguồn/bằng chứng | Append-only theo audit/license | Bổ sung bằng chứng, không xóa lịch sử nguồn |

### 24.3. Quy tắc kế thừa và snapshot

- Profile mùa là baseline; profile giải chỉ ghi phần khác biệt đã xác minh.
- Giá trị vắng mặt trong profile giải kích hoạt fallback; không đồng nghĩa giá trị 0. Cần phân biệt MISSING, NOT_APPLICABLE, SUPPRESSED và explicit override-null nếu schema vật lý cần hỗ trợ.
- MatchState được khởi tạo từ baseline và trạng thái hợp lệ trước trận, sau đó được simulation cập nhật. Không persist từng tick vào hồ sơ mùa.
- Snapshot chỉ được tạo tại checkpoint/event cần replay, audit hoặc khôi phục; snapshot phải mang schema/state version và match clock.
- SaveProfile là slot tiến trình offline theo Q-004; metadata save/revision không sở hữu dữ liệu master Player theo nghĩa nguồn chuẩn và không làm thay đổi profile mùa.

### 24.4. Footedness và tránh nhân đôi năng lực

Chân thuận/chân không thuận không mặc định là một scalar đủ cho mọi hành động. Đề xuất lưu giá trị chung và chỉ tạo override theo foot × action_type × attribute_id khi dữ liệu cho thấy khác biệt có ý nghĩa (ví dụ chuyền, sút, rê, chạm bước một). Quy tắc đọc: giá trị chung → override đúng chân/hành động. Không tự tạo hai bộ 88 thuộc tính trái/phải; không cộng cả baseline lẫn override như hai modifier độc lập.

### 24.5. Risk, state và mô tả không được nhập vào OVR nền

- Rủi ro chấn thương là xác suất có điều kiện theo horizon/exposure, không phải năng lực thấp. Không đảo chiều rồi nhét vào OVR.
- Trạng thái phong độ, fatigue, sharpness là giá trị theo thời gian; không ghi đè năng lực mùa.
- Hình thể và dữ liệu mô tả không tự động đại diện cho kỹ năng, archetype hoặc hiệu quả gameplay.
- Thuộc tính composite đang chờ ablation phải giữ trạng thái khóa gameplay; không cộng trùng với các thành phần.

### 24.6. Metadata tối thiểu và versioning

Các trường khái niệm cần được hỗ trợ tùy entity: schema_version, record_revision, definition_version_id, value_status, unit_code, direction, value_raw, value_normalized, confidence, uncertainty, source_id, measured_at, valid_from, valid_to, created_at, updated_at. MatchState cần thêm observed_at, match_clock, state_version; risk cần as_of_time, forecast_horizon, model_version, exposure_denominator.

PK vẫn là opaque ID; UUIDv7/ULID và cách triển khai vật lý chưa được quyết định. Không khóa SQL type, index hoặc serialization trước khi chọn DB/engine và thử nghiệm migration.

### 24.7. Quan hệ khái niệm

- Player 1:N PlayerSeasonProfile.
- PlayerSeasonProfile 1:N PlayerAttributeValue.
- PlayerSeasonProfile 0:N PlayerCompetitionProfile; mỗi profile giải thuộc đúng một profile mùa cha và một CompetitionSeason.
- PlayerSeasonProfile 0:N PlayerFootAbilityOverride.
- PlayerSeasonProfile 0:N InjuryRiskProfile.
- Player 1:N PlayerBodyProfile.
- Match 1:N MatchState; Player 1:N MatchState theo các trận.
- PlayerAttributeValue/RiskProfile 1:N AttributeEvidence theo lineage.
- AttributeDefinitionVersion được tham chiếu bởi mọi giá trị có sử dụng định nghĩa đó.
- AttributeGameplayBinding tham chiếu AttributeDefinitionVersion và subsystem/config version.

### 24.8. Cổng review và giới hạn

Bản nháp này làm rõ owner, scope, vòng đời, persistence, fallback và metadata ở mức khái niệm; chưa chứng minh hiệu năng, độ tin cậy, tính đúng của migration hoặc khả năng replay. G02 trong checklist vẫn chưa được đánh dấu đạt cho tới khi schema được review, các constraint được thử nghiệm và bằng chứng được lưu. G10 (OVR/gameplay integration) tiếp tục khóa. Không thay đổi 88 ID, taxonomy chín nhóm hoặc các quyết định AUD-001 đã duyệt.

Workbook V1.9 có sheet 30_AUD002_SCHEMA, 31_AUD002_VONG_DOI, 32_AUD002_TU_DIEN_TRUONG. File nhị phân được tạo và kiểm tra cấu trúc trong phiên làm việc; chưa được commit lên GitHub.


## 25. Ràng buộc toàn vẹn và invariant schema

**Workbook:** V2.0, sheet 33_AUD002_RANG_BUOC.  
**Trạng thái:** 28 ràng buộc khái niệm đã đặc tả; chưa triển khai thành constraint của DB cụ thể.

### 30.1. Khóa và quan hệ

- Player: opaque PK ổn định; không dùng tên/số áo làm khóa.
- PlayerSeasonProfile: UNIQUE(player_id, season_id); FK player/season hợp lệ.
- PlayerCompetitionProfile: UNIQUE(parent_profile_id, competition_season_id); parent phải cùng player và season với kỳ giải.
- Sparse override: UNIQUE theo owner profile + attribute + definition version; absence nghĩa là fallback, không phải 0.
- AttributeDefinitionVersion: UNIQUE(attribute_id, version); version đã được tham chiếu không được sửa nội dung tại chỗ.
- PlayerAttributeValue: UNIQUE(profile_id, attribute_id, definition_version_id); FK definition/version hợp lệ.
- Foot override: UNIQUE(profile, foot, action_type, attribute, definition_version); foot target chỉ LEFT/RIGHT.

### 30.2. Giá trị và provenance

- Mọi value phải tương thích data class, unit, direction và definition version.
- MISSING, NOT_APPLICABLE, SUPPRESSED không được diễn giải thành số 0; status/value phải nhất quán.
- OBSERVED yêu cầu source/evidence và measured_at; ESTIMATED/IMPUTED phải có method/provenance.
- Raw value giữ đơn vị gốc; normalized value yêu cầu mapping version rõ ràng.
- Evidence append-only; đính chính bằng superseding record/revision, không hard-delete dấu vết.

### 30.3. State, risk, temporal và save

- MatchState source profile phải thuộc cùng player; match clock không giảm; event import idempotent.
- MatchState không được ghi vào PlayerSeasonProfile; runtime state không thuộc OVR baseline.
- Injury risk probability nằm trong [0,1], forecast horizon > 0, as_of_time và exposure denominator/unit/window bắt buộc; model version/calibration phải truy được.
- Temporal interval phải hợp lệ; chính sách overlap và biên inclusive/exclusive phải thống nhất ở bước physical schema.
- Snapshot mang schema/state version, match clock và checksum.
- Save restore bảo toàn identity/revision; reward event có idempotency key để tránh nhân đôi.
- Revision tăng đơn điệu; sửa lịch sử tạo revision/audit mới.

### 30.4. Cổng gameplay

AttributeGameplayBinding phải được kiểm tra với data class và acceptance status. Composite pending ablation, state, risk và descriptive không được bật vào baseline OVR. Mặc định gameplay_enabled=false cho binding chưa được nghiệm thu.

## 26. Kiểm thử schema và phạm vi xác minh

**Workbook:** V2.0, sheet 34_AUD002_TEST_SCHEMA và 35_AUD002_KET_QUA.

- Đã lập 22 kịch bản kiểm thử tổng hợp: uniqueness/FK, parent-child consistency, fallback, missingness, provenance, foot override, state clock/idempotency, risk bounds, temporal validity, gameplay gate, restore/reward deduplication, version mismatch và revision monotonicity.
- Reference validator chạy trên fixture tổng hợp: **22/22 kịch bản logic đạt kết quả mong đợi**.
- Đây chỉ là kiểm tra logic tham chiếu ở cấp mô hình; không phải DB integration test, concurrency test, migration test trên engine thật hoặc performance test.
- 28 ràng buộc đang ở trạng thái ĐỀ XUẤT. Chưa có DB engine được chọn nên chưa viết SQL DDL hay khẳng định constraint đã chạy trong production.
- G02 chỉ có thể xem xét mở sau review nghiệp vụ, review schema và kiểm thử trên implementation được chọn. G10 OVR/gameplay tiếp tục khóa.
- Không thay đổi 88 ID, taxonomy chín nhóm hoặc quyết định AUD-001.


## 27. AUD-002 — ánh xạ 88 thuộc tính vào mô hình lưu trữ

**Trạng thái:** BẢN NHÁP ÁNH XẠ LOGIC; CHƯA PHẢI SCHEMA VẬT LÝ HAY QUYỀN GHI/GAMEPLAY.

Workbook V2.1 bổ sung sheet `36_AUD002_ANH_XA_88`, đối chiếu từng ID từ sheet nguồn với lớp dữ liệu, thực thể lưu trữ logic, phép đo, nguồn ưu tiên, semantics khi thiếu dữ liệu, phạm vi override, chính sách OVR/gameplay và cổng nghiệm thu.

Kết quả kiểm tra cấu trúc:
- 88/88 ID nguồn có đúng một dòng ánh xạ; không thay đổi ID.
- 88/88 có định nghĩa thao tác, đại lượng đo/phương pháp và nguồn ưu tiên ở mức bản nháp.
- Phân lớp theo workbook: 80 BASELINE_ABILITY; 2 BASELINE_COMPOSITE_PENDING_ABLATION; 1 BASELINE_ABILITY_PROFILED_BY_FOOT; 1 DESCRIPTIVE; 1 BASELINE_PROFILE; 1 RISK_PROFILE; 1 STATE_VALUE; 1 STATE_RESPONSE_PARAMETER.
- Toàn bộ 88 thuộc tính vẫn không có trọng số OVR được duyệt. Không thuộc tính nào được tự động bật gameplay.
- Mọi giá trị thiếu phải giữ trạng thái MISSING/UNKNOWN phù hợp; không thay bằng 0.

### 27.1. Quy tắc ánh xạ và override

- Năng lực nền được lưu theo PlayerSeasonProfile/PlayerAttributeValue. PlayerCompetitionProfile chỉ là sparse delta khi có bằng chứng khác biệt theo giải; field không override fallback về cùng definition version ở profile mùa.
- Thuộc tính theo chân dùng PlayerFootAbilityOverride với dimension chân × hành động; không nhân bản 88 thuộc tính thành bộ trái/phải.
- Composite thủ môn (Đối mặt, Kiểm soát bóng bổng) giữ trạng thái chờ ablation; không cộng đồng thời điểm composite và các thành phần tạo nên nó.
- Độ ổn định phong độ là tham số hồ sơ mùa; trạng thái sắc bén thi đấu là MatchState theo thời điểm; mức nhạy phong độ là tham số của mô hình chuyển trạng thái, không phải trạng thái phong độ hiện tại.
- Nguy cơ chấn thương thuộc InjuryRiskProfile, phải có loại rủi ro, horizon, exposure denominator, as-of time, model version và calibration; không được đưa trực tiếp vào OVR.
- Độ dài sải chân là mô tả hình thái/chuyển động, không tự suy ra tốc độ hay năng lực thể chất; cần xác nhận thực thể mở rộng PlayerBodyProfile/LocomotionProfile.

### 27.2. Giới hạn bằng chứng

88/88 là độ bao phủ ánh xạ cấu trúc, không có nghĩa 88/88 đã được đo hoặc xác minh thực nghiệm. Chưa có dataset cầu thủ, telemetry prototype, độ tin cậy test–retest, calibration cohort, kiểm định bias hoặc DB integration test. Các logical entity extension và override policy vẫn cần review trước khi chuyển thành schema vật lý.

## 28. AUD-002 — truy vết tới subsystem

Workbook V2.1 sheet `37_AUD002_TRACE_SUBSYSTEM` ghi đường đi từ nguồn/evidence → transform/gating → consumer subsystem → biến đầu ra, kèm access mode và rủi ro đếm trùng.

Nguyên tắc:
1. Mỗi kết quả gameplay phải có một đường nhân quả được định nghĩa; không cộng nhiều thuộc tính tương quan vào cùng biến đầu ra nếu chưa có ablation.
2. Perception/Decision không được tính lại lợi thế đã phản ánh trong Action Execution; thuộc tính thực thi không được đại diện cho chất lượng cơ hội hoặc lựa chọn chiến thuật.
3. State và risk là đầu vào runtime có thời gian/horizon, không được ghi ngược vào hồ sơ năng lực nền.
4. Foot override phải có precedence rõ ràng để tránh nhân đôi generic ability và foot modifier.
5. Mô tả hình thái chỉ phục vụ mô tả/animation/biomechanics sau kiểm chứng, không phải buff gameplay.
6. Mọi runtime binding trong ma trận hiện ở trạng thái PROPOSED; chưa được kích hoạt.

## 29. Đối chiếu và cổng nghiệm thu ánh xạ

Workbook V2.1 sheet `38_AUD002_DOI_CHIEU` ghi nhận:
- PASS: 88 thuộc tính nguồn; 88 dòng ánh xạ; 88 ID duy nhất; tập ID nguồn và ánh xạ khớp tuyệt đối.
- PASS: 88/88 có nội dung định nghĩa, phép đo và nguồn ở mức bản nháp; storage entity có ánh xạ logic nhưng một số cần review extension.
- PASS: không có trọng số OVR được duyệt; gameplay binding chưa bật.
- NOT RUN: xác minh thực nghiệm (0/88 đã xác nhận bằng dataset/prototype); DB physical schema/integration test chưa triển khai.

Do đó, AUD-002 đạt **cổng bao phủ ánh xạ logic**, chưa đạt cổng xác nhận đo lường, calibration, DB implementation hoặc gameplay. G02 tiếp tục chờ implementation test; G10 OVR/gameplay tiếp tục khóa.


## 30. Kết quả review nghiệp vụ workbook V2.1 — 2026-12-22

**Trạng thái:** ĐÃ RÀ SOÁT CẤU TRÚC VÀ NHẬN DIỆN VẤN ĐỀ; CÁC KIẾN NGHỊ DƯỚI ĐÂY CHƯA ĐƯỢC DUYỆT THÀNH THAY ĐỔI TAXONOMY/THIẾT KẾ.

### 30.1. Phạm vi kiểm tra và kết quả cấu trúc

Đã mở workbook V2.1 trong Project và kiểm tra các sheet 04, 17–38:
- Workbook có 39 sheet.
- Sheet 04 có 88 thuộc tính, 88 ID duy nhất.
- Sheet 27 có 88 dòng ma trận đo lường; sheet 36 có 88 dòng ánh xạ; sheet 37 có 88 dòng truy vết subsystem.
- Tập ID giữa sheet 04, 27, 36 và 37 khớp hoàn toàn: không thiếu, không thừa, không trùng.
- Tên thuộc tính và nhãn nhóm ở sheet 04 khớp với sheet 36 trên cả 88 dòng.
- Phân lớp ở sheet 36: 80 BASELINE_ABILITY; 2 BASELINE_COMPOSITE_PENDING_ABLATION; 1 BASELINE_ABILITY_PROFILED_BY_FOOT; 1 DESCRIPTIVE; 1 BASELINE_PROFILE; 1 RISK_PROFILE; 1 STATE_VALUE; 1 STATE_RESPONSE_PARAMETER.
- Sheet 38 tự ghi 22/22 fixture logic tham chiếu PASS; đây không phải DB integration test. Không có dữ liệu thực nghiệm được cung cấp trong workbook; 0/88 được xác minh thực nghiệm.

### 30.2. Vấn đề nghiệp vụ cần xử lý trước khi khóa từ điển

**R1 — Taxonomy nhóm chưa khớp DEC-019 (BLOCKER).**
DEC-019/DOC-011 đã duyệt nhóm cấp cao là: Kỹ thuật, Thể chất, Tư duy, Tấn công, Phòng ngự, Thủ môn, Tương tác bóng, Chuyển động, Phong độ. Workbook hiện dùng “Tư duy & tâm lý” và “Thể trạng & ổn định”. Không được coi hai nhãn này là thay đổi đã duyệt. Cần lập bảng ánh xạ 88 thuộc tính về taxonomy đã duyệt và xin duyệt riêng mọi thay đổi tên/ranh giới nhóm.

**R2 — Trộn taxonomy với data class (BLOCKER).**
Nhóm “Thể trạng & ổn định” có 5 thuộc tính nhưng đang chứa nhiều bản chất dữ liệu:
- ATTR_COND_01 — Độ ổn định phong độ: BASELINE_PROFILE.
- ATTR_COND_02 — Chống chịu mệt mỏi: BASELINE_ABILITY.
- ATTR_COND_03 — Nguy cơ chấn thương: RISK_PROFILE, LOWER_IS_BETTER.
- ATTR_COND_04 — Độ sắc bén thi đấu: STATE_VALUE.
- ATTR_COND_05 — Mức nhạy với phong độ: STATE_RESPONSE_PARAMETER.
Không thể lưu cả năm như cùng một loại “chỉ số cầu thủ” hoặc áp chung một thang 0–99. Cần tách rõ nhóm phân loại nghiệp vụ (taxonomy) khỏi lớp lưu trữ/chu kỳ sống (baseline, profile, risk, state, response, descriptive). Việc gán lại nhóm từng thuộc tính vẫn là đề xuất.

**R3 — Sheet danh mục gốc 04 chưa phản ánh định nghĩa chuẩn hóa (BLOCKER).**
Sheet 04 vẫn giữ câu định nghĩa đo lường chung cho cả 88 thuộc tính; định nghĩa thao tác chi tiết nằm ở các sheet AUD-002 và mapping sheet 36. Do đó workbook hiện có hai tầng nội dung: danh mục nguồn cũ và định nghĩa AUD-002 mới. Trước khi xuất dữ liệu hoặc sinh schema, phải xác định sheet/registry nào là nguồn chuẩn có hiệu lực, đồng bộ định nghĩa và version; không được chỉ dựa vào việc ID khớp để kết luận từ điển đã hoàn tất.

**R4 — Composite và thuộc tính theo chân cần cổng riêng (BLOCKER cho gameplay binding).**
ATTR_GK_06 (Đối mặt) và ATTR_GK_07 (Kiểm soát bóng bổng) được phân lớp composite pending ablation; ATTR_BALL_05 (Tiếp xúc bóng bằng chân không thuận) cần mô hình theo chân/hành động. Phải có thành phần cấu thành, quy tắc tổng hợp, dữ liệu bằng chứng và test phân biệt; không được đưa composite vào gameplay/OVR hoặc fallback sai khi chưa qua cổng. Hiện workbook đã khóa mặc định, cần giữ nguyên.

**R5 — Rủi ro đo lường và hiệu chuẩn (BLOCKER cho dữ liệu thật/OVR).**
Các phép đo vẫn là đề xuất; độ tin cậy hiện tại chưa đánh giá, điểm neo 0–99 chưa có, chưa có cohort/dataset và chưa có kiểm định độc lập. Những đại lượng gốc như thời gian, sai số, bán kính hoặc xác suất phải được chuyển đổi có định nghĩa, chiều và hiệu chuẩn; không được hiểu HIGHER_IS_BETTER của điểm năng lực là chiều của đại lượng vật lý thô.

**R6 — Định nghĩa, đơn vị và missingness cần hợp đồng dữ liệu nhất quán.**
Trước DB V1, mỗi thuộc tính phải khai báo rõ raw measure/unit, normalized measure (nếu có), direction của từng đại lượng, điều kiện quan sát, mẫu số/cơ hội, confidence/uncertainty, timestamp/validity, definition_version, provenance và missingness. MISSING/UNKNOWN/NOT_ASSESSED không được đổi thành 0; state không được fallback sang baseline; risk không được fallback thành năng lực.

### 30.3. Những gì đã đạt và chưa đạt

| Hạng mục | Kết quả |
|---|---|
| Bao phủ ID 88/88 giữa các sheet | ĐẠT — kiểm tra cấu trúc |
| Tên thuộc tính/nhóm giữa sheet 04 và 36 | ĐẠT — khớp 88/88 |
| Ma trận đo lường và truy vết | ĐỦ 88/88 dòng nháp |
| Taxonomy so với DEC-019 | CHƯA ĐẠT — cần ánh xạ/duyệt |
| Nguồn chuẩn định nghĩa trong workbook | CHƯA ĐẠT — sheet 04 chưa đồng bộ |
| Composite/foot-specific acceptance | CHƯA ĐẠT — giữ binding khóa |
| Xác minh thực nghiệm | CHƯA THỰC HIỆN — 0/88 |
| Physical schema/DDL/DB integration | CHƯA THỰC HIỆN |
| OVR/G10/runtime binding | TIẾP TỤC KHÓA |

### 30.4. Trình tự xử lý tiếp theo

1. Lập taxonomy crosswalk: nhóm hiện tại → nhóm DEC-019 → lý do → trạng thái đề xuất/duyệt cho từng thuộc tính.
2. Tách data class và storage lifecycle khỏi taxonomy; rà lại 5 thuộc tính ATTR_COND và 3 trường hợp composite/foot-specific.
3. Chốt nguồn chuẩn của definition registry; đồng bộ sheet 04 với định nghĩa đã review nhưng chỉ sau khi các thay đổi được duyệt.
4. Chuẩn hóa measurement contract và missingness/provenance cho 88 thuộc tính.
5. Sau khi các blocker nghiệp vụ được xử lý, mới tạo physical schema/DDL/migration và DB integration tests.
6. OVR/G10 và runtime binding tiếp tục khóa cho tới khi có bằng chứng và phê duyệt tương ứng.

**Yêu cầu hỗ trợ từ người dùng:** Chưa cần quyết định ngay ở bước kiểm kê. Khi có taxonomy crosswalk và phương án xử lý cụ thể cho các thuộc tính xung đột, sẽ trình đúng các điểm cần duyệt; không yêu cầu người dùng tự sửa workbook.


## 31. Bản ánh xạ taxonomy đề xuất theo DEC-019 — CHƯA DUYỆT

Mục này chỉ là phương án để chuẩn bị review; không thay đổi taxonomy DEC-019, không xóa thuộc tính và không sửa workbook nguồn.

### 31.1. Quy tắc ánh xạ

- 72 thuộc tính thuộc các nhóm Kỹ thuật, Thể chất, Tấn công, Phòng ngự, Thủ môn, Tương tác bóng và Chuyển động: giữ nguyên nhóm hiện tại vì nhãn đã khớp taxonomy DEC-019.
- 11 thuộc tính thuộc nhóm workbook “Tư duy & tâm lý”: đề xuất đổi nhãn nhóm về “Tư duy” theo DEC-019; giữ nguyên ID và tên thuộc tính. Việc đổi nhãn chỉ là đồng bộ taxonomy, không có nghĩa mọi thuộc tính đã được kiểm chứng.
- 5 thuộc tính thuộc nhóm workbook “Thể trạng & ổn định” được xem xét riêng:
  - ATTR_COND_01 — Độ ổn định phong độ: đề xuất thuộc nhóm “Phong độ”, data class BASELINE_PROFILE.
  - ATTR_COND_02 — Chống chịu mệt mỏi: đề xuất thuộc nhóm “Thể chất”, data class BASELINE_ABILITY.
  - ATTR_COND_03 — Nguy cơ chấn thương: đề xuất giữ như Risk Profile ngoài 9 nhóm DNA; không xóa khỏi hệ thống dữ liệu, không đưa vào OVR.
  - ATTR_COND_04 — Độ sắc bén thi đấu: đề xuất thuộc nhóm “Phong độ”, data class STATE_VALUE.
  - ATTR_COND_05 — Mức nhạy với phong độ: đề xuất chuyển thành tham số mô hình/response parameter ngoài danh mục năng lực DNA; vẫn giữ ID và lịch sử để chờ quyết định.

### 31.2. Kết quả đếm nếu áp dụng phương án đề xuất

| Nhóm DEC-019 | Số thuộc tính đề xuất |
|---|---:|
| Kỹ thuật | 19 |
| Thể chất | 12 |
| Tư duy | 11 |
| Tấn công | 8 |
| Phòng ngự | 9 |
| Thủ môn | 10 |
| Tương tác bóng | 7 |
| Chuyển động | 8 |
| Phong độ | 2 |
| **Tổng thuộc tính đề xuất nằm trong 9 nhóm** | **86** |
| Risk Profile ngoài taxonomy DNA | 1 |
| Response parameter ngoài taxonomy DNA | 1 |
| **Tổng bản ghi được bảo toàn** | **88** |

### 31.3. Vì sao không ép đủ 88 vào 9 nhóm

DEC-019 xác định taxonomy Player DNA cấp cao, không yêu cầu mọi biến phục vụ gameplay hoặc y tế đều phải là năng lực DNA. Ép Risk Profile hoặc response parameter vào một nhóm năng lực sẽ làm sai ngữ nghĩa và có thể dẫn đến lưu trữ, hiệu chuẩn hoặc sử dụng OVR không phù hợp. Phương án 86 + 2 bản ghi ngoài taxonomy bảo toàn toàn bộ ID, đồng thời tách đúng bản chất dữ liệu; đây vẫn là kiến nghị cần người dùng duyệt.

### 31.4. Điểm cần người dùng quyết định ở vòng duyệt

1. Có đồng ý đổi nhãn “Tư duy & tâm lý” thành “Tư duy” để khớp DEC-019, giữ nguyên 11 thuộc tính con không?
2. Có đồng ý phân ATTR_COND_02 — Chống chịu mệt mỏi sang “Thể chất” không?
3. Có đồng ý giữ ATTR_COND_03 — Nguy cơ chấn thương như Risk Profile ngoài taxonomy DNA không?
4. Có đồng ý giữ ATTR_COND_05 — Mức nhạy với phong độ như tham số mô hình ngoài taxonomy DNA không?
5. Có đồng ý xếp ATTR_COND_01 và ATTR_COND_04 vào nhóm “Phong độ” không?

Không cần quyết định về DDL hoặc OVR ở vòng này. Chỉ sau khi taxonomy/data class được duyệt mới đồng bộ sheet 04 và định nghĩa registry; schema vật lý vẫn là bước sau.


## 32. Review Measurement Contract cho 88 thuộc tính — 2026-12-22

**Trạng thái:** ĐÃ KIỂM TRA CẤU TRÚC VÀ PHÁT HIỆN KHOẢNG TRỐNG; CÁC QUY TẮC BỔ SUNG LÀ ĐỀ XUẤT, CHƯA ĐƯỢC DUYỆT THÀNH THIẾT KẾ CUỐI HOẶC ÁP VÀO WORKBOOK NGUỒN.

### 32.1. Phạm vi và kết quả định lượng

Đối chiếu sheet 27 (88 dòng đo lường), sheet 32 (từ điển trường), sheet 33 (28 constraint), sheet 34–35 (fixture/reference checks) và sheet 36 (88 logical mappings):
- Sheet 27 có 88 ID duy nhất, không có ô trống trong 15 cột của ma trận đo lường.
- 84/88 dòng có `HIGHER_IS_BETTER`; 2 dòng `DESCRIPTIVE`; 1 dòng `LOWER_IS_BETTER`; 1 dòng `STATE_VALUE`. Đây là chiều giá trị đề xuất ở lớp điểm/thuộc tính, không đủ để suy ra chiều của từng raw metric.
- 53/88 dòng (60,2%) dùng cùng mẫu đại lượng gốc “Sai số hành động (m/°/ms) và tỷ lệ thành công có điều kiện (%)” và cùng cách tính “Đo theo scenario đã chuẩn hóa; không dùng số lần thô”. Mẫu này chưa chỉ rõ thuộc tính nào dùng mét, độ, mili giây, tỷ lệ hay tổ hợp nào; không thể triển khai trực tiếp thành typed metric.
- Cả 88 dòng dùng chung một nội dung phân tích/hiệu chỉnh; nguồn dữ liệu ưu tiên; trạng thái độ tin cậy; mẫu tối thiểu đề xuất; trạng thái điểm neo 0–99; và cổng nghiệm thu. Đây là hướng dẫn khung, chưa phải protocol riêng cho từng thuộc tính.
- Trường “đại lượng đo gốc/đơn vị” hiện là văn bản tự do với 11 mẫu khác nhau; chưa phải unit registry hay cấu trúc typed measure. Một số dòng gộp nhiều đại lượng khác đơn vị vào cùng một ô.
- Không có dữ liệu thực nghiệm để đánh giá reliability, validity, calibration hoặc anchor; giữ nguyên 0/88 xác minh thực nghiệm và 0/88 có anchor 0–99 được nghiệm thu.

### 32.2. Phát hiện và mức độ

**MC-01 — Raw measure chưa được đặc tả riêng đủ chi tiết (BLOCKER cho telemetry/DB).**  
53 dòng dùng mẫu “sai số hành động (m/°/ms) + tỷ lệ thành công” mà không chỉ rõ metric cụ thể, đơn vị áp dụng, công thức, aggregation và tiêu chí thành công theo từng thuộc tính. Cần một hoặc nhiều measure component có mã riêng cho mỗi thuộc tính; không lưu chuỗi đơn vị gộp làm hợp đồng thực thi.

**MC-02 — Direction đang trộn chiều raw và chiều score (BLOCKER cho normalization).**  
`HIGHER_IS_BETTER` của điểm năng lực không đồng nghĩa raw metric tăng là tốt. Ví dụ sai số, thời gian, độ trễ hoặc rủi ro thường có chiều raw thấp hơn là tốt; tỷ lệ thành công thường ngược lại. Cần khai báo riêng `raw_direction` cho từng measure component và `score_direction` cho output đã chuẩn hóa. Không đảo chiều bằng suy luận từ tên thuộc tính.

**MC-03 — Mẫu số/cơ hội quan sát chưa được định nghĩa thành cấu trúc (BLOCKER cho so sánh).**  
Các ô có nhắc “cơ hội”, “độ khó”, “tình huống” nhưng chưa có định nghĩa machine-readable về eligible opportunity, inclusion/exclusion, denominator, exposure window và cách xử lý opportunity không hợp lệ. Mọi tỷ lệ phải có numerator, denominator, điều kiện lọc và quy tắc không đủ mẫu.

**MC-04 — Scenario test chưa thành protocol có version và ngưỡng (BLOCKER cho nghiệm thu).**  
88 scenario riêng biệt là nền tảng tốt, nhưng chưa có protocol_id/version, setup chính xác, số lần lặp theo điều kiện, ground-truth rule, threshold/pass band, quy tắc loại outlier và cách tái lập. Không dùng “scenario đã chuẩn hóa” như bằng chứng rằng protocol đã được chuẩn hóa.

**MC-05 — Reliability/uncertainty chưa có tiêu chí áp dụng theo loại biến (BLOCKER cho xác minh).**  
Cả 88 dòng đều ghi chưa đánh giá; mẫu ≥30 lần/cầu thủ/tình huống và ≥10 cầu thủ/nhóm là đề xuất khởi tạo chung, không thay thế power analysis hoặc thiết kế theo loại biến. Cần phân biệt test–retest, inter-rater, model calibration, confidence interval/posterior uncertainty và reliability của nguồn đo.

**MC-06 — Provenance chưa gắn đến từng quan sát và phương pháp (BLOCKER cho truy nguyên).**  
Nguồn ưu tiên được mô tả chung (telemetry, tracking, motion capture, dữ liệu trận), chưa xác định source_id/source_version, acquisition method, license/consent, processing pipeline và lineage cho từng measurement batch. Telemetry nội bộ cũng phải ghi method/version.

**MC-07 — Measurement field dictionary còn thiếu/không nhất quán (BLOCKER cho schema contract).**  
Sheet 32 có các trường hữu ích nhưng:
- Enum `value_status` liệt kê OBSERVED/ESTIMATED/IMPUTED/MISSING/NOT_APPLICABLE/SUPPRESSED, trong khi chính sách khác nhắc UNKNOWN và NOT_ASSESSED. Cần thống nhất enum và semantics; không tự động đồng nhất các trạng thái này.
- `confidence` được mô tả “probability or calibrated score”, dễ lẫn với năng lực hoặc reliability. Cần định nghĩa xác suất/confidence của điều gì, calibration dataset/model và semantics.
- `uncertainty` chỉ “khi có thể”, chưa nêu khi nào bắt buộc; với estimate/risk/model output cần interval/SE/posterior hoặc lý do không có.
- Chưa thấy trường chuẩn tách `raw_direction`, `score_direction`, `protocol_version`, `measurement_method_version`, `normalization_version`, `denominator_definition_id`, `opportunity_definition_id` và `cohort_id` (khi normalization dựa cohort).
- `value_raw` cho phép numeric/category nhưng chưa mô tả cấu trúc vector/multi-component, trong khi nhiều raw measures có m, °, ms và % cùng lúc.

**MC-08 — Gate chung không thay thế gate riêng theo data class (BLOCKER cho gameplay).**  
RISK_PROFILE, STATE_VALUE, STATE_RESPONSE_PARAMETER, DESCRIPTIVE, foot-specific và composite pending ablation cần acceptance gate riêng. Không áp dụng chung một quy trình chuẩn hóa ability 0–99; không fallback state/risk sang baseline ability. Giữ gameplay binding mặc định false cho tới khi gate đúng lớp dữ liệu đạt.

### 32.3. Đề xuất Measurement Contract tối thiểu

Mỗi thuộc tính cần có một `AttributeDefinitionVersion` bất biến, liên kết tới một hoặc nhiều `MeasureDefinition`. Mỗi MeasureDefinition tối thiểu khai báo:
1. `measure_id`, `attribute_id`, `definition_version_id`, `measure_role` (primary/supporting/outcome/control).
2. `raw_value_type`, `unit_code`, `raw_direction`, miền hợp lệ và precision; measure vector phải có component schema riêng.
3. `observation_unit`, `protocol_id`, `protocol_version`, `scenario_id`, điều kiện đủ tư cách quan sát và setup.
4. `numerator_definition`, `denominator_definition_id` hoặc exposure definition; inclusion/exclusion và minimum-opportunity policy nếu là rate.
5. `aggregation_method`, `outlier_policy`, `quality_flags`, quy tắc xử lý measurement không hợp lệ.
6. `normalization_method_id/version`, `score_direction`, cohort/reference population và thời điểm hiệu lực nếu có normalized score.
7. Provenance: `source_id/version`, `acquisition_method_version`, `pipeline_version`, license/consent status, `measured_at`, `valid_from/to`.
8. Estimate quality: `value_status`, `confidence` với semantics cụ thể, `uncertainty_type/value`, model/calibration version nếu dùng mô hình.
9. `missing_reason` và chính sách phân biệt MISSING, UNKNOWN, NOT_ASSESSED, NOT_APPLICABLE, SUPPRESSED; tuyệt đối không map ngầm sang 0.
10. `acceptance_gate_id/version`, trạng thái duyệt và bằng chứng gắn với đúng definition/protocol version.

Các trường trên là đề xuất logical contract, không phải yêu cầu phải thêm tất cả thành cột phẳng trong một bảng. Có thể tách MeasureDefinition, MeasurementObservation, Evidence/Provenance và NormalizedAttributeValue để giữ quan hệ một thuộc tính — nhiều phép đo.

### 32.4. Quy tắc kiểm tra tự động đề xuất

- **Schema/type:** unit_code phải tồn tại trong registry; raw value phải khớp type/range/component schema; direction phải thuộc enum; definition/protocol/method/normalization version phải tồn tại.
- **Status/value:** OBSERVED cần raw value + measured_at + provenance; ESTIMATED/IMPUTED cần method/model version và uncertainty hoặc lý do miễn; MISSING/UNKNOWN/NOT_ASSESSED/NOT_APPLICABLE/SUPPRESSED không được có normalized score hợp lệ nếu chưa có quy tắc riêng được duyệt.
- **Rate/denominator:** numerator không âm; denominator/exposure hợp lệ; numerator không vượt denominator khi định nghĩa là subset; mẫu số bằng 0 tạo trạng thái NOT_ASSESSED/INSUFFICIENT_OPPORTUNITY, không tạo 0%.
- **Direction/normalization:** raw_direction và score_direction tách biệt; phép biến đổi phải có version/test; không suy ra hướng từ HIGHER_IS_BETTER.
- **Temporal/provenance:** measured_at không thay valid time; protocol/model/source version được lưu; sửa dữ liệu tạo revision/superseding evidence, không ghi đè mất lineage.
- **Class isolation:** state chỉ dùng timestamp/state channel; risk có horizon/exposure/model calibration; response parameter là hệ số mô hình; descriptive không vào OVR; composite/foot-specific cần ablation và acceptance riêng.
- **Reproducibility:** cùng input + definition/protocol/method/normalization version phải tái tạo được output trong tolerance được quy định.

### 32.5. Trình tự khắc phục

1. Lập bảng 88 thuộc tính × raw measure component × unit × raw direction × numerator/denominator × protocol × data class; đánh dấu TBD thay vì tự suy đoán.
2. Chọn 3–5 thuộc tính đại diện (một kỹ thuật, một tư duy/AI, một thể chất, một thủ môn, một state/risk) để thử nghiệm contract trước khi nhân rộng.
3. Chốt enum status, confidence/uncertainty semantics, unit registry và versioning.
4. Viết validator cho contract và negative fixtures; kiểm tra missingness, direction inversion, denominator zero, unit mismatch, stale version, invalid provenance và data-class leakage.
5. Chỉ sau khi người dùng duyệt contract và taxonomy mới đồng bộ workbook, definition registry và tạo physical schema/DDL/DB integration.
6. Không hiệu chuẩn 0–99, không bật OVR/G10 hoặc gameplay binding khi chưa có dataset, reliability, calibration, ablation và acceptance evidence.

**Kết luận:** workbook V2.1 có 88/88 dòng đo lường được điền, nhưng chưa có 88/88 executable measurement contracts. Đây là khoảng cách giữa “đã mô tả phương pháp đề xuất” và “đã xác định đủ cấu trúc để thu thập, kiểm tra, tái lập và nghiệm thu dữ liệu”. Taxonomy crosswalk ở mục 31 vẫn CHƯA DUYỆT; mục 32 không tự thay đổi taxonomy hay các quyết định hiện hành.


## 33. Sáu Measurement Contract mẫu — bản thiết kế thử nghiệm v0.1 — 2026-12-22

**Trạng thái:** BẢN NHÁP KỸ THUẬT ĐÃ SOẠN; CHƯA ĐƯỢC DUYỆT LÀ ĐỊNH NGHĨA CUỐI, CHƯA CÓ DỮ LIỆU THỰC NGHIỆM, CHƯA CÓ HIỆU CHUẨN VÀ CHƯA BẬT GAMEPLAY/OVR.  
**Phạm vi:** ATTR_TECH_01, ATTR_PHY_01, ATTR_MENTAL_03, ATTR_GK_02, ATTR_COND_03, ATTR_COND_04. ID và data class được đối chiếu với sheet 04, các sheet định nghĩa nhóm, sheet 27 và sheet 36 của workbook V2.1.  
**Quy ước:** protocol ID hậu tố DRAFT là mã dự thảo để quản lý tài liệu, không phải ID registry đã phát hành. Các phép đo dưới đây là thiết kế có thể triển khai prototype sau khi duyệt; không phải dữ liệu hoặc kết quả đã quan sát.

### 33.1. Nguyên tắc chung áp dụng cho sáu hợp đồng

- Mỗi hợp đồng tách rõ Attribute Definition, Measure Definition, Protocol Definition, Observation/Evidence và Normalization. Không gộp nhiều raw measure khác đơn vị vào một trường số.
- Raw direction thuộc từng measure component; score direction thuộc output chuẩn hóa. Không suy ra raw direction từ HIGHER_IS_BETTER của attribute.
- Observation phải ghi đủ player/entity, protocol/version, scenario, điều kiện kiểm soát, thời điểm, source/method/pipeline version và quality flags.
- Mỗi tỷ lệ phải định nghĩa tử số, mẫu số, eligible opportunity và exclusion. Denominator bằng 0 hoặc không đủ điều kiện tạo INSUFFICIENT_OPPORTUNITY/NOT_ASSESSED, không tạo 0%.
- Mỗi estimate phải ghi value_status, semantics của confidence, uncertainty type/value và model/calibration version khi áp dụng. OBSERVED, ESTIMATED, IMPUTED, MISSING, UNKNOWN, NOT_ASSESSED, NOT_APPLICABLE và SUPPRESSED phải được phân biệt; enum cuối cùng vẫn cần thống nhất trong registry.
- Không có giá trị hợp lệ thì giữ trạng thái thiếu tương ứng; không fallback state/risk sang baseline ability.
- Các mức lặp và số cầu thủ trong workbook là gợi ý prototype, không được hiểu là cỡ mẫu nghiên cứu đã chứng minh đủ lực thống kê.

### 33.2. MC-S01 — ATTR_TECH_01: Kiểm soát bóng

**Identity / lifecycle**
- Data class: BASELINE_ABILITY; logical target: PlayerSeasonProfile → PlayerAttributeValue.
- Definition version: đề xuất `ATTR_TECH_01_DEF_DRAFT_0.1`.
- Protocol: `MC-PROT-TECH01-DRAFT-0.1`.
- Ý nghĩa đo: khả năng duy trì quyền kiểm soát bóng khi đang dẫn bóng/chịu áp lực; không đo chất lượng cú chạm đầu, giữ bóng sát chân trong không gian hẹp hoặc kỹ năng rê vượt người như các thuộc tính lân cận.

**Measure components**
1. `TECH01_CONTROL_RETAIN_RATE`: tỷ lệ eligible possession challenge mà cầu thủ giữ được quyền kiểm soát qua cửa sổ quan sát đã định nghĩa. Raw type: integer numerator + integer denominator; unit: ratio/%; raw direction HIGHER_IS_BETTER.
2. `TECH01_UNFORCED_LOSS_RATE`: số lần mất bóng ngoài ý muốn trên 100 eligible challenges; unit: events/100 opportunities; raw direction LOWER_IS_BETTER.
3. `TECH01_BALL_DEVIATION`: sai lệch vị trí bóng so với vùng kiểm soát cho phép trong cửa sổ quan sát; unit: m, có thể lưu median và percentile đã định trước; raw direction LOWER_IS_BETTER.

Không cộng ba measure thô trực tiếp. Measure 1 là outcome chính; measure 2 là outcome đối chiếu; measure 3 là telemetry cơ chế. Chỉ tạo normalized attribute sau khi kiểm tra độ tin cậy, tính phân biệt và đóng góp tăng thêm.

**Opportunity / denominator**
- Eligible opportunity bắt đầu khi cầu thủ có quyền kiểm soát bóng chủ động và chịu một mức áp lực đối kháng được protocol định nghĩa; kết thúc theo sự kiện giữ bóng ổn định, chuyền/sút có chủ đích, mất bóng, bóng chết hoặc hết cửa sổ.
- Loại trừ đường chuyền lỗi khiến cầu thủ không thể kiểm soát, bóng ngoài vùng chơi, va chạm/vi phạm làm dừng tình huống và tracking bị mất vượt ngưỡng chất lượng.
- Lưu riêng số eligible, excluded và exclusion_reason; không chỉ lưu tỷ lệ cuối.

**Protocol / controls**
- Scenario dự thảo: dẫn bóng qua hành lang, đối thủ gây áp lực từ nhiều góc/khoảng cách; phân tầng mức áp lực và tốc độ/hướng bóng.
- Khóa/ghi: vị trí và vai trò, chân sử dụng, tốc độ/hướng bóng, khoảng cách/góc đối thủ, số đối thủ, không gian trống, trạng thái thân người, loại mặt sân và phiên bản physics.
- Ground truth quyền kiểm soát phải dựa trên event/ball-player tracking có tiêu chí rõ; không lấy kết quả thắng/thua pha bóng làm nhãn duy nhất.
- Báo cáo tỷ lệ theo strata độ khó; mô hình phân cấp hoặc điều chỉnh theo cơ hội để tránh so sánh thô giữa cầu thủ có phân bố cơ hội khác nhau.

**Acceptance**
- Event labeling và denominator agreement đạt ngưỡng được duyệt; kiểm tra inter-rater nếu có gán nhãn thủ công.
- Test–retest ổn định trong điều kiện tương đương; CI được báo cáo; kiểm tra fairness theo chân, vai trò, tốc độ và mức áp lực.
- Ablation chứng minh measure này không chỉ lặp lại ATTR_TECH_03 (Khống chế bóng gần) hoặc ATTR_TECH_04 (Rê bóng).
- Chưa có dữ liệu để đặt ngưỡng pass/fail hoặc anchor 0–99.

### 33.3. MC-S02 — ATTR_PHY_01: Tăng tốc

**Identity / lifecycle**
- Data class: BASELINE_ABILITY; logical target: PlayerSeasonProfile → PlayerAttributeValue.
- Definition version: `ATTR_PHY_01_DEF_DRAFT_0.1`.
- Protocol: `MC-PROT-PHY01-DRAFT-0.1`.
- Ý nghĩa đo: khả năng tăng vận tốc trong pha xuất phát và đoạn chạy ngắn; phân biệt với tốc độ tối đa khi chạy ổn định và sức bùng nổ trong các hành động không phải chạy.

**Measure components**
1. `PHY01_SPLIT_TIME_0_5M`: thời gian từ trigger xuất phát hợp lệ đến khi trọng tâm cơ thể qua mốc 5 m; unit s; raw direction LOWER_IS_BETTER.
2. `PHY01_SPLIT_TIME_0_10M`: thời gian đến mốc 10 m; unit s; raw direction LOWER_IS_BETTER.
3. `PHY01_VELOCITY_CURVE`: chuỗi vận tốc theo thời gian/vị trí, unit m/s; derived acceleration m/s² chỉ tính từ phương pháp lọc và đạo hàm đã version hóa. Không dùng một giá trị gia tốc nhiễu đơn lẻ làm ground truth.
4. `PHY01_START_REACTION_TIME` chỉ được ghi như control/covariate nếu protocol có tín hiệu xuất phát; không nhập vào acceleration score vì thời gian phản ứng không đồng nhất với khả năng tăng tốc cơ học.

**Protocol / controls**
- Scenario: xuất phát từ trạng thái đứng yên, chạy thẳng 5 m và 10 m; ghi đồng thời timing gates và tracking vận tốc.
- Chuẩn hóa mặt sân, giày/traction condition nếu mô phỏng vật lý, hướng chạy, tư thế xuất phát, trigger, tải trước test, nghỉ giữa lần chạy và phiên bản locomotion/animation/physics.
- Thực hiện các lần lặp hợp lệ theo protocol; đánh dấu false start, trượt chân, va chạm, tracking drop và fatigue carry-over.
- Lưu cả từng trial; không chỉ lưu best time. Tóm tắt chính dùng median/mean đã chọn trước cùng dispersion và CI; không đổi phương pháp sau khi xem kết quả.

**Acceptance**
- Sai số đồng bộ timestamp và tracking được đo/giới hạn; split-time tái lập trong tolerance được phê duyệt.
- Kiểm tra test–retest và sensitivity theo tư thế xuất phát/mặt sân; đánh giá ảnh hưởng hình thể như covariate chứ không âm thầm “trừ” khỏi raw data.
- Ablation phân biệt với ATTR_PHY_02 (Tốc độ tối đa) và thuộc tính sức bùng nổ.
- Chỉ sau calibration theo cohort và kiểm định độc lập mới xem xét map thành score năng lực; raw seconds luôn được giữ.

### 33.4. MC-S03 — ATTR_MENTAL_03: Ra quyết định

**Identity / lifecycle**
- Data class: BASELINE_ABILITY; logical target: PlayerSeasonProfile → PlayerAttributeValue.
- Definition version: `ATTR_MENTAL_03_DEF_DRAFT_0.1`.
- Protocol: `MC-PROT-MENTAL03-DRAFT-0.1`.
- Ý nghĩa đo: chất lượng lựa chọn trong tập phương án khả thi dựa trên thông tin, mục tiêu, chiến thuật, rủi ro và thời gian tại thời điểm quyết định. Không đo nhận thức tín hiệu, dự báo diễn biến hoặc kỹ năng thực hiện sau lựa chọn.

**Measure components**
1. `MENTAL03_DECISION_REGRET`: chênh lệch giữa giá trị chiến thuật của phương án tốt nhất khả thi và phương án được chọn tại thời điểm quyết định; unit: expected utility point theo phiên bản value model; raw direction LOWER_IS_BETTER.
2. `MENTAL03_FEASIBLE_ACTION_RATE`: tỷ lệ lựa chọn nằm trong tập phương án khả thi theo ràng buộc không gian/thời gian/kỹ thuật; unit %; raw direction HIGHER_IS_BETTER.
3. `MENTAL03_DECISION_LATENCY`: thời gian từ thời điểm thông tin đủ điều kiện đến thời điểm khóa lựa chọn; unit ms; không mặc định thấp hơn luôn tốt hơn. Phân tích theo deadline/pressure band và dùng làm measure phụ hoặc control, không tự đưa vào score.

**Ground truth / protocol**
- Scenario có 2–4 phương án khả thi, giá trị chiến thuật khác nhau; giữ cố định thông tin mà cầu thủ/AI được phép nhận, vai trò, mục tiêu chiến thuật và khả năng thực thi.
- Tập phương án khả thi và utility phải do evaluator/version cụ thể xác định trước khi chạy; không dùng hindsight (kết quả cuối cùng của pha bóng) để chấm ngược quyết định.
- Khi nhiều phương án có utility tương đương trong tolerance, tất cả được coi là lựa chọn tốt; tránh ép một đáp án duy nhất.
- Ghi perception snapshot, information available, feasible action set, policy/utility version, selected action, decision timestamp và execution result riêng biệt. Execution failure không được tự động gán thành decision error.

**Acceptance**
- Inter-rater/annotator agreement hoặc consistency của evaluator đạt tiêu chí được duyệt; utility model có audit và version.
- Kiểm tra độ ổn định khi đổi cách diễn đạt scenario, thứ tự phương án, thời gian và đối thủ; kiểm soát bias do thiếu thông tin hoặc phương án không thực thi được.
- Ablation chứng minh đóng góp độc lập so với ATTR_MENTAL_01 (Nhận thức), ATTR_MENTAL_02 (Phán đoán) và thuộc tính kỹ thuật thực thi.
- Không hiệu chuẩn 0–99 trước khi chứng minh construct validity và predictive validity; latency không được dùng làm proxy đơn giản cho chất lượng quyết định.

### 33.5. MC-S04 — ATTR_GK_02: Bay người

**Identity / lifecycle**
- Data class: BASELINE_ABILITY; logical target: PlayerSeasonProfile → PlayerAttributeValue.
- Definition version: `ATTR_GK_02_DEF_DRAFT_0.1`.
- Protocol: `MC-PROT-GK02-DRAFT-0.1`.
- Ý nghĩa đo: năng lực thực thi động tác đổ/nhảy ngang/vươn người để mở rộng vùng tiếp cận bóng; tách khỏi nhận biết hướng sút, vị trí xuất phát, bắt dính và kiểm soát bóng sau tiếp xúc.

**Measure components**
1. `GK02_REACH_MARGIN`: khoảng cách có dấu giữa điểm chạm xa nhất hợp lệ của thủ môn và quỹ đạo bóng tại mặt phẳng/không gian đánh giá; unit m; quy ước dương khi vùng với tới bao phủ điểm bóng, âm khi không tới; không diễn giải nếu tracking confidence dưới ngưỡng.
2. `GK02_CONTACT_SUCCESS_RATE`: tỷ lệ eligible dive trials có tiếp xúc bóng đúng vùng cơ thể/tay theo mục tiêu protocol; unit %; raw direction HIGHER_IS_BETTER.
3. `GK02_LANDING_CONTROL`: chỉ số sự kiện tiếp đất mất kiểm soát/sai tư thế hoặc thời gian ổn định sau tiếp đất; unit event/trial hoặc ms theo định nghĩa riêng; raw direction LOWER_IS_BETTER. Đây là measure an toàn/cơ chế, không cộng thẳng với reach margin.

**Protocol / controls**
- Scenario: thủ môn xuất phát ở tư thế và vị trí chuẩn; bóng được đưa tới nhiều tọa độ ngoài vùng với tới ban đầu, thay đổi khoảng cách, độ cao, góc và tốc độ.
- Tách hai nhánh: (a) phản ứng theo tín hiệu đã biết/được cung cấp để đo execution; (b) phản ứng với tín hiệu thị giác để nghiên cứu tổng thể, nhưng nhánh (b) không được trộn vào thuộc tính Bay người nếu không kiểm soát nhận thức.
- Khóa vị trí xuất phát, stance, thời điểm trigger, quỹ đạo/tốc độ bóng, chiều bay, bề mặt, kích thước cơ thể và phiên bản animation/physics.
- Ghi đầy đủ điểm chạm, body trajectory, time-to-contact, landing pose và quality/confidence của tracking.

**Acceptance**
- Có kiểm tra phân biệt reach capability với positioning, anticipation/reaction và catching.
- Đo độ tin cậy tracking ở các pose cực trị; loại trial nếu điểm chạm hoặc quỹ đạo không xác định đủ chắc chắn.
- Ablation cho thấy Bay người không chỉ tái đo ATTR_GK_01 (Phản xạ) hoặc ATTR_GK_03 (Bắt bóng).
- Không đưa composite tổng hợp vào OVR/gameplay trước khi ablation và acceptance riêng đạt; giữ raw component.

### 33.6. MC-S05 — ATTR_COND_03: Nguy cơ chấn thương

**Identity / lifecycle**
- Data class: RISK_PROFILE; logical target: InjuryRiskProfile; không phải PlayerAttributeValue baseline và không thuộc OVR.
- Definition version: `ATTR_COND_03_DEF_DRAFT_0.1`.
- Protocol/model: `MC-MODEL-COND03-DRAFT-0.1`.
- Ý nghĩa đo: nguy cơ sự kiện chấn thương được định nghĩa theo loại sự kiện, population, horizon và exposure; không phải chấn thương hiện tại, mức đau, số trận nghỉ hoặc năng lực thể chất.

**Measure components**
1. `COND03_INJURY_EVENT_COUNT`: số sự kiện chấn thương mới đáp ứng case definition, phân theo loại/chẩn đoán và mức độ; unit events.
2. `COND03_EXPOSURE_HOURS`: tổng thời gian phơi nhiễm có nguy cơ theo định nghĩa hoạt động; unit player-hours. Phải phân biệt training exposure và match exposure nếu risk model yêu cầu.
3. `COND03_INJURY_RATE`: số sự kiện / 1.000 player-hours trong cohort/time window; unit events per 1,000 player-hours; raw direction LOWER_IS_BETTER. Đây là thống kê mô tả cohort, không phải xác suất cá nhân.
4. `COND03_RISK_PROBABILITY`: xác suất cá nhân có ít nhất một sự kiện thuộc case definition trong horizon cố định (horizon phải được khai báo trong model version); unit probability 0–1; lower probability = lower estimated risk. Không đổi thành thang 0–99 năng lực.
5. `COND03_UNCERTAINTY`: confidence/credible interval hoặc uncertainty representation đã chọn; luôn kèm model version và calibration cohort.

**Denominator / label / model**
- Exposure phải dương, có unit, activity scope, time window và inclusion/exclusion. Người không có exposure không được tính là “0 risk”.
- Case definition phải nêu loại chấn thương, tiêu chí xác nhận, recurrence/new event, severity và cách xử lý censored follow-up.
- Tách rate theo exposure khỏi probability theo horizon; không chuyển đổi giữa hai đại lượng nếu chưa có survival/hazard model và giả định được kiểm định.
- Predictors chỉ dùng dữ liệu có provenance, thời điểm và quyền sử dụng phù hợp; không suy luận chẩn đoán y tế từ telemetry gameplay không được xác thực.
- Model output phải có model_version, training cohort, calibration version, horizon, feature window, last_updated_at và reason/status. Không có model đủ điều kiện => UNKNOWN/NOT_ASSESSED, không fallback về baseline hoặc zero.

**Acceptance / safety**
- Kiểm định temporal split và external validation; báo cáo calibration curve, Brier/log loss, discrimination và uncertainty; đánh giá subgroup bias, drift và missing-not-at-random.
- Đánh giá utility của cảnh báo và false positive/false negative theo chi phí gameplay/availability; không dùng accuracy đơn độc.
- Model phải có quy trình monitor, expiry/staleness và withdraw; estimate hết hạn chuyển thành STALE/NOT_ASSESSED theo chính sách, không tiếp tục dùng âm thầm.
- Không sử dụng cho chẩn đoán, tư vấn y tế hoặc quyết định ngoài phạm vi mô phỏng game; risk estimate không phải nhãn năng lực và không tham gia OVR.

### 33.7. MC-S06 — ATTR_COND_04: Độ sắc bén thi đấu

**Identity / lifecycle**
- Data class: STATE_VALUE; logical target: MatchState; không lưu như baseline ability và không fallback từ PlayerSeasonProfile.
- Definition version: `ATTR_COND_04_DEF_DRAFT_0.1`.
- State model: `MC-STATE-COND04-DRAFT-0.1`.
- Ý nghĩa đo: trạng thái sẵn sàng thực thi ở mức thi đấu tại một thời điểm, phản ánh nhịp thi đấu/cảm giác bóng/khả năng duy trì cường độ thực chiến; biến thiên theo thời gian. Không đồng nhất với kỹ năng nền, phong độ dài hạn, mệt mỏi hay chấn thương.

**Measure components / evidence**
1. `COND04_MATCH_RHYTHM_EVIDENCE`: bằng chứng nhịp thi đấu như số phút/chuỗi tình huống thực chiến trong cửa sổ gần nhất; unit minutes/events, không tự coi exposure nhiều là sharpness cao.
2. `COND04_EXECUTION_DEVIATION`: sai lệch thực thi trong một tập hành động chuẩn hóa so với baseline cá nhân và context tương đương; lưu từng component với unit riêng (m, ms, angle, success/failure).
3. `COND04_INTENSITY_MAINTENANCE`: khả năng duy trì chất lượng thực thi qua các đoạn lặp/cường độ; lưu trajectory theo block và recovery interval, không gộp với fatigue profile nếu chưa phân biệt construct.
4. `COND04_STATE_ESTIMATE`: latent state estimate tại timestamp; unit là internal state scale chỉ sau khi scale/anchor được định nghĩa và kiểm định. Phải lưu model/state version, observed_at, input window, uncertainty và update reason.

**Temporal protocol**
- So sánh cùng cầu thủ ở các thời điểm sau khoảng không thi đấu khác nhau, có control cho training load, fatigue, injury/rehab, role, opponent, match minutes, surface và action difficulty.
- State update phải là time-indexed estimate; ghi observed_at, valid_from/to, input window, decay/recovery model version và freshness.
- Tách state estimate khỏi các input evidence. Không lấy số phút thi đấu làm state trực tiếp; không dùng kết quả trận thắng/thua làm nhãn sharpness.
- Decay/recovery function chỉ được áp dụng sau khi có dữ liệu dọc; không đặt hệ số suy giảm theo ngày bằng cảm tính.
- Nếu không đủ quan sát hoặc state estimate hết hạn, trả UNKNOWN/NOT_ASSESSED/STALE theo enum được chốt; không mượn baseline ability để lấp.

**Acceptance**
- Có longitudinal evidence và kiểm tra khả năng dự báo thực thi trong giai đoạn tiếp theo, sau khi điều chỉnh ability, fatigue, injury và context.
- Kiểm tra temporal leakage, calibration theo thời điểm, sensitivity với khoảng nghỉ và thay đổi lịch thi đấu; uncertainty phải tăng khi evidence giảm.
- Ablation chứng minh state bổ sung thông tin ngoài baseline ability và fatigue; tránh double-count trong gameplay.
- Chỉ có thể tác động runtime sau khi state model, bounded effect, update cadence và expiry policy được duyệt; hiện vẫn LOCKED.

### 33.8. Cross-contract validation và negative fixtures

Tạo bộ test dự thảo `MC-VAL-6-DRAFT-0.1`, tối thiểu gồm:
- Raw unit mismatch: từ chối gán giây vào trường m/s hoặc trộn m, °, ms trong một scalar.
- Direction inversion: kiểm tra thời gian tăng tốc giảm là cải thiện raw outcome, trong khi score direction vẫn HIGHER_IS_BETTER sau normalization được duyệt.
- Zero denominator: không trả 0% khi không có eligible opportunities/exposure.
- Opportunity leakage: loại trial không đủ điều kiện khỏi cả numerator và denominator, đồng thời lưu exclusion reason.
- Decision hindsight leakage: không cho phép dùng outcome tương lai để chấm lựa chọn tại thời điểm quyết định.
- GK perception/execution leakage: từ chối protocol Bay người nếu không kiểm soát được tín hiệu nhận biết khi mục tiêu là execution.
- Injury horizon/exposure mismatch: không so sánh probability khác horizon hoặc rate khác exposure unit; không có exposure thì không phát risk=0.
- State fallback violation: không lấy baseline ability, risk hoặc last-known state hết hạn để giả lập state hiện tại.
- Missingness/status violation: MISSING/UNKNOWN/NOT_ASSESSED/NOT_APPLICABLE/SUPPRESSED không được tự có normalized score hợp lệ.
- Version/provenance violation: từ chối observation không truy được definition/protocol/method/source/model version tương ứng.

### 33.9. Ma trận readiness sau khi soạn contract

| Thuộc tính | Raw measures đã định nghĩa ở mức draft | Denominator / temporal contract | Gate riêng | 0–99 / runtime |
|---|---|---|---|---|
| ATTR_TECH_01 | Có — 3 components | Opportunity-based | Reliability + ablation | Khóa |
| ATTR_PHY_01 | Có — split time/velocity curve | Trial-based | Repeatability + construct separation | Khóa |
| ATTR_MENTAL_03 | Có — regret/feasible rate/latency | Decision opportunity | Evaluator validity + leakage | Khóa |
| ATTR_GK_02 | Có — reach/contact/landing | Dive trial | Tracking validity + ablation | Khóa |
| ATTR_COND_03 | Có — event/exposure/rate/probability | Exposure + horizon | Risk calibration + external validation | Không OVR |
| ATTR_COND_04 | Có — evidence + latent state | Timestamp + input window | Temporal validation + freshness | Runtime khóa |

**Kết luận:** sáu hợp đồng đã có cấu trúc raw measure, direction, denominator/temporal semantics, protocol controls và acceptance gate ở mức bản nháp. Đây chưa phải bằng chứng rằng phép đo đã hợp lệ hoặc đủ dữ liệu. Cần review thiết kế, thống nhất enum/unit/version registry, triển khai validator/fixture và thu thập telemetry thử nghiệm trước khi phát hành definition version. Taxonomy crosswalk mục 31 vẫn CHƯA DUYỆT; các mục 32–33 không tự thay đổi taxonomy, OVR, G10 hoặc gameplay binding.


## 34. Validator và Negative Test Fixtures cho sáu hợp đồng — 2026-12-22

**Trạng thái:** ĐÃ TẠO MÃ NGUỒN VÀ UNIT TEST DỰ THẢO TRÊN GITHUB; CHƯA CÓ KẾT QUẢ CHẠY TEST ĐƯỢC XÁC NHẬN TRONG MÔI TRƯỜNG CI/LOCAL; CHƯA PHẢI PRODUCTION VALIDATOR.

### 34.1. Artefact đã tạo

Thư mục `tools/measurement_contract/`:
- `validator.py`: validator logic dùng Python standard library; hàm `validate_observation` kiểm tra một observation và `validate_batch` kiểm tra batch/duplicate identity.
- `test_validator.py`: 18 unit tests gồm một ca hợp lệ và 17 ca lỗi/biên.
- `README.md`: hướng dẫn chạy và nêu giới hạn.

Lệnh chạy dự kiến từ thư mục trên: `python -m unittest -v`. Không cần package bên ngoài.

### 34.2. Các nhóm kiểm tra được mã hóa

1. Attribute ID và data class: baseline ability, risk profile, state value không được tráo lớp.
2. Status/missingness: không cho phép trạng thái MISSING/UNKNOWN/NOT_ASSESSED/NOT_APPLICABLE/SUPPRESSED/STALE mang raw/normalized value.
3. Version/provenance: yêu cầu definition, protocol, method, source version; observation assessed cần source_id, measured_at, pipeline_version.
4. Unit/type/range: unit theo measure ID, numeric scalar, percentage và probability range.
5. Direction: yêu cầu raw_direction tường minh, không tự suy từ score direction.
6. Rate: yêu cầu numerator/denominator dương/hợp lệ; numerator không vượt denominator cho success-rate.
7. Ra quyết định: từ chối label dùng future outcome/hindsight.
8. Thủ môn: từ chối protocol execution nếu perception bị trộn không kiểm soát.
9. Risk: yêu cầu horizon/model cho probability; injury rate phải dùng player-hours.
10. State: yêu cầu validity interval; từ chối baseline fallback và expired state.
11. Estimate: yêu cầu uncertainty; batch không chấp nhận duplicate attribute/measure/timestamp.

### 34.3. Negative fixtures đã khai báo trong unit test

| Test | Kỳ vọng |
|---|---|
| Valid acceleration trial | PASS |
| Unit mismatch | REJECT — UNIT_MISMATCH |
| Missing raw direction | REJECT — INVALID_RAW_DIRECTION |
| Missing provenance | REJECT — MISSING_PROVENANCE |
| Data-class leakage | REJECT — DATA_CLASS_MISMATCH |
| Missing status zero-fill | REJECT — MISSINGNESS_HAS_VALUE |
| Rate denominator = 0 | REJECT — INVALID_DENOMINATOR |
| Numerator > denominator | REJECT — NUMERATOR_EXCEEDS_DENOMINATOR |
| Decision hindsight | REJECT — DECISION_HINDSIGHT_LEAKAGE |
| GK perception/execution mixing | REJECT — GK_PERCEPTION_EXECUTION_LEAKAGE |
| Risk probability lacks horizon/model | REJECT — MISSING_RISK_HORIZON / MISSING_RISK_MODEL |
| Probability outside [0,1] | REJECT — PROBABILITY_OUT_OF_RANGE |
| Injury-rate exposure unit mismatch | REJECT — EXPOSURE_UNIT_MISMATCH |
| State validity interval missing | REJECT — STATE_VALIDITY_MISSING |
| State baseline fallback | REJECT — STATE_BASELINE_FALLBACK |
| Expired state | REJECT — STATE_EXPIRED |
| Estimate without uncertainty | REJECT — ESTIMATE_WITHOUT_UNCERTAINTY |
| Duplicate batch observation | REJECT — DUPLICATE_OBSERVATION |

### 34.4. Giới hạn hiện tại và việc chưa thể tuyên bố

- Unit test được viết nhưng chưa chạy trong GitHub Actions hoặc môi trường local đã xác nhận; do đó chưa tuyên bố PASS.
- Validator hiện là scalar pilot; các measure vector/trajectory cần component schema và validator chuyên biệt.
- Enum status, unit registry, measure IDs và version registry chưa được phê duyệt chính thức.
- Chưa kiểm tra đầy đủ confidence semantics, cohort normalization, temporal leakage tổng quát, statistical reliability, calibration, source licensing/consent hoặc scientific validity.
- Chưa có JSON Schema/physical DDL/DB integration; validator không phải security boundary và không tạo normalized score.
- Các rule hiện là bản thực thi thử của đề xuất ở mục 32–33; mọi thay đổi quy tắc phải được version hóa và review.

### 34.5. Gate tiếp theo

1. Chạy unit tests thực tế và sửa mọi test/code mismatch; sau đó đưa vào CI.
2. Chuẩn hóa registry cho attribute/measure/unit/status/direction/version.
3. Mở rộng test theo property/fuzz và integration test khi schema vật lý được duyệt.
4. Review riêng các ngưỡng/range và logic aggregation; không lấy test pass làm bằng chứng đo lường có validity.
5. Chỉ sau khi contract, taxonomy và registry được duyệt mới thiết kế DDL/DB integration. OVR/G10/runtime binding vẫn khóa.

**Kết luận:** dự án đã có validator và 18 test case dưới dạng mã nguồn trên GitHub. Đây là bước chuyển từ quy tắc văn bản sang kiểm tra có thể chạy; chưa phải bằng chứng rằng validator đã chạy thành công hay dữ liệu đầu vào đã có giá trị khoa học. Không sửa workbook nguồn và không thay đổi các quyết định đang chờ duyệt.


## 35. GitHub Actions CI cho Measurement Contract — 2026-12-22

**Workflow:** `.github/workflows/measurement-contract-tests.yml`  
**Tên:** AUD-002 Measurement Contract Tests  
**Trạng thái GitHub:** workflow tồn tại và API trả về `state=active`.  
**Trạng thái thực thi:** CHƯA CÓ WORKFLOW RUN ĐƯỢC GHI NHẬN tại thời điểm kiểm tra.

### 35.1. Cấu hình
- Trigger: push lên `main` khi thay đổi `tools/measurement_contract/**` hoặc chính workflow; pull request với cùng path filters; và `workflow_dispatch`.
- Runner: `ubuntu-latest`; Python 3.12.
- Permission tối thiểu: `contents: read`.
- Các bước: checkout, setup Python, compileall, chạy `python -m unittest -v` trong thư mục `tools/measurement_contract`.
- Có timeout 10 phút và concurrency group để hủy run cũ cùng ref.

### 35.2. Kết quả kiểm tra sau khi tạo
GitHub API xác nhận workflow ID `463415773`, tên và trạng thái active. Truy vấn workflow runs theo commit tạo workflow và danh sách runs của repository đều trả về rỗng. Vì vậy:
- Chưa có run ID, job log hoặc test summary.
- Không được ghi nhận 18/18 PASS.
- Việc workflow active chỉ xác nhận cấu hình đã được GitHub nhận diện, không xác nhận workflow đã chạy.

### 35.3. Việc cần làm để đóng gate CI
1. Kích hoạt `workflow_dispatch` từ tab Actions của repository hoặc tạo một push/PR tiếp theo chạm vào thư mục test.
2. Kiểm tra job, compile step và từng unit test; nếu fail thì sửa code/test rồi chạy lại.
3. Ghi lại run URL, run ID, kết quả và số test pass/fail sau khi có log thật.
4. Sau khi CI pass mới chuyển gate “validator test harness” sang VERIFIED; vẫn không đồng nghĩa với DB integration hoặc empirical validation.

**Kết luận:** CI workflow đã được cài đặt và GitHub nhận diện active, nhưng lần chạy đầu tiên chưa xuất hiện. Không sửa workbook, không khóa schema/DDL, không bật OVR/G10/runtime và không thay đổi taxonomy đang chờ duyệt.


## 36. CI run đầu tiên và sửa cấu hình — 2026-12-22

- Run #1: [50977148319](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/50977148319) — FAILED tại bước `Set up Python`, trước khi compile hoặc chạy unit tests. Log cho thấy `actions/setup-python@v5` không hỗ trợ `cache: false`; không có test nào được thực thi.
- Đã sửa workflow bằng cách bỏ thuộc tính `cache: false`. Không đổi mã validator hay test trong lần sửa này.
- Run #2: [50977243872](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/50977243872) — trạng thái QUEUED tại thời điểm cập nhật hồ sơ; chưa có kết luận và chưa có test result.

**Gate:** CI configuration defect #1 đã được sửa. Gate xác nhận test suite vẫn OPEN cho đến khi run #2 (hoặc run kế tiếp) hoàn tất với conclusion SUCCESS và logs cho thấy compile + unittest đều chạy. Không được suy diễn run #1 là unit-test failure vì test step bị skipped.


## 37. Kết quả CI chính thức cho 18 unit tests — 2026-12-22

<badge>PASS — 18/18</badge>

- Workflow run: [#2 — 50977243872](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/50977243872)
- Commit được kiểm tra: `18442528254f21881f627b626dc0bccaee96ffaf` (workflow sau khi bỏ `cache: false`).
- Job: `Python unit tests`; conclusion: `success`.
- Python: CPython 3.12.16.
- `compileall`: SUCCESS.
- `python -m unittest -v`: Ran 18 tests; OK; 18/18 PASS.
- Log đã được truy xuất và đối chiếu; cả hai step compile và unittest đều completed/success.

**Ý nghĩa:** bộ test hiện tại chạy được trên GitHub-hosted Ubuntu runner và 18 ca đã khai báo đều pass. Run #1 thất bại ở setup-python trước khi test chạy, đã khắc phục bằng cách bỏ option cache không hợp lệ; run #1 không được tính là test failure.

**Giới hạn không thay đổi:** 18/18 PASS chỉ xác nhận implementation hiện tại thỏa các fixture hiện tại. Chưa chứng minh scientific validity, calibration/reliability, coverage toàn bộ 88 thuộc tính, JSON Schema/DDL, DB integration, telemetry integration, OVR/G10 hoặc runtime binding. Cần mở rộng test coverage và review semantics trước khi dùng làm production gate.


## 38. Siết kiểm tra raw direction và protocol version — 2026-12-22

**Kết quả CI đã xác minh:** GitHub Actions run #4 `50977414131` — job `Python unit tests` completed/success; CPython 3.12.16; compileall SUCCESS; `Ran 20 tests ... OK`. Log đã được truy xuất, xác nhận cả hai test mới đều PASS. [Workflow run](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/50977414131).

Sau khi CI run #2 xác nhận 18/18 test PASS, rà soát sâu phát hiện validator trước đó chỉ kiểm tra raw_direction thuộc enum hợp lệ, chưa đối chiếu chiều mong đợi theo từng measure. Đã bổ sung:
- Registry dự thảo `EXPECTED_RAW_DIRECTION` cho các measure scalar trong pilot; ví dụ split time và decision latency là LOWER_IS_BETTER, success rate là HIGHER_IS_BETTER, các profile evidence/state descriptive được đánh dấu DESCRIPTIVE.
- Lỗi `RAW_DIRECTION_MISMATCH` khi raw direction đảo chiều hoặc bị thay bằng score direction.
- So sánh `protocol_version` với `expected_protocol_version` khi payload cung cấp giá trị kỳ vọng; mismatch trả `PROTOCOL_VERSION_MISMATCH`.
- Bổ sung 2 unit tests: raw direction inversion và protocol version mismatch.

**CI:** run #2 vẫn xác nhận 18/18 PASS cho commit trước. Hai test mới được thêm ở commit `55becf4`; run #4 `50977414131` đã completed/success trên commit `55becf4a00a12a2ef106761b9bfa4973c43577f5`. Log xác nhận compileall SUCCESS và `Ran 20 tests ... OK` (20/20 PASS).

**Giới hạn:** registry chiều raw là đề xuất kỹ thuật trong pilot, cần review đối chiếu Measurement Contract trước khi coi là canonical. Các measure descriptive có thể cần phân biệt “direction of raw measure” với “desirability”; không biến nhãn này thành score direction. Không có thay đổi taxonomy, workbook, DDL, DB, OVR/G10 hay runtime.


## 39. Xác nhận CI 20/20 và chuyển sang coverage review — 2026-12-22

- GitHub Actions run #4 `50977414131` đã hoàn tất thành công trên commit `55becf4a00a12a2ef106761b9bfa4973c43577f5`.
- Log xác nhận CPython 3.12.16, `compileall` SUCCESS và `python -m unittest -v`: `Ran 20 tests ... OK`.
- Hai ca mới kiểm tra đảo chiều raw direction và mismatch protocol version đều PASS.
- Phạm vi xác nhận chỉ là 20 unit-test fixtures của validator. Chưa xác nhận scientific validity, calibration/reliability, coverage toàn bộ 88 thuộc tính, JSON Schema/DDL, DB integration, telemetry, OVR/G10 hoặc runtime binding.
- Bước tiếp theo: lập Coverage Review cho 88 thuộc tính, truy vết từ định nghĩa → raw measure → unit/direction → denominator → protocol → provenance → status/uncertainty → acceptance gate. Không sửa workbook, taxonomy, OVR/G10 hoặc runtime binding trong bước review.
