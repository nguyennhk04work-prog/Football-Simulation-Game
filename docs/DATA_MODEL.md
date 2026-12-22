<!-- DOC-004 | Mô hình dữ liệu | Phiên bản 1.0.2 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

# Data Model — Baseline

## Quy tắc định danh
ID thực thể dài hạn ổn định qua mùa và thay đổi nghề nghiệp. Dữ liệu mùa/nhiệm kỳ có ID riêng, tham chiếu thực thể gốc. Không dùng tên, số áo, CLB hiện tại hoặc mùa hiện tại làm khóa.

## Thực thể chính
| Entity | Ý nghĩa | ID |
|---|---|---|
| Player | Danh tính dài hạn cầu thủ | Player ID |
| Player Season Profile | Hồ sơ/thẻ cầu thủ theo giai đoạn | ID riêng + Player ID |
| Manager | Danh tính dài hạn HLV | Manager ID |
| Manager Season Profile | Profile HLV theo mùa/nhiệm kỳ | ID riêng + Manager ID |
| Club | CLB | Club ID |
| Competition | Giải đấu | Competition ID |
| Season | Mùa giải | Season ID |
| Manager Tenure | Nhiệm kỳ HLV tại CLB | Tenure ID |
| Match | Trận đấu | Match ID |

## Manager
manager_id, thông tin nhận diện cơ bản và liên kết đến các profile mùa/nhiệm kỳ.

## Manager Tenure
tenure_id, manager_id, club_id, start_date, end_date. HLV trở lại CLB ở giai đoạn khác phải có tenure riêng; không ghi đè lịch sử.

## Manager Season Profile
Các trường nền dự kiến: manager_season_profile_id, manager_id, season_id, tenure_id, club_id, tactical_philosophy, formation_preferences, build_up_profile, pressing_profile, defensive_block_profile, transition_profile, team_organization_profile, data_version. Trường chi tiết và enum còn mở. Profile phản ánh HLV trong giai đoạn cụ thể.

## Player và Player Season Profile
Player giữ identity khi đổi CLB/sang mùa mới. Player Season Profile tham chiếu Player ID và mô tả dữ liệu/thẻ theo mùa. Phát hành thẻ mới không tạo cầu thủ mới.

## Quan hệ
Manager 1:N ManagerTenure; Manager 1:N ManagerSeasonProfile; Club 1:N ManagerTenure; Season 1:N ManagerSeasonProfile; Tenure 1:N ManagerSeasonProfile; Player 1:N PlayerSeasonProfile.

## Versioning/integrity
Schema có version; ID không tái sử dụng; kiểm tra tham chiếu khi import; giữ profile mùa cũ; migration khi đổi cấu trúc; trường chiến thuật dùng schema validation.

## Câu hỏi mở
Profile cầu thủ theo mùa hay theo giải? Xử lý dữ liệu hư cấu/bản quyền? Độ chi tiết chỉ số? HLV dẫn dắt nhiều đội trong cùng mùa? Lịch sử chuyển nhượng/đăng ký thi đấu?

## PSCIS — Mô hình bốn tầng đề xuất
Tham chiếu đặc tả DOC-011. Dữ liệu được phân tách thành Player (identity), Player Season Profile (năng lực theo mùa), Card Variant (mẫu phát hành) và Card Inventory (bản ghi thẻ người chơi sở hữu). Player Season Profile không đồng nhất với Card Variant; Card Inventory không phải nguồn dữ liệu cầu thủ gốc. Schema chi tiết, cách tổ chức theo mùa/giải và quyền dữ liệu vẫn cần duyệt.

## Player DNA — nhóm thuộc tính đề xuất
Chín nhóm: Kỹ thuật, Thể chất, Tư duy, Tấn công, Phòng ngự, Thủ môn, Tương tác bóng, Chuyển động và Phong độ. Đây là taxonomy cấp cao; cần từ điển thuộc tính con, định nghĩa, đơn vị/thang đo, nguồn, công thức và quy tắc tránh trùng lặp trước khi tạo schema sản xuất. Tham chiếu DOC-011.

## Card Inventory và kinh tế
Card Inventory cần lưu owner/save profile, card_variant_id, nguồn nhận, thời điểm nhận, trạng thái và audit metadata. Cơ chế duplicate-to-fragments và Box Draw được mô tả ở DOC-013, chưa được duyệt.
