<!-- DOC-015 | Bản đồ thực thể và định danh V0.1 | Phiên bản 0.1.7 | ĐÃ DUYỆT BASELINE KHÁI NIỆM | 2026-12-22 -->

# DOC-015 — Bản đồ thực thể và định danh V0.1

- **Mã tài liệu:** DOC-015
- **Phiên bản:** 0.1.7
- **Trạng thái:** ĐÃ DUYỆT — BASELINE KHÁI NIỆM AUD-001; SCHEMA VẬT LÝ CHỜ THIẾT KẾ/PROTOTYPE
- **Ngày:** 2026-12-22
- **Phạm vi:** AUD-001; chuẩn hóa thực thể, khóa định danh và quan hệ dữ liệu nền.
- **Căn cứ:** DOC-004, DOC-011, DOC-014, QLDA-002; workbook sheet 02_DINH_DANH.
- **Nguyên tắc:** Các lựa chọn Q-001 đến Q-007 đã được người dùng duyệt ngày 2026-12-22. Tài liệu là baseline khái niệm; không tự xác nhận schema vật lý, migration, import hoặc dữ liệu sản xuất đã nghiệm thu.

## 1. Mục tiêu thiết kế

1. Mỗi đối tượng dài hạn có một ID ổn định, không phụ thuộc tên hiển thị, số áo, CLB, OVR hoặc mùa.
2. Dữ liệu thay đổi theo mùa/nhiệm kỳ được lưu ở profile hoặc bản ghi quan hệ có thời gian hiệu lực; không ghi đè lịch sử.
3. Mẫu thẻ được tách khỏi hồ sơ chuyên môn; thẻ người chơi sở hữu được tách khỏi mẫu thẻ.
4. Quan hệ nhiều-nhiều và lịch sử đăng ký phải có thực thể liên kết, không nhét danh sách ID vào một ô.
5. Có thể xác minh nguồn, lưu phiên bản, import và kiểm tra khóa ngoại.
6. Không thiết kế quá sâu các hệ thống chưa đến giai đoạn triển khai; phần ngoài lõi được đánh dấu mở rộng.

## 2. Phân lớp thực thể

### 2.1. Danh tính gốc (master identity)

| Thực thể | PK đề xuất | Ý nghĩa | Ghi chú |
|---|---|---|---|
| Player | player_id | Danh tính dài hạn cầu thủ | Không đổi khi chuyển CLB, đổi số áo hoặc sang mùa mới |
| Manager | manager_id | Danh tính dài hạn HLV | DEC-004 đã duyệt |
| Club | club_id | Danh tính CLB | Không gộp hai CLB khác thực thể dù trùng tên |
| NationalTeam | national_team_id | Danh tính đội tuyển | Tách biệt với CLB |
| Competition | competition_id | Danh tính giải đấu | Không đồng nhất với một mùa tổ chức cụ thể |
| Season | season_id | Danh tính mùa dữ liệu/mùa bóng | Quy tắc mùa cần chuẩn hóa |
| Stadium | stadium_id | Danh tính sân vận động | Có trong phạm vi SYS_ID của workbook nhưng thiếu sheet 02 |

### 2.2. Hồ sơ theo thời gian (season/tenure profiles)

| Thực thể | PK đề xuất | FK bắt buộc | Ý nghĩa |
|---|---|---|---|
| PlayerSeasonProfile | player_season_profile_id | player_id, season_id | Dữ liệu chuyên môn của cầu thủ ở phạm vi mùa được xác định |
| ManagerTenure | manager_tenure_id | manager_id, club_id | Một giai đoạn HLV dẫn dắt một CLB; mỗi lần quay lại tạo bản ghi mới |
| ManagerSeasonProfile | manager_season_profile_id | manager_id, season_id, manager_tenure_id | Hồ sơ HLV trong mùa và nhiệm kỳ cụ thể |

**Lựa chọn Q-001 — ĐÃ XÁC NHẬN BỞI NGƯỜI DÙNG:** Chọn phương án C, kết hợp profile mùa và profile theo giải khi cần. Profile mùa (scope SEASON) là hồ sơ nền. Profile theo giải (scope COMPETITION) chỉ được tạo khi có nhu cầu lưu khác biệt chuyên môn/dữ liệu riêng đã được xác định; không tự động tạo chỉ vì cầu thủ tham dự giải.

