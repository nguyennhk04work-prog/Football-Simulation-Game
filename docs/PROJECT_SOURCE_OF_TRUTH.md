# QLDA-005 — Project Source of Truth

- **Mã tài liệu:** QLDA-005
- **Phiên bản:** 1.0.0
- **Trạng thái:** ĐỀ XUẤT BAN HÀNH — cần chủ dự án xác nhận
- **Ngày lập:** 2026-12-23
- **Phạm vi:** Toàn bộ Football Simulation Game, mọi repository branch/PR và mọi phiên ChatGPT thuộc Dự án Hồi Sinh.

## 1. Mục đích và hiệu lực

Tài liệu này tạo một điểm vào thống nhất cho mọi phiên làm việc, kể cả khi dự án được tiếp tục qua hàng trăm hoặc hàng nghìn phiên chat. Mục tiêu là giảm phụ thuộc vào lịch sử hội thoại, ngăn mất quyết định, tránh làm lại và bảo đảm mọi phiên đều tiếp tục từ trạng thái GitHub có thể kiểm chứng.

QLDA-005 **không thay thế** QLDA-001, sổ đăng ký quyết định hoặc quyết định đã duyệt. Khi có mâu thuẫn, áp dụng thứ tự ưu tiên trong QLDA-001. Các tài liệu mới này chỉ được coi là quy trình chính thức sau khi chủ dự án xác nhận.

## 2. Định danh và nguồn chính thức

- **Tên sản phẩm:** Football Simulation Game (Dự án Hồi Sinh).
- **Repository:** https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- **Default branch:** `main`.
- **Ngôn ngữ làm việc/tài liệu:** Tiếng Việt.
- **Nền tảng mục tiêu:** PC.
- **Định hướng sản phẩm:** Game bóng đá 3D, simulation-first, offline-first, có chiều sâu chiến thuật và thế giới bóng đá dài hạn.

Nguồn sự thật theo từng loại thông tin:

| Loại thông tin | Nguồn bắt buộc |
|---|---|
| Quyết định sản phẩm đã duyệt | `docs/SO_DANG_KY_QUYET_DINH.md` và xác nhận rõ của chủ dự án |
| Yêu cầu, kiến trúc, thiết kế | Tài liệu chuẩn hiện hành trong `docs/` |
| Source code, branch, commit, PR | GitHub repository |
| Build, test, CI | Kết quả chạy thực tế và GitHub Actions |
| Dữ liệu đầu vào | File gốc, provenance, schema và trạng thái xác minh |
| Ý định/ngữ cảnh chưa được ghi nhận | Lịch sử hội thoại có thể truy cập; phải hợp nhất vào tài liệu nếu có giá trị lâu dài |

Không có phiên chat nào được phép tự nhận là nguồn sự thật duy nhất.

## 3. Tầm nhìn sản phẩm — không được thu hẹp tùy tiện

Xây dựng một game bóng đá 3D trên PC, ưu tiên mô phỏng chân thực và chơi offline. Kết quả trận đấu phải phát sinh từ năng lực và đặc điểm cầu thủ, thể lực, nhận thức, quyết định AI, chiến thuật tập thể, tương tác bóng/người và luật thi đấu — không phải chỉ từ animation hoặc các đoạn script định sẵn.

Phạm vi tầm nhìn đã ghi nhận trong tài liệu dự án:

- Match simulation có chiều sâu: chuyển động, xử lý bóng, chuyền, sút, đỡ bóng, tranh chấp, va chạm, thủ môn, luật và trọng tài.
- AI cầu thủ có nhận thức, quan sát, ghi nhớ, đánh giá tình huống, ra quyết định và thực thi hành động.
- AI tập thể và chiến thuật: đội hình, vai trò, build-up, pressing, defensive block, chuyển trạng thái và triết lý HLV.
- Thể lực, mệt mỏi, chấn thương, thay người, thống kê và tác động xuyên suốt trận/mùa.
- Thế giới bóng đá: cầu thủ, HLV, CLB, giải đấu, mùa giải, lịch thi đấu, sự nghiệp, phát triển và quản lý.
- Định danh cầu thủ/HLV ổn định; card/profile theo mùa tách khỏi identity dài hạn.
- Có mùa thẻ cầu thủ và HLV; Manager ID ổn định; Manager Season Profile riêng theo mùa và nhiệm kỳ tại CLB.
- Các chế độ chơi, nội dung và kinh tế Box Draw/free-to-play theo tài liệu sản phẩm đã duyệt.
- Offline-first: gameplay cốt lõi và save/load không phụ thuộc Internet.
- Tiếng Việt là ngôn ngữ chính.

