# QLDA-001 — Quy chế quản lý dự án

- **Mã tài liệu:** QLDA-001
- **Phiên bản:** 1.1.0
- **Trạng thái:** ĐÃ DUYỆT
- **Ngày ban hành:** 2026-12-22
- **Phạm vi:** Toàn bộ dự án Football Simulation Game và mọi cuộc trò chuyện thuộc Project ChatGPT liên quan.

## 1. Mục đích
Bảo đảm quyết định, đặc tả, danh mục, dữ liệu, mã nguồn và sản phẩm phát triển được lưu trữ có kiểm soát; có thể tiếp tục công việc giữa nhiều cuộc trò chuyện mà không phụ thuộc vào trí nhớ hội thoại.

## 2. Ba không gian làm việc

### 2.1. Project ChatGPT — không gian làm việc
Dùng để trao đổi, nghiên cứu, phân tích, thiết kế, lập phương án, rà soát và chuẩn bị quyết định. Nội dung trao đổi chưa tự động trở thành quyết định chính thức.

### 2.2. Tài liệu chuẩn — căn cứ dự án
Là các tài liệu có mã, phiên bản, trạng thái và lịch sử thay đổi được lưu trong thư mục `docs/` của repository. Đây là căn cứ để xác định yêu cầu, đặc tả, quy chuẩn và quyết định hiện hành.

### 2.3. GitHub — kho lưu trữ chính thức
Repository chính thức: https://github.com/nguyennhk04work-prog/Football-Simulation-Game

GitHub lưu mã nguồn, dữ liệu, tài liệu chuẩn, lịch sử phiên bản, cấu hình và sản phẩm bàn giao. Thay đổi chỉ được xem là đã lưu khi thao tác GitHub thành công và có bằng chứng commit hoặc kết quả tương đương.

## 3. Thứ tự ưu tiên khi có mâu thuẫn
1. Quyết định mới nhất có trạng thái ĐÃ DUYỆT trong sổ đăng ký quyết định.
2. Tài liệu chuẩn hiện hành có trạng thái ĐÃ DUYỆT.
3. Đặc tả và danh mục đã được duyệt.
4. Nội dung trao đổi trong Project ChatGPT.
5. Đề xuất, giả thuyết hoặc kết quả nghiên cứu chưa được duyệt.

Nếu hai tài liệu đã duyệt mâu thuẫn, không tự chọn một bên. Tạo mục cần làm rõ, ghi nhận ảnh hưởng và yêu cầu người dùng quyết định.

## 4. Trạng thái bắt buộc
- **ĐỀ XUẤT:** phương án đang xin ý kiến; không được coi là quyết định.
- **ĐÃ DUYỆT:** người dùng đã xác nhận rõ; được dùng làm căn cứ triển khai.
- **ĐANG THỰC HIỆN:** công việc đã được cho phép và đang triển khai.
- **ĐÃ XÁC MINH:** kết quả đã được kiểm tra bằng bằng chứng phù hợp.
- **TẠM HOÃN:** chưa thực hiện; cần điều kiện hoặc quyết định khác.
- **ĐÃ THAY THẾ:** không còn hiệu lực; phải chỉ rõ mục thay thế.
- **ĐÃ HỦY:** không tiếp tục; giữ lịch sử.

Không chuyển trạng thái ĐỀ XUẤT thành ĐÃ DUYỆT nếu không có xác nhận rõ ràng của người dùng.

## 5. Quy tắc bảo toàn quyết định
- Không tự ý thay đổi, diễn giải mở rộng hoặc đảo ngược quyết định đã duyệt.
- Muốn thay đổi quyết định đã duyệt phải tạo đề xuất sửa đổi, nêu lý do, tác động, phương án chuyển đổi và chờ xác nhận.
- Khi được duyệt, cập nhật sổ đăng ký quyết định, tài liệu chịu ảnh hưởng và nhật ký thay đổi.
- Giữ lịch sử; không âm thầm ghi đè nội dung cũ hoặc xóa dấu vết quyết định.
- Nếu phát hiện mâu thuẫn hoặc thiếu dữ kiện, dừng phần việc bị ảnh hưởng và hỏi đúng điểm cần xác nhận.

## 6. Quy tắc mã định danh và phiên bản
Mọi tài liệu, danh mục, đặc tả, quyết định, hệ thống và bản ghi dữ liệu chính thức phải có mã định danh ổn định, định nghĩa, phiên bản và trạng thái.

Quy ước mã:
- Tài liệu: `DOC-NNN`
- Quyết định: `DEC-NNN`
- Hệ thống: `SYS-NNN`
- Danh mục: `CAT-NNN`
- Đặc tả: `SPEC-NNN`
- Quy chuẩn: `STD-NNN`
- Bản ghi dữ liệu: dùng mã thực thể riêng được định nghĩa trong tài liệu mô hình dữ liệu.

Mã đã cấp không tái sử dụng. Tên hiển thị có thể đổi nhưng mã định danh ổn định.

Phiên bản tài liệu dùng quy tắc:
- Số lớn: thay đổi lớn, ảnh hưởng cấu trúc hoặc tương thích.
- Số giữa: bổ sung hoặc sửa đổi nội dung có ý nghĩa nhưng không phá vỡ cấu trúc.
- Số nhỏ: sửa lỗi chính tả, diễn đạt hoặc siết rõ nghĩa không đổi yêu cầu.

Mỗi tài liệu phải có khối thông tin đầu trang: mã, tên, phiên bản, trạng thái, ngày cập nhật, người/nguồn phê duyệt và tài liệu liên quan (nếu có).