**Lựa chọn Q-002 — ĐÃ XÁC NHẬN BỞI NGƯỜI DÙNG:** Chọn phương án A. Giữ NationalTeam trong nền tảng dữ liệu V1 với danh tính đội tuyển và các quan hệ dữ liệu nền cần thiết. Gameplay đội tuyển được triển khai ở giai đoạn sau; xác nhận này không đồng nghĩa duyệt hoặc cam kết triển khai gameplay đội tuyển trong V1.

**Lựa chọn Q-003 — ĐÃ XÁC NHẬN BỞI NGƯỜI DÙNG:** Chọn phương án A. Có thực thể Stadium tối thiểu trong data foundation V1, có stadium_id ổn định và thông tin định danh/địa điểm cơ bản để Match tham chiếu. Asset 3D, khán đài, mặt cỏ, ánh sáng và chi tiết trình diễn sân được để ở giai đoạn presentation sau.

**Quy tắc dữ liệu đề xuất để triển khai lựa chọn C:**
- Một Player có tối đa một PlayerSeasonProfile nền cho mỗi Season.
- PlayerSeasonProfile theo giải phải tham chiếu profile mùa nền và một CompetitionSeason cụ thể.
- Profile theo giải chỉ lưu các giá trị khác biệt/ghi đè có chủ đích hoặc dữ liệu đặc thù giải; không sao chép toàn bộ profile mùa.
- Khi không có profile theo giải, hệ thống dùng profile mùa nền.
- Ràng buộc duy nhất: một profile mùa cho (player_id, season_id); một profile giải cho (player_season_profile_id, competition_season_id).
- Cần phân biệt dữ liệu gốc mùa, dữ liệu riêng giải và giá trị kế thừa trong API/query; không được coi giá trị vắng mặt là 0.

**Ghi chú mô hình:** Có thể biểu diễn profile mùa và profile giải trong một bảng có parent_profile_id/scope hoặc hai bảng chuyên biệt. Phương án vật lý chưa chốt; phải bảo đảm profile giải thuộc đúng Player và Season của profile mùa cha.

**Lưu ý ManagerSeasonProfile:** DEC-005 đã duyệt rằng mỗi mùa và mỗi nhiệm kỳ dẫn dắt CLB có profile riêng. Vì vậy, khóa nghiệp vụ đề xuất là manager_id + season_id + manager_tenure_id (với ràng buộc manager_id phải khớp manager trong tenure). club_id có thể truy ra từ tenure; không nên lưu trùng nếu không có yêu cầu snapshot.

### 2.3. Quan hệ có thời gian hiệu lực

| Thực thể | PK đề xuất | FK | Mục đích |
|---|---|---|---|
| PlayerClubRegistration | player_club_registration_id | player_id, club_id, start_date, end_date | Lịch sử đăng ký/gắn bó cầu thủ với CLB |
| PlayerNationalTeamCallup | national_team_callup_id | player_id, national_team_id, start_date, end_date | Lịch sử được triệu tập/gắn bó đội tuyển |
| CompetitionSeason | competition_season_id | competition_id, season_id | Một lần tổ chức cụ thể của một giải trong một mùa |
| CompetitionClubEntry | competition_club_entry_id | competition_season_id, club_id | CLB tham gia một kỳ giải |
| CompetitionNationalTeamEntry | competition_national_team_entry_id | competition_season_id, national_team_id | Đội tuyển tham gia một kỳ giải |

Các bảng quan hệ trên là đề xuất mô hình hóa để giữ lịch sử. Chưa phải yêu cầu phải triển khai tất cả ngay ở prototype đầu tiên.

### 2.4. Thẻ và quyền sở hữu (phụ thuộc DEC-018)