Không tự ý loại bỏ các mode, hệ thống thẻ, chiều sâu mô phỏng hoặc mục tiêu offline để làm tiến độ có vẻ nhanh hơn. Có thể chia release thành prototype, vertical slice, alpha, beta và release; chia giai đoạn không đồng nghĩa hủy phạm vi sản phẩm.

## 4. Nguyên tắc sản phẩm và kiến trúc

1. **Simulation-first:** simulation là nguồn sự thật; animation, UI và presentation không tự quyết định kết quả.
2. **Offline-first:** trận đấu và tiến trình lõi hoạt động offline.
3. **Data-driven:** dữ liệu cầu thủ/HLV/CLB/giải/mùa/chiến thuật có schema, version, validation và provenance.
4. **Stable identity:** ID dài hạn không bị thay bằng tên, số áo hoặc card mùa.
5. **Seasonal profile:** dữ liệu theo mùa/nhiệm kỳ không ghi đè identity gốc.
6. **Modular:** Domain và Simulation độc lập tương đối với engine; engine integration qua adapter.
7. **Testable:** fixed timestep phù hợp, seed/log có thể tái hiện, scenario tests và benchmark.
8. **Save compatibility:** save schema có version và migration.
9. **Evidence-led:** không chuyển trạng thái thành hoàn tất nếu thiếu bằng chứng.
10. **Vertical-slice delivery:** ưu tiên một lát gameplay tích hợp có thể chạy và kiểm chứng hơn nhiều primitive rời rạc.

### Công nghệ

- Hướng prototype Unreal Engine 5.9, C++ và Blueprint đã được ghi nhận trong các tài liệu/biên bản gần nhất; Unity là phương án dự phòng.
- Engine cuối cùng chưa được khóa. Phải xác minh ADR và sổ quyết định trước khi coi bất kỳ lựa chọn nào là quyết định cuối.
- C++ engine-independent simulation core hiện có trong `Source/FootballSimCore/`.
- Không được tuyên bố đã có Unreal project, game executable hoặc playable build khi chưa có file/build/run evidence.

## 5. Trạng thái hiện trạng — snapshot đã kiểm tra 2026-12-23

**Mốc repository:** `main` tại commit `49773f7f51d3a85d21612cf36a34d1d087d45bf5` khi bắt đầu lập bộ tài liệu này.

Đã xác minh từ GitHub tree/README:
- Repository tồn tại, private, default branch `main`.
- Có CMake project và C++ simulation core trong `Source/FootballSimCore/`.
- Có test suites cho player motion, ball motion, collision, ball-player contact, ball interaction/foot action và world step.
- Có GitHub Actions workflow cho C++ core tests và measurement contract tests.
- README hiện mô tả rõ các phần physics là primitive độc lập, chưa phải gameplay hoàn chỉnh.

Chưa có bằng chứng trong tree `main` tại snapshot:
- Unreal `.uproject`, game Content/Config hoặc Unreal runtime integration.
- Bản build game cài/chạy được hoặc packaged executable.
- Một trận đấu hoàn chỉnh có đội bóng, AI, luật, bàn thắng, đồng hồ và kết quả.
- Career/season loop, save/load gameplay, UI/graphics/audio hoàn chỉnh.

Các PR physics đang mở và có quan hệ phụ thuộc/chaining. Ví dụ PR #31 là draft, base vào branch của PR #30; không được coi là tích hợp vào `main`. Danh sách PR, trạng thái và CI phải được kiểm tra trực tiếp mỗi phiên; không dùng snapshot này như trạng thái vĩnh viễn.

