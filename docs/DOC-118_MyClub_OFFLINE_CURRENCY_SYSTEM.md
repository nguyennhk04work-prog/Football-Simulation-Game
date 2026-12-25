<!-- DOC-118 | Thiết kế hệ thống tiền tệ MyClub Offline | Phiên bản 0.2.0 | ĐỀ XUẤT THIẾT KẾ — CHỜ DUYỆT | 2026-12-25 -->

# DOC-118 — Thiết kế hệ thống tiền tệ MyClub Offline

- **Mã tài liệu:** DOC-118
- **Phiên bản:** 0.2.0
- **Trạng thái:** ĐỀ XUẤT THIẾT KẾ — CHỜ PROJECT OWNER DUYỆT; CHƯA CÓ THÔNG SỐ CÂN BẰNG
- **Phạm vi:** MyClub Offline — trải nghiệm xây dựng/sưu tập đội hình theo mô hình Ultimate Team, toàn bộ đối thủ do AI điều khiển.
- **Căn cứ:** DOC-013 / DEC-017, DEC-022, DEC-023; DOC-117 / DEC-029 (đang được ghi nhận trong PR #96 Draft); Season Card System đã chốt SS theo từng năm từ 2006 đến hiện tại, TOTY và TOTS tách riêng theo từng năm.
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


## 13. Đồng bộ với toàn bộ hệ thống chế độ chơi (bổ sung v0.2.0)

DOC-118 mô tả nền tảng tiền tệ lấy MyClub Offline làm trường hợp ưu tiên đầu tiên; không được hiểu đây là một nền kinh tế biệt lập chỉ tồn tại trong MyClub. Các mode theo DEC-029 phải kết nối với cùng một khung Reward/Economy thông qua adapter theo mode, nhưng quyền sở hữu tiến trình và tài nguyên phải được xác định rõ.

### 13.1 Danh mục mode bắt buộc phải được xét

Thứ tự sản phẩm giữ nguyên DEC-029:
1. MyClub Offline.
2. Exhibition.
3. Tournament.
4. Player / Manager Career (bao gồm cả hai hướng Player Career và Manager Career).
5. Online với bạn bè.
6. Training / Practice.

Không mode nào được tự ý thêm vào danh mục hoặc đổi thứ tự.

### 13.2 Nguyên tắc dùng chung và ranh giới dữ liệu

- Một Reward Framework dùng chung chịu trách nhiệm chuẩn hóa kết quả hoạt động, điều kiện hợp lệ, entitlement, chống nhận trùng và ghi ledger.
- Mỗi mode cung cấp Mode Adapter để báo cáo kết quả theo hợp đồng thống nhất; adapter không tự tạo tiền hoặc tự cấp vật phẩm ngoài Reward Framework.
- Match Runtime có thể phát kết quả trận chung, nhưng quyền nhận thưởng do mode policy quyết định. Cùng một trận không được tự động cấp nhiều bộ thưởng chỉ vì được gọi từ nhiều lớp hệ thống.
- MyClub Wallet là ví tiến trình của MyClub Offline. Không mặc định Exhibition, Tournament, Career, Training hoặc Online with Friends được cộng GP vào ví MyClub.
- Mọi phần thưởng liên mode (nếu được thiết kế và duyệt) phải có loại entitlement, điều kiện nhận, đích nhận, giới hạn và quy tắc save/load được chỉ rõ.
- Career có tiến trình và dữ liệu kinh tế riêng của sự nghiệp (ví dụ ngân sách CLB/lương/thu nhập cầu thủ) nếu thiết kế mode yêu cầu; không đồng nhất chúng với Match GP, Event Tokens hoặc Scout Fragments.
- Training / Practice mặc định phục vụ luyện tập; không tự cấp tài nguyên kinh tế lặp vô hạn. Bất kỳ phần thưởng nào cũng phải có policy và giới hạn được duyệt.
- Online with Friends không được trở thành điều kiện để kiếm, tiêu hoặc đồng bộ tài nguyên cốt lõi của MyClub Offline. Phần online chỉ được trao quyền thưởng riêng khi có thiết kế và quyết định tương thích với DEC-015.
- Exhibition không mặc định là nguồn farm GP. Nếu sau này muốn có tiến trình/phần thưởng, phải có chính sách eligibility riêng.
- Tournament có thể có reward adapter riêng theo giải và vòng tiến trình, nhưng phần thưởng phải được cấp một lần theo entitlement của giải; không cấp lại bằng cách tải lại kết quả hoặc khôi phục save.
- Sự kiện và nhiệm vụ là lớp meta-progression có thể xuất hiện trong mode phù hợp; không được coi Event là mode thứ bảy.

### 13.3 Bản đồ tích hợp ban đầu — đề xuất, chưa duyệt chi tiết

| Mode | Nguồn kết quả cho Reward Framework | Ví/tiến trình đích | Ranh giới cần giữ |
|---|---|---|---|
| MyClub Offline | Trận AI, mục tiêu MyClub, event/competition offline | MyClub Wallet, collection, MyClub progression | Hoạt động hoàn toàn offline; là ưu tiên đầu tiên |
| Exhibition | Kết quả trận giao hữu | Mặc định không cấp MyClub currency | Không biến thành đường farm |
| Tournament | Kết quả trận và trạng thái hoàn tất giải | Tournament progression; phần thưởng liên mode chỉ khi duyệt | Giải thưởng theo entitlement, không nhận trùng |
| Player Career | Kết quả trận và mốc sự nghiệp cầu thủ | Player Career save/progression | Tách thu nhập/tiến trình sự nghiệp khỏi MyClub Wallet |
| Manager Career | Kết quả trận, mùa giải, quản trị CLB | Manager Career save/economy | Tách tài chính CLB khỏi ví MyClub |
| Online với bạn bè | Kết quả trận online được xác thực theo thiết kế online | Online profile/progression riêng nếu được duyệt | Không phụ thuộc để vận hành MyClub Offline |
| Training / Practice | Kết quả bài tập và đánh giá kỹ năng | Training progression | Không tạo nguồn farm tài nguyên vô hạn |

Bản đồ trên là hướng phân lớp để tránh xung đột; nó chưa phê duyệt bất kỳ phần thưởng, loại tiền, số lượng, giá trị hay quyền chuyển tài nguyên nào.

### 13.4 Hợp đồng tích hợp tối thiểu

Mỗi Mode Adapter khi được thiết kế phải cung cấp tối thiểu:
- Mode ID và profile/save slot sở hữu kết quả.
- Activity/Match/Competition ID ổn định.
- Kết quả và trạng thái hoàn tất.
- Điều kiện hợp lệ, quit/abandon/forfeit và các trường hợp bị loại.
- Các mốc đã đạt cùng timestamp/sequence nội bộ.
- Entitlement key duy nhất để chống cấp trùng.
- Reward policy/catalog version được dùng để đánh giá.
- Đích nhận thưởng (mode-local hoặc shared entitlement) và khả năng offline.
- Trạng thái ghi save/khôi phục và cách xử lý khi giao dịch bị gián đoạn.

### 13.5 Điều kiện trước khi chốt kinh tế liên mode

Không được chốt số lượng thưởng, tỷ lệ, giá, giới hạn, chuyển đổi hoặc quyền dùng chung ví cho tới khi:
1. DOC-119 định nghĩa Reward Framework dùng chung và adapter theo mode.
2. DOC-120 định nghĩa Objectives & Missions cùng phạm vi áp dụng từng mode.
3. Từng mode có gameplay loop và save ownership đủ rõ.
4. Có mô phỏng exploit/farming và kiểm thử nhận thưởng trùng.
5. Project Owner phê duyệt riêng các quyết định ảnh hưởng cân bằng hoặc quyền sở hữu tài nguyên.

### 13.6 Lịch sử phiên bản

- **0.2.0 — 2026-12-25:** Bổ sung nguyên tắc đồng bộ tiền tệ/phần thưởng với toàn bộ sáu mode theo DEC-029; tách ví MyClub khỏi kinh tế Career và các mode khác; quy định adapter và chống farm. Không thay đổi quyết định kinh tế đã duyệt và không chốt thông số cân bằng.


## 14. Đồng bộ với Season Card System (bổ sung v0.3.0)

### 14.1 Nguyên tắc nền tảng

Currency, Rewards, Objectives/Missions và Season Card System phải dùng chung định danh dữ liệu mùa thẻ và cùng tham chiếu một nguồn dữ liệu cầu thủ/thẻ có kiểm soát. Không được xây nhiệm vụ/phần thưởng bằng cách tự tạo một biến thể thẻ không tồn tại trong Season Card catalog.

Các quyết định Season Card đã chốt phải được bảo toàn:
- SS có phạm vi từng năm từ 2006 đến hiện tại.
- TOTY và TOTS là hai nhóm riêng biệt, phân tách theo từng năm.
- Không gộp TOTY/TOTS thành một loại chung; không tự thay đổi phạm vi năm.
- Việc một cầu thủ có thẻ thuộc mùa/nhóm nào phải dựa trên record đã được xác minh trong dữ liệu Season Card, không suy luận từ OVR hoặc danh tiếng cầu thủ.

### 14.2 Hợp đồng định danh Season Card

Mọi nhiệm vụ, phần thưởng, cửa hàng, Scout catalog hoặc entitlement có liên quan đến thẻ mùa phải tham chiếu định danh ổn định tối thiểu:
- Player ID.
- Season Card ID / Card Variant ID.
- Card family/type (SS, TOTY, TOTS hoặc nhóm khác đã được phê duyệt).
- Season year.
- Data provenance / verification status.
- Catalog/schema version.

Các trường trên là yêu cầu hợp đồng dữ liệu; tên field triển khai cuối cùng do Architecture/Data sessions chuẩn hóa. Không dùng tên cầu thủ hiển thị làm khóa định danh duy nhất.

Reward grant phải tham chiếu đúng Card ID và catalog version. Nếu record chưa xác minh, thiếu dữ liệu hoặc không còn tương thích, hệ thống phải từ chối cấp thẻ và trả lỗi có thể truy vết; không tự tạo bản thay thế.

### 14.3 Liên kết Objectives & Missions với mùa thẻ

Các nhóm mục tiêu có thể được thiết kế (đều là đề xuất, chưa duyệt nội dung cụ thể):
- Collection objectives: thu thập các thẻ thuộc một năm hoặc một card family.
- Squad objectives: xây dựng đội hình có điều kiện về mùa thẻ, nhưng phải kiểm tra đúng Card ID.
- Match objectives: sử dụng cầu thủ/thẻ đủ điều kiện trong trận thuộc mode được chỉ định.
- Milestone objectives: hoàn tất mốc sưu tập hoặc tiến trình theo mùa.
- Event objectives: hoàn thành thử thách theo chủ đề Season Card đang được bật trong nội dung game.
- Career objectives: chỉ liên kết thẻ mùa nếu Career mode có thiết kế tương ứng; không tự đưa MyClub card inventory vào Career.

Mỗi objective phải khai báo:
- Mode scope và save/profile scope.
- Season year, card family và tập Card ID được phép (nếu có).
- Điều kiện tính tiến trình: sở hữu, đưa vào đội hình, ra sân hay hoàn thành trận.
- Có tính cầu thủ dự bị/đội hình phụ hay không.
- Quy tắc khi thẻ bị quy đổi, chuyển khỏi đội hình hoặc không còn sở hữu.
- Thời điểm khóa tiến trình và entitlement duy nhất cho phần thưởng.

Không được mặc định “sở hữu thẻ” tương đương “đã sử dụng thẻ trong trận”. Các điều kiện này phải là loại objective tách biệt.

### 14.4 Liên kết Rewards với Season Card

Reward catalog có thể tham chiếu:
- Season Card cụ thể đã được xác minh.
- Vật phẩm hỗ trợ sưu tập.
- Currency đã được cấp quyền cho mode/save tương ứng.
- Cosmetic hoặc nội dung tiến trình không ảnh hưởng chỉ số thẻ.

Mỗi reward definition cần có reward ID, mode eligibility, season/card references, quantity (nếu áp dụng), entitlement key, catalog version và quy tắc xử lý khi người chơi đã sở hữu phần thưởng đó.

Với phần thưởng là Season Card:
- Cấp đúng Card ID, không chỉ cấp tên cầu thủ.
- Kiểm tra duplicate theo quy tắc Card ID đã định nghĩa.
- Nếu trùng, xử lý theo duplicate policy đã được phê duyệt; không tự động đổi thành Scout Fragments nếu chưa có quyết định về tỷ lệ và quyền quy đổi.
- Không tự chọn một mùa khác khi Card ID mục tiêu không hợp lệ.
- Phần thưởng đã claim phải idempotent qua load, restore và xử lý lại event.

### 14.5 Mùa thẻ, sự kiện và vòng đời nội dung offline

- Event có thể giới thiệu mục tiêu/phần thưởng xoay quanh một Season Card year hoặc family, nhưng không tạo ra card record mới ngoài catalog.
- Các nội dung mùa có thể được đóng gói sẵn trong bản game hoặc content update; MyClub Offline phải tiếp tục hoạt động khi không có server.
- Nếu event có thời hạn, cần định nghĩa rõ thời gian dựa trên clock nào, hành vi khi người chơi offline qua thời hạn, và quyền claim đã đạt trước khi kết thúc.
- Không xóa thẻ đã sở hữu chỉ vì event/mùa nội dung kết thúc.
- Không tự đặt tỷ lệ xuất hiện, giá, số lượng thẻ phát hành, hoặc thời điểm phát hành Season Card.

### 14.6 Bản đồ liên kết giữa bốn hệ thống

| Hệ thống | Vai trò | Hợp đồng với Season Card |
|---|---|---|
| Currency / Economy | Quản lý tài nguyên và giao dịch | Chỉ chi tiêu cho nội dung Season Card khi payment policy được duyệt; ghi transaction và catalog version |
| Rewards | Cấp entitlement/thẻ/vật phẩm | Cấp đúng Card ID và chống claim trùng |
| Objectives / Missions | Đo tiến trình và điều kiện | Tham chiếu year, card family, Card ID và điều kiện sở hữu/sử dụng rõ ràng |
| Season Card System | Nguồn dữ liệu chuẩn của thẻ mùa | Cung cấp định danh, metadata, trạng thái xác minh và phiên bản catalog |

### 14.7 Ranh giới phê duyệt

Các nội dung sau vẫn CHƯA được chốt bởi phần bổ sung này:
- Giá/loại tiền để mở Box Draw hoặc nhận Season Card.
- Tỷ lệ xuất hiện, xác suất, pity parameters và cấu hình pool.
- Số lượng GP/Event Tokens/Scout Fragments thưởng từ nhiệm vụ.
- Công thức quy đổi duplicate card sang Scout Fragments.
- Danh sách objective, điều kiện chi tiết, giới hạn lặp và lịch mùa.
- Quyền chuyển Season Card hoặc tài nguyên giữa các mode/save.
- Bất kỳ OVR, attribute, gameplay modifier hoặc bonus nào của thẻ.

Các thông số này cần tài liệu thiết kế và phê duyệt riêng; DOC-118 không được dùng làm căn cứ tự ý chốt chúng.

### 14.8 Lịch sử phiên bản

- **0.3.0 — 2026-12-25:** Bổ sung hợp đồng đồng bộ Currency, Rewards, Objectives/Missions với Season Card System; giữ nguyên SS theo từng năm từ 2006 đến hiện tại và tách TOTY/TOTS theo từng năm; yêu cầu tham chiếu Card ID đã xác minh. Không chốt giá, tỷ lệ, phần thưởng hoặc chỉ số thẻ.