| Thực thể | PK đề xuất | FK | Ý nghĩa |
|---|---|---|---|
| CardVariant | card_variant_id | PlayerSeasonProfile hoặc ManagerSeasonProfile; card_type_id | Mẫu phát hành thẻ gắn với profile nguồn |
| CardInventory | card_inventory_id | card_variant_id, save_profile_id | Một bản ghi của một thẻ cụ thể được sở hữu trong một save |
| SaveProfile | save_profile_id | — | Hồ sơ lưu cục bộ/tiến trình người chơi |
| CardType | card_type_id | — | Taxonomy loại thẻ; không phải một lần phát hành |

**Ràng buộc đề xuất cho CardVariant:** Nếu dùng một bảng chung cho thẻ cầu thủ và HLV, bản ghi phải tham chiếu đúng một trong hai loại profile: player_season_profile_id XOR manager_season_profile_id. Không được để cả hai cùng có giá trị hoặc cùng rỗng. Nếu DB không thuận tiện cho ràng buộc XOR, dùng hai bảng biến thể riêng với interface chung ở tầng ứng dụng.

**Ràng buộc CardInventory:** Mỗi lần sở hữu là một inventory ID riêng; không unique theo save_profile_id + card_variant_id, vì người chơi có thể sở hữu bản trùng nếu luật game cho phép. Không thêm giao dịch, trao đổi, phân rã hoặc fragment vào schema lõi trước khi các quy tắc kinh tế được duyệt.

**Trạng thái:** Toàn bộ phân lớp PSCIS và các tên thực thể liên quan CardVariant/CardInventory vẫn phụ thuộc DEC-018 chưa được duyệt. DEC-003 đã duyệt việc có mùa thẻ cho cầu thủ và HLV; mô hình cụ thể vẫn cần được duyệt.

### 2.5. Trận đấu

| Thực thể | PK đề xuất | FK/quan hệ | Ý nghĩa |
|---|---|---|---|
| Match | match_id | competition_season_id, stadium_id (nullable) | Một trận đấu cụ thể |
| MatchParticipant | match_participant_id | match_id; club_id hoặc national_team_id | Đội tham dự trận; phân biệt sân nhà/sân khách |

Đề xuất dùng MatchParticipant để hỗ trợ cả CLB và đội tuyển, với ràng buộc mỗi participant tham chiếu đúng một loại tổ chức. Một trận có đúng hai participant ở phiên bản mô hình tối thiểu; có đúng một bên HOME và một bên AWAY. Không dùng cột home_club_id/away_club_id cố định nếu ngay từ đầu cần hỗ trợ cả trận đội tuyển.

Lineup, cầu thủ tham gia, sự kiện trận, thống kê, kết quả và replay là các thực thể con có thể bổ sung ở giai đoạn hệ thống trận đấu; không gộp tất cả vào một bản ghi Match.

## 3. Sơ đồ quan hệ khái niệm

- Player 1:N PlayerSeasonProfile.
- Season 1:N PlayerSeasonProfile.
- Manager 1:N ManagerTenure; Club 1:N ManagerTenure.
- Manager 1:N ManagerSeasonProfile; Season 1:N ManagerSeasonProfile; ManagerTenure 1:N ManagerSeasonProfile.
- Player 1:N PlayerClubRegistration; Club 1:N PlayerClubRegistration.
- Competition 1:N CompetitionSeason; Season 1:N CompetitionSeason.
- CompetitionSeason 1:N Match.
- Match 1:N MatchParticipant; mỗi MatchParticipant tham chiếu đúng một Club hoặc NationalTeam.
- PlayerSeasonProfile 1:N CardVariant hoặc ManagerSeasonProfile 1:N CardVariant (theo đúng loại profile nguồn).
- CardVariant 1:N CardInventory; SaveProfile 1:N CardInventory.

Sơ đồ này là quan hệ khái niệm; chưa phải schema vật lý.

## 4. Quy tắc khóa và định danh

### 4.1. Khóa chính
- Mỗi thực thể/bảng có một PK riêng, bất biến, không tái sử dụng.
- PK không chứa thông tin dễ thay đổi như tên, CLB, mùa, vị trí, số áo, OVR hoặc loại thẻ.
- Định dạng vật lý (UUID/ULID/sequence có namespace) chưa khóa; cần chọn sau khi xác định engine, DB, offline save và chiến lược đồng bộ.
- ID hiển thị cho người dùng, nếu có, phải tách khỏi PK nội bộ.

