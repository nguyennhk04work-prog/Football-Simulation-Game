<!-- DOC-014 | Báo cáo rà soát workbook nền tảng dữ liệu V1 | Phiên bản 1.0.0 | ĐÃ XÁC MINH KẾT QUẢ RÀ SOÁT | 2026-12-22 -->

# DOC-014 — Báo cáo rà soát workbook nền tảng dữ liệu V1

- **Mã tài liệu:** DOC-014
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐÃ XÁC MINH KẾT QUẢ RÀ SOÁT; CÁC KIẾN NGHỊ CHƯA ĐƯỢC DUYỆT
- **Ngày rà soát:** 2026-12-22
- **Tệp nguồn:** `Bo_danh_muc_nen_tang_game_bong_da_v1.xlsx`
- **Phạm vi:** Toàn bộ 16 sheet; đối chiếu DOC-004, DOC-011, DOC-012, DOC-005 và QLDA-002.
- **Nguyên tắc:** Báo cáo ghi nhận tình trạng tệp tại thời điểm kiểm tra. Không tự sửa workbook, không phê duyệt thay người dùng và không chuyển đề xuất thiết kế thành quyết định.

## 1. Kết luận điều hành

Workbook là một **bản khung danh mục thiết kế có tổ chức**, có phạm vi bao quát nhiều nền tảng quan trọng: định danh, mùa thẻ, thuộc tính, bản sắc, kỹ năng, đặc tính, AI, chiến thuật, vật lý, hoạt ảnh, kiểm thử, kinh tế và xác minh nguồn.

Tuy nhiên, workbook **chưa đủ điều kiện làm schema dữ liệu sản xuất hoặc nguồn nhập dữ liệu cầu thủ thật**. Các lý do chính:

1. Một số sheet chưa xác định khóa chính ở cấp từng dòng; hướng dẫn chung nói mã ở cột đầu dùng để liên kết nhưng điều này không đúng với nhiều sheet.
2. Mô hình định danh chưa bao phủ các thực thể đã có trong DOC-004 và PSCIS, đặc biệt Player Season Profile, Card Variant, Card Inventory, Manager Season Profile và Match.
3. Phần lớn thuộc tính/kỹ năng/đặc tính mới có tên và mã; định nghĩa đo lường, điều kiện, tác động và cách kiểm thử vẫn là câu mô tả dùng chung.
4. Taxonomy thuộc tính trong sheet 04 chưa khớp hoàn toàn với 9 nhóm ở DOC-011; nhóm Thể trạng & ổn định đang trộn nhiều loại khái niệm khác nhau.
5. Chưa có cấu trúc dữ liệu thực tế gắn nguồn và bằng chứng cho từng giá trị; sheet 15 hiện mới là mẫu trường xác minh.
6. Quy tắc dữ liệu, kiểu dữ liệu, enum, khóa ngoại và validation chưa được thiết lập trong Excel.

**Đánh giá:** Có thể dùng workbook làm đầu vào cho giai đoạn chuẩn hóa thiết kế; chưa được dùng làm dữ liệu chuẩn đã nghiệm thu, chưa dùng để chấm chỉ số cầu thủ, gán DNA hàng loạt hoặc xây pipeline import sản xuất.

## 2. Phương pháp và phạm vi kiểm tra

Đã mở workbook bằng thư viện đọc/kiểm tra XLSX và kiểm tra nội dung của từng sheet, không chỉ đọc tiêu đề.

Các hạng mục đã kiểm tra:
- Tên sheet, kích thước, toàn bộ vùng dữ liệu có nội dung và tiêu đề cột.
- Số dòng dữ liệu, mã và trường có khả năng làm khóa.
- Ô trống trong các dòng dữ liệu, công thức và ô báo lỗi.
- Excel Tables, vùng bảng, bộ lọc và freeze panes.
- Data validation, conditional formatting, merged cells.
- Hàng/cột ẩn, hyperlink, comment, defined names và external links.
- Tính nhất quán giữa các sheet và đối chiếu tài liệu chuẩn trong GitHub.

### 2.1. Kết quả cấu trúc workbook

- Có **16 sheet**, theo thứ tự từ `00_HUONG_DAN` đến `15_XAC_MINH_NGUON`.
- Có **314 dòng dữ liệu** (không tính 16 dòng tiêu đề), không phát hiện ô trống bên trong các dòng dữ liệu đã khai báo.
- Cả 16 sheet đều có Excel Table, đặt tên tuần tự `T_01` đến `T_16`.
- Cả 16 sheet đều có bộ lọc và cố định hàng đầu tại `A2`.
- Không phát hiện công thức, ô lỗi công thức, data validation, conditional formatting, merged cells, hàng/cột ẩn, hyperlink, comment, defined name hoặc external link.
- Các mã bản ghi tại các cột mã riêng đã kiểm tra trong sheet 04, 05, 06, 07, 08, 09, 13 và 14 không bị trùng trong phạm vi cột mã đó.
- Ở sheet 10, 11 và 12, cột A là mã nhóm lặp lại theo chủ đích; chưa có mã dòng riêng được chỉ định rõ.

