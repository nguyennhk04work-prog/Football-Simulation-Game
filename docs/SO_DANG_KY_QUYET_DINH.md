# QLDA-002 — Sổ đăng ký quyết định

- **Mã tài liệu:** QLDA-002
- **Phiên bản:** 1.0.3
- **Trạng thái:** ĐÃ DUYỆT
- **Ngày cập nhật:** 2026-12-22

Sổ này ghi các quyết định có ảnh hưởng đến dự án. Chỉ mục có trạng thái ĐÃ DUYỆT mới là quyết định chính thức.

## Danh sách quyết định

| Mã quyết định | Nội dung | Trạng thái | Căn cứ / tài liệu |
|---|---|---|---|
| DEC-001 | Game bóng đá 3D trên PC, ưu tiên mô phỏng chân thực và chơi ngoại tuyến | ĐÃ DUYỆT | Project Charter |
| DEC-002 | Phần lõi phải chơi và lưu tiến trình ngoại tuyến; tính năng trực tuyến không phải điều kiện bắt buộc | ĐÃ DUYỆT | Project Charter |
| DEC-003 | Có hệ thống mùa thẻ cho cả cầu thủ và huấn luyện viên | ĐÃ DUYỆT | Data Model |
| DEC-004 | Mỗi huấn luyện viên có mã định danh dài hạn ổn định (Manager ID) | ĐÃ DUYỆT | Data Model |
| DEC-005 | Mỗi mùa giải và mỗi nhiệm kỳ dẫn dắt câu lạc bộ có hồ sơ mùa huấn luyện viên riêng (Manager Season Profile) | ĐÃ DUYỆT | Data Model |
| DEC-006 | Tiếng Việt là ngôn ngữ chính; giữ nguyên tên riêng và thuật ngữ chuyên môn cần thiết | ĐÃ DUYỆT | QLDA-001 |
| DEC-007 | Áp dụng mô hình quản lý Project ChatGPT – Tài liệu chuẩn – GitHub; GitHub là kho lưu trữ chính thức | ĐÃ DUYỆT | QLDA-001 |
| DEC-008 | Không tự ý thay đổi quyết định đã duyệt; đề xuất không được xem là quyết định | ĐÃ DUYỆT | QLDA-001 |
| DEC-009 | Mọi tài liệu, danh mục và bản ghi chính thức có mã định danh, định nghĩa, phiên bản và trạng thái | ĐÃ DUYỆT | QLDA-001 |
| DEC-010 | Cấu hình máy phát triển được người dùng mô tả ở mức cao | ĐÃ DUYỆT | Cần xác minh cấu hình phần cứng cụ thể |

## Quyết định đã duyệt trong gói ngày 2026-12-22

