<!-- DOC-004 | Mô hình dữ liệu | Phiên bản 1.0.1 | ĐỀ XUẤT | Cập nhật 2026-12-22. Trạng thái quyết định cụ thể theo sổ QLDA-002. -->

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