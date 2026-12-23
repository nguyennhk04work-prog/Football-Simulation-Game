# QLDA-006 — Quy trình liên tục giữa các phiên làm việc

- **Mã tài liệu:** QLDA-006
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐỀ XUẤT BAN HÀNH — cần chủ dự án xác nhận
- **Ngày lập:** 2026-12-23
- **Phạm vi:** Tất cả phiên ChatGPT, tác nhân kỹ thuật và người cộng tác tham gia dự án.

## 1. Mục tiêu

Mọi phiên mới phải có thể tiếp tục công việc từ GitHub và tài liệu chuẩn mà không cần dựa vào việc nhớ lại hàng trăm cuộc trò chuyện. Phiên chat là giao diện làm việc tạm thời; repository và tài liệu chuẩn mới là trí nhớ lâu dài của dự án.

## 2. Thứ tự nạp thông tin khi mở phiên

### Bước A — Đọc nguồn chuẩn
Đọc tối thiểu:
1. `README.md`
2. `docs/QUY_CHE_QUAN_LY_DU_AN.md`
3. `docs/PROJECT_SOURCE_OF_TRUTH.md`
4. `docs/SESSION_CONTINUITY_PROTOCOL.md`
5. `docs/BAO_CAO_TRANG_THAI_DU_AN.md`
6. `docs/SO_DANG_KY_QUYET_DINH.md`
7. `docs/ROADMAP.md`
8. `docs/PRODUCT_EXECUTION_ROADMAP.md`
9. `docs/DANH_MUC_TAI_LIEU.md` và `docs/NHAT_KY_THAY_DOI.md`
10. Tài liệu chuyên môn liên quan trực tiếp task.

Đọc phần mới nhất của tài liệu, không chỉ phần đầu. Nếu một file không tồn tại hoặc không truy cập được, ghi rõ.

### Bước B — Xác minh GitHub trực tiếp
Mỗi phiên phải kiểm tra:
- Repository, quyền truy cập, default branch và HEAD SHA mới nhất.
- Branch đang hoạt động liên quan đến task.
- PR mở: title, head/base branch, head SHA, draft/open/merged/closed, changed files, review và checks/CI.
- Commit gần nhất trên branch liên quan.
- Workflow runs mới nhất và kết quả test thực tế.
- Các thay đổi kể từ snapshot trong báo cáo trạng thái.

Không suy ra trạng thái hiện tại từ handoff cũ. Không coi draft PR/branch là đã tích hợp. Không coi CI của commit cũ là CI của HEAD mới.

### Bước C — Chọn đúng điểm tiếp tục
Ghi nội bộ hoặc báo cáo ngắn:
- Phase/milestone/workstream.
- Deliverable đang làm.
- Branch/PR/commit SHA.
- Việc gần nhất đã hoàn thành và bằng chứng.
- Việc tiếp theo chính xác.
- Dependency, gate, blocker và rủi ro.
- Việc đã xong cần tránh làm lại.

Nếu điểm tiếp tục chưa rõ, ưu tiên điều tra read-only. Chỉ hỏi chủ dự án nếu có xung đột sản phẩm hoặc quyết định phê duyệt thật sự chặn tiến độ.

## 3. Quy tắc vận hành trong phiên

- Tiếp tục từ trạng thái GitHub mới nhất, không dựng lại lịch sử bằng suy đoán.
- Làm việc theo vertical slice và critical path; hạn chế audit không tạo ra hành động sửa/triển khai.
- Trước khi sửa file, đọc bản mới nhất và SHA hiện tại.
- Tạo branch có mục tiêu rõ ràng; commit nhỏ, mô tả rõ.
- Một PR nên giải quyết một deliverable tích hợp; tránh xếp chồng nhiều PR nhỏ phụ thuộc nhau nếu có thể hợp nhất an toàn.
- Mỗi thay đổi có test phù hợp; chạy test và kiểm tra CI trước khi báo PASS.
- Khi thay đổi ảnh hưởng requirement, architecture, data contract hoặc quyết định, cập nhật tài liệu chuẩn cùng thay đổi code.
- Không tạo thêm tài liệu chỉ để tăng số lượng. Mỗi tài liệu mới phải có owner, mục đích, trạng thái và điểm truy cập.
- Ưu tiên sản phẩm chạy được hơn mở rộng các kiểm toán lý thuyết không chặn gameplay.
- Không bỏ qua lỗi vật lý/simulation nghiêm trọng; xử lý theo mức độ ảnh hưởng và critical path.

## 4. Phân biệt trạng thái bằng chứng