| Mã quyết định | Nội dung | Trạng thái | Ranh giới / điều kiện |
|---|---|---|---|
| DEC-011 | Unreal Engine 5.9 cho prototype | ĐÃ DUYỆT — PHẠM VI PROTOTYPE; HỢP NHẤT VÀO DEC-026 | Không khóa engine cuối cùng; thực hiện theo phạm vi DEC-026 |
| DEC-012 | C++ cho lõi mô phỏng; Blueprint cho lắp ráp/thử nghiệm/trình diễn | ĐÃ DUYỆT | Chi tiết module và hiệu năng kiểm chứng trong prototype |
| DEC-014 | Ba trụ cột tham chiếu PES + FC 25 + FO3; không sao chép nội dung độc quyền | ĐÃ DUYỆT | Định hướng sản phẩm, không phải yêu cầu sao chép |
| DEC-015 | Online đấu bạn bè bên cạnh lõi offline-first | ĐÃ DUYỆT | Online là mở rộng; offline không phụ thuộc server |
| DEC-016 | OVR 40–99, 99 cực hiếm; độ hiếm không đồng nghĩa sức mạnh | ĐÃ DUYỆT | Công thức, trọng số và phân phối chờ mô phỏng |
| DEC-017 | Cày chay/không nạp tiền; không Team Color; Mini Color +3 | ĐÃ DUYỆT | Hiệu ứng, stacking và cân bằng Mini Color chờ mô phỏng |
| DEC-018 | PSCIS bốn tầng | ĐÃ DUYỆT | Schema vật lý và pipeline chờ thiết kế/kiểm thử |
| DEC-019 | Player DNA chín nhóm | ĐÃ DUYỆT | Thuộc tính con, định nghĩa, đơn vị, nguồn và công thức chờ chuẩn hóa |
| DEC-020 | Sở trường/đặc tính ẩn Đồng/Bạc/Vàng, kích hoạt theo ngữ cảnh | ĐÃ DUYỆT | Trigger, cường độ và giới hạn chờ prototype |
| DEC-021 | AI nhận thức giới hạn, scan sân, quyết định từ HLV + DNA + tình huống; sai số có nguyên nhân | ĐÃ DUYỆT | Thuật toán và tham số chờ prototype |
| DEC-022 | Box Draw không hoàn lại, minh bạch, chống trùng trong box; Pity tùy chọn | ĐÃ DUYỆT | Xác suất, pool, pity threshold/reset và kiểm thử kinh tế chờ mô phỏng |
| DEC-023 | Match GP, Event Tokens, Scout Fragments | ĐÃ DUYỆT | Nguồn/sink, pacing và giới hạn chờ mô phỏng |
| DEC-024 | Xác minh dữ liệu 5 giải: Premier League, La Liga, Bundesliga, Serie A, Ligue 1 cho mùa 2026/27 | ĐÃ DUYỆT | Phạm vi ưu tiên dữ liệu; nguồn, ngày chốt, quyền và trạng thái từng giá trị phải được xác minh |
| DEC-025 | SS 26/27 là mùa khởi tạo hệ thống mùa thẻ | ĐÃ DUYỆT | Lịch phát hành và taxonomy từng series vẫn cần xác minh |
| DEC-026 | Thử nghiệm Unreal Engine 5 (C++/Blueprint/Motion Matching), Unity dự phòng | ĐÃ DUYỆT — PHẠM VI PROTOTYPE | Chưa khóa engine sản phẩm cuối; phải qua benchmark và tiêu chí prototype |

## Hạng mục chưa được khóa — chờ prototype hoặc bằng chứng

| Mã | Hạng mục | Trạng thái | Điều kiện |
|---|---|---|---|
| DEC-013 | Camera, điều khiển, cấu hình đồ họa và mục tiêu hiệu năng | CHỜ PROTOTYPE | Có prototype chơi được, benchmark và cấu hình PC cụ thể |
| TECH-001 | Physics-driven hay Hybrid cho bóng | CHỜ PROTOTYPE | Scenario tests, độ ổn định, cảm giác điều khiển, khả năng tái lập và hiệu năng |
| DATA-001 | UUIDv7 hay ULID; SQLite/JSON/binary | CHỜ THIẾT KẾ/PROTOTYPE | Đánh giá offline generation, sortability, migration, backup, performance |
| ECON-001 | OVR formula, Mini Color stacking, Box Draw/Pity values, resource pacing | CHỜ MÔ PHỎNG | Simulation kinh tế, phân phối phần thưởng và kiểm thử lạm phát |
| AI-001 | Scan frequency, perception ranges, decision scoring và error parameters | CHỜ PROTOTYPE | Scenario tests, telemetry và benchmark |


## Quy tắc ghi sổ
- Mỗi quyết định có một mã DEC duy nhất.
- Không tái sử dụng mã.
- Khi thay đổi quyết định, tạo mục mới liên kết mục cũ; mục cũ chuyển ĐÃ THAY THẾ sau khi người dùng duyệt.
- Ghi người/nguồn phê duyệt và ngày phê duyệt trong bản ghi chi tiết nếu cần truy vết.
- Không suy diễn sự im lặng hoặc việc tiếp tục trao đổi thành chấp thuận.

## Mẫu bản ghi chi tiết
- Mã:
- Tên:
- Bối cảnh:
- Nội dung quyết định:
- Trạng thái:
- Người/nguồn phê duyệt:
- Ngày:
- Phạm vi ảnh hưởng:
- Tài liệu liên quan:
- Quyết định bị thay thế (nếu có):


