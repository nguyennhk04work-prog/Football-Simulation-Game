<!-- DOC-119 | Shared Reward Framework | Phiên bản 0.1.0 | ĐỀ XUẤT THIẾT KẾ — CHỜ DUYỆT | 2026-12-25 -->

# DOC-119 — Shared Reward Framework
## Khung phần thưởng dùng chung cho toàn bộ chế độ chơi

- **Mã tài liệu:** DOC-119
- **Phiên bản:** 0.1.0
- **Trạng thái:** ĐỀ XUẤT THIẾT KẾ — CHỜ PROJECT OWNER DUYỆT
- **Phạm vi:** Reward framework dùng chung cho sáu mode theo DEC-029, Economy/Currency theo DOC-118 và Season Card System.
- **Tài liệu liên quan:** DOC-117 / DEC-029; DOC-118; DOC-013 / DEC-017, DEC-022, DEC-023; DEC-001/002; DEC-015.
- **Nguyên tắc quản trị:** Đây là đề xuất kiến trúc và quy tắc; không tự tạo quyết định về giá trị phần thưởng, tỷ lệ, currency, quyền chuyển tài nguyên hoặc thông số gameplay.

---

## 1. Mục tiêu

Xây dựng một khung thống nhất để mọi mode có thể:
1. Báo cáo kết quả hoạt động theo hợp đồng chung.
2. Xác định hoạt động có đủ điều kiện nhận thưởng hay không.
3. Tạo phần thưởng nhất quán, có thể giải thích và truy vết.
4. Ngăn nhận trùng khi xử lý lại trận, tải save, restore backup hoặc khởi động lại game.
5. Cấp tiền tệ, vật phẩm, Season Card và tiến trình theo đúng quyền sở hữu mode/profile.
6. Hoạt động offline đối với MyClub Offline, không phụ thuộc máy chủ.
7. Cho phép từng mode có chính sách thưởng riêng mà không nhân bản logic cốt lõi.

Khung này không biến mọi mode thành cùng một nền kinh tế. Dùng chung cơ chế đánh giá và cấp entitlement không đồng nghĩa dùng chung ví, inventory hoặc quyền nhận thưởng.

## 2. Phạm vi mode bắt buộc

Giữ nguyên thứ tự DEC-029:

| Ưu tiên | Mode | Nguyên tắc phần thưởng đề xuất |
|---:|---|---|
| 1 | MyClub Offline | Phần thưởng chính cho tiến trình sưu tập/đội hình; offline, đối thủ AI |
| 2 | Exhibition | Mặc định không phát thưởng kinh tế lặp; phục vụ trận giao hữu |
| 3 | Tournament | Có thể phát thưởng theo mốc/hoàn tất giải nếu policy được cấu hình |
| 4 | Player / Manager Career | Phần thưởng thuộc hồ sơ sự nghiệp; không mặc định đổ vào MyClub Wallet |
| 5 | Online với bạn bè | Chỉ phát thưởng nếu có policy chống khai thác và phạm vi được duyệt; không là phụ thuộc của offline |
| 6 | Training / Practice | Mặc định phục vụ luyện tập; không tạo nguồn farm tài nguyên vô hạn |

Player Career và Manager Career là hai hướng thuộc cùng hạng mục ưu tiên 4; policy phải phân biệt profile và tiến trình nếu dữ liệu sở hữu khác nhau.

Không thêm mode ngoài DEC-029. Không suy diễn Ranked PvP, public matchmaking, co-op hoặc live-service.

## 3. Các nguyên tắc thiết kế bất biến

### 3.1 Tách kết quả trận khỏi quyền nhận thưởng
Match Runtime chỉ cung cấp dữ liệu kết quả đã hoàn tất và các sự kiện liên quan. Match Runtime không tự cộng GP, cấp thẻ hoặc sửa ví.

### 3.2 Eligibility trước entitlement
Một hoạt động chỉ có thể tạo phần thưởng sau khi mode policy, điều kiện hoàn tất, tính hợp lệ và trạng thái nhận thưởng được kiểm tra.

### 3.3 Một kết quả — một lần xử lý cấp thưởng
Mỗi nguồn thưởng phải có định danh ổn định. Retry cùng một kết quả không được tạo entitlement mới.