**Kết luận trạng thái:** dự án có nền tảng tài liệu, C++ physics/simulation primitives và CI; chưa có playable football game được xác minh. Trạng thái này không phủ nhận công sức đã làm, nhưng phải giữ đúng ranh giới giữa nền tảng kỹ thuật và sản phẩm chơi được.

## 6. Cách đo tiến độ

Không dùng một phần trăm tổng thể thiếu cơ sở. Báo cáo theo deliverable và bằng chứng:

- **Designed:** đặc tả/decision được ghi nhận.
- **Implemented:** code/data đã tồn tại trên branch cụ thể.
- **Built:** build thành công trên môi trường cụ thể.
- **Tested:** test cụ thể chạy thành công.
- **Integrated:** đã vào branch tích hợp được chỉ định.
- **Runnable:** chạy được trên môi trường mục tiêu.
- **Playable:** người chơi có thể thực hiện vòng gameplay có ý nghĩa.
- **Accepted:** đạt acceptance criteria sản phẩm đã duyệt.

CI pass chỉ chứng minh các job đã chạy. Nó không tự chứng minh tính chân thực bóng đá, domain validity, hiệu năng mục tiêu hoặc playable status.

## 7. Quyền tự chủ triển khai và ranh giới phê duyệt

Chủ dự án đã giao quyền chủ động định hướng kỹ thuật, kiến trúc, thứ tự công việc và tổ chức triển khai để hoàn thiện game đúng tầm nhìn ban đầu.

Vì vậy, người thực hiện được tự quyết các công việc kỹ thuật thông thường: phân rã task, chọn cấu trúc module, refactor nội bộ, viết test, sửa lỗi, chọn cách triển khai tương thích và ưu tiên critical path.

Vẫn phải giữ các gate sau:
- Không tự ý thay đổi tầm nhìn/phạm vi sản phẩm đã duyệt.
- Không biến proposal thành quyết định sản phẩm đã duyệt.
- Không thay đổi quyết định chính thức hoặc schema/data contract đã duyệt mà không có quy trình thay đổi.
- Không merge/đóng PR, force-push hoặc xóa lịch sử nếu chưa có quyền/ủy quyền rõ ràng theo quy chế hiện hành.
- Chỉ hỏi chủ dự án khi có lựa chọn sản phẩm thực sự ảnh hưởng trải nghiệm/phạm vi/chi phí và không thể suy ra từ tài liệu.

## 8. Bộ tài liệu điều phối bắt buộc

- `README.md`: cổng vào repository.
- `docs/PROJECT_SOURCE_OF_TRUTH.md` (tài liệu này): bản đồ nguồn sự thật và trạng thái nền.
- `docs/SESSION_CONTINUITY_PROTOCOL.md`: quy trình mọi phiên phải tuân thủ.
- `docs/PRODUCT_EXECUTION_ROADMAP.md`: trình tự phát triển và acceptance gates.
- `docs/BAO_CAO_TRANG_THAI_DU_AN.md`: snapshot vận hành cập nhật theo bằng chứng.
- `docs/SO_DANG_KY_QUYET_DINH.md`: trạng thái phê duyệt.
- `docs/NHAT_KY_THAY_DOI.md`: lịch sử thay đổi.
- `docs/DANH_MUC_TAI_LIEU.md`: chỉ mục tài liệu.

Nếu thông tin lặp lại, tài liệu chuyên biệt giữ chi tiết; tài liệu này chỉ định tuyến và tóm lược. Khi cập nhật trạng thái, phải ghi ngày và commit/PR/CI tương ứng.

## 9. Quy tắc thay đổi tài liệu chuẩn

Mọi thay đổi phải:
1. Kiểm tra tài liệu và quyết định liên quan.
2. Giữ mã tài liệu ổn định; tăng phiên bản theo QLDA-001.
3. Ghi ngày, trạng thái, lý do và tài liệu ảnh hưởng.
4. Cập nhật danh mục và nhật ký khi cần.
5. Kiểm tra liên kết và tính nhất quán.
6. Ghi commit/PR và bằng chứng CI nếu có.

Không âm thầm xóa lịch sử. Tài liệu hết hiệu lực phải được đánh dấu ĐÃ THAY THẾ và dẫn tới tài liệu thay thế.