Dùng các nhãn sau trong mọi báo cáo:
- **ĐÃ XÁC MINH:** đã kiểm tra trực tiếp bằng source, commit, CI, build hoặc test.
- **ĐÃ DUYỆT:** chủ dự án đã xác nhận rõ quyết định/yêu cầu.
- **ĐỀ XUẤT:** chưa được duyệt; không coi là cam kết.
- **CHƯA XÁC MINH:** chưa có đủ bằng chứng.
- **ĐANG THỰC HIỆN:** có branch/task/commit hoạt động.
- **CHỜ CI:** commit đã push, CI chưa hoàn tất.
- **BỊ CHẶN:** nêu nguyên nhân và điều kiện gỡ blocker.
- **ĐÃ TÍCH HỢP:** có bằng chứng commit trên branch tích hợp.
- **ĐÃ CHẠY ĐƯỢC / ĐÃ CHƠI ĐƯỢC:** phải có bằng chứng runtime riêng; không suy ra từ build hoặc unit test.

Không sử dụng “xong 100%” cho một subsystem nếu acceptance criteria chưa được liệt kê và xác minh.

## 5. Bảo vệ GitHub và lịch sử

- Không force-push, rewrite history hoặc xóa branch có dữ liệu chưa được bảo toàn.
- Không merge/đóng PR nếu chưa được cho phép theo quy chế và quyền phê duyệt hiện hành.
- Không thay đổi base branch của PR một cách tùy tiện.
- Không tạo commit trực tiếp lên `main` trừ khi quy trình dự án đã cho phép rõ.
- Sau mỗi thao tác ghi, đọc lại GitHub để xác minh file/commit/PR thực sự tồn tại.
- Nếu thao tác thất bại, báo thất bại; không mô tả như đã hoàn tất.
- Khi có xung đột SHA/concurrent update, fetch lại và reconcile; không ghi đè mù.

## 6. Handoff bắt buộc cuối mỗi phiên

Cuối mỗi phiên hoặc khi chat sắp dài, cập nhật GitHub nếu có thay đổi có giá trị lâu dài và tạo handoff theo mẫu:

### PROJECT HANDOFF

- **Ngày/giờ:** ISO 8601 + múi giờ nếu biết.
- **Repository:** URL.
- **Phase/milestone:** trạng thái hiện tại.
- **Branch:** tên và HEAD SHA.
- **PR:** số, title, base/head, draft/state, URL.
- **Đã làm:** các thay đổi thực tế.
- **Bằng chứng:** commit, file, test command, CI run URL/status.
- **Chưa làm/chưa xác minh:** nêu rõ.
- **Blockers/rủi ro:** tác động và điều kiện giải quyết.
- **Quyết định đang chờ:** chỉ quyết định thật sự cần chủ dự án.
- **Next actions:** hành động cụ thể, xếp theo thứ tự ưu tiên.
- **Do not repeat:** những phần đã hoàn tất hoặc đã audit.
- **Nguồn cần đọc:** các file và line/section liên quan.

Handoff phải độc lập, đủ để một phiên mới bắt đầu bằng việc đọc GitHub và thực hiện Next actions. Không chỉ viết “tiếp tục công việc trước”.

## 7. Câu lệnh khởi động chuẩn cho phiên mới

Sao chép nguyên khối sau:

> Bạn đang tiếp quản Dự án Hồi Sinh — Football Simulation Game.
>
> Repository chính thức: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
>
> Tuân thủ QLDA-001, QLDA-005 và QLDA-006. Hãy đọc README, Project Source of Truth, Session Continuity Protocol, báo cáo trạng thái, sổ quyết định, roadmap và tài liệu chuyên môn liên quan. Sau đó kiểm tra trực tiếp GitHub: main HEAD, branches, PRs, commit SHAs và CI mới nhất.
>
> Chủ dự án đã giao quyền chủ động định hướng kỹ thuật, kiến trúc, thứ tự và tổ chức triển khai để hoàn thiện game theo tầm nhìn ban đầu. Không hỏi lại các quyết định kỹ thuật thông thường; tự chọn phương án tốt nhất, ghi lại lý do và triển khai. Chỉ hỏi khi có quyết định sản phẩm thực sự chưa thể suy ra hoặc thay đổi một quyết định đã duyệt.
>
> Ưu tiên vertical slice gameplay có thể build, chạy và chơi được; không sa đà audit không tạo ra tiến độ sản phẩm. Không tuyên bố build/test/integration/playable nếu thiếu bằng chứng. Không làm lại phần đã hoàn tất. Cuối phiên cập nhật tài liệu chuẩn và PROJECT HANDOFF đầy đủ.

## 8. Khi không thể truy cập nguồn

Nếu GitHub, connector, Project file hoặc tài liệu không truy cập được:
- Nêu rõ nguồn nào bị thiếu.
- Không tự tạo SHA, trạng thái PR, CI hoặc nội dung file.
- Tiếp tục phần việc độc lập, rủi ro thấp nếu có thể.
- Ghi blocker và yêu cầu phục hồi đúng nguồn cần thiết.
