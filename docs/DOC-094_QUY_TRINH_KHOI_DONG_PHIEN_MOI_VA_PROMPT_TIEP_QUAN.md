# DOC-094 — Quy trình khởi động phiên mới và câu lệnh tiếp quản dự án

- **Mã tài liệu:** DOC-094
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐỀ XUẤT QUY TRÌNH SỬ DỤNG — KHÔNG THAY THẾ QLDA-001
- **Ngày lập:** 2026-12-23
- **Phạm vi:** Mọi phiên ChatGPT tiếp quản hoặc tiếp tục dự án Football Simulation Game.

## 1. Mục đích

Tạo một quy trình khởi động thống nhất để phiên làm việc mới xác minh được trạng thái thực tế, tìm đúng điểm tiếp tục, tránh làm trùng hoặc bỏ sót công việc, bảo toàn quyết định đã duyệt và bàn giao được cho phiên tiếp theo.

DOC-094 là hướng dẫn vận hành. Khi có khác biệt, QLDA-001, sổ quyết định và tài liệu chuẩn đã duyệt có quyền ưu tiên theo thứ tự quy định trong QLDA-001.

## 2. Nguyên tắc nguồn sự thật

Không có một nguồn đơn lẻ trả lời được mọi loại câu hỏi. Phải dùng đúng nguồn cho đúng loại thông tin:

1. **GitHub source code, branch, commit, PR, CI:** bằng chứng về trạng thái triển khai và kiểm thử thực tế.
2. **Sổ đăng ký quyết định:** nguồn chuẩn để xác định quyết định nào đã được người dùng duyệt, còn mở, bị thay thế hoặc bị hủy.
3. **Tài liệu chuẩn trong `docs/`:** nguồn chuẩn về yêu cầu, kiến trúc, đặc tả, quy trình và trạng thái tài liệu.
4. **Project files/workbooks/dữ liệu được cung cấp:** nguồn dữ liệu đầu vào; phải xác minh phiên bản, cấu trúc và việc đồng bộ lên GitHub.
5. **Lịch sử hội thoại:** nguồn bổ sung để truy tìm ý định, trao đổi, phê duyệt và ngữ cảnh chưa được ghi vào tài liệu. Không mặc định phiên mới có quyền truy cập toàn bộ lịch sử chat cũ.

Khi có mâu thuẫn:
- Áp dụng thứ tự ưu tiên trong QLDA-001.
- Trạng thái code phải được xác minh bằng branch/commit/PR/CI, không suy ra từ lời kể.
- Trạng thái phê duyệt phải dựa trên xác nhận rõ ràng của người dùng và sổ quyết định; không suy ra từ việc AI đã đề xuất hoặc tự triển khai.
- Không tự hợp nhất hai tài liệu đã duyệt nếu chúng mâu thuẫn; ghi nhận xung đột và xin quyết định.

## 3. Quy trình bắt buộc khi khởi động phiên mới

### Bước 1 — Nạp quy tắc quản trị
Đọc tối thiểu:
- `README.md`
- `docs/QUY_CHE_QUAN_LY_DU_AN.md`
- `docs/BAO_CAO_TRANG_THAI_DU_AN.md`
- `docs/SO_DANG_KY_QUYET_DINH.md`
- `docs/ROADMAP.md`
- `docs/DANH_MUC_TAI_LIEU.md`
- `docs/NHAT_KY_THAY_DOI.md`
- Tài liệu chuyên môn trực tiếp liên quan đến hạng mục tiếp tục.

Không chỉ đọc phần đầu tài liệu nếu trạng thái mới nhất nằm ở phần cuối.

### Bước 2 — Kiểm tra GitHub trực tiếp
Kiểm tra và ghi nhận:
- Repository, quyền truy cập, default branch và HEAD commit.
- Danh sách branch có liên quan; không chỉ nhìn nhánh `main`.
- Các PR đang mở, đặc biệt PR draft, PR đang chờ review hoặc CI.
- PR gần nhất: base/head branch, head SHA, trạng thái merge, CI/checks, review comments và changed files.
- Commit mới nhất trên nhánh liên quan và các thay đổi kể từ mốc đã ghi trong báo cáo trạng thái.
- Working tree/local changes nếu công cụ môi trường cho phép kiểm tra.