## Danh mục DEC-014 đến DEC-026 — nội dung đã được duyệt ngày 2026-12-22

Các mục DEC-014 đến DEC-026 đã được người dùng duyệt trong gói tổng hợp ngày 2026-12-22, với ranh giới prototype/đặc tả nêu ở bảng trên.

| Mã quyết định | Nội dung đã duyệt | Trạng thái | Tài liệu |
|---|---|---|---|
| DEC-014 | Ba trụ cột tham chiếu PES + FC 25 + FO3; không sao chép nội dung độc quyền | ĐÃ DUYỆT | DOC-005 |
| DEC-015 | Hỗ trợ online đấu bạn bè bên cạnh lõi offline-first | ĐÃ DUYỆT | DOC-005 |
| DEC-016 | OVR trong khoảng 40–99, 99 là trần cực hiếm; độ hiếm không đồng nghĩa sức mạnh | ĐÃ DUYỆT | DOC-013 |
| DEC-017 | Không nạp tiền; kinh tế cày chay; không Team Color, chỉ Mini Color +3 | ĐÃ DUYỆT | DOC-013 |
| DEC-018 | PSCIS bốn tầng: Player → Player Season Profile → Card Variant → Card Inventory | ĐÃ DUYỆT | DOC-011 |
| DEC-019 | Player DNA gồm chín nhóm thuộc tính: Kỹ thuật, Thể chất, Tư duy, Tấn công, Phòng ngự, Thủ môn, Tương tác bóng, Chuyển động, Phong độ | ĐÃ DUYỆT | DOC-011 |
| DEC-020 | Sở trường/đặc tính ẩn phân cấp Đồng/Bạc/Vàng và kích hoạt theo ngữ cảnh | ĐÃ DUYỆT | DOC-011 |
| DEC-021 | AI nhận thức giới hạn, scan sân trước khi nhận bóng, quyết định từ chiến thuật HLV + DNA + tình huống, có sai số có nguyên nhân | ĐÃ DUYỆT | DOC-012 |
| DEC-022 | Box Draw rút không hoàn lại, chống trùng trong box, lịch sử minh bạch và Pity tùy chọn | ĐÃ DUYỆT | DOC-013 |
| DEC-023 | Ba loại tài nguyên cày chay: Match GP, Event Tokens, Scout Fragments | ĐÃ DUYỆT | DOC-013 |
| DEC-024 | Ưu tiên xác minh dữ liệu cầu thủ 5 giải VĐQG hàng đầu châu Âu mùa 2026/27 trước khi chấm chỉ số/gán DNA | ĐÃ DUYỆT | DOC-005 |
| DEC-025 | Dùng SS 26/27 làm mùa khởi tạo cho hệ thống mùa thẻ | ĐÃ DUYỆT | DOC-005 |
| DEC-026 | Thử nghiệm Unreal Engine 5 (C++/Blueprint/Motion Matching), Unity dự phòng | ĐÃ DUYỆT | DOC-005, DOC-003 |

### Ghi chú cần làm rõ
- PSCIS là tên viết tắt làm việc; cần xác nhận tên đầy đủ và ý nghĩa.
- “5 giải hàng đầu” cần xác định chính xác danh sách giải, mùa và quy tắc chuyển nhượng/đăng ký.
- Online đấu bạn bè cần kiến trúc mạng, đồng bộ, lưu trữ và xử lý cheat/rollback; không làm suy yếu offline.
- Pity, chống trùng, Mini Color và quy tắc Box Draw cần đặc tả toán học và kiểm thử kinh tế.
- Việc dùng tên/hình ảnh cầu thủ thật cần xác minh nguồn và quyền sử dụng.
- Chưa xác minh workbook 16 sheet, workbook SS 26/27 hoặc danh sách 25 cầu thủ từ repository; các nội dung đó hiện chỉ là thông tin người dùng báo cáo.


## Biên bản phê duyệt gói tổng hợp — 2026-12-22