### 3.4 Quyền sở hữu tường minh
Mọi reward phải khai báo đích nhận: MyClub profile/save, Career save, Tournament context hoặc phạm vi khác đã được duyệt. Không tự động chia sẻ giữa các ví/save.

### 3.5 Offline-first
MyClub Offline phải đánh giá và cấp thưởng từ dữ liệu nội bộ đã cài đặt, không yêu cầu server/account/network. Nội dung phụ thuộc thời gian hoặc dịch vụ ngoài không được làm hỏng vòng lặp offline.

### 3.6 Không có thông số kinh tế ngầm
DOC-119 không chốt số GP, Event Tokens, Scout Fragments, giá item, payout curve, giới hạn, xác suất Box Draw hoặc công thức đổi duplicate.

## 4. Phân loại phần thưởng

Reward Catalog đề xuất hỗ trợ các nhóm sau; việc một mode được phép dùng nhóm nào phải được khai báo trong policy:

| Nhóm | Ví dụ loại entitlement | Ràng buộc |
|---|---|---|
| Currency | Match GP, Event Tokens, Scout Fragments | Theo DOC-118; đúng wallet scope; không tự chuyển đổi |
| Season Card | Card ID đã xác minh | Phải khớp catalog/version và duplicate policy được duyệt |
| Item | Vật phẩm tiêu hao/hỗ trợ | Phải có item definition và quyền sở hữu rõ |
| Cosmetic | Nội dung hiển thị/trang trí | Không tự tạo gameplay advantage |
| Progression | XP, milestone flag, unlock flag | Scope theo mode/profile |
| Competition | Vé/lượt/qualification entitlement | Chỉ theo cấu hình giải và policy được duyệt |
| Recognition | Kết quả, thành tích, huy hiệu | Không mặc định có giá trị kinh tế |

Không phải mọi loại reward đều phải được triển khai ngay. Reward type chưa có catalog hoặc schema hợp lệ phải bị từ chối cấp, không tự tạo record thay thế.

## 5. Hợp đồng dữ liệu logic

Tên field dưới đây là yêu cầu logic; Architecture/Data sessions có thể chuẩn hóa tên triển khai.

### 5.1 Activity Result
Một kết quả hoạt động cần tối thiểu:
- activity/result ID ổn định.
- mode ID và mode policy version.
- save/profile scope.
- activity type (match, tournament stage, objective milestone, training session...).
- trạng thái: started, completed, abandoned, invalid hoặc tương đương.
- dữ liệu outcome cần thiết (ví dụ thắng/hòa/thua, thống kê hợp lệ, thứ hạng giải).
- completion evidence / event sequence reference.
- content/catalog version và simulation/rules version khi liên quan.

Không dùng timestamp đơn lẻ làm khóa duy nhất. Nếu runtime chưa cung cấp ID ổn định, adapter phải tạo correlation ID bền vững theo hợp đồng được chuẩn hóa.

### 5.2 Reward Definition
Mỗi reward definition cần:
- reward ID ổn định.
- reward type và payload reference.
- mode eligibility.
- activity/condition selector.
- quantity hoặc payload value nếu có.
- destination scope.
- repeat policy.
- claim policy (auto-grant hoặc claimable).
- catalog/schema version.
- effective content version và trạng thái enabled/disabled.
- Season Card reference fields nếu reward cấp thẻ.

### 5.3 Entitlement
Mỗi lần người chơi đủ điều kiện phải tạo một entitlement có:
- entitlement ID duy nhất.
- reward ID và reward catalog version.
- source activity/result ID hoặc objective/event source ID.
- mode ID và save/profile scope.
- trạng thái pending, granted, claimed, rejected hoặc expired (nếu loại reward có expiry đã được duyệt).
- idempotency key.
- thời điểm logic trong tiến trình save và audit metadata.
- lý do từ chối nếu không cấp được.

Entitlement là quyền được nhận reward; nó không đồng nghĩa reward đã được ghi vào wallet/inventory. Hai trạng thái phải được xử lý nhất quán.

## 6. Eligibility và outcome policy