Các kết quả trên xác nhận cấu trúc tệp có thể đọc và kiểm tra được; không chứng minh nội dung chuyên môn đã đúng hoặc dữ liệu thực tế đã được xác minh.

## 3. Rà soát từng sheet

### 00_HUONG_DAN — Hướng dẫn
**Nội dung:** 11 mục hướng dẫn về mục đích, phạm vi, ngôn ngữ, quy tắc mã, dữ liệu, xác minh, phiên bản, mô phỏng, cân bằng và cách sử dụng.

**Điểm tốt:** Có nguyên tắc không suy diễn dữ liệu cầu thủ; yêu cầu nguồn/ngày/trạng thái xác minh; nhấn mạnh mã ổn định và kết quả thi đấu không được bảo đảm bởi một chỉ số đơn lẻ.

**Vấn đề:**
- Quy tắc “các mã ở cột đầu dùng để liên kết giữa các danh mục” không đúng với sheet 04 và 05, nơi mã thuộc tính/mã hồ sơ nằm ở cột C; cũng không đủ cho sheet 10–12, nơi cột A là mã nhóm lặp lại.
- OVR 40–99, Mini Color +3, không Team Color và không bán vật phẩm/lượt quay bằng tiền thật được viết như quy tắc áp dụng, trong khi các nội dung liên quan vẫn là đề xuất DEC-016/017 trong QLDA-002.
- “Mỗi trang tính là một danh mục độc lập” chưa làm rõ quan hệ khóa ngoại, bảng tham chiếu và quy tắc phụ thuộc.

**Kiến nghị:** Chuyển sang quy định mỗi sheet/bảng phải khai báo rõ tên khóa chính, cột khóa, tính duy nhất, khóa ngoại và trạng thái phê duyệt của từng quy tắc.

### 01_HE_THONG — Danh mục hệ thống
**Nội dung:** 15 hệ thống từ định danh, mùa, thẻ, thuộc tính, DNA, kỹ năng, đặc tính, AI, chiến thuật, vật lý, hoạt ảnh, trận đấu, kinh tế, sự kiện đến xác minh.

**Điểm tốt:** Phạm vi bao quát và có cột phụ thuộc giữa các hệ thống. Các mã hệ thống ở cột B là duy nhất.

**Vấn đề:**
- Danh mục hệ thống chưa có mã liên kết đến tài liệu đặc tả, chủ sở hữu, trạng thái, phiên bản schema hoặc tiêu chí nghiệm thu.
- SYS_ID nêu sân vận động trong phạm vi nhưng sheet 02 chưa có thực thể sân vận động.
- SYS_MATCH và SYS_EVENT được liệt kê nhưng mô hình dữ liệu chưa có thực thể Match hoặc Event cụ thể.
- Cột “Phụ thuộc” là văn bản tự do; Excel chưa kiểm tra mã hệ thống được tham chiếu có tồn tại.

**Kiến nghị:** Bổ sung ma trận truy vết SYS ↔ DOC/SPEC ↔ entity ↔ test; chuẩn hóa phụ thuộc thành danh sách mã có kiểm tra.

### 02_DINH_DANH — Định danh
**Nội dung:** 7 loại thực thể: cầu thủ, HLV, CLB, đội tuyển, giải đấu, mùa giải và nhiệm kỳ.

**Điểm tốt:** Có ý thức tách ID ổn định khỏi tên hiển thị và lịch sử CLB; không tạo ID cầu thủ mới khi đổi CLB.

**Vấn đề cần xử lý trước khi khóa schema:**
- Thiếu các thực thể trong DOC-004/PSCIS: Player Season Profile, Card Variant, Card Inventory, Manager Season Profile và Match.
- Chưa có Save Profile/Owner nếu Card Inventory gắn với tiến trình lưu cục bộ.
- Chưa có định danh sân vận động dù SYS_ID có nêu.
- TENURE_ID cho phép tham chiếu MANAGER_ID hoặc PLAYER_ID, trong khi DOC-004 định nghĩa Manager Tenure là nhiệm kỳ HLV tại CLB. Nếu cần lịch sử cầu thủ tại CLB/đội tuyển, nên phân biệt thực thể đăng ký/đợt gắn bó của cầu thủ thay vì dùng chung Manager Tenure.
- Trường ngày sinh “ngày sinh hoặc năm sinh” chưa có quy tắc biểu diễn độ chính xác, nguồn và xử lý ngày không rõ.
- Chưa có external/source ID, alias, quy tắc hợp nhất bản ghi trùng người và trạng thái định danh.
- Chưa định nghĩa các quan hệ N:N như cầu thủ–đội tuyển, cầu thủ–CLB theo giai đoạn, CLB–giải–mùa và Match–Competition–Season.