Người dùng xác nhận: “Tôi duyệt toàn bộ các đề xuất mặc định trong gói tổng hợp. Không có ngoại lệ.” Phạm vi bao gồm DEC-014 đến DEC-026, DEC-012, Q-006/Q-007 và các nguyên tắc kiến trúc nêu trong DOC-003. Không suy diễn việc phê duyệt này thành nghiệm thu prototype, công thức cân bằng, schema vật lý hoặc hiệu năng cuối cùng.


## Quyết định bổ sung — 2026-12-22

| Mã quyết định | Nội dung | Trạng thái | Ranh giới / điều kiện |
|---|---|---|---|
| DEC-027 | Tạm giữ nguyên định nghĩa và ID ATTR_TECH_02 / ATTR_BALL_01; ghi nhận overlap chưa giải quyết và không chấm điểm độc lập cho hai thuộc tính cho đến khi có bằng chứng phân biệt construct | ĐÃ DUYỆT — QUYẾT ĐỊNH TẠM THỜI | Không gộp/xóa/đổi data class hoặc sửa workbook; không tạo scoring/OVR/G10/runtime binding riêng; chỉ xem xét lại bằng đề xuất mới có controlled tests, discriminant validity và ablation/incremental validity. Căn cứ: DOC-058, DOC-059. Người duyệt: Project owner; ngày 2026-12-22. |

### Bản ghi chi tiết DEC-027
- **Bối cảnh:** DOC-058 xác định định nghĩa nguồn TECH_02 (Chạm bước một) và BALL_01 (Chất lượng tiếp xúc bóng đầu tiên) chồng lấn về first contact và favorable post-contact state. Phân chia metric đề xuất trong DOC-057 chưa được định nghĩa nguồn hỗ trợ.
- **Nội dung quyết định:** Chọn Option C trong DOC-059: giữ nguyên cả hai source rows và ID; ghi nhận unresolved overlap; không tạo hai điểm năng lực độc lập trong thời gian chờ bằng chứng.
- **Trạng thái:** ĐÃ DUYỆT — QUYẾT ĐỊNH TẠM THỜI.
- **Người/nguồn phê duyệt:** Project owner, xác nhận trong cuộc trò chuyện dự án ngày 2026-12-22 ("C. Duyệt. Tiếp tục.").
- **Phạm vi ảnh hưởng:** AUD-002 measurement governance, future score/consumer design. Không thay đổi taxonomy, data class, source definition, workbook, schema hay gameplay runtime.
- **Tài liệu liên quan:** DOC-058, DOC-059.
- **Quyết định bị thay thế:** Không có.

## Quyết định bổ sung — DEC-028 — 2026-12-22

| Mã quyết định | Nội dung | Trạng thái | Ranh giới / điều kiện |
|---|---|---|---|
| DEC-028 | Chấp thuận hướng CCD bóng chịu gia tốc không đổi va chạm capsule cầu thủ tịnh tiến tuyến tính, phân miền closest-point và cô lập nghiệm đa thức bậc bốn | ĐÃ DUYỆT — HƯỚNG KỸ THUẬT | Cho phép triển khai và kiểm thử query/World-Step; không chứng nhận sai số số học, không phê duyệt resting-contact solver, hiệu chuẩn vật lý, gameplay realism hoặc production binding. Căn cứ DOC-092. Người duyệt: Project owner; ngày 2026-12-22. |

### Bản ghi chi tiết DEC-028
- **Bối cảnh:** World-Step V1 có accelerated sphere-plane TOI nhưng chưa phát hiện va chạm cầu thủ khi bóng đi theo quỹ đạo cong do gia tốc.
- **Nội dung quyết định:** Chọn hướng relative-motion reduction, chia start-cap/cylinder/end-cap theo closest-point parameter, lập đa thức bậc bốn theo từng miền và tìm nghiệm tiếp xúc sớm nhất.
- **Trạng thái:** ĐÃ DUYỆT — HƯỚNG KỸ THUẬT; nghiệm thu kỹ thuật và độ bền số học vẫn là các cổng riêng.
- **Người/nguồn phê duyệt:** Project owner, xác nhận “Duyệt. Tiếp tục.” trong hội thoại dự án ngày 2026-12-22.
- **Phạm vi ảnh hưởng:** Collision query và World-Step C++; không thay đổi mô hình cầu thủ, thuộc tính Player DNA, OVR/G10, schema dữ liệu hoặc gameplay binding.
- **Tài liệu liên quan:** DOC-092.
- **Quyết định bị thay thế:** Không có.