## 7. Phân biệt dữ liệu và bằng chứng
Mỗi thông tin quan trọng phải được phân loại:
- **ĐÃ XÁC MINH:** có nguồn hoặc phép thử kiểm chứng được; ghi nguồn và ngày kiểm tra.
- **CHƯA XÁC MINH:** chưa đủ bằng chứng; không dùng làm sự thật.
- **GIẢ ĐỊNH:** tạm dùng để phân tích; ghi điều kiện và cách kiểm tra.
- **DỮ LIỆU MẪU:** chỉ phục vụ thử nghiệm; không phải dữ liệu sản phẩm.
- **ĐÃ DUYỆT:** được người dùng chấp nhận làm yêu cầu/định hướng; trạng thái này không đồng nghĩa với dữ kiện bên ngoài đã được xác minh.

## 8. Ngôn ngữ
Tiếng Việt là ngôn ngữ chính trong trao đổi, tài liệu, danh mục và giao diện. Giữ nguyên tên riêng cầu thủ, câu lạc bộ, giải đấu và thuật ngữ chuyên môn cần thiết. Khi dùng thuật ngữ tiếng Anh, ưu tiên có giải nghĩa tiếng Việt ở lần xuất hiện đầu tiên trong tài liệu.

## 9. Quy trình hoàn thành một hạng mục
1. Xác định mã công việc và phạm vi.
2. Nghiên cứu, đề xuất; đánh dấu rõ phần chưa xác minh.
3. Xin xác nhận nếu nội dung ảnh hưởng quyết định hoặc yêu cầu.
4. Cập nhật tài liệu chuẩn và tăng phiên bản phù hợp.
5. Cập nhật sổ quyết định/danh mục/nhật ký thay đổi.
6. Ghi thay đổi lên GitHub.
7. Kiểm tra lại nội dung, đường dẫn và commit.
8. Báo cáo rõ phần hoàn thành, phần chưa làm và bằng chứng.

Không tuyên bố đã cập nhật tệp, GitHub, build hoặc kiểm thử nếu thao tác tương ứng chưa thực sự thành công.

## 10. Bắt đầu cuộc trò chuyện mới
Trước khi tiếp tục công việc quan trọng:
1. Đọc README và quy chế này.
2. Đọc sổ đăng ký quyết định và trạng thái dự án.
3. Đọc tài liệu chuẩn liên quan đến hạng mục.
4. Kiểm tra các thay đổi gần nhất trong GitHub khi cần.
5. Nêu rõ căn cứ và điểm còn mở; không yêu cầu người dùng lặp lại thông tin đã có trong tài liệu.

## 11. Phân vai và giới hạn
Người dùng là người phê duyệt cuối cùng đối với yêu cầu, định hướng và thay đổi thiết kế. Trợ lý có thể nghiên cứu, đề xuất, soạn thảo, kiểm tra và thực hiện cập nhật được cho phép; không tự cấp quyền phê duyệt cho đề xuất của mình.

## 12. Quy trình đồng bộ GitHub sau mỗi lượt phản hồi
Để hạn chế thất thoát ngữ cảnh do giới hạn hội thoại, mọi lượt phản hồi có nội dung liên quan đến dự án trong Project này phải đi kèm một lượt cập nhật dữ liệu lên GitHub.

Quy trình bắt buộc:
1. Đọc trạng thái repository và phiên bản mới nhất của tài liệu liên quan trước khi sửa.
2. Chuyển nội dung mới của lượt trao đổi thành bản ghi phù hợp: yêu cầu, quyết định đã duyệt, đề xuất, giả định, kết quả nghiên cứu, tiến độ hoặc việc cần làm.
3. Ghi vào đúng tài liệu hiện có; chỉ tạo tài liệu mới khi thực sự cần và phải cấp mã định danh.
4. Không biến đề xuất thành quyết định đã duyệt. Nếu chưa rõ trạng thái, ghi là ĐỀ XUẤT hoặc CHƯA QUYẾT ĐỊNH.
5. Thực hiện một lượt ghi/commit GitHub cho lượt phản hồi đó và kiểm tra kết quả.
6. Trong phản hồi, báo rõ tệp đã cập nhật, nội dung được lưu và mã commit/đường dẫn kiểm chứng.

Nếu lượt trao đổi không tạo ra nội dung dự án mới, vẫn cập nhật một bản ghi ngắn trong nhật ký làm việc để duy trì dấu vết lượt trao đổi; không tạo thay đổi giả hoặc sửa nội dung chuyên môn vô nghĩa. Nếu GitHub không truy cập được hoặc thao tác ghi thất bại, phải nói rõ chưa đồng bộ và không được tuyên bố đã lưu.

Quy tắc này áp dụng cho các lượt làm việc liên quan đến dự án, không yêu cầu cập nhật repository cho trao đổi cá nhân hoặc chủ đề không liên quan.

## 13. Lịch sử phiên bản
| Phiên bản | Ngày | Nội dung | Trạng thái |
|---|---|---|---|
| 1.0.0 | 2026-12-22 | Ban hành cơ chế Project ChatGPT – Tài liệu chuẩn – GitHub và quy tắc bảo toàn quyết định | ĐÃ DUYỆT |
| 1.1.0 | 2026-12-22 | Bổ sung quy trình đồng bộ GitHub sau mỗi lượt phản hồi liên quan đến dự án | ĐÃ DUYỆT |