**Kiến nghị:** Thiết kế lại danh mục thực thể và sơ đồ quan hệ dựa trên DOC-004 cùng PSCIS; tách identity, profile theo thời gian, đăng ký thi đấu và inventory.

### 03_MUA_THE — Mùa thẻ
**Nội dung:** 18 nhóm thẻ cầu thủ/HLV, gồm SS, TOTS, TOTY, POTM, các giải đấu, thẻ biểu tượng, huyền thoại, sự kiện và nhóm HLV.

**Điểm tốt:** Có quy tắc gắn thẻ với mùa, giải, chiến dịch hoặc giai đoạn; nhắc độ hiếm không đồng nghĩa sức mạnh.

**Vấn đề:**
- Đây là taxonomy nhóm thẻ, chưa phải mô hình Card Variant. Chưa có định danh của một lần phát hành cụ thể, profile nguồn, mùa/giải, ngày phát hành, bộ chỉ số, điều kiện phát hành và version.
- Chưa phân biệt loại thẻ, chiến dịch phát hành, độ hiếm và biến thể chỉ số.
- Một số nhãn có thể chồng lấn về khái niệm (ví dụ nhóm biểu tượng/huyền thoại/biểu tượng đặc biệt); cần định nghĩa ranh giới và tiêu chí phân loại.
- Chưa có quy tắc về một thẻ gắn nhiều giải/chiến dịch hoặc nhiều nguồn thành tích.

**Kiến nghị:** Tách Card Type taxonomy khỏi bản ghi Card Variant; không tạo Card Variant chỉ từ tên nhóm.

### 04_TU_DIEN_THUOC_TINH — Từ điển thuộc tính
**Nội dung:** 88 thuộc tính thuộc 9 nhóm: Kỹ thuật, Thể chất, Tư duy & tâm lý, Tấn công, Phòng ngự, Thủ môn, Tương tác bóng, Chuyển động, Thể trạng & ổn định.

**Điểm tốt:** Có mã thuộc tính riêng ở cột C; mã không trùng trong sheet. Có cột định nghĩa đo lường, phân biệt thuộc tính gần nghĩa, thang đo và ghi chú.

**Vấn đề nghiêm trọng:**
- 88/88 dòng đang dùng cùng một câu định nghĩa chung (“Mức năng lực trong phạm vi hành động được định nghĩa...”) và cùng một câu phân biệt chung. Vì vậy các cột quan trọng nhất chưa thực sự định nghĩa thuộc tính.
- Thang đo 0–99 được áp dụng đồng loạt, nhưng chưa có điểm neo ý nghĩa cho 0, các mức trung gian và 99; chưa có quy tắc vị trí, vai trò, mùa, nguồn hoặc độ tin cậy.
- Nhóm thuộc tính chưa khớp hoàn toàn DOC-011: DOC-011 có nhóm “Phong độ”; workbook dùng “Thể trạng & ổn định”. Cần xác định đâu là năng lực nền, trạng thái ngắn hạn, độ bền, nguy cơ chấn thương và độ nhạy với phong độ.
- ATTR_COND_03 “Nguy cơ chấn thương” là đại lượng rủi ro, không hiển nhiên cùng chiều tốt/xấu với các năng lực 0–99. Cần định nghĩa hướng thang đo.
- Một số khái niệm có khả năng giao thoa: kiểm soát bóng/chạm bước một/khống chế bóng gần; nhận thức/phán đoán/nhận thức không gian; tăng tốc/tốc độ bước đầu/sức bùng nổ; chọn vị trí/di chuyển không bóng/canh thời điểm chạy chỗ; độ ổn định phong độ/độ sắc bén/mức nhạy với phong độ.
- Chưa có thuộc tính nào liên kết rõ với công thức OVR, vai trò/vị trí, subsystem mô phỏng hoặc test case.

**Kiến nghị:** Chưa chốt 88 thuộc tính. Tạo từ điển từng thuộc tính với định nghĩa thao tác, phạm vi, chiều tốt/xấu, thang đo, ví dụ biên, yếu tố tác động, subsystem sử dụng, thuộc tính gần nghĩa và test phân biệt. Đối chiếu lại 9 nhóm với DOC-011 trước khi duyệt.

