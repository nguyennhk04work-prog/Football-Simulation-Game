<!-- DOC-118 | Thiết kế hệ thống tiền tệ MyClub Offline | Phiên bản 0.1.0 | ĐỀ XUẤT THIẾT KẾ — CHỜ DUYỆT | 2026-12-25 -->

# DOC-118 — Thiết kế hệ thống tiền tệ MyClub Offline

- **Mã tài liệu:** DOC-118
- **Phiên bản:** 0.1.0
- **Trạng thái:** ĐỀ XUẤT THIẾT KẾ — CHỜ PROJECT OWNER DUYỆT; CHƯA CÓ THÔNG SỐ CÂN BẰNG
- **Phạm vi:** MyClub Offline — trải nghiệm xây dựng/sưu tập đội hình theo mô hình Ultimate Team, toàn bộ đối thủ do AI điều khiển.
- **Căn cứ:** DOC-013 / DEC-017, DEC-022, DEC-023; DOC-117 / DEC-029 (đang được ghi nhận trong PR #96 Draft).
- **Nguyên tắc:** Không thay thế hoặc tự sửa bất kỳ quyết định đã duyệt nào. Mọi nội dung ngoài DEC hiện hành trong tài liệu này là đề xuất, không phải quyết định.

## 1. Mục tiêu thiết kế

Hệ thống tiền tệ phải:
1. Cho phép người chơi kiếm tài nguyên bằng cách chơi game, hoàn thành nhiệm vụ và tham gia sự kiện offline.
2. Tạo lựa chọn chi tiêu có ý nghĩa mà không bán sức mạnh bằng tiền thật.
3. Hỗ trợ bộ sưu tập cầu thủ, xây dựng đội hình và tiến trình dài hạn.
4. Hoạt động đầy đủ khi không có kết nối mạng hoặc máy chủ.
5. Có thể kiểm tra, khôi phục và chống ghi nhận trùng giao dịch/phần thưởng trong phạm vi save offline.
6. Tránh lạm phát tài nguyên, farm lặp và tình trạng người chơi bị buộc phải cày một hoạt động duy nhất.

Không đặt mục tiêu sao chép nguyên trạng cửa hàng, giá cả, tỷ lệ hoặc live-service của EA.

## 2. Ranh giới đã duyệt và đề xuất

### 2.1 Những gì đã được duyệt

| Mã | Nội dung đã duyệt | Căn cứ |
|---|---|---|
| DEC-017 | Kinh tế cày chay; mô hình dự kiến không có nạp tiền; không bán sức mạnh | DOC-013 |
| DEC-022 | Box Draw hữu hạn, rút không hoàn lại; Pity tùy chọn; cần minh bạch pool/lịch sử | DOC-013 |
| DEC-023 | Có ba tài nguyên: Match GP, Event Tokens, Scout Fragments | DOC-013 |
| DEC-001/002 | Lõi game và tiến trình phải hoạt động offline/local save | QLDA-002 |
| DEC-029 | MyClub Offline là mode ưu tiên số 1, xây dựng đội hình và đấu AI | DOC-117 / PR #96 Draft |

### 2.2 Các nội dung chưa được duyệt trong DOC-118

- Vai trò chi tiết và cách sử dụng của từng tài nguyên.
- Nguồn kiếm, nơi tiêu, giới hạn số dư và quy tắc chuyển đổi.
- Giá vật phẩm, phần thưởng cụ thể, tỷ lệ và tốc độ kiếm/tiêu.
- Việc tài nguyên nào được dùng cho Box Draw hoặc từng loại gói thẻ.
- Có hay không giới hạn theo ngày/tuần, cơ chế giảm thưởng khi farm.
- Cấu trúc cửa hàng, thị trường AI và các danh mục vật phẩm.
- Các quy tắc nhiệm vụ, sự kiện và phần thưởng chi tiết.

## 3. Phân loại ba tài nguyên

### 3.1 Match GP — tài nguyên phổ thông dùng lâu dài

**Vai trò đề xuất:** đơn vị tích lũy chính kiếm được từ hoạt động bóng đá thường xuyên.

Nguồn phát sinh đề xuất:
- Hoàn thành trận đấu MyClub với AI.
- Phần thưởng theo kết quả trận, nhưng không chỉ thưởng thắng.
- Mốc tiến trình dài hạn và một số nhiệm vụ thường xuyên.
- Các giải đấu/chế độ offline đủ điều kiện.

Nguyên tắc:
- Hoàn thành trận hợp lệ là điều kiện nền để nhận thưởng cơ bản.
- Thắng/thua/hòa có thể ảnh hưởng phần thưởng bổ sung, nhưng không được khiến người chơi thua liên tục mất hoàn toàn khả năng phát triển.
- Không thưởng vô hạn cho việc khởi động, thoát hoặc lặp lại trận bất thường.
- Không gắn GP trực tiếp với OVR hoặc sức mạnh cầu thủ theo cách tạo pay-to-win.

Các sink có thể xem xét:
- Mua vật phẩm tiêu hao/hỗ trợ không trực tiếp tạo lợi thế thi đấu mất cân bằng.
- Mua gói nội dung hoặc lượt mở nội dung nếu mô hình Box Draw được duyệt xác định GP là phương tiện thanh toán.
- Phí dịch vụ trong hệ thống thị trường AI nếu sau này được duyệt.
- Các chi phí quản lý đội hình chỉ khi có thiết kế riêng; không tự đặt phí cho thay đổi đội hình cơ bản.

**Chưa chốt:** GP có phải tiền thanh toán Box Draw hay không; giá, giới hạn số dư, mức thưởng và danh mục sink.

### 3.2 Event Tokens — tài nguyên theo sự kiện

**Vai trò đề xuất:** tài nguyên kiếm được từ nội dung sự kiện, tạo mục tiêu chơi theo chủ đề và giai đoạn.

Nguồn phát sinh đề xuất:
- Hoàn thành mục tiêu sự kiện.
- Mốc tiến trình sự kiện.
- Thử thách đặc biệt được mở trong sự kiện.

Sink có thể xem xét:
- Cửa hàng phần thưởng sự kiện.
- Đổi vật phẩm/chủ đề/thẻ nằm trong phạm vi sự kiện.
- Nội dung Box Draw riêng của sự kiện, chỉ khi quy tắc box và phương tiện thanh toán được phê duyệt.

Nguyên tắc đề xuất:
- Mỗi loại Event Token phải có event ID hoặc nhóm sự kiện xác định; không để người chơi nhầm token giữa các sự kiện.
- Hiển thị rõ nguồn nhận, nơi dùng, thời gian hiệu lực và quy tắc khi sự kiện kết thúc.
- Ưu tiên không tự động xóa số dư token trong một save offline chỉ vì lịch hệ thống thay đổi. Nếu có hạn sử dụng, phải thông báo trước, có ngày kết thúc xác định và xử lý được khi máy chơi offline trong thời gian dài.
- Không bắt buộc kết nối máy chủ để nhận hoặc sử dụng token của sự kiện đã có trong dữ liệu game.

**Chưa chốt:** token dùng chung hay tách theo từng sự kiện; có hết hạn không; có được chuyển đổi khi sự kiện kết thúc không; vật phẩm và giá đổi.

### 3.3 Scout Fragments — vật liệu quy đổi bộ sưu tập

**Vai trò đề xuất:** tài nguyên phụ hình thành từ xử lý thẻ cầu thủ trùng, giúp bản sao dư thừa vẫn có giá trị.

Nguồn phát sinh đã xác định ở mức nguyên tắc:
- Quy đổi thẻ trùng.

Nguyên tắc bảo vệ bộ sưu tập đề xuất:
- Không tự động tiêu hủy thẻ trùng.
- Người chơi phải nhìn thấy số lượng thẻ sẽ quy đổi và lượng Fragment nhận được trước khi xác nhận.
- Có lịch sử giao dịch và có thể truy nguyên thẻ nguồn.
- Không được quy đổi thẻ duy nhất đang được đội hình/đội hình dự bị/đội hình chiến thuật tham chiếu nếu thao tác đó làm hỏng dữ liệu đội hình.
- Phải có xác nhận bổ sung nếu hành động không thể đảo ngược.
- Không dùng Scout Fragments làm tiền tệ chung cho mọi hoạt động.

Sink có thể xem xét:
- Đổi cầu thủ hoặc nội dung trong một danh mục Scout riêng.
- Đổi vật phẩm sưu tập không trực tiếp tăng sức mạnh.
- Các lựa chọn quy đổi giới hạn theo mùa, nếu được phê duyệt.

**Chưa chốt:** công thức quy đổi theo loại/độ hiếm/phiên bản thẻ; danh mục Scout; giá; có giới hạn theo mùa hay không.

## 4. Quy tắc chung về phát sinh và tiêu hao

Đề xuất áp dụng nguyên tắc **mọi giao dịch phải có lý do, nguồn và dấu vết**:

- Mỗi lần cộng/trừ tài nguyên phải là một giao dịch có ID duy nhất.
- Giao dịch phải ghi rõ loại tài nguyên, số lượng, nguồn/sink, thời điểm trong save, mode/event liên quan và phiên bản quy tắc.
- Không cho phép số dư âm.
- Không dùng số thực dấu phẩy động cho số dư; dùng số nguyên với đơn vị nhỏ nhất đã định nghĩa.
- Một phần thưởng đã nhận không được ghi nhận lần hai khi người chơi tải lại save hoặc khôi phục backup.
- Các giao dịch nhiều bước phải có tính nguyên tử: hoặc hoàn tất toàn bộ, hoặc không thay đổi số dư.
- Giao dịch thất bại phải có mã lý do để QA kiểm tra.
- Không tự động chuyển đổi giữa GP, Event Tokens và Scout Fragments nếu chưa có tỷ lệ chuyển đổi được duyệt.

## 5. Luồng giao dịch chuẩn

### 5.1 Nhận tài nguyên

1. Mode/nhiệm vụ/sự kiện phát sinh kết quả đủ điều kiện.
2. Reward Evaluator kiểm tra điều kiện, lịch sử nhận và giới hạn.
3. Reward Ledger tạo transaction ID duy nhất.
4. Wallet cập nhật số dư trong cùng một giao dịch lưu.
5. UI hiển thị phần thưởng và nguồn nhận.
6. SaveProfile ghi nhận trạng thái mới.

### 5.2 Chi tiêu tài nguyên

1. Người chơi chọn vật phẩm/dịch vụ.
2. UI hiển thị chi phí và số dư sau giao dịch dự kiến.
3. Economy Service xác thực giá/điều kiện từ dữ liệu nội bộ có phiên bản.
4. Kiểm tra số dư và trạng thái vật phẩm.
5. Trừ tài nguyên và cấp vật phẩm trong cùng giao dịch nguyên tử.
6. Ghi lịch sử giao dịch và lưu SaveProfile.

Không được trừ tiền trước rồi mới gọi một thao tác cấp vật phẩm có thể thất bại mà không có cơ chế rollback an toàn.

## 6. Kiến trúc logic đề xuất

| Thành phần | Trách nhiệm |
|---|---|
| Wallet | Đọc số dư từng loại tài nguyên trong SaveProfile |
| Economy Catalog | Định nghĩa loại tài nguyên, item, giá và phiên bản catalog |
| Reward Evaluator | Xác minh điều kiện nhận thưởng |
| Reward Ledger | Ghi giao dịch cộng/trừ và chống ghi nhận trùng |
| Spend Validator | Kiểm tra giá, điều kiện, số dư và giới hạn |
| Duplicate Conversion | Xử lý quy đổi thẻ trùng sang Scout Fragments |
| Event Economy Adapter | Liên kết token với event ID và trạng thái sự kiện |
| SaveProfile Persistence | Lưu wallet, ledger checkpoint và trạng thái phần thưởng |

Đây là phân lớp logic đề xuất, chưa phải tên class/module C++ bắt buộc.

## 7. Lưu trữ và an toàn offline

- Wallet thuộc SaveProfile; mỗi slot có số dư và lịch sử tiến trình riêng.
- Không phụ thuộc server để cộng/trừ tài nguyên trong MyClub Offline.
- Dùng transaction ID và entitlement ID để chống cấp thưởng trùng khi tải lại hoặc xử lý lại cùng một kết quả.
- Backup/restore phải giữ được tính nhất quán giữa Wallet, Reward Ledger, Card Inventory và trạng thái nhiệm vụ.
- Mỗi giao dịch cần schema/version để hỗ trợ migration.
- Khi restore một backup cũ, game không được giả vờ có thể chứng minh tuyệt đối tính toàn vẹn trước chỉnh sửa bên ngoài nếu không có trust anchor/server. Mục tiêu V1 là nhất quán nội bộ, phát hiện lỗi cấu trúc và ngăn duplicate do luồng save/load hợp lệ.
- Không yêu cầu online hoặc tài khoản máy chủ để chơi MyClub Offline.

## 8. Quy tắc cân bằng — nguyên tắc trước khi có con số

Các tiêu chí cần đo trong mô phỏng:
- Thời gian trung bình để đạt mục tiêu GP đầu tiên.
- Số trận cần thiết để tiếp cận một mục tiêu chi tiêu phổ thông.
- Tỷ lệ GP phát sinh so với GP bị tiêu trong các kiểu người chơi khác nhau.
- Tốc độ tích lũy Event Tokens trong một sự kiện.
- Tỷ lệ thẻ trùng và tốc độ hình thành Scout Fragments.
- Giá trị kỳ vọng của phần thưởng so với thời gian chơi.
- Khả năng hoàn thành nội dung khi chỉ chơi offline và thời lượng chơi thấp.
- Chênh lệch tiến trình giữa người chơi thắng nhiều và người chơi có tỷ lệ thắng thấp hơn.
- Khả năng hoàn thành mục tiêu mà không phải lặp một trận duy nhất.

Không chọn giá, tỷ lệ, giới hạn hoặc thời lượng mục tiêu trước khi có mô hình phần thưởng và dữ liệu mô phỏng.

## 9. Các trường hợp kiểm thử bắt buộc

- Nhận cùng một phần thưởng hai lần do xử lý lại kết quả trận.
- Thoát game giữa bước trừ tiền và cấp vật phẩm.
- Khôi phục backup trước giao dịch.
- Hai thao tác chi tiêu liên tiếp cùng dùng một số dư.
- Số dư không đủ.
- Số dư sát giới hạn lưu trữ.
- Event kết thúc khi người chơi đang offline.
- Quy đổi thẻ trùng đang được đội hình tham chiếu.
- Giao dịch có catalog version cũ.
- Lỗi ghi save sau khi Reward Ledger đã tạo giao dịch.
- Load save có wallet/ledger không nhất quán.

## 10. Phụ thuộc và bước thiết kế tiếp theo

DOC-118 chỉ đặc tả nền tảng tiền tệ. Các tài liệu tiếp theo cần thiết kế riêng:
1. DOC-119 — Reward Framework: phần thưởng trận đấu, giải đấu, mốc tiến trình và quy tắc eligibility.
2. DOC-120 — Objectives & Missions: Daily, Weekly, Seasonal, Milestone và Event Objectives.
3. DOC-121 — Store, Scout & AI Market: danh mục, luồng mua/đổi và mô hình thị trường offline.
4. DOC-122 — Economy Balance Model: mô phỏng earn/sink, giá, giới hạn và pacing.

Các mã tài liệu trên là đề xuất quản lý tài liệu, chưa được tạo hoặc duyệt.

## 11. Tiêu chí hoàn tất thiết kế DOC-118

- Ba tài nguyên được phân biệt rõ và không bị dùng lẫn vai trò.
- Mỗi nguồn phát sinh và sink đều được truy vết.
- Có luồng nhận thưởng/chi tiêu nguyên tử.
- Có thiết kế Wallet và Reward Ledger gắn với SaveProfile.
- Có quy tắc idempotency, backup/restore và migration.
- Không còn giả định ngầm về giá, tỷ lệ, giới hạn hoặc Box Draw payment.
- Có test matrix và dữ liệu đầu vào cho mô phỏng cân bằng.

## 12. Lịch sử phiên bản

- **0.1.0 — 2026-12-25:** Bản thiết kế đầu tiên; giữ nguyên ba tài nguyên đã duyệt và chuyển các chi tiết chưa có quyết định thành đề xuất chờ Project Owner xem xét. Chưa có thông số kinh tế được chốt.