### 6.1 Điều kiện chung
Policy có thể kiểm tra:
- Hoạt động thuộc mode được phép.
- Hoạt động đã hoàn tất hợp lệ.
- Kết quả đến từ runtime/adapter hợp lệ, không phải trạng thái giả lập UI.
- Profile/save đích còn hợp lệ.
- Điều kiện lặp lại và giới hạn đã được cấu hình.
- Nguồn thưởng chưa được xử lý.
- Reward definition còn hiệu lực và tương thích catalog.
- Không có xung đột với trạng thái entitlement đã tồn tại.

### 6.2 Kết quả thắng/hòa/thua
Đối với mode có thi đấu:
- Policy có thể phân biệt completion reward và outcome bonus.
- Không được giả định mọi phần thưởng chỉ dành cho người thắng.
- Nếu có thưởng theo kết quả, cấu hình phải công khai và kiểm thử được.
- Thua trận không được mặc định làm mất mọi tiến trình cơ bản nếu mục tiêu thiết kế là khuyến khích chơi tiếp.
- Không chốt công thức hoặc trọng số trong tài liệu này.

### 6.3 Hoạt động không hợp lệ
Ví dụ cần policy xử lý:
- Trận bị hủy/thoát giữa chừng.
- Kết quả không có completion marker.
- Trận bị khởi tạo lặp bất thường.
- Kết quả không khớp mode/save context.
- Runtime hoặc catalog version không tương thích.
- Kết quả đã được ghi nhận trước đó.

Mặc định đề xuất: không cấp reward kinh tế khi hoạt động không chứng minh được hoàn tất hợp lệ; ghi reason code để QA và UI giải thích.

## 7. Chính sách theo từng mode

### 7.1 MyClub Offline
- Là mode ưu tiên 1 và là trường hợp offline-first chuẩn.
- Có thể nhận Match GP, Event Tokens, Scout Fragments hoặc Season Card chỉ theo reward definition đã được duyệt.
- Wallet và Card Inventory thuộc MyClub save/profile scope.
- AI match phải có kết quả hoàn tất hợp lệ trước khi đánh giá thưởng.
- Cùng một match result không được cấp thưởng lần hai khi người chơi tải lại save hoặc retry pipeline.
- Các sự kiện offline phải dùng content catalog được cài sẵn; không yêu cầu server.
- Thưởng từ collection/objective/event phải dùng entitlement ID ổn định.

### 7.2 Exhibition
- Mặc định không cấp Match GP hoặc tài nguyên MyClub chỉ vì hoàn tất một trận Exhibition.
- Có thể lưu kết quả/thống kê cục bộ phục vụ trải nghiệm giao hữu.
- Nếu tương lai muốn cấp thưởng, cần policy riêng, chống farm và quyết định phê duyệt rõ ràng.
- Không tái sử dụng MyClub reward policy ngầm.

### 7.3 Tournament
- Có thể định nghĩa reward cho hoàn tất vòng, đạt mốc hoặc kết thúc giải.
- Mỗi giải/season/tournament instance cần ID ổn định.
- Một mốc chỉ được cấp một lần theo entitlement key, kể cả khi bracket hoặc kết quả được tải lại.
- Không vừa cấp reward ở cấp match vừa cấp reward giải cho cùng một điều kiện nếu policy không chủ đích cho phép.
- Thể thức và payout cụ thể nằm ngoài phạm vi DOC-119.

### 7.4 Player Career và Manager Career
- Phần thưởng thuộc career save/profile tương ứng.
- Thu nhập, lương, ngân sách CLB, phí chuyển nhượng hoặc tài chính sự nghiệp là dữ liệu Career Economy; không đồng nhất với ba tài nguyên MyClub.
- Có thể dùng Reward Framework để ghi nhận milestone, unlock hoặc recognition.
- Không tự động chuyển Career reward thành Match GP hoặc Season Card của MyClub.
- Việc liên kết/chuyển giao giữa Career và MyClub cần quyết định riêng.

### 7.5 Online với bạn bè
- Không được làm MyClub Offline phụ thuộc server.
- Chỉ cấp reward nếu có xác thực kết quả, policy chống gian lận/farm và entitlement scope rõ ràng.
- Không mặc định trận Friend Match tạo tài nguyên MyClub.
- Khi offline hoặc dịch vụ không khả dụng, MyClub core vẫn phải hoạt động.