### 05_BAN_SAC_CAU_THU — Bản sắc cầu thủ
**Nội dung:** 22 hồ sơ thuộc 3 nhóm: Thể hình (6), Kiểu tư duy (10), Xu hướng hành vi (6).

**Điểm tốt:** Có mô tả và cột “Không được suy diễn”, giúp hạn chế gán stereotype từ thể hình hoặc phong cách.

**Vấn đề:**
- Đây là các archetype/profile định tính, không đồng nghĩa với 9 nhóm thuộc tính Player DNA trong DOC-011. Cần xác định đây là lớp mô tả bổ sung, không thay thế thuộc tính.
- Chưa có quy tắc một cầu thủ có thể mang nhiều profile, mức độ phù hợp, bằng chứng, thời điểm áp dụng và cách profile ảnh hưởng AI.
- Một số mô tả như “nhà kiến tạo có tầm nhìn”, “bản năng dứt điểm” có thể trùng với thuộc tính hoặc đặc tính ở sheet 07.
- Chưa có trường liên kết trực tiếp đến Player Season Profile hoặc hồ sơ xác minh.

**Kiến nghị:** Đổi cách diễn giải thành thư viện archetype/xu hướng; quy định cơ chế gán và trọng số riêng, tránh biến profile thành nhãn cố định hoặc thay thế chỉ số.

### 06_THU_VIEN_KY_NANG — Thư viện kỹ năng
**Nội dung:** 48 kỹ năng, gồm rê bóng (16), chuyền bóng (11), dứt điểm (11) và phòng ngự (10).

**Điểm tốt:** Có mã riêng, nhóm, tên, định nghĩa, điều kiện kích hoạt, tác động mô phỏng, yêu cầu hoạt ảnh và giới hạn.

**Vấn đề nghiêm trọng:**
- Các cột định nghĩa, điều kiện kích hoạt, tác động, hoạt ảnh và giới hạn đang lặp lại cùng nội dung chung trên các dòng; chưa mô tả đặc thù từng kỹ năng.
- Một số mục có thể là hành vi chiến thuật/phối hợp hơn là kỹ năng kỹ thuật cá nhân, ví dụ “phối hợp nhanh”, “bọc lót phòng ngự”, “bẫy pressing”. Cần phân loại lại giữa kỹ thuật, hành vi AI và chỉ dẫn chiến thuật.
- Chưa có cấp năng lực, điều kiện thực hiện, lỗi thực thi, biến thể theo chân thuận, trạng thái bóng, tư thế và áp lực.
- Chưa có quan hệ rõ với thuộc tính nền và animation state/action.

**Kiến nghị:** Mỗi kỹ năng phải có điều kiện tiền đề, hành động vật lý, kết quả có thể xảy ra, xác suất/tham số nếu cần, lỗi thất bại, thuộc tính liên quan và scenario test. Phân biệt kỹ năng cá nhân với hành vi tập thể.

### 07_THU_VIEN_DAC_TINH — Thư viện đặc tính
**Nội dung:** 15 đặc tính, có cấp Đồng/Bạc/Vàng.

**Điểm tốt:** Nêu nguyên tắc kích hoạt theo bối cảnh, cần nhiều bằng chứng và không phải buff vô điều kiện.

**Vấn đề:**
- Các mô tả ý nghĩa, điều kiện phát huy, bằng chứng và giới hạn đều đang dùng câu chung; chưa có tiêu chí riêng cho từng đặc tính.
- Chưa định nghĩa cấp Đồng/Bạc/Vàng khác nhau thế nào về tần suất, độ ổn định, chất lượng hoặc phạm vi tác động.
- Chưa có cấu trúc gán đặc tính cho Player Season Profile, nguồn bằng chứng theo từng cầu thủ/mùa và lịch sử thay đổi.
- Một số đặc tính có thể trùng kỹ năng hoặc thuộc tính, ví dụ chuyên gia má ngoài, chuyên gia chuyền một chạm, rê bóng không gian hẹp, cắt bóng chủ động và ra chân nhanh.

**Kiến nghị:** Tách “có thể thực hiện kỹ năng” khỏi “xu hướng/đặc tính nổi bật”; định nghĩa trigger, hiệu ứng, giới hạn, cấp độ và phép thử cho từng đặc tính.

### 08_BO_MAY_AI — Bộ máy AI
**Nội dung:** 8 lớp/năng lực: nhận thức, dự đoán, đánh giá, ra quyết định, thực thi, ghi nhớ ngữ cảnh, phối hợp tập thể và mô hình sai lầm.

**Điểm tốt:** Phù hợp định hướng AI có nhận thức giới hạn, không toàn tri và có sai số có nguyên nhân trong DOC-012.