### 4.2. Khóa nghiệp vụ và chống trùng
- Player: không thể dùng tên + ngày sinh làm PK; có thể dùng các trường này để phát hiện ứng viên trùng, cần quy trình hợp nhất có audit.
- Manager: tương tự Player; không gộp chỉ dựa trên tên.
- Club/NationalTeam/Competition: cần alias, tên lịch sử và external source ID để đối chiếu.
- Profile: unique key phụ thuộc phạm vi mùa/giải đã chọn.
- ManagerSeasonProfile: unique theo Manager + Season + Tenure.
- CompetitionSeason: unique theo Competition + Season.
- Match: PK riêng; không dùng ngày/đội làm PK vì có thể đổi lịch hoặc tái đấu.

### 4.3. Quan hệ và lịch sử
- Mọi FK phải tham chiếu bản ghi tồn tại; không xóa cascade identity/profile lịch sử.
- Bản ghi lịch sử nên dùng trạng thái hoặc ngày hiệu lực; sửa sai dữ liệu nguồn phải có revision/audit.
- Quan hệ có thời gian cần quy tắc khoảng ngày, timezone, ngày chưa rõ và khoảng thời gian chồng lấn.
- Không dùng một bảng TENURE chung cho Manager và Player. ManagerTenure có nghĩa riêng theo DEC-005; lịch sử cầu thủ dùng PlayerClubRegistration hoặc quan hệ đăng ký tương ứng.

### 4.4. Metadata dữ liệu
Mọi bảng dữ liệu quan trọng cần xem xét các trường chung:
- schema_version
- data_version hoặc record_revision
- created_at, updated_at (UTC)
- record_status
- source/evidence reference đối với dữ liệu thực tế
- valid_from, valid_to đối với dữ liệu có hiệu lực theo thời gian

Không nhất thiết lặp tất cả trường trên ở mọi bảng nếu có audit/versioning tập trung; phương án vật lý cần được thiết kế ở bước schema.

## 5. Phân loại mức độ cần thiết

| Mức | Thực thể | Lý do |
|---|---|---|
| Core identity | Player, Manager, Club, Competition, Season | Các đối tượng gốc |
| Core profile | PlayerSeasonProfile, ManagerTenure, ManagerSeasonProfile | Lưu dữ liệu theo thời gian và thực thi DEC-005 |
| Competition/match foundation | CompetitionSeason, Match, MatchParticipant | Định nghĩa kỳ giải và trận |
| History/registration | PlayerClubRegistration, PlayerNationalTeamCallup, Competition entries | Giữ lịch sử quan hệ |
| Card/collection | CardType, CardVariant, CardInventory, SaveProfile | Phụ thuộc DEC-018 và thiết kế save |
| Reference | NationalTeam, Stadium | Cần nếu phạm vi đội tuyển/sân được giữ trong sản phẩm |

## 6. Các điểm không nhất quán được xử lý trong phương án

1. Sheet 02 đang dùng một loại “Nhiệm kỳ” có thể tham chiếu MANAGER_ID hoặc PLAYER_ID. Phương án tách ManagerTenure và PlayerClubRegistration/PlayerNationalTeamCallup.
2. DOC-004 có Manager Season Profile và Manager Tenure nhưng sheet 02 chưa liệt kê.
3. PSCIS mô tả bốn tầng nhưng sheet 02 chưa có PlayerSeasonProfile, CardVariant và CardInventory.
4. SYS_ID nhắc sân vận động nhưng sheet 02 chưa có Stadium.
5. SYS_MATCH được liệt kê nhưng sheet 02 chưa có Match.
6. Competition và Season đang được liệt kê độc lập; cần thực thể CompetitionSeason để định danh một kỳ giải cụ thể.
7. Cầu thủ và đội tuyển cần quan hệ lịch sử riêng, không tái sử dụng TENURE_ID của HLV.

## 7. Các câu hỏi cần người dùng quyết định