### 7.6 Training / Practice
- Mặc định không cấp currency lặp vô hạn.
- Có thể ghi nhận tiến trình bài tập, completion và recognition.
- Nếu có reward hữu hạn, phải định nghĩa attempt/lesson ID, repeat policy và entitlement key.
- Không biến việc restart bài tập thành nguồn farm.

## 8. Đồng bộ với Season Card System

### 8.1 Season Card là nguồn dữ liệu chuẩn
Reward Framework không tự tạo dữ liệu cầu thủ hoặc card. Nó chỉ tham chiếu Season Card Catalog đã được xác minh.

Mọi reward cấp Season Card phải chứa hoặc tham chiếu:
- Card ID ổn định.
- Player identity reference.
- Season year.
- Card family/type (SS, TOTY, TOTS hoặc nhóm khác đã được phê duyệt).
- Catalog/schema version.
- Data provenance và verification status.

### 8.2 Bảo toàn quyết định mùa thẻ
- SS có theo từng năm từ 2006 đến hiện tại.
- TOTY và TOTS tách riêng theo từng năm.
- Không gộp TOTY/TOTS giữa các năm.
- Không tự thêm card family hoặc biến thể thẻ.
- Không suy diễn OVR, attributes, gameplay modifiers hoặc bonus từ reward definition.

### 8.3 Fail-closed khi dữ liệu không hợp lệ
Nếu Card ID không tồn tại, chưa xác minh, thiếu identity, sai season year/family hoặc catalog version không tương thích:
- Không cấp thẻ.
- Không tự chọn card gần giống hoặc mùa khác.
- Không tự tạo card record.
- Ghi entitlement rejection với reason code có thể truy vết.
- Cho phép xử lý lại sau khi catalog được sửa, nhưng phải giữ idempotency và không nhân đôi phần thưởng.

### 8.4 Duplicate card
- Duplicate check phải dựa trên Card ID và policy inventory đã được duyệt.
- Không tự động đổi duplicate thành Scout Fragments trong DOC-119.
- Nếu duplicate policy chưa được cấu hình, entitlement cần chuyển sang trạng thái cần xử lý/không cấp, không tự áp dụng tỷ lệ quy đổi.
- Không xóa hoặc làm hỏng card đang được squad/lineup tham chiếu.

### 8.5 Objective và reward không được đánh đồng
Reward Framework chỉ cấp entitlement sau khi điều kiện được xác nhận. Objectives & Missions (DOC-120) chịu trách nhiệm định nghĩa tiến trình như sở hữu thẻ, đưa thẻ vào đội hình, ra sân hoặc hoàn thành trận. “Sở hữu” không đồng nghĩa “đã sử dụng”.

## 9. Repeatability, claim và anti-farm

Mỗi reward definition phải chọn một repeat policy:
- Once per profile/save.
- Once per activity instance.
- Once per tournament instance/stage.
- Once per event instance.
- Repeatable theo quota hoặc điều kiện cấu hình.
- Non-rewarding (chỉ ghi nhận kết quả).

Các policy có quota chỉ có hiệu lực khi quota được cấu hình và lưu bền vững. DOC-119 không đặt quota hay reset period.

Nguyên tắc anti-farm:
- Không cấp reward khi chỉ bắt đầu hoạt động.
- Không cấp lại khi replay/reprocess cùng result ID.
- Không cho phép reset save hợp lệ tạo entitlement mới cho cùng nguồn đã nhận nếu restore semantics yêu cầu giữ lịch sử.
- Không coi UI animation hoặc thông báo hiển thị là bằng chứng cấp thưởng.
- Không để Exhibition/Training trở thành nguồn farm mặc định.
- Không dùng một kết quả để nhận nhiều lần qua nhiều adapter/mode.
- Có reason code cho rejected, duplicate, ineligible và capped (nếu quota được duyệt).

## 10. Luồng xử lý chuẩn

### 10.1 Auto-grant
1. Mode Adapter gửi Activity Result.
2. Result Validator kiểm tra schema, mode, profile/save scope và completion.
3. Mode Reward Policy xác định reward definitions đủ điều kiện.
4. Reward Evaluator kiểm tra eligibility, repeat policy và catalog compatibility.
5. Entitlement Service tạo entitlement với idempotency key.
6. Grant Transaction kiểm tra destination và áp dụng reward nguyên tử.
7. Ledger/Inventory/Wallet/Persistence cập nhật cùng transaction boundary phù hợp.
8. UI nhận kết quả đã commit và hiển thị nguồn, nội dung, trạng thái.