**Vấn đề:**
- “Mô hình sai lầm” là cơ chế xuyên suốt nhiều lớp hơn là một lớp xử lý ngang hàng với nhận thức/thực thi.
- Quan hệ giữa quan sát, scan, memory, belief state và đánh giá tình huống chưa được mô tả thành luồng dữ liệu/trạng thái rõ.
- Đầu vào/đầu ra mới là văn bản; chưa có schema dữ liệu, thời điểm cập nhật, tần suất, ngân sách xử lý hoặc quyền truy cập thông tin.
- Chưa làm rõ dữ liệu nào đến từ quan sát cá nhân, đồng đội truyền tin hay thông tin chiến thuật được phép biết.

**Kiến nghị:** Đối chiếu DOC-012 để tách pipeline, subsystem và cross-cutting error model; định nghĩa data contract và telemetry cho từng bước.

### 09_HANH_VI_AI — Hành vi AI
**Nội dung:** 14 hành vi trong pha có bóng, không bóng và phòng ngự.

**Điểm tốt:** Có điều kiện kích hoạt, yếu tố ảnh hưởng, kết quả mong đợi và rủi ro; có thể làm bộ scenario ban đầu.

**Vấn đề:**
- Mới là tập ví dụ, chưa bao phủ đầy đủ trạng thái trận, vai trò, chuyển trạng thái, bóng chết, thủ môn, tranh chấp, phản công, phối hợp tuyến và hành vi khi đội hình mất cấu trúc.
- Điều kiện kích hoạt định tính, chưa có ngưỡng hoặc điều kiện loại trừ.
- Chưa có ưu tiên khi nhiều hành vi cùng hợp lệ, cách hủy hành vi, xử lý xung đột và phối hợp đồng đội.
- Có giao thoa với kỹ năng sheet 06 và thuộc tính/đặc tính sheet 04/07; chưa có ma trận liên kết.

**Kiến nghị:** Xây thư viện hành vi theo state/role/phase; mỗi hành vi cần điều kiện vào/ra, ưu tiên, điều kiện hủy, dữ liệu nhận thức cần thiết và test tái lập.

### 10_HLV_CHIEN_THUAT — HLV và chiến thuật
**Nội dung:** 14 dòng trường dữ liệu về triết lý, đội hình, triển khai bóng, pressing, phòng ngự, chuyển trạng thái, tấn công, bóng chết, điều chỉnh và phát triển cầu thủ.

**Điểm tốt:** Có nguyên tắc tránh tuyệt đối hóa một sơ đồ hoặc một phong cách; có xét điều kiện thể lực và cấu trúc hỗ trợ.

**Vấn đề:**
- Cột A lặp mã nhóm (MGR_FORM, MGR_PRESS, MGR_TRANS, MGR_ATTACK); đây là mã nhóm chứ không phải khóa dòng. Chưa có mã trường dữ liệu duy nhất.
- Chưa có cấu trúc Manager Season Profile theo DEC-005: profile ID, Manager ID, Season ID, Tenure ID, Club ID và version.
- Ví dụ enum còn là văn bản tự do; chưa có giá trị chuẩn, quy tắc kết hợp hoặc điều kiện chuyển đổi.
- Chưa mô tả cách chỉ dẫn HLV chuyển thành hành vi cá nhân/tập thể và cách kiểm thử hiệu ứng chiến thuật.

**Kiến nghị:** Tạo mã trường duy nhất, tách taxonomy nhóm khỏi field ID; liên kết với Manager Season Profile và định nghĩa enum/transition rules.

### 11_VAT_LY_BONG — Vật lý bóng
**Nội dung:** 10 thành phần thuộc cơ thể, di chuyển, va chạm, bóng và môi trường.

**Điểm tốt:** Có nguyên tắc mô phỏng liên tục, tránh thắng tranh chấp tuyệt đối và tránh quỹ đạo phi vật lý.

**Vấn đề:**
- Cột A là mã nhóm lặp lại, chưa có mã riêng cho từng thành phần.
- Chưa có đơn vị SI, thông số, miền giá trị, công thức, điều kiện biên hoặc hệ tọa độ.
- Chưa xác định timestep, substep, solver, ma sát, restitution, mô hình va chạm, mô-men, damping, cấu hình bóng/mặt sân và tiêu chí sai số.
- Chưa có scenario test định lượng; mô tả “có quán tính” chưa đủ để nghiệm thu.

**Kiến nghị:** Tách danh mục khái niệm khỏi bảng tham số vật lý; mỗi tham số có đơn vị, miền hợp lệ, nguồn, version và test đo được.

### 12_HOAT_ANH_HINH_ANH — Hoạt ảnh và hình ảnh
**Nội dung:** 13 hạng mục gồm chạy, xoay, rê, chuyền, sút, đỡ bóng, phòng ngự, thủ môn, khuôn mặt, thể hình, trang phục, phụ kiện và ăn mừng.