| Mã | Câu hỏi | Phương án khuyến nghị | Tác động |
|---|---|---|---|
| Q-001 | PlayerSeasonProfile theo mùa hay mùa + giải? | Phương án C: profile mùa làm nền; profile giải chỉ tạo khi cần, tham chiếu profile mùa và lưu phần khác biệt | ĐÃ XÁC NHẬN — 2026-12-22 |
| Q-002 | Có giữ đội tuyển trong phạm vi dữ liệu lõi V1 không? | A: Giữ NationalTeam và các quan hệ dữ liệu nền trong V1; gameplay triển khai sau | ĐÃ XÁC NHẬN — 2026-12-22 |
| Q-003 | Có cần quản lý sân vận động ngay trong data foundation V1 không? | A: Có Stadium ID và metadata định danh/địa điểm tối thiểu; asset trình diễn để sau | ĐÃ XÁC NHẬN — 2026-12-22 |
| Q-004 | SaveProfile có đại diện một slot lưu offline hay một danh tính người chơi? | A: Một hồ sơ tiến trình/slot lưu độc lập; không đồng nhất với tài khoản/danh tính người chơi. Mỗi SaveProfile sở hữu 0:N CardInventory; backup/restore là thao tác trên toàn slot và phải có version/migration. | ĐÃ XÁC NHẬN — 2026-12-22 |
| Q-005 | Có chấp nhận dùng ID nội bộ opaque (UUID/ULID) thay vì mã có ý nghĩa không? | A: Có; dùng ID nội bộ opaque, mã hiển thị/external ID tách riêng; chốt UUIDv7/ULID ở thiết kế vật lý | ĐÃ XÁC NHẬN — 2026-12-22 |
| Q-006 | CardVariant dùng bảng chung hay tách thẻ cầu thủ/HLV? | A: Một bảng chung với XOR profile reference; chỉ tách bảng nếu DB/prototype chứng minh CHECK constraint không khả thi hoặc gây rủi ro | ĐÃ XÁC NHẬN — 2026-12-22 |
| Q-007 | Match V1 chỉ có CLB hay hỗ trợ cả đội tuyển? | A: Data model hỗ trợ Club và NationalTeam qua MatchParticipant; gameplay prototype ban đầu tập trung CLB | ĐÃ XÁC NHẬN — 2026-12-22 |

## 8. Đề xuất phạm vi nghiệm thu AUD-001

AUD-001 chỉ được coi là hoàn tất khi:
- Người dùng duyệt hoặc điều chỉnh danh sách thực thể lõi.
- PK/FK, cardinality và unique business keys được mô tả.
- ManagerTenure không còn bị dùng chung cho lịch sử cầu thủ.
- PlayerSeasonProfile scope được quyết định: phương án C đã được người dùng xác nhận; cần hoàn thiện thiết kế kế thừa và khóa duy nhất.
- Quan hệ Competition–Season–Match được xác định.
- Phạm vi SaveProfile/CardInventory và thẻ HLV được làm rõ theo trạng thái DEC.
- Có sơ đồ quan hệ và ma trận truy vết với sheet workbook/DOC-004/DOC-011.
- DOC-004 và workbook chỉ được cập nhật sau khi các điểm ảnh hưởng quyết định được duyệt.

## 9. Trạng thái

- Q-001: ĐÃ XÁC NHẬN — phương án C.
- Q-002: ĐÃ XÁC NHẬN — phương án A; NationalTeam thuộc nền tảng dữ liệu V1, gameplay đội tuyển để giai đoạn sau.
- Q-003: ĐÃ XÁC NHẬN — phương án A; Stadium có định danh và metadata tối thiểu trong V1, asset trình diễn để sau.
- Q-004: ĐÃ XÁC NHẬN — phương án A; SaveProfile là một slot tiến trình offline độc lập, không phải danh tính/tài khoản người chơi; một máy/người dùng cục bộ có thể có nhiều slot; CardInventory thuộc đúng một SaveProfile; backup/restore phải bảo toàn ID và revision, tránh nhân đôi phần thưởng.
- Q-005: ĐÃ XÁC NHẬN — phương án A; PK nội bộ opaque ID; mã hiển thị và external/source ID tách riêng; UUIDv7/ULID để thiết kế vật lý quyết định.
- Q-006: ĐÃ XÁC NHẬN — phương án A; CardVariant dùng bảng chung, tham chiếu XOR đúng một trong PlayerSeasonProfile hoặc ManagerSeasonProfile.
- Q-007: ĐÃ XÁC NHẬN — phương án A; MatchParticipant hỗ trợ Club hoặc NationalTeam; gameplay prototype ban đầu tập trung CLB.
- AUD-001: HOÀN TẤT PHẦN QUYẾT ĐỊNH KHÁI NIỆM — Q-001 đến Q-007 được người dùng duyệt ngày 2026-12-22.
- Còn chờ: schema vật lý, lựa chọn UUIDv7/ULID, migration, validation, import, kiểm thử ràng buộc và cập nhật workbook; đây là công việc kỹ thuật, không phải câu hỏi phê duyệt còn mở.
- Không tự động thay đổi các quyết định ngoài phạm vi người dùng đã duyệt.