## Quyết định bổ sung — DEC-029 — 2026-12-22

| Mã quyết định | Nội dung | Trạng thái | Ranh giới / điều kiện |
|---|---|---|---|
| DEC-029 | Chấp thuận DOC-093: interval arithmetic outward-rounded, conservative root isolation, kết quả fail-closed và xử lý uncertainty/TOI interval overlap | ĐÃ DUYỆT — HƯỚNG KỸ THUẬT | Cho phép triển khai theo DOC-093; chưa nghiệm thu formal numerical certification, chưa thay thế API CCD/World-Step cho đến khi geometry enclosure và end-to-end integration được kiểm thử. Người duyệt: Project owner; ngày 2026-12-22. |

### Bản ghi chi tiết DEC-029
- **Bối cảnh:** DOC-092 đang dùng floating-point root isolation và epsilon heuristic; API không thể biểu diễn uncertainty hoặc bounded TOI.
- **Nội dung quyết định:** Chọn interval arithmetic với outward bounds, root isolation bảo thủ, trạng thái Hit/NoHit/Uncertain/InvalidInput và fail-closed khi thứ tự TOI không thể chứng minh.
- **Trạng thái:** ĐÃ DUYỆT — HƯỚNG KỸ THUẬT; từng giai đoạn implementation/verification vẫn phải qua CI và cập nhật hồ sơ.
- **Người/nguồn phê duyệt:** Project owner, xác nhận “Duyệt. Tiếp tục.” trong hội thoại dự án ngày 2026-12-22.
- **Phạm vi ảnh hưởng:** numerical layer cho accelerated CCD; không thay đổi OVR/G10, Player DNA, workbook AUD-002, schema dữ liệu, card economy hoặc gameplay binding.
- **Tài liệu liên quan:** DOC-093, DOC-092.
- **Quyết định bị thay thế:** Không có.

## Quyết định bổ sung — DEC-030 — 2026-12-22

| Mã quyết định | Nội dung | Trạng thái | Ranh giới / điều kiện |
|---|---|---|---|
| DEC-030 | Chấp thuận DOC-094: tách impact restitution khỏi persistent support; deterministic PGS với accumulated normal multipliers, residual/iteration cap; chỉ gom contact khi TOI brackets thỏa intersection/hull-width; giai đoạn đầu chỉ normal support, không warm-start qua World-Step | ĐÃ DUYỆT — HƯỚNG KỸ THUẬT | Cho phép triển khai theo DOC-094. Không đồng nghĩa nghiệm thu solver hoặc production physics. Mọi trạng thái không hội tụ/không chắc chắn phải fail-closed; static-support helper phase 1 chỉ dùng cho fixed/constant-velocity support normals đã giới hạn trong DOC-094. Người duyệt: Project owner; ngày 2026-12-22. |

### Bản ghi chi tiết DEC-030
- **Bối cảnh:** DOC-093 fail-closed khi World-Step gặp post-impact/resting contact chưa có support solver; repeated accelerated rebounds chưa hoàn thiện.
- **Nội dung quyết định:** Chấp thuận tách impact và resting support; PGS deterministic trên accumulated normal multipliers; manifold clustering dựa trên TOI interval; fail-closed khi không hội tụ; normal support trước, static friction/rolling/spin sau; không warm-start qua World-Step ở phiên bản đầu.
- **Trạng thái:** ĐÃ DUYỆT — HƯỚNG KỸ THUẬT; implementation và verification theo từng phase.
- **Người/nguồn phê duyệt:** Project owner, xác nhận “Duyệt. Tiếp tục.” ngày 2026-12-22.
- **Phạm vi ảnh hưởng:** C++ Simulation Core / World-Step; không thay đổi Player DNA, AUD-002, OVR/G10, PSCIS, economy hoặc engine decision.
- **Tài liệu liên quan:** DOC-094, DOC-093, DOC-088.
- **Quyết định bị thay thế:** Không có.