**Điểm tốt:** Nhấn mạnh hoạt ảnh phải phù hợp điều kiện và không tự quyết định kết quả mô phỏng; có lưu ý quyền sử dụng tài sản.

**Vấn đề:**
- Cột A là mã nhóm lặp lại; chưa có asset/action ID duy nhất.
- “Liên kết dữ liệu” hiện là mô tả văn bản, chưa phải khóa tham chiếu đến Player ID, mùa, kỹ năng, trạng thái mô phỏng hoặc asset catalog.
- Chưa có metadata asset: nguồn, quyền sử dụng, nền tảng, định dạng, skeleton/rig, LOD, version, người tạo và trạng thái duyệt.
- Chưa có quy tắc đồng bộ animation với physics/ball contact, blend, cancel và recovery.

**Kiến nghị:** Tách animation action catalog, visual identity catalog và asset registry; mọi asset phải có nguồn/quyền/version và liên kết có cấu trúc.

### 13_THI_DAU_KIEM_THU — Thi đấu và kiểm thử
**Nội dung:** 8 hạng mục gồm luật thi đấu, AI, vật lý, DNA, cân bằng, thủ môn, replay và online.

**Điểm tốt:** Có tiêu chí đạt và lỗi cần phát hiện; đã nhấn mạnh khả năng tái hiện lỗi.

**Vấn đề:**
- Chưa có Test ID riêng, mức ưu tiên, tiền điều kiện, dữ liệu đầu vào, bước chạy, kết quả kỳ vọng định lượng, kết quả thực tế và bằng chứng.
- TEST_AI/PHYS/DNA/BAL/GK/REPLAY đang ở mức mô tả mục tiêu, chưa phải test case có thể chạy lặp lại.
- TEST_NET nằm trong danh mục nhưng online đấu bạn bè vẫn là đề xuất DEC-015, chưa phải phạm vi đã duyệt. Cần đánh dấu là hạng mục tương lai/tùy chọn.
- Chưa có bộ luật/phiên bản luật được chọn và nguồn tham chiếu.

**Kiến nghị:** Xây test case có mã, seed, phiên bản dữ liệu, cấu hình, ngưỡng pass/fail và log. Phân tách test bắt buộc của offline core với test online tùy phạm vi.

### 14_KINH_TE_SU_KIEN — Kinh tế và sự kiện
**Nội dung:** 12 hạng mục về Match GP, vé sự kiện, mảnh tuyển trạch, xu đặc biệt miễn phí, Box Draw, lượt tuyển chọn, Pity, thẻ trùng, nhiệm vụ ngày/tuần/mùa và cân bằng.

**Điểm tốt:** Đề cập minh bạch lịch sử, chống lạm dụng, tránh áp lực đăng nhập và tránh biến trùng lặp thành hình phạt.

**Vấn đề:**
- Các quy tắc kinh tế chưa được duyệt trong DEC-016/017/022/023 nhưng đang được trình bày như quy tắc áp dụng.
- Chưa có bảng nguồn–sink cho từng tài nguyên, tốc độ kiếm/tiêu, giới hạn, tồn kho, hết hạn, ledger giao dịch và quy tắc rollback.
- Box Draw chưa có cấu trúc pool, trọng số/xác suất, quy tắc rút không hoàn lại, xử lý pool hết, lịch sử, pity state và kiểm thử xác suất.
- Chưa có mô hình chống exploit có thể kiểm tra; mô tả “giới hạn chống cày tự động” chưa thành tiêu chí.
- Chưa có định nghĩa vòng đời event, timezone, reset, điều kiện tham gia và xử lý offline.

**Kiến nghị:** Giữ toàn bộ nội dung ở trạng thái đề xuất; chỉ đặc tả kinh tế sau khi người dùng duyệt các DEC liên quan. Khi đó cần mô hình ledger và mô phỏng kinh tế định lượng.

### 15_XAC_MINH_NGUON — Xác minh nguồn
**Nội dung:** 11 trường mô tả hồ sơ, mã dữ liệu, giá trị, trạng thái, nguồn, ngày kiểm tra, người kiểm tra, lý do, lịch sử, độ tin cậy và quy tắc cấm suy diễn.

**Điểm tốt:** Đúng hướng truy nguyên nguồn và cấm gán kỹ năng từ OVR/danh tiếng/cảm tính.