Không được coi PR draft là đã merge; không được coi commit trên branch riêng là đã có trên `main`; không được suy ra CI PASS chỉ từ nội dung PR.

### Bước 3 — Đối chiếu lịch sử và quyết định
- Tìm các xác nhận duyệt, yêu cầu thay đổi, điểm dừng và hướng dẫn bàn giao trong ngữ cảnh hội thoại có thể truy cập.
- Đối chiếu với sổ quyết định và nhật ký thay đổi.
- Nếu không truy cập được toàn văn một cuộc trò chuyện, file hoặc nguồn nào, nêu rõ giới hạn; không tuyên bố đã đọc toàn bộ.
- Phân loại từng nội dung là ĐÃ DUYỆT, ĐỀ XUẤT, GIẢ ĐỊNH, CHƯA XÁC MINH, ĐANG THỰC HIỆN hoặc ĐÃ XÁC MINH.

### Bước 4 — Lập bảng đối chiếu điểm tiếp tục
Trước khi code hoặc sửa tài liệu, lập tóm tắt:
- Phase / milestone / workstream hiện tại.
- PR và branch đang hoạt động.
- Commit SHA làm căn cứ.
- Hạng mục gần nhất đã hoàn tất và bằng chứng.
- Hạng mục đang dở và việc tiếp theo chính xác.
- Các gate đang chờ: người dùng duyệt, review, CI, test, benchmark hoặc validation.
- Các lỗi, rủi ro, mâu thuẫn và việc tồn đọng.
- Các mục đã hoàn tất để tránh làm lại.

Nếu các nguồn không đủ để xác định duy nhất điểm tiếp tục, phải dừng trước thay đổi có rủi ro và hỏi đúng một câu làm rõ quan trọng nhất. Không tự chọn một phase hoặc PR theo phỏng đoán.

## 4. Rà soát toàn diện — không đồng nghĩa làm lại từ đầu

Rà soát theo lớp và có truy vết:
- Yêu cầu và quyết định: thiếu, mâu thuẫn, chưa được duyệt.
- Tài liệu: sai phiên bản, liên kết hỏng, thiếu mã/trạng thái, thông tin lỗi thời.
- Kiến trúc và tích hợp: ownership, dependency, API, schema, lifecycle và ranh giới module.
- Source code: correctness, edge cases, numerical stability, error handling, determinism và maintainability.
- Tests/CI: coverage thực tế, test âm, regression, compiler/platform matrix và tính tái lập.
- Dữ liệu: identity, provenance, schema, versioning, migration, validation và quyền sử dụng.
- Mô phỏng bóng đá: tính nhất quán vật lý, hành vi cầu thủ, AI nhận thức/ra quyết định, chiến thuật, luật, hiệu năng và khả năng hiệu chuẩn.
- Sản phẩm: build, runtime, UX, save/load, offline behavior và tích hợp engine.

Với mỗi phát hiện, ghi: ID hoặc vị trí, bằng chứng, mức độ nghiêm trọng, ảnh hưởng, nguyên nhân gốc (nếu xác định được), phương án và trạng thái. Phân biệt lỗi đã tái hiện với nghi vấn chưa xác minh.

Không mở rộng phạm vi vô hạn trong mỗi lượt. Ưu tiên rủi ro cao, dependency đang chặn và công việc trên critical path; duy trì backlog các phát hiện còn lại.

## 5. Quy tắc triển khai và bảo vệ repository

- Tiếp tục trên đúng branch/PR/workstream đang hoạt động, trừ khi có lý do và kế hoạch chuyển nhánh rõ ràng.
- Không ghi đè, force-push, merge, đóng PR hoặc thay đổi quyết định đã duyệt nếu chưa được cho phép.
- Trước khi sửa, đọc phiên bản mới nhất của file và kiểm tra SHA để tránh ghi đè thay đổi mới.
- Chia thay đổi thành lát nhỏ, có test tương ứng; ưu tiên additive và backward-compatible khi phù hợp.
- Chạy đúng build/test/CI cần thiết; ghi chính xác lệnh, kết quả và phạm vi test.
- CI pass chỉ chứng minh các job/test đã chạy đạt; không tự động chứng minh scientific validity, gameplay realism, production readiness hoặc domain approval.
- Không đưa proposal, fixture tổng hợp, draft schema hoặc test-only behavior thành production contract khi chưa được duyệt.
- Cập nhật tài liệu, danh mục, nhật ký, báo cáo trạng thái và PR description khi thay đổi làm ảnh hưởng chúng.
- Sau mỗi thao tác ghi GitHub, xác minh commit/file/PR thực sự tồn tại.
- Nếu không có quyền hoặc công cụ không hỗ trợ thao tác, nêu rõ và cung cấp nội dung sẵn sàng áp dụng; không tuyên bố đã ghi.

## 6. Bàn giao bắt buộc sau mỗi phản hồi

Cuối **mọi phản hồi liên quan đến dự án**, phải có khối `PROJECT HANDOFF` đủ độc lập để sao chép sang phiên mới.

Khối bàn giao tối thiểu gồm:
1. Repository và ngày/giờ cập nhật.
2. Phase, milestone, workstream.
3. Branch, PR, trạng thái PR và commit SHA đã xác minh.
4. Việc đã làm trong lượt này.
5. File/code/CI đã thay đổi và bằng chứng.
6. Kiểm thử đã chạy, kết quả, kiểm thử chưa chạy.
7. Gate, rủi ro, lỗi và câu hỏi đang chờ.
8. Việc tiếp theo — ghi bằng hành động cụ thể, theo thứ tự.
9. Những việc tuyệt đối không làm lại hoặc không được tự ý thay đổi.
10. Các nguồn chưa truy cập được hoặc thông tin còn chưa xác minh.

Quy tắc độ tin cậy:
- Gắn nhãn **ĐÃ XÁC MINH**, **CHƯA XÁC MINH**, **ĐỀ XUẤT**, **CHỜ DUYỆT** hoặc **CHỜ CI**.
- Không ghi “hoàn thành”, “đã merge”, “CI pass” hoặc “đã cập nhật GitHub” nếu không có bằng chứng.
- Nếu không có thay đổi code/repository trong lượt này, ghi rõ.
- Bản bàn giao trong chat không thay thế nghĩa vụ cập nhật tài liệu chính thức theo QLDA-001.
- Nếu không thể đồng bộ GitHub, vẫn phải xuất handoff trong chat và ghi rõ chưa đồng bộ.

## 7. Câu lệnh khởi động phiên mới — bản chuẩn

Sao chép nguyên khối dưới đây vào phiên ChatGPT mới:

> **NẠP DỰ ÁN VÀ TIẾP QUẢN CÔNG VIỆC**
>
> Dự án: Football Simulation Game  
> Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
>
> Hãy tiếp quản dự án theo QLDA-001 và DOC-094. Trước khi làm bất kỳ thay đổi nào:
>
> 1. Đọc README, quy chế quản lý, báo cáo trạng thái, sổ quyết định, roadmap, danh mục tài liệu, nhật ký thay đổi và các tài liệu chuyên môn liên quan.
> 2. Kiểm tra trực tiếp GitHub: default branch/HEAD, các branch liên quan, commit gần nhất, tất cả PR đang mở có liên quan (kể cả draft), base/head SHA, trạng thái merge, checks/CI, review comments và changed files. Không chỉ kiểm tra `main`.
> 3. Đọc các Project files và lịch sử hội thoại trước trong phạm vi thực sự được cung cấp/truy cập. Phân biệt nội dung đã được duyệt với đề xuất. Nếu không truy cập được nguồn nào, nói rõ; tuyệt đối không giả vờ đã đọc.
> 4. Đối chiếu các nguồn để xác định đúng phase, milestone, PR, branch, commit, điểm dừng, công việc đã hoàn tất, công việc dang dở, gate đang chờ và việc tiếp theo. GitHub xác nhận trạng thái code; sổ quyết định xác nhận trạng thái phê duyệt; tài liệu chuẩn xác nhận yêu cầu và thiết kế.
> 5. Rà soát toàn diện dự án để tìm sai sót/thiếu sót về yêu cầu, kiến trúc, code, dữ liệu, mô phỏng vật lý, AI, gameplay, tích hợp, test/CI, hiệu năng và tài liệu. Không làm lại từ đầu; không lặp lại việc đã hoàn tất. Ghi phát hiện có bằng chứng, mức độ ưu tiên và hướng xử lý.
> 6. Tiếp tục đúng điểm dừng gần nhất trên branch/PR phù hợp. Tuân thủ quyết định đã duyệt; không tự phê duyệt proposal, không merge/force-push/đóng PR hoặc thay đổi quyết định nếu chưa được phép. Triển khai từng lát nhỏ, kiểm thử và xác minh kết quả.
> 7. Cập nhật các tài liệu chuẩn bị ảnh hưởng, nhật ký thay đổi, danh mục và báo cáo trạng thái theo QLDA-001. Sau thao tác GitHub, xác minh commit và nội dung thực tế.
> 8. Báo cáo tiến độ bằng tiếng Việt dễ hiểu, nêu rõ việc đã làm, kết quả, ý nghĩa, rủi ro và việc tiếp theo. Không khẳng định điều chưa được kiểm chứng.
> 9. **BẮT BUỘC:** Cuối mỗi phản hồi liên quan đến dự án, tạo khối PROJECT HANDOFF theo DOC-094 để có thể sao chép nguyên văn sang phiên mới. Handoff phải ghi branch/PR/commit SHA, phase/milestone, thay đổi, test, gate, vấn đề còn mở và bước tiếp theo cụ thể. Nếu chưa đồng bộ GitHub, ghi rõ.
>
> Bắt đầu bằng việc nạp và đối chiếu trạng thái; trình bày kết quả xác minh và các phát hiện ưu tiên trước khi thực hiện thay đổi có rủi ro. Chủ động triển khai các công việc đã được duyệt và nằm trong phạm vi cho phép.