### 10.2 Claimable reward
1. Evaluator tạo entitlement pending.
2. UI hiển thị reward và điều kiện đã hoàn tất.
3. Người chơi xác nhận claim.
4. Claim Service xác minh entitlement vẫn hợp lệ và chưa claim.
5. Grant Transaction cấp reward nguyên tử.
6. Entitlement chuyển granted/claimed theo state model.
7. Lưu lịch sử claim và trạng thái UI.

### 10.3 Lỗi giữa giao dịch
- Nếu chưa commit: không thay đổi wallet/inventory và cho phép retry an toàn.
- Nếu đã commit nhưng UI chưa nhận phản hồi: retry phải trả lại trạng thái đã commit, không cấp lần hai.
- Nếu reward payload không hợp lệ: giữ trace/reason code; không cấp một phần.
- Nếu save write thất bại: áp dụng recovery/rollback nhất quán; không để entitlement báo đã nhận trong khi reward không tồn tại hoặc ngược lại.

## 11. Save, offline và recovery

- Mọi entitlement/grant phải gắn với save/profile scope rõ ràng.
- MyClub Offline lưu entitlement, wallet transaction và card inventory trong cùng hệ thống SaveProfile đã chuẩn hóa.
- Career entitlement thuộc career save tương ứng.
- Save/load/backup/restore phải bảo toàn tính nhất quán giữa entitlement, ledger và nội dung đã cấp.
- Sử dụng idempotency key ổn định, không chỉ dựa trên thời gian.
- Schema migration phải có version và kiểm tra dữ liệu cũ.
- Không tuyên bố chống sửa save tuyệt đối khi không có trust anchor/server.
- Offline content phải xác định catalog version cục bộ và không chờ dịch vụ mạng để cấp reward cốt lõi.

## 12. Quan sát, lịch sử và giải thích cho người chơi

Mỗi grant/rejection nên truy nguyên được:
- Hoạt động nào tạo ra nó.
- Mode và profile/save nào.
- Reward definition/version nào.
- Điều kiện nào đạt hoặc không đạt.
- Nội dung nào đã cấp.
- Thời điểm logic/transaction ID.
- Nếu từ chối: reason code và hướng khắc phục phù hợp.

UI nên phân biệt:
- Đã đạt điều kiện.
- Có phần thưởng chờ nhận.
- Đã nhận.
- Không đủ điều kiện.
- Phần thưởng không khả dụng do dữ liệu/catalog lỗi.

Không hiển thị thông báo “đã nhận” trước khi transaction commit thành công.

## 13. Kiến trúc logic đề xuất

| Thành phần | Trách nhiệm |
|---|---|
| Mode Reward Adapter | Chuẩn hóa Activity Result từ từng mode |
| Result Validator | Xác minh schema, completion và scope |
| Mode Reward Policy | Quy định mode nào được nhận loại reward nào |
| Reward Catalog | Định nghĩa reward và phiên bản |
| Reward Evaluator | Đánh giá eligibility/repeat policy |
| Entitlement Service | Tạo và quản lý quyền nhận |
| Claim Service | Xử lý phần thưởng cần người chơi xác nhận |
| Grant Transaction | Cấp reward nguyên tử vào đúng đích |
| Reward Ledger | Ghi lịch sử và chống cấp trùng |
| Economy/Inventory Adapter | Kết nối DOC-118 và inventory/card catalog |
| SaveProfile Persistence | Lưu entitlement và trạng thái đã cấp |

Đây là phân lớp logic, không bắt buộc tên class/module C++.

## 14. Ma trận kiểm thử tối thiểu