**Vấn đề:**
- Đây mới là từ điển trường và ví dụ; chưa có bản ghi xác minh thực tế nào trong sheet.
- Chưa có Source ID, Evidence ID, loại nguồn, URL/tài liệu, mốc thời gian bằng chứng, trích đoạn/dữ kiện hỗ trợ, ngày truy cập và quyền sử dụng.
- “Tạm xác nhận” chưa có tiêu chí khác “Đã xác minh”; “Độ tin cậy Cao/Trung bình/Thấp” chưa có rubric.
- Chưa định nghĩa một giá trị có thể cần nhiều nguồn, nguồn mâu thuẫn, người duyệt độc lập hoặc hết hạn xác minh.
- Lịch sử thay đổi đang mô tả bằng văn bản, chưa có bảng audit append-only.

**Kiến nghị:** Thiết kế riêng Source Registry, Evidence Record, Verification Record và Data Revision; mỗi giá trị thực tế phải truy về bằng chứng cụ thể.

## 4. Đối chiếu với tài liệu chuẩn và quyết định

### 4.1. DOC-004 — Mô hình dữ liệu
- DOC-004 đã nêu Player, Player Season Profile, Manager, Manager Season Profile, Club, Competition, Season, Manager Tenure và Match.
- Sheet 02 mới có 7 loại thực thể và chưa mô tả các profile theo mùa, Card Variant, Card Inventory hoặc Match.
- DOC-004 định nghĩa Manager Tenure cho HLV; sheet 02 cho TENURE_ID tham chiếu cả MANAGER_ID hoặc PLAYER_ID. Đây là điểm không nhất quán cần quyết định/thiết kế lại.
- DOC-004 yêu cầu schema version, khóa ngoại, migration và lịch sử profile; workbook chưa thể hiện các quy tắc đó thành cấu trúc kiểm tra được.

### 4.2. DOC-011 — PSCIS và Player DNA
- PSCIS bốn tầng trong DOC-011 chưa được biểu diễn đầy đủ ở sheet 02/03.
- Taxonomy 9 nhóm ở DOC-011 khác nhóm “Thể trạng & ổn định” trong sheet 04; cần thống nhất trước khi tạo schema.
- Sheet 05 là archetype/profile định tính, không nên đồng nhất với 9 nhóm thuộc tính.
- Sở trường/đặc tính Đồng/Bạc/Vàng ở sheet 07 mới là khung; chưa có điều kiện kích hoạt và hiệu ứng định lượng theo từng mục.

### 4.3. DOC-012 — AI nhận thức
- Sheet 08/09 có cùng định hướng AI không toàn tri, có sai số nguyên nhân và hành vi theo tình huống.
- Cần làm rõ pipeline quan sát → scan → belief state → đánh giá → quyết định → thực thi → đánh giá lại, đồng thời tách mô hình sai số xuyên suốt.
- Chưa có test case định lượng để chứng minh AI chỉ phản ứng với thông tin đã nhận biết hoặc tái hiện lỗi theo seed.

### 4.4. QLDA-002 — Trạng thái quyết định
Các quy tắc OVR 40–99, Mini Color +3, không Team Color, kinh tế không nạp tiền, PSCIS bốn tầng, 9 nhóm DNA, cấp đặc tính và Box Draw liên quan vẫn là các đề xuất DEC-014 đến DEC-026 theo sổ quyết định. Việc người dùng duyệt **phạm vi rà soát workbook** không đồng nghĩa duyệt các quy tắc thiết kế nằm trong workbook.

## 5. Danh sách vấn đề ưu tiên

| Mã | Mức ưu tiên | Vấn đề | Ảnh hưởng |
|---|---|---|---|
| AUD-001 | P0 — chặn schema | Chưa thống nhất mô hình thực thể/khóa PSCIS và các profile theo mùa | Không thể tạo schema dữ liệu ổn định |
| AUD-002 | P0 — chặn schema | Sheet 04 chưa có định nghĩa đo lường riêng cho từng thuộc tính | Không thể chấm chỉ số nhất quán |
| AUD-003 | P0 — chặn schema | Khóa chính và quy tắc liên kết chưa rõ ở sheet 10–12; hướng dẫn cột đầu không chính xác | Không thể kiểm tra tham chiếu tự động |
| AUD-004 | P0 — chặn dữ liệu thật | Chưa có nguồn/bằng chứng gắn với từng giá trị thực tế | Không thể xác minh dữ liệu cầu thủ |
| AUD-005 | P1 — cao | Taxonomy sheet 04 không khớp hoàn toàn DOC-011 | Nguy cơ trùng/nhầm loại thuộc tính |
| AUD-006 | P1 — cao | Kỹ năng, đặc tính, archetype và hành vi AI giao thoa | Logic gameplay/AI khó tách trách nhiệm |
| AUD-007 | P1 — cao | Sheet 13 chưa có test case có thể thực thi và ngưỡng pass/fail | Không thể nghiệm thu bằng kiểm thử |
| AUD-008 | P1 — cao | Mô hình vật lý thiếu đơn vị, tham số và scenario định lượng | Không thể benchmark/điều chỉnh có căn cứ |
| AUD-009 | P1 — cao | Kinh tế chưa có ledger, nguồn–sink và đặc tả xác suất | Không thể mô phỏng/cân bằng kinh tế |
| AUD-010 | P2 — vừa | Thiếu metadata asset, quyền sử dụng và version ở sheet 12 | Rủi ro quản lý tài sản và bản quyền |
| AUD-011 | P2 — vừa | Danh mục hệ thống chưa có ma trận truy vết và validation phụ thuộc | Khó quản lý thay đổi liên hệ thống |
| AUD-012 | P2 — vừa | Trạng thái đề xuất/đã duyệt chưa được gắn cho từng quy tắc trong workbook | Có thể hiểu nhầm đề xuất là quyết định |