**Kết luận:** Phương án khuyến nghị là tách identity, profile theo thời gian, quan hệ đăng ký, kỳ giải/trận đấu và inventory. Không dùng một bảng “Nhiệm kỳ” đa nghĩa; không trộn hồ sơ chuyên môn với mẫu thẻ hoặc bản thẻ sở hữu.


### Q-004 — quyết định đã xác nhận

- `SaveProfile` đại diện một slot tiến trình offline độc lập, có `save_profile_id` ổn định trong phạm vi save container.
- Một người dùng cục bộ có thể có nhiều SaveProfile; chưa cần tài khoản trực tuyến để tạo hoặc sử dụng slot.
- `CardInventory` thuộc về đúng một SaveProfile; không đặt CardInventory trực tiếp dưới Player hay CardVariant.
- SaveProfile cần metadata tối thiểu: `save_schema_version`, `save_revision`, `created_at`, `updated_at`, `display_name` (nếu cần), `record_status`.
- Backup/export và restore phải bảo toàn ID, revision và lịch sử giao dịch cần thiết; không được tạo bản sao phần thưởng khi restore/rollback.
- Người dùng chọn phương án A ngày 2026-12-22. Đây là quyết định trong phạm vi AUD-001 về ý nghĩa SaveProfile; không tự động phê duyệt PSCIS hoặc DEC-018.


### Q-005 — quyết định đã xác nhận

- Người dùng chọn phương án A ngày 2026-12-22: PK nội bộ là opaque ID, không mã hóa ý nghĩa nghiệp vụ; mã hiển thị và external/source ID là trường riêng.
- UUIDv7/ULID chưa chọn ở tầng vật lý; sẽ đánh giá theo DB, engine, offline generation, sortability và đồng bộ trước khi khóa schema.


### Q-006 — quyết định đã duyệt

- Người dùng chọn A ngày 2026-12-22: dùng một bảng `CardVariant` chung cho thẻ cầu thủ và HLV.
- Bản ghi phải tham chiếu đúng một trong hai profile nguồn: `player_season_profile_id XOR manager_season_profile_id`; cấm cả hai cùng NULL hoặc cùng có giá trị.
- Chỉ chuyển sang hai bảng chuyên biệt nếu DB/prototype chứng minh ràng buộc XOR không thể bảo đảm đáng tin cậy hoặc tạo chi phí/rủi ro vượt lợi ích; mọi thay đổi phải được ghi nhận.

### Q-007 — quyết định đã duyệt

- Người dùng chọn A ngày 2026-12-22: mô hình Match/MatchParticipant hỗ trợ cả Club và NationalTeam.
- Prototype gameplay đầu tiên tập trung trận CLB; dữ liệu đội tuyển vẫn thuộc data foundation V1, gameplay đội tuyển triển khai sau.

### Gói duyệt tổng hợp ngày 2026-12-22

- Người dùng duyệt toàn bộ đề xuất mặc định trong gói tổng hợp, không có ngoại lệ.
- Trạng thái và ranh giới nghiệm thu được quản lý tại QLDA-002: quyết định sản phẩm/kiến trúc được duyệt; thông số định lượng, lựa chọn vật lý và hiệu năng cần prototype không được xem là đã nghiệm thu.