## 8. Mẫu PROJECT HANDOFF

Dùng cấu trúc sau ở cuối mỗi phản hồi:

```text
PROJECT HANDOFF
Project: Football Simulation Game
Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
Snapshot time:
Phase / Milestone / Workstream:
Branch:
PR:
PR status:
Verified HEAD / commit SHA:

Completed this turn:
- ...

Files/code changed:
- ...

Tests / CI:
- Passed:
- Failed:
- Not run:

Current blockers / risks / pending approvals:
- ...

Next actions (ordered):
1. ...
2. ...

Do not repeat / do not change without approval:
- ...

Sources not accessible / facts not verified:
- ...

GitHub sync:
- Updated: ...
- Commit: ...
- Or: NOT SYNCED — reason ...
END PROJECT HANDOFF
```

## 9. Ví dụ trạng thái tại thời điểm lập tài liệu

Tại thời điểm 2026-12-23, lần kiểm tra GitHub trong phiên lập DOC-094 ghi nhận PR #18 có tiêu đề “DOC-100 Phase D11: restitution in oblique mixed target network”, đang OPEN và DRAFT, chưa merge; head branch là `feat/doc100-phase-d11-restitution-mixed-network`, head SHA `8a535bf5f1d389db1e9e5b985b9a671bcdaae2c6`. PR mô tả GCC, Clang và MSVC CI đang chờ. Đây là snapshot theo thời điểm, không phải trạng thái vĩnh viễn; mọi phiên mới phải truy vấn GitHub lại.

Không suy ra Phase D11 là phase tổng thể duy nhất của toàn bộ dự án nếu roadmap hoặc các workstream khác cho thấy phạm vi khác. Ghi rõ phase của workstream đang xử lý.

## 10. Giới hạn và cách xử lý lịch sử hội thoại

ChatGPT có thể không tự truy cập toàn văn mọi cuộc trò chuyện khác trong cùng Project. Vì vậy:
- Không yêu cầu AI khẳng định đã đọc toàn bộ chat cũ nếu không có nội dung thực tế.
- Dùng tài liệu chuẩn và handoff trên GitHub làm cầu nối bền vững.
- Khi một quyết định chỉ có trong chat mà chưa vào sổ quyết định, tìm lại bằng chứng hội thoại nếu có thể; nếu không, ghi là chưa xác minh và hỏi người dùng, không tự biến thành quyết định.
- Khuyến nghị người dùng giữ nguyên khối handoff cuối phiên và dán vào phiên mới khi cần; đây là phương án dự phòng, không thay thế hồ sơ GitHub.

## 11. Lịch sử phiên bản

| Phiên bản | Ngày | Nội dung | Trạng thái |
|---|---|---|---|
| 1.0.0 | 2026-12-23 | Tạo quy trình khởi động phiên mới, kiểm tra GitHub nhiều nhánh/PR, rà soát có truy vết, handoff bắt buộc và câu lệnh chuẩn | ĐỀ XUẤT QUY TRÌNH SỬ DỤNG |