## 6. Kế hoạch xử lý đề xuất

Các việc dưới đây là **kiến nghị**, chưa phải phê duyệt thiết kế:

1. **Khóa bản đồ thực thể và định danh:** đối chiếu DOC-004, DEC-003/004/005 và PSCIS; xác định đầy đủ entity, PK, FK, cardinality, vòng đời và lịch sử.
2. **Chuẩn hóa từ điển thuộc tính:** rà từng thuộc tính, loại trùng nghĩa, xác định chiều thang đo, định nghĩa đo lường và subsystem sử dụng.
3. **Tách taxonomy:** phân biệt thuộc tính năng lực, trạng thái phong độ/thể trạng, archetype, kỹ năng, đặc tính và hành vi AI.
4. **Chuẩn hóa AI/HLV:** định nghĩa data contract, state/role/phase, điều kiện vào/ra, ưu tiên, sai số và telemetry.
5. **Chuẩn hóa vật lý/hoạt ảnh:** bổ sung đơn vị, tham số, asset metadata, quyền sử dụng và scenario tests.
6. **Xây test catalog:** chuyển mô tả kiểm thử thành test case có seed, cấu hình, bước chạy, ngưỡng và bằng chứng.
7. **Xây provenance pipeline:** Source Registry → Evidence → Verification → Data Revision; không nhập dữ liệu thật khi chưa có bằng chứng.
8. **Xây bộ dữ liệu mẫu:** chỉ dùng dữ liệu giả lập, có nhãn SAMPLE, để kiểm tra schema và các trường hợp lỗi.
9. **Bổ sung validation:** unique key, foreign key, enum, miền giá trị, trường bắt buộc, version và kiểm tra chéo.

## 7. Điều kiện nghiệm thu nền móng dữ liệu V1

Chỉ đề xuất nghiệm thu khi đồng thời đạt các điều kiện:
- Mọi bảng có PK rõ ràng; quan hệ có FK và cardinality được định nghĩa.
- Các thực thể/profile theo mùa và lịch sử không bị trộn với identity.
- Mỗi thuộc tính/kỹ năng/đặc tính có định nghĩa riêng, cách đo/điều kiện, giới hạn và test phù hợp.
- Phân biệt rõ dữ liệu thực tế, game-design, giả định và sample.
- Mọi giá trị dữ liệu thực tế có nguồn, bằng chứng, ngày kiểm tra, trạng thái và lịch sử.
- Có schema version và quy tắc migration.
- Có bộ validation có thể chạy lặp lại; các ca lỗi chính được phát hiện.
- Các câu hỏi thiết kế chưa được duyệt được ghi nhận và chờ người dùng quyết định.

## 8. Trạng thái sau đợt rà soát

- **Đã hoàn thành:** kiểm tra cấu trúc và nội dung của toàn bộ 16 sheet; đối chiếu tài liệu nền; lập danh sách vấn đề và thứ tự ưu tiên.
- **Chưa thực hiện:** sửa workbook, chốt schema, chấm chỉ số cầu thủ, gán DNA, nhập dữ liệu thực tế, tạo pipeline hoặc triển khai code.
- **Trạng thái workbook:** BẢN KHUNG THIẾT KẾ — CHƯA NGHIỆM THU DỮ LIỆU V1.
- **Trạng thái kiến nghị:** ĐỀ XUẤT; cần người dùng duyệt từng thay đổi thiết kế ảnh hưởng quyết định.

**Kết luận:** Workbook có giá trị làm nền để chuẩn hóa, nhưng chưa phải “móng đã đổ xong”. Việc tiếp theo đúng thứ tự là giải quyết AUD-001 đến AUD-004 trước, sau đó mới mở rộng các lớp dữ liệu và gameplay phụ thuộc.