| ID | Trường hợp | Kết quả mong đợi |
|---|---|---|
| RW-001 | Cùng Activity Result gửi hai lần | Chỉ một entitlement/grant |
| RW-002 | Retry sau khi grant commit nhưng UI timeout | Trả trạng thái đã cấp, không cấp lần hai |
| RW-003 | Trận bị abandon | Không cấp completion reward |
| RW-004 | Exhibition không có reward policy | Không cấp currency |
| RW-005 | Training lặp lại | Không farm reward ngoài policy |
| RW-006 | Tournament stage replay | Mốc chỉ cấp theo repeat policy |
| RW-007 | Career reward | Ghi đúng Career save, không vào MyClub Wallet |
| RW-008 | MyClub offline không có mạng | Đánh giá/cấp reward nội bộ thành công |
| RW-009 | Reward tham chiếu Card ID chưa xác minh | Fail-closed, không cấp card |
| RW-010 | Card ID sai season year/family | Từ chối và ghi reason code |
| RW-011 | Duplicate card, chưa có duplicate policy | Không tự quy đổi Fragment |
| RW-012 | Restore backup rồi xử lý lại result | Không duplicate entitlement |
| RW-013 | Crash giữa entitlement và grant | Recovery nhất quán, retry an toàn |
| RW-014 | Catalog version không tương thích | Không cấp payload sai |
| RW-015 | Hai adapter gửi cùng source result | Một nguồn chỉ được xử lý một lần |
| RW-016 | Save write thất bại | Không báo đã nhận khi grant chưa commit |
| RW-017 | Online service unavailable | MyClub Offline vẫn hoạt động |
| RW-018 | Reward quota (nếu có) đã đạt | Từ chối với reason code rõ |

## 15. Tiêu chí hoàn tất thiết kế

DOC-119 chỉ được xem là hoàn tất thiết kế khi:
- Có hợp đồng Activity Result, Reward Definition và Entitlement.
- Có policy riêng cho đủ sáu mode theo DEC-029.
- Tách rõ shared framework khỏi mode-specific wallet/inventory.
- Có luồng auto-grant và claimable reward.
- Có idempotency, anti-farm, save/restore và failure recovery.
- Có hợp đồng Season Card dùng Card ID đã xác minh và catalog version.
- Bảo toàn SS theo năm 2006 đến hiện tại; TOTY/TOTS tách riêng từng năm.
- Không còn thông số kinh tế hoặc gameplay tự ý được chốt.
- QA có thể kiểm thử theo ma trận ở Mục 14.

Thiết kế hoàn tất không đồng nghĩa đã code, build, test trong Unreal Engine hoặc nghiệm thu game.

## 16. Các quyết định còn cần Project Owner phê duyệt

Tài liệu này không tự quyết định:
- Mode nào thực sự cấp Match GP/Event Tokens/Scout Fragments và mức nào.
- Exhibition có reward tùy chọn hay luôn không thưởng.
- Tournament payout và cấu trúc giải.
- Career reward model chi tiết.
- Online Friend Match có reward hay không.
- Training milestone reward có giới hạn gì.
- Reward nào auto-grant, reward nào cần claim.
- Repeat quota, reset period, event expiry và lịch mùa.
- Duplicate card policy và tỷ lệ Scout Fragments.
- Card reward catalog, danh sách Card ID và điều kiện phát hành.
- Bất kỳ giá, số lượng, tỷ lệ, xác suất, pity, OVR, attribute hoặc gameplay bonus nào.

Các quyết định cần được ghi thành DEC hoặc phê duyệt rõ ràng trước khi chuyển thành thông số production.

## 17. Phụ thuộc và bước tiếp theo

1. DOC-118 cung cấp nền tảng currency, wallet và ledger.
2. DOC-119 cung cấp framework và policy phần thưởng.
3. **DOC-120 — Objectives & Missions** sẽ định nghĩa nguồn tiến trình/điều kiện tạo entitlement, bao gồm Daily, Weekly, Seasonal, Milestone và Event Objectives dưới dạng đề xuất chờ duyệt.
4. DOC-121 có thể đặc tả Store, Scout và AI Market.
5. DOC-122 có thể mô phỏng cân bằng kinh tế sau khi các policy và dữ liệu đầu vào được duyệt.

DOC-120 phải dùng chung entitlement/idempotency contract của DOC-119 và đồng bộ Season Card bằng Card ID, season year, card family, catalog version và verification status.

## 18. Lịch sử phiên bản

- **0.1.0 — 2026-12-25:** Tạo bản thiết kế nền tảng cho Reward Framework dùng chung sáu mode; bổ sung contract, eligibility, entitlement, anti-farm, save/recovery, policy theo mode và Season Card synchronization. Chưa chốt thông số kinh tế hoặc gameplay.
