# QLDA-005 — Nhật ký thay đổi dự án

- **Mã tài liệu:** QLDA-005
- **Phiên bản:** 1.8.41
- **Trạng thái:** ĐANG THEO DÕI
- **Ngày cập nhật:** 2026-12-22

| Ngày | Mã thay đổi | Hạng mục | Nội dung | Trạng thái |
|---|---|---|---|---|
| 2026-12-22 | CHG-001 | Nền tảng dự án | Tạo bộ tài liệu nền: tầm nhìn, gameplay, kiến trúc, dữ liệu và lộ trình | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-002 | Đánh giá engine | Thêm so sánh Unreal/Unity và đề xuất Unreal Engine 5.9 cho prototype; chưa khóa engine | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-003 | Prototype | Thêm kế hoạch prototype, hướng dẫn môi trường Windows, .gitignore và Git LFS | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-004 | Quản trị | Ban hành quy chế ba lớp, sổ đăng ký quyết định, quy chuẩn mã/phiên bản và báo cáo trạng thái | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-005 | Rà soát và hợp nhất đợt 1 | Bổ sung mã DOC-001 đến DOC-008; tạo danh mục DOC-009 và báo cáo rà soát DOC-010; cập nhật trạng thái và README. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-006 | Hợp nhất lộ trình toàn diện | Cập nhật lộ trình 10 giai đoạn; bổ sung PSCIS, Player DNA, AI nhận thức, Box Draw và kinh tế cày chay; ghi DEC-014 đến DEC-026 ở trạng thái đề xuất; tạo DOC-011 đến DOC-013. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-007 | Rà soát workbook nền tảng dữ liệu V1 | Người dùng duyệt phạm vi rà soát toàn bộ 16 sheet. Đã kiểm tra cấu trúc/nội dung, đối chiếu DOC-004/011/012 và lập DOC-014. Không sửa workbook, không chốt schema và không thay đổi trạng thái DEC. | ĐÃ GHI NHẬN |\n| 2026-12-22 | CHG-008 | AUD-001 — bản đồ thực thể và định danh | Đọc lại tài liệu chuẩn và workbook sheet 02; lập DOC-015 với phương án identity/profile/registration/competition/match/card, quy tắc PK/FK và 7 câu hỏi chờ người dùng duyệt. Chưa sửa DOC-004 hoặc workbook, chưa thay đổi quyết định. | ĐÃ GHI NHẬN |\n| 2026-12-22 | CHG-009 | Xác nhận Q-001 trong AUD-001 | Người dùng chọn phương án C: profile mùa làm nền; profile theo giải chỉ tạo khi cần, tham chiếu profile mùa và lưu phần khác biệt. Cập nhật DOC-015 v0.1.1 và DOC-005; Q-002 đến Q-007 vẫn mở. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-010 | Xác nhận Q-002 trong AUD-001 | Người dùng chọn phương án A: giữ NationalTeam và các quan hệ dữ liệu nền trong V1; gameplay đội tuyển triển khai sau. Cập nhật DOC-015, DOC-005, DOC-009 và nhật ký; không sửa DOC-004/workbook, không thay đổi quyết định gameplay. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-011 | Xác nhận Q-003 trong AUD-001 | Người dùng chọn phương án A: tạo Stadium ID và metadata định danh/địa điểm tối thiểu trong data foundation V1; asset 3D/trình diễn để giai đoạn sau. Cập nhật DOC-015, DOC-005, DOC-009 và nhật ký; chưa sửa DOC-004/workbook. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-012 | AUD-001 — làm rõ Q-004 | Bổ sung phương án SaveProfile đại diện một slot tiến trình offline, CardInventory thuộc SaveProfile, kèm metadata version/revision và nguyên tắc backup/restore. Đây là đề xuất chờ người dùng xác nhận, không thay đổi DEC-003/DEC-018. Cập nhật DOC-015 v0.1.4 và DOC-009; chưa sửa DOC-004/workbook. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-013 | Xác nhận Q-004 trong AUD-001 | Người dùng chọn phương án A: SaveProfile là một slot tiến trình offline độc lập; hỗ trợ nhiều slot; CardInventory thuộc SaveProfile; backup/restore phải bảo toàn ID/revision và chống nhân đôi phần thưởng. Cập nhật DOC-015 v0.1.5, DOC-009, DOC-005; Q-005 đến Q-007 vẫn mở. Không thay đổi DEC-003/DEC-018; chưa sửa DOC-004/workbook. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-014 | Xác nhận Q-005 trong AUD-001 | Người dùng chọn phương án A: PK nội bộ opaque ID; mã hiển thị và external/source ID tách riêng; UUIDv7/ULID để bước schema quyết định. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-015 | Duyệt gói tổng hợp và hoàn tất AUD-001 | Người dùng duyệt toàn bộ đề xuất mặc định, không ngoại lệ. Xác nhận Q-006 CardVariant chung với XOR; Q-007 MatchParticipant hỗ trợ Club/NationalTeam. Duyệt DEC-012, DEC-014–026 và nguyên tắc kiến trúc; DEC-013 cùng thông số định lượng/engine cuối/schema vật lý tiếp tục chờ prototype hoặc thiết kế kỹ thuật. Cập nhật DOC-015, DOC-004, DOC-003, DOC-011–013, QLDA-002, DOC-005 và DOC-009. | ĐÃ GHI NHẬN |\n| 2026-12-22 | CHG-016 | AUD-002 — rà soát từ điển thuộc tính Player DNA | Người dùng duyệt tiếp tục AUD-002. Kiểm tra workbook V1.1: 88 thuộc tính/9 nhóm; 88/88 dòng dùng định nghĩa và phân biệt chung; phát hiện lệch taxonomy nhóm phong độ, trộn năng lực/trạng thái/rủi ro và các cụm chồng lấn cần test. Tạo DOC-016 v0.1.0 và workbook V1.2 chỉ bổ sung sheet rà soát; chưa sửa/gộp/xóa thuộc tính hoặc chốt thang đo/OVR. | ĐÃ GHI NHẬN |\n| 2026-12-22 | CHG-017 | AUD-002 — bản nháp chuẩn hóa nhóm Kỹ thuật | Soạn định nghĩa thao tác, ranh giới thuộc tính, phân lớp, chiều giá trị, subsystem và scenario test cho 19 thuộc tính Kỹ thuật. Tạo DOC-016 v0.2.0 và workbook V1.3 sheet 18; giữ nguyên sheet 04 gốc. Mọi nội dung là đề xuất chờ duyệt/kiểm thử; chưa chốt thang 0–99, OVR hoặc công thức gameplay. | ĐÃ GHI NHẬN |

## Commit liên quan CHG-005
- DOC-001: `6d97ed6255ab3150f2298cf1fceadaeb8c6ce3ee`
- DOC-002: `7229824327501ebd18e6128ceb8a039b1fbfe005`
- DOC-003: `7e3addd5fc81500df3a5b32323e2b8ffb145924f`
- DOC-004: `67f26fa5bdf1cdb60b05084bb8dc7de6f2474f92`
- DOC-005: `8145eb6b544f6bfa6f01cfd6f6ebf8913a77e91e`
- DOC-006: `3d7dc511b3bcab878797929a2ef278b4ca59aaca`
- DOC-007: `56252d8af353c01eb6274f4d5be7d197151cc18d`
- DOC-008: `424830638d2a9e82bd90fbdf8661d574fd474cc8`
- DOC-009: `dedae18017b964a56c9234807dcb0045ddc16d5b`
- DOC-010: `68bc030591657c8c6b138c8d3f2f6342a08f28eb`
- DOC-009 — đồng bộ phiên bản tự tham chiếu trong danh mục: `e4941ff1bb0cd2b67b4d85dd1f704ccecefd9451`
- QLDA-004 — cập nhật báo cáo trạng thái: `d9aa38c59d9d74b40debf3fd1948fd6d9804b640`
- README — liên kết danh mục và báo cáo rà soát: `fb5149f144aeec5aa5b1a79152bf17bb459f6ab4`
- QLDA-005 — commit của lần cập nhật nhật ký hiện tại được lưu trong lịch sử Git; không tự tham chiếu SHA của chính commit này.

## Commit liên quan CHG-006
- DOC-004 — mô hình dữ liệu: `6fbb825a7bc2cf096edef3be4b1d9e06dad4fc81`
- DOC-002 — gameplay systems: `4635de1a8928faf59a93f265d750d5c1990e9895`
- DOC-003 — technical architecture: `c1c20bc8581ad2f992230445e579aea1e3e44fd3`
- DOC-011 — PSCIS/Player DNA: `f42b897a92dd5b8b705d0074179b48a61c7dbf42`
- DOC-012 — AI nhận thức: `d314018190c164688ac11236e93111c006a35e73`
- DOC-013 — kinh tế/Box Draw: `0255d77e487cc3cbd91257bf49c8cb7f68e9d689`
- DOC-005 — lộ trình: `5a96f256b6b478d9ccdd4b6c3a1aaa4f8c98d569`
- QLDA-002 — đăng ký đề xuất DEC-014 đến DEC-026: `e937265baa906200103c600bc0271d339ea12141`
- DOC-009 — danh mục: `a8e291e42f1f8675ccf547afeec2c5053850e9cc`
- DOC-010 — báo cáo hợp nhất: `ec7b32dd8e2c4bf3af6b0a03fdb9c5e438ee9008`
- QLDA-004 — báo cáo trạng thái: `6c15e4480d783dc241632f9a2c4b758e7308bce0`
- README — liên kết tài liệu mới: `df63166aa3384d4b6afad24ae167aaf07ca5ac49`

## Commit liên quan CHG-007
- DOC-014 — Báo cáo rà soát workbook nền tảng dữ liệu V1: `40589b9fa3e72fc2b6c01ecfd378892869573d73`
- DOC-009 — Danh mục tài liệu: `80ab7c66d008437ffb48fb4606f3ee433b030838`
- DOC-005 — Lộ trình: `a706837971d4f238e04606adc6eb9bbdc7202334`.
- QLDA-005 — commit hiện tại được lưu trong lịch sử Git; không tự tham chiếu SHA của chính commit này.

## Quy tắc
- Mỗi thay đổi có mã CHG duy nhất, ngày, phạm vi, mô tả, trạng thái và commit GitHub tương ứng khi có.
- Nhật ký không thay thế lịch sử commit; nó giải thích ý nghĩa thay đổi.
- Không ghi commit SHA nếu chưa lấy được kết quả thực tế từ GitHub.
- Bổ sung SHA sau khi commit thành công; nếu chưa có thì ghi rõ chưa đối chiếu.
\n\n## Commit liên quan CHG-009\n- DOC-015 — SHA sẽ bổ sung sau khi cập nhật thành công.\n- DOC-005 — SHA sẽ bổ sung sau khi cập nhật thành công.\n\n## Commit liên quan CHG-008\n- DOC-015 — Bản đồ thực thể và định danh V0.1: `fbeafc2b53ec4d467b64f065b2b0f25a0baeb675`\n- DOC-009 — Danh mục tài liệu: `61ce56d0a78d222b037928b63e59fd72fa8a9207`\n- DOC-005 — Lộ trình: `3aadb5db4aa7b782707dde6f85dc6e26ee5e009a`\n- QLDA-005 — commit nhật ký hiện tại được lưu trong lịch sử Git; không tự tham chiếu SHA của chính commit này.\n

## Commit liên quan CHG-010
- DOC-015, DOC-005, DOC-009 và QLDA-005: SHA sẽ bổ sung sau khi cập nhật thành công và xác minh.


## Commit liên quan CHG-011
- DOC-015, DOC-005, DOC-009 và QLDA-005: SHA sẽ bổ sung sau khi cập nhật thành công và xác minh.


## Commit liên quan CHG-015
- Sẽ bổ sung SHA sau khi toàn bộ cập nhật tài liệu hoàn tất và xác minh.

| 2026-12-22 | CHG-018 | AUD-002 — bản nháp chuẩn hóa nhóm Thể chất | Soạn định nghĩa thao tác, ranh giới, phân lớp, chiều giá trị, subsystem và scenario test cho 11 thuộc tính Thể chất. Tạo DOC-016 v0.3.0 và workbook V1.4 sheet 19; giữ nguyên sheet 04 gốc. Nội dung chờ duyệt/kiểm thử; chưa hiệu chuẩn 0–99, chưa chốt OVR hoặc công thức gameplay. | ĐÃ GHI NHẬN |

| 2026-12-22 | CHG-019 | AUD-002 — bản nháp chuẩn hóa nhóm Tư duy & tâm lý | Soạn định nghĩa thao tác, ranh giới, phân lớp, chiều giá trị, subsystem AI/mô phỏng và scenario test cho 11 thuộc tính Tư duy & tâm lý. Tạo DOC-016 v0.4.0 và workbook V1.5 sheet 20; giữ nguyên sheet 04 gốc. Nội dung chờ duyệt/kiểm thử; chưa hiệu chuẩn 0–99, chưa chốt OVR hoặc công thức gameplay. | ĐÃ GHI NHẬN |


| 2026-12-22 | CHG-020 | AUD-002 — bản nháp chuẩn hóa nhóm Tấn công | Soạn định nghĩa thao tác, ranh giới, phân lớp, chiều giá trị, subsystem và scenario test cho 8 thuộc tính Tấn công. Tạo DOC-016 v0.5.0 và workbook V1.6 sheet 21; giữ nguyên sheet 04 gốc. Nội dung chờ duyệt/kiểm thử; chưa hiệu chuẩn 0–99, chưa chốt OVR hoặc công thức gameplay. | ĐÃ GHI NHẬN |

| 2026-12-22 | CHG-021 | AUD-002 — bản nháp chuẩn hóa nhóm Phòng ngự | Soạn định nghĩa thao tác, ranh giới, phân lớp, chiều giá trị, subsystem và scenario test cho 9 thuộc tính Phòng ngự. Cập nhật DOC-016 v0.6.0 và DOC-009; workbook nguồn chưa được chỉnh sửa trong lượt này. Nội dung chờ duyệt/kiểm thử; chưa hiệu chuẩn 0–99, chưa chốt OVR hoặc công thức gameplay. | ĐÃ GHI NHẬN |

| 2026-12-22 | CHG-022 | AUD-002 — bản nháp chuẩn hóa nhóm Thủ môn | Soạn định nghĩa thao tác, ranh giới, phân lớp, chiều giá trị, subsystem và scenario test cho 10 thuộc tính Thủ môn. Cập nhật DOC-016 v0.7.0 và DOC-009; workbook Excel nguồn chưa được chỉnh sửa trong lượt này. Nội dung chờ duyệt/kiểm thử; chưa hiệu chuẩn 0–99, chưa chốt OVR hoặc công thức gameplay. | ĐÃ GHI NHẬN |


| 2026-12-22 | CHG-023 | AUD-002 — hoàn tất bản nháp 3 nhóm cuối | Soạn định nghĩa thao tác, ranh giới, phân lớp, chiều giá trị, subsystem và scenario test cho 7 thuộc tính Tương tác bóng, 8 thuộc tính Chuyển động và 5 thuộc tính nhóm nguồn Thể trạng & ổn định (ánh xạ taxonomy Phong độ). DOC-016 được nâng lên v1.0.0: đủ 9/9 nhóm, 88/88 thuộc tính có bản nháp; DOC-009 đồng bộ trạng thái. Workbook Excel nguồn V1.6 chưa được sửa trong lượt này. Các định nghĩa vẫn chờ duyệt/hiệu chuẩn; chưa chốt 0–99, OVR hoặc công thức gameplay. | ĐÃ GHI NHẬN |

## Commit liên quan CHG-023
- DOC-016 — `9c816155c405e76a839a18590b859ee5247b3462`
- DOC-009 — `197319def4d099e28a02f5be34f668d1b949d140`
- QLDA-005 — commit nhật ký hiện tại được lưu trong lịch sử Git; không tự tham chiếu SHA của chính commit này.


| 2026-12-22 | CHG-024 | AUD-002 — đồng bộ workbook và kiểm tra toàn vẹn | Tạo workbook V1.7 với các sheet đặc tả 18–26 cho đủ 9 nhóm; chuẩn hóa enum phân lớp và chiều giá trị; kiểm tra 88/88 mã khớp danh mục gốc, không thiếu/thừa/trùng. DOC-016 mục 20 ghi rõ kết quả và giới hạn. File Excel đã tạo trong phiên làm việc nhưng CHƯA được commit lên repository; không ghi nhận là đã cập nhật file nhị phân trên GitHub. Chưa hiệu chuẩn 0–99/OVR/gameplay. | ĐÃ GHI NHẬN, CHỜ ĐỒNG BỘ FILE |



| 2026-12-22 | CHG-025 | AUD-002 — ma trận chồng lấn và ablation | Bổ sung DOC-016 mục 21: 12 cụm/cặp ưu tiên kiểm tra chồng lấn liên nhóm, telemetry tách pipeline và quy trình ablation 7 bước. Phân biệt giữ độc lập, giữ dạng mô tả/state, khóa gameplay hoặc chỉ xem xét gộp sau bằng chứng. Không thay đổi 88 ID hay quyết định thiết kế đã duyệt. | ĐÃ GHI NHẬN |


| 2026-12-22 | CHG-026 | AUD-002 — ma trận đo lường và hiệu chuẩn | Tạo workbook V1.8 với sheet 27 (ma trận đo lường/telemetry 88 thuộc tính), sheet 28 (quy trình hiệu chuẩn 9 giai đoạn), sheet 29 (10 cổng nghiệm thu). Kiểm tra tự động: 88 ID nguồn khớp 88 ID ma trận, 88 duy nhất, không thiếu/thừa. DOC-016 mục 22–23 cập nhật. Các đại lượng, mẫu prototype và phương pháp đều là đề xuất; chưa có dữ liệu thực nghiệm, chưa đánh giá độ tin cậy, chưa có anchor 0–99. File Excel đã tạo tại phiên làm việc, CHƯA commit file nhị phân lên repository. | ĐÃ GHI NHẬN |


| 2026-12-22 | CHG-027 | AUD-002 — mô hình lưu trữ Player DNA | Thiết kế bản nháp schema khái niệm cho PlayerSeasonProfile, profile giải dạng sparse delta, PlayerAttributeValue, MatchState, InjuryRiskProfile, foot-specific sparse override, PlayerBodyProfile, provenance và gameplay binding. Tạo workbook V1.9 sheet 30–32; cập nhật DOC-016 mục 24 và DOC-004. Không khóa schema vật lý/SQL, UUIDv7/ULID, migration, OVR hoặc gameplay; G02/G10 vẫn chờ review/bằng chứng. Workbook nhị phân được tạo trong phiên làm việc, CHƯA commit lên GitHub. | ĐÃ GHI NHẬN — CHỜ REVIEW/THỬ NGHIỆM |


| 2026-12-22 | CHG-028 | AUD-002 — ràng buộc và kiểm thử schema | Bổ sung workbook V2.0: 28 invariant/ràng buộc đề xuất, 22 kịch bản fixture reference; validator logic tham chiếu đạt 22/22. Cập nhật DOC-016 mục 25–26, DOC-004. Kết quả không phải DB integration/concurrency/migration test; chưa khóa DB/engine, chưa viết DDL production; G02 chờ review, G10 OVR/gameplay vẫn khóa. Workbook nhị phân CHƯA commit lên GitHub. | ĐÃ GHI NHẬN — CHỜ IMPLEMENTATION TEST |


| 2026-12-22 | CHG-029 | AUD-002 — ánh xạ 88 thuộc tính và truy vết subsystem | Tạo workbook V2.1 sheets 36–38: ánh xạ 88/88 ID, phân lớp lưu trữ, override/fallback, OVR/gameplay gate và truy vết subsystem; kiểm tra cấu trúc ID đạt 88/88. Cập nhật DOC-016 v1.4.0, DOC-004 v1.0.5 và DOC-009. Kết quả chỉ xác nhận bao phủ ánh xạ logic; 0/88 được xác nhận thực nghiệm, chưa có DB integration/DDL, không bật runtime binding, OVR/G10 tiếp tục khóa. Workbook nhị phân CHƯA commit lên GitHub. | ĐÃ GHI NHẬN — CHỜ REVIEW/THỰC NGHIỆM |


| 2026-12-22 | CHG-030 | Nạp lại nguồn và xác lập điểm tiếp tục AUD-002 | Đối chiếu README, QLDA-001, QLDA-002, QLDA-004, DOC-009, DOC-011, DOC-016, ROADMAP và các workbook PSCIS trong Project Library. Xác nhận baseline AUD-001 đã duyệt; AUD-002 đạt bao phủ ánh xạ logic 88/88 và truy vết subsystem, 22/22 fixture logic tham chiếu đạt; 0/88 thuộc tính có xác nhận thực nghiệm, schema vật lý/DB integration chưa triển khai, workbook V2.1 chưa commit nhị phân. Ghi nhận phiên làm việc và điểm tiếp tục: review nghiệp vụ/định nghĩa, xác minh dữ liệu thực tế và chuẩn bị DB implementation test; không thay đổi quyết định đã duyệt. | ĐÃ GHI NHẬN |


| 2026-12-22 | CHG-031 | Đồng bộ quyết định và tài liệu chuẩn | Người dùng duyệt đồng bộ. Đối chiếu QLDA-002 v1.0.2 xác nhận Q-001–Q-007, DEC-011/012 và DEC-014–026 đã duyệt; DEC-013 còn chờ prototype. Cập nhật DOC-005, DOC-010, QLDA-004 và DOC-009; ghi rõ 5 giải ưu tiên và SS 26/27. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-032 | Kiểm tra workbook AUD-002 V2.1 | Mở workbook trong Project: 39 sheet; 88 thuộc tính; sheet 36–38 ánh xạ/truy vết/đối chiếu; 88/88 mapping logic, 22/22 fixture logic tham chiếu theo workbook, 0/88 thực nghiệm; G10 khóa; chưa physical schema/DDL/DB integration; runtime binding chưa bật. Workbook chưa commit nhị phân GitHub trong commit này. | ĐÃ GHI NHẬN |


| 2026-12-22 | CHG-033 | AUD-002 — review nghiệp vụ workbook V2.1 | Kiểm tra workbook 39 sheet; xác nhận 88/88 ID khớp giữa danh mục/ma trận đo lường/ánh xạ/truy vết. Ghi nhận blocker taxonomy so với DEC-019, trộn taxonomy với data class, sheet 04 chưa đồng bộ định nghĩa, composite/foot-specific và measurement/validation. Cập nhật DOC-016 v1.5.0 và DOC-009 v1.2.8. Không đổi quyết định, không tạo DDL, không bật OVR/G10/runtime binding. | ĐÃ GHI NHẬN — REVIEW; CHỜ XỬ LÝ BLOCKER |


| 2026-12-22 | CHG-034 | AUD-002 — taxonomy crosswalk đề xuất | Lập phương án đối chiếu 88 thuộc tính với taxonomy DEC-019: 72 giữ nhóm, 11 đổi nhãn về Tư duy, 5 trường hợp phân loại riêng; phương án đề xuất gồm 86 thuộc tính trong 9 nhóm và 2 bản ghi ngoài taxonomy DNA. Ghi DOC-016 v1.6.0; chưa được người dùng duyệt, chưa sửa workbook nguồn, không thay đổi DEC-019. | ĐỀ XUẤT — CHỜ DUYỆT |


| 2026-12-22 | CHG-035 | AUD-002 — review Measurement Contract 88 thuộc tính | Kiểm tra sheet 27, 32–36 của workbook V2.1. Xác nhận 88/88 dòng có nội dung nhưng 53/88 còn dùng mẫu raw measure chung; 88/88 dùng nội dung khung chung cho phân tích/nguồn/reliability/sample/anchor/gate; phát hiện thiếu cấu trúc raw-vs-score direction, denominator/opportunity, protocol/method/normalization version, provenance chi tiết và semantics status/confidence/uncertainty. Bổ sung DOC-016 v1.7.0 mục 32 và DOC-009 v1.3.0. Đây là review/đề xuất, chưa sửa workbook nguồn, chưa tạo DDL, không bật OVR/G10/runtime binding. | ĐÃ GHI NHẬN — CHỜ CHUẨN HÓA VÀ DUYỆT |


| 2026-12-22 | CHG-036 | AUD-002 — sáu Measurement Contract mẫu | Đối chiếu ID/data class và soạn contract draft v0.1 cho ATTR_TECH_01 Kiểm soát bóng, ATTR_PHY_01 Tăng tốc, ATTR_MENTAL_03 Ra quyết định, ATTR_GK_02 Bay người, ATTR_COND_03 Nguy cơ chấn thương và ATTR_COND_04 Độ sắc bén thi đấu. Mỗi contract tách raw measures/direction, denominator hoặc temporal semantics, protocol controls, provenance/uncertainty và acceptance gate; bổ sung negative fixtures liên hợp. Cập nhật DOC-016 v1.8.0 và DOC-009 v1.3.1. Không sửa workbook nguồn, chưa có telemetry/hiệu chuẩn, không tạo DDL, không mở OVR/G10/runtime binding. | ĐÃ GHI NHẬN — BẢN NHÁP CHỜ REVIEW/VALIDATION |


| 2026-12-22 | CHG-037 | AUD-002 — Validator và Negative Test Fixtures | Tạo tools/measurement_contract/validator.py, test_validator.py (18 unit tests dự thảo) và README; validator kiểm tra data class, status/missingness, version/provenance, unit/type/range/direction, denominator, hindsight leakage, GK perception/execution, risk horizon/exposure, state expiry/fallback và duplicate batch observations. Bổ sung DOC-016 v1.9.0 và DOC-009 v1.3.2. Chưa xác nhận test run/CI, chưa có JSON Schema/DDL/DB integration, không sửa workbook và không mở OVR/G10/runtime binding. | ĐÃ GHI NHẬN — CHỜ CHẠY TEST VÀ REVIEW |


| 2026-12-22 | CHG-038 | CI cho AUD-002 Measurement Contract | Tạo `.github/workflows/measurement-contract-tests.yml`: push/PR path filters + workflow_dispatch, Python 3.12, compileall và unittest; GitHub xác nhận workflow active (ID 463415773) nhưng danh sách workflow runs rỗng, chưa có test result. Bổ sung DOC-016 v1.10.0 và DOC-009 v1.3.3. | WORKFLOW ACTIVE — CHỜ LẦN CHẠY ĐẦU TIÊN |


| 2026-12-22 | CHG-039 | Sửa cấu hình GitHub Actions AUD-002 | Run #1 (50977148319) fail tại setup-python vì `cache: false` không hỗ trợ; test steps bị skipped, chưa phải lỗi unit test. Đã bỏ cấu hình gây lỗi. Run #2 (50977243872) đang QUEUED tại thời điểm ghi nhận. Cập nhật DOC-016 v1.11.0 và DOC-009 v1.3.4. | ĐÃ SỬA CẤU HÌNH — CHỜ RUN #2 |


| 2026-12-22 | CHG-040 | Xác nhận CI AUD-002 18/18 PASS | GitHub Actions run #2 (50977243872) chạy thành công trên CPython 3.12.16; compileall SUCCESS; unittest báo `Ran 18 tests ... OK`. Run #1 lỗi setup-python trước khi chạy test, đã sửa ở commit 1844252. Cập nhật DOC-016 v1.12.0 và DOC-009 v1.3.5. PASS chỉ áp dụng 18 fixture hiện có, không đồng nghĩa scientific validation/DB integration. | VERIFIED — 18/18 UNIT TESTS PASS |


| 2026-12-22 | CHG-041 | Siết validator raw direction/protocol version | Bổ sung EXPECTED_RAW_DIRECTION theo measure, lỗi RAW_DIRECTION_MISMATCH, kiểm tra expected_protocol_version và 2 unit tests. Run #4 (`50977414131`) completed/success trên commit `55becf4a00a12a2ef106761b9bfa4973c43577f5`; CPython 3.12.16, compileall SUCCESS, `Ran 20 tests ... OK` (20/20 PASS). Cập nhật DOC-016 v1.14.0, DOC-009 v1.3.7 và QLDA-005 v1.8.1. PASS chỉ xác nhận 20 unit-test fixtures; không đồng nghĩa scientific validation, coverage đủ 88 thuộc tính hoặc DB integration. | VERIFIED — CI 20/20 UNIT TESTS PASS |


| 2026-12-22 | CHG-042 | Nạp nguồn và rà soát trạng thái phiên làm việc | Đối chiếu README, QLDA-001, QLDA-002, QLDA-004, QLDA-005, DOC-011 và các commit mới nhất; xác nhận AUD-002 validator hiện có 20/20 unit tests PASS trên GitHub Actions. Đối chiếu workbook Project V2.1: 39 sheet, 88/88 mapping logic; G01 đạt cấu trúc, G02–G09 còn chờ bằng chứng, G10 khóa; 0/88 thực nghiệm, chưa có DDL/DB integration/migration production. Đây là bản ghi nạp nguồn, không thay đổi quyết định hoặc trạng thái nghiệm thu. Hướng công việc kế tiếp được đề xuất: audit coverage measurement contract cho đủ 88 thuộc tính, rồi mới chốt physical schema và DB integration plan. | ĐÃ GHI NHẬN — NEXT STEP CHỜ TRIỂN KHAI |


| 2026-12-22 | CHG-043 | AUD-002 coverage audit 88 thuộc tính | Đối chiếu workbook V2.1: 88/88 ID hiện diện và duy nhất trong measurement, logical mapping, subsystem trace; không có ID thiếu/thừa, tên lệch hoặc ô trống ở các bảng đã kiểm tra. Phát hiện validator hiện chỉ hỗ trợ 6/88 attribute ID (6,82%); 82 ID còn lại chưa có contract rule machine-readable. Tạo DOC-017, đề xuất chuẩn hóa registry trước khi mở rộng validator và trước DDL/DB integration. Không thay đổi OVR, G10, runtime binding hay quyết định đã duyệt. | AUDIT CẤU TRÚC HOÀN TẤT — COVERAGE CONTRACT CÒN THIẾU |


| 2026-12-22 | CHG-044 | AUD-002-A — registry staging 88 thuộc tính và structural CI guard | Tạo `data/measurement_contract/attribute_registry.csv` với 88/88 ID duy nhất, tên/nhóm và trạng thái PENDING_DECOMPOSITION; tạo DOC-018 quy định cách phân rã component và nguyên tắc không suy đoán. Bổ sung `registry_validator.py` và 5 fixture tests kiểm tra row count, duplicate ID, required columns và khóa OVR/runtime; mở rộng GitHub Actions để chạy structural guard khi registry thay đổi. Kiểm tra dữ liệu nguồn tại phiên làm việc: 88 dòng, 88 ID duy nhất, 88/88 giữ trạng thái staging; chưa có measurement component được duyệt hoặc dữ liệu thực nghiệm. CI mới được cấu hình, chờ GitHub Actions chạy xác nhận. | IMPLEMENTED — CHỜ CI RUN |


| 2026-12-22 | CHG-045 | AUD-002-A — sửa fixture CI và kiểm tra registry staging | GitHub Actions run #7 (50984882169) phát hiện test negative fixture thiếu cột bị lỗi khi ghi CSV do fixture gửi dư key; 24 test khác trong lượt đó đạt, registry validation step bị skip vì unit-test job fail. Sửa fixture bằng extrasaction=ignore. Kiểm tra độc lập CSV staging tại phiên làm việc: 88 dòng, 88 ID duy nhất, đủ cột, không trống identity, 88/88 đúng trạng thái PENDING/TBD, runtime NOT_AUTHORIZED và OVR EXCLUDED_BY_DEFAULT. Chưa có kết quả CI sau sửa tại thời điểm ghi nhận. | FIX APPLIED — CI RE-RUN PENDING |


| 2026-12-22 | CHG-046 | AUD-002-A — xác nhận CI registry staging | GitHub Actions run #8 (50984965986) trên commit 3085069bc412b99aae7897cda7ba20dc07b78c66 hoàn tất SUCCESS: compileall SUCCESS, 25/25 unit tests PASS (20 pilot contract + 5 registry structural fixtures), bước registry structural validation báo 88/88 PASS. Xác nhận đây là structural/fixture coverage; chưa phải 88 measurement contract đã phân rã, chưa mở rộng validator rules tới 88, chưa có empirical validation hoặc DB integration. | VERIFIED — CI 25/25 + REGISTRY 88/88 STRUCTURAL PASS |


| 2026-12-22 | CHG-047 | AUD-002 — phân loại mức độ sẵn sàng phân rã phép đo | Rà soát 88 dòng sheet 27: 80 BASELINE_ABILITY, 2 composite pending ablation và 6 lớp đặc biệt/khác; phát hiện 53/88 (60,23%) dùng chung một mẫu raw measure chung, chưa đủ căn cứ tạo component ID/unit/denominator/protocol riêng. 35 dòng còn lại có họ phép đo cụ thể hơn nhưng vẫn là proposal, cần tách thành component và review. Tạo DOC-019, liệt kê 53 ID bị ảnh hưởng và thứ tự xử lý. Không tự sinh measure ID, không mở OVR/G10/runtime binding, không tuyên bố empirical validation. | TRIAGE COMPLETE — DECOMPOSITION WORK OPEN |


| 2026-12-22 | CHG-048 | AUD-002 — bản nháp phân rã ứng viên 10 thuộc tính Kỹ thuật | Từ định nghĩa thao tác, ranh giới và scenario hiện có, lập DOC-020 với các chiều quan sát ứng viên cho 10 thuộc tính Kỹ thuật đang dùng mẫu đo chung. Không tạo measure ID, unit, numerator/denominator hoặc protocol chưa được xác nhận; giữ mọi chiều ở trạng thái proposal để review. Không thay đổi 88 ID, OVR, gameplay hay runtime binding. | PROPOSAL — CHỜ REVIEW/PHÂN RÃ COMPONENT |


| 2026-12-22 | CHG-049 | AUD-002 — bản nháp phân rã ứng viên nhóm Thể chất và Tư duy/Tâm lý | Tạo DOC-021 cho 5 thuộc tính Thể chất dùng mẫu đo chung (tăng tốc, nhanh nhẹn, thăng bằng, phối hợp cơ thể, linh hoạt); tạo DOC-022 cho 10 thuộc tính Tư duy/Tâm lý (bình tĩnh, phán đoán, ra quyết định, nhận thức, nhận thức không gian, tư duy chiến thuật, đánh giá rủi ro, sáng tạo, thích nghi, lãnh đạo). Tài liệu xác định chiều quan sát, ranh giới chống trùng lặp và câu hỏi mở; không tạo measure ID/unit/protocol chưa được duyệt, không tuyên bố kiểm định. | PROPOSAL — CHỜ DOMAIN REVIEW |


| 2026-12-22 | CHG-050 | AUD-002 — bản nháp phân rã nhóm Tấn công và Phòng ngự | Tạo DOC-023 cho 13 thuộc tính tấn công/phòng ngự dùng mẫu đo chung. Tài liệu làm rõ quan sát ứng viên, phase/role controls, attribution và ranh giới giữa nhận thức–hành vi, vị trí–di chuyển, lựa chọn–thực thi, cá nhân–tập thể. Tất cả vẫn là proposal; không tạo component ID, unit hay ngưỡng chưa được xác nhận. | PROPOSAL — CHỜ DOMAIN REVIEW |


| 2026-12-22 | CHG-051 | AUD-002 — bản nháp phân rã nhóm Thủ môn và Tương tác bóng | Tạo DOC-024 cho 12 thuộc tính Thủ môn/Tương tác bóng dùng mẫu đo chung. Đã nêu ranh giới giữa phán đoán–phản xạ, chọn vị trí–quyết định băng ra, bảo vệ bóng–che chắn bóng, chạm đầu tiên–khống chế bóng bổng, năng lực chân không thuận–độ bất đối xứng. Các chiều đo vẫn ở trạng thái proposal; không tạo measure ID/unit hoặc cho phép runtime. | PROPOSAL — CHỜ DOMAIN REVIEW |


| 2026-12-22 | CHG-052 | AUD-002 — hoàn tất candidate briefs cho toàn bộ 53 thuộc tính dùng mẫu đo chung | Tạo DOC-025 cho ATTR_MOVE_02, ATTR_MOVE_08 và ATTR_COND_01; kết hợp DOC-020 đến DOC-025, candidate briefs hiện bao phủ 53/53 ID được DOC-019 xác định. Tổng hợp theo nhóm: TECH 10, PHY 5, MENTAL 10, ATTACK/DEF 13, GK/BALL 12, MOVE/COND 3. Đây là bao phủ phân tích đề xuất, không phải component contract approval; các trường unit, protocol, measure ID và bằng chứng vẫn chờ review. | CANDIDATE TRIAGE 53/53 COMPLETE — CONTRACT DECOMPOSITION OPEN |


| 2026-12-22 | CHG-053 | AUD-002 — triage 35 dòng phép đo chuyên biệt còn lại | Tạo DOC-026 phân loại 35/35 dòng không dùng mẫu chung thành 6 họ đề xuất: kỹ thuật/độ chính xác (9), đầu ra thể chất/hiệu quả vận động (9), chú ý/thoát áp sát/cắt bóng/tắc bóng (4), thủ môn (4), động học không gian (6), lớp condition/profile đặc biệt (3). Ghi rõ MOVE_05 là mô tả, GK_07 composite pending ablation, COND_03 risk, COND_04 state, COND_05 response parameter; không ép các lớp này thành baseline scalar. Tạo DOC-025 cho 3 thuộc tính MOVE/COND còn dùng mẫu chung, hoàn tất candidate briefs 53/53. Không tạo component ID/unit hoặc mở runtime/OVR. | TRIAGE COMPLETE — CONTRACT DECOMPOSITION OPEN |


| 2026-12-22 | CHG-054 | AUD-002 — thiết kế cổng riêng cho 5 lớp thuộc tính đặc biệt | Tạo DOC-027 cho COND_03 risk profile, COND_04 runtime state, COND_05 state-response parameter, MOVE_05 descriptive kinematics và GK_07 composite pending ablation. Định nghĩa lifecycle, exposure/horizon, uncertainty, coordinate/time semantics, ablation và safeguards; không tạo measure ID, risk model, state equation, composite formula hoặc runtime authorization. | DESIGN PROPOSAL — CHỜ DOMAIN/GOVERNANCE REVIEW |


| 2026-12-22 | CHG-055 | AUD-002 — candidate briefs cho 9 thuộc tính kỹ thuật chuyên biệt | Tạo DOC-028 cho kiểm soát bóng, rê bóng, chuyền ngắn/dài, tầm nhìn chuyền bóng, sút xa, lực sút, đánh đầu và chân không thuận. Làm rõ ranh giới giữa kiểm soát–rê bóng, tầm nhìn–ra quyết định, lực–độ chính xác, đánh đầu–tranh chấp trên không và năng lực chân không thuận–độ bất đối xứng. Tất cả vẫn là proposal, chưa có component IDs hoặc đơn vị được phê duyệt. | PROPOSAL — CHỜ DOMAIN REVIEW |


| 2026-12-22 | CHG-056 | AUD-002 — hoàn tất candidate brief coverage 88/88 | Tạo DOC-029 (6 thể chất chuyên biệt), DOC-030 (1 tâm lý chuyên biệt), DOC-031 (4 tấn công/phòng ngự), DOC-032 (3 thủ môn), DOC-033 (7 bóng/chuyển động/thể trạng). Tạo DOC-034 làm coverage matrix, đối chiếu workbook: source dictionary 88 ID; measurement matrix 88 hàng/88 ID duy nhất; 53 generic + 35 specialized = 88/88, không thiếu/trùng. Đây chỉ là độ bao phủ tài liệu phân tích; chưa phải component approval/empirical validation. | CANDIDATE BRIEF COVERAGE 88/88 — DOMAIN REVIEW / CONTRACT DECOMPOSITION OPEN |


| 2026-12-22 | CHG-057 | AUD-002 — machine-readable candidate brief coverage ledger và CI guard | Tạo `data/measurement_contract/brief_coverage.csv` gồm 88 ID, ánh xạ tới DOC-020..DOC-033, trạng thái DRAFTED_NOT_APPROVED / PENDING_DOMAIN_REVIEW, measure_id NOT_CREATED, NOT_VALIDATED, runtime NOT_AUTHORIZED, OVR EXCLUDED_BY_DEFAULT. Mở rộng registry_validator để kiểm tra 88 dòng, ID duy nhất, tài liệu tham chiếu không trống và khóa an toàn; bổ sung 5 test coverage. Tổng unit tests dự kiến tăng từ 25 lên 30; chờ GitHub Actions xác nhận. | IMPLEMENTED — CI PENDING |


| 2026-12-22 | CHG-058 | AUD-002 — xác nhận CI cho coverage ledger 88 thuộc tính | GitHub Actions run #12 (50986244649), commit cbeaaf5b79a53e0fa51f61f9231a9e7fc0a3613b, hoàn tất SUCCESS. 30/30 unit tests PASS; attribute registry 88/88 STRUCTURAL PASS; candidate brief coverage CSV 88/88 STRUCTURAL PASS. Kiểm tra trực tiếp file CSV: 89 dòng gồm header + 88 ID, hàng cuối ATTR_COND_05. Đây là structural/document coverage, không phải component approval hoặc empirical validation. | VERIFIED — CI 30/30; REGISTRIES 88/88 + 88/88 |


| 2026-12-22 | CHG-059 | AUD-002 — rà soát chồng lấn 14 cụm thuộc tính | Tạo DOC-035 xác định 14 cụm rủi ro chồng lấn (first touch/close control; dribble/shield/pressure escape; passing; shooting; acceleration/agility; strength/power/jump; endurance/fatigue/recovery/economy; defensive cognition/action; tackle; goalkeeper high-ball; goalkeeper response; cognitive constructs; attacking space; weak foot). Tạo `data/measurement_contract/overlap_review.csv` và mở rộng validator để kiểm tra 14 cụm, ID thuộc tính tham chiếu tồn tại, không trùng ID trong cụm và chưa tự ý quyết định merge/validation. Bổ sung 5 test; chờ CI xác nhận. Đây là risk review, không phải kết luận thống kê hay quyết định gộp thuộc tính. | IMPLEMENTED — CI PENDING |


| 2026-12-22 | CHG-060 | AUD-002 — xác nhận CI cho overlap review | GitHub Actions run #15 (50986627648), commit b87ad10be7450aa0f2ed91d0ad2a0a3985ad1c7a, SUCCESS. 35/35 unit tests PASS; attribute registry 88/88 STRUCTURAL PASS; brief coverage 88/88 STRUCTURAL PASS; overlap ledger 14/14 STRUCTURAL PASS. Validator xác nhận ID tham chiếu tồn tại trong registry và không trùng trong từng cụm. Không kết luận tính phân biệt/chồng lấn thực nghiệm. | VERIFIED — CI 35/35; REGISTRIES 88/88 + 88/88 + 14/14 |


| 2026-12-22 | CHG-061 | AUD-002 — phân tích sâu cụm OVL-001 | Đối chiếu trực tiếp workbook sheets 18, 24, 27; tạo DOC-036 phân biệt possession-phase control, first-contact execution, close-control sequence, first-touch direction và repeatability. Bổ sung ATTR_BALL_02 vào OVL-001 vì nguồn định nghĩa đây là hướng đỡ bóng ở lần chạm nhận bóng; cập nhật DOC-035 và overlap ledger. Không tạo measure ID hoặc phê duyệt scalar/merge. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-062 | AUD-002 — xác nhận CI sau khi cập nhật OVL-001 | GitHub Actions run #16 (50986801021), commit 302e525e809906bd95d601cf05c8faf34bfa72bb, SUCCESS. 35/35 unit tests PASS; registry 88/88, brief coverage 88/88 và overlap review 14/14 STRUCTURAL PASS. OVL-001 đã bổ sung ATTR_BALL_02. | VERIFIED — CI SUCCESS |


| 2026-12-22 | CHG-063 | AUD-002 — phân tích sâu cụm OVL-002 | Đối chiếu workbook sheets 18, 21, 24, 27; tạo DOC-037 tách take-on/dribbling, body shielding, integrated ball protection và pressure escape. Đánh dấu ATTR_BALL_03 là MERGE CANDIDATE với ATTR_TECH_05 nếu không chứng minh được phạm vi rộng hơn; giữ quyết định chờ domain review, không gộp trong registry. Không tạo measure ID hoặc scalar score. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-064 | AUD-002 — phân tích sâu cụm OVL-003 | Đối chiếu workbook sheets 18, 20, 27, 04; tạo DOC-038 phân biệt thực thi chuyền ngắn/dài/chọc khe/tạt bóng với phát hiện phương án chuyền (TECH_10), nhận thức tín hiệu rộng (MENTAL_05) và lựa chọn hành động (MENTAL_03). Đề xuất task battery tách detection–choice–execution, kiểm soát visibility/receiver run/opponent pressure và ngăn temporal leakage. Chưa phê duyệt gộp hay measure ID. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-065 | AUD-002 — phân tích sâu cụm OVL-004 | Đối chiếu membership OVL-004 với ledger và định nghĩa trong workbook sheets 18, 27, 04; tạo DOC-039 tách dứt điểm, sút xa, lực sút, vô-lê, đánh đầu và độ xoáy theo event/task riêng. Làm rõ lựa chọn sút, di chuyển trong vòng cấm, bình tĩnh và bối cảnh thủ môn là biến liên quan/cross-cluster, không tự nhập vào năng lực thực thi. Không tạo measure ID, scoring, OVR hay runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-066 | AUD-002 — phân tích sâu cụm OVL-005 | Đối chiếu trực tiếp workbook sheets 04, 19, 25, 27 và ledger OVL-005; tạo DOC-040 phân biệt tăng tốc, nhanh nhẹn, bán kính xoay người, đổi hướng và tốc độ bước đầu. Xác định PHY_03/MOVE_03 là cặp có nguy cơ trùng lặp cao nhất; MOVE_03 là merge/child-profile candidate chờ kiểm chứng. Tách planned/reactive agility và cue latency; kiểm soát entry speed, with-ball/without-ball, traction và animation/input latency. Ghi rõ giới hạn nguồn: chưa có interaction rows chuyên biệt cho cụm này. Không tạo measure ID, scoring, OVR hoặc runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-067 | AUD-002 — phân tích sâu cụm OVL-006 | Đối chiếu workbook sheets 04, 19, 27 và ledger; tạo DOC-041 phân biệt sức mạnh (force capacity), sức bật (jump outcome) và sức bùng nổ (rapid force development). Đề xuất task contrasts và controls cho body size, leverage, posture, opponent load, jump approach, force-onset và sampling. Ghi rõ không dùng cân nặng/contest win/jump height đơn lẻ làm đại diện cho toàn bộ constructs; không tạo runtime event mapping. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-068 | AUD-002 — phân tích sâu cụm OVL-007 | Đối chiếu workbook sheets 04, 19, 25, 27 và ledger; tạo DOC-042 phân biệt thể lực/sustained work capacity (PHY_07), chống chịu mệt mỏi (COND_02), hồi phục (PHY_11) và hiệu quả chạy/running economy (MOVE_06). Xác định PHY_07/COND_02 là cặp merge/child-profile candidate; tách trong-bout decline, between-bout recovery và cost-per-work; phân biệt baseline trait với fatigue/readiness state. Không tạo measure ID, scoring, state lifecycle hay runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-069 | AUD-002 — phân tích sâu cụm OVL-008 | Đối chiếu workbook V2.1 sheets 04, 20, 22, 27, 36, 37 và DOC-035; tạo DOC-043 tách cue acquisition, defensive threat perception, spatial representation, prediction, marking, team-shape maintenance, pressing choice, challenge timing và interception execution. Bổ sung pairwise scenario tests, opportunity/context controls và temporal-leakage safeguards. Đăng ký DOC-043 trong danh mục tài liệu. Không merge thuộc tính, không tạo measure ID/scoring, không mở OVR hoặc runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-070 | AUD-002 — phân tích sâu cụm OVL-009 | Đối chiếu workbook V2.1 sheets 04, 22, 27, 36, 37 và DOC-035/DOC-043; tạo DOC-044 phân biệt quyết định/thời điểm can thiệp (DEF_09), kỹ thuật xoạc bóng (DEF_04) và kỹ thuật tắc bóng đứng (DEF_05). Bổ sung pairwise task contrasts, legal-contact/opportunity controls và attribution giữa decision–execution–outcome. Đăng ký DOC-044 trong danh mục tài liệu. Không merge thuộc tính, không tạo measure ID/scoring, không mở OVR hoặc runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-071 | AUD-002 — phân tích sâu cụm OVL-010 | Đối chiếu trực tiếp workbook V2.1 sheets 04, 23, 27, 36, 37 và DOC-035; tạo DOC-045 phân biệt bắt bóng có điều kiện, kiểm soát/chiếm lĩnh bóng bổng (composite pending ablation), đấm bóng và quyết định băng ra. Xây taxonomy cơ hội CATCHABLE/PUNCH-APPROPRIATE/CLAIM/HOLD/SWEEPER-GO/SWEEPER-STAY/NO-VALID-INTERVENTION; tách decision–movement–contact–outcome và yêu cầu ablation GK_07. Đăng ký DOC-045 trong danh mục. Không đổi data class, không merge thuộc tính, không tạo measure ID/scoring, không mở OVR/runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-072 | AUD-002 — phân tích sâu cụm OVL-011 | Đối chiếu workbook V2.1 sheets 04, 23, 27, 36, 37 và DOC-035; tạo DOC-046 phân biệt GK_05 phán đoán trước cú sút, GK_01 phản xạ sau tín hiệu, GK_02 thực thi bay người và GK_06 xử lý 1v1 dạng composite. Xác định mốc thông tin trước/sau khi bóng rời chân, kiểm soát temporal leakage, opportunity/censoring và ablation GK_06 với GK_01/GK_02/GK_05/GK_04/GK_10. Đăng ký DOC-046 trong danh mục. Không đổi data class, không merge thuộc tính, không tạo measure ID/scoring, không mở OVR/runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-073 | AUD-002 — phân tích sâu cụm OVL-012 | Đối chiếu workbook V2.1 sheets 04, 20, 27, 36, 37 và DOC-035; tạo DOC-047 phân biệt bảy cấu trúc: nhận thức/cue detection, biểu diễn không gian, dự báo, ước lượng rủi ro, lựa chọn hành động, vận dụng chiến thuật theo pha và thích nghi qua nhiều lần phơi nhiễm. Bổ sung chuỗi kiểm thử, kiểm soát information envelope/occlusion, reference-action ownership, uncertainty, opportunity denominator, temporal leakage và ablation với thuộc tính miền. Đăng ký DOC-047 trong danh mục. Không đổi data class, không merge thuộc tính, không tạo measure ID/scoring, không mở OVR/runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-074 | AUD-002 — phân tích sâu cụm OVL-013 | Đối chiếu workbook V2.1 sheets 04, 21, 27, 36, 37 và DOC-035; tạo DOC-048 phân biệt chất lượng vị trí (ATTACK_01), quỹ đạo di chuyển không bóng (ATTACK_02), di chuyển chuyên biệt trong vòng cấm (ATTACK_03), đồng bộ thời điểm chạy (ATTACK_04) và nhận diện/chuyển hóa khoảng trống (ATTACK_05). Bổ sung kiểm soát role/instruction, opportunity, offside timestamp, decoy/pinning, teammate attribution, multiple-valid-space và physical confounds. Đăng ký DOC-048 trong danh mục. Không đổi data class, không merge thuộc tính, không tạo measure ID/scoring, không mở OVR/runtime binding. | PROPOSAL — DOMAIN REVIEW REQUIRED |


| 2026-12-22 | CHG-075 | AUD-002 — rà soát nhất quán toàn cục OVL-014 | Đối chiếu workbook V2.1 sheets 04, 17, 27–38 và hồ sơ DOC-036..048; xác nhận 88/88 ID khớp giữa từ điển/ánh xạ/trace, 88/88 lớp lưu trữ khớp trace và chiều giá trị khớp ma trận đo. Ghi nhận 53/88 hàng đo còn dùng mẫu generic/underspecified, 6/88 có pilot validator, 0/88 empirical validation, 28 ràng buộc schema khái niệm và 22 fixture tham chiếu không phải DB integration. Xác nhận 88/88 OVR excluded by default và 88/88 runtime binding proposed only. Tạo DOC-049, hoàn tất lượt rà soát tài liệu 14/14 ở mức dự thảo; không phê duyệt domain, không đổi lớp dữ liệu/ID, không mở OVR/runtime. | FINAL AUDIT CANDIDATE — DOMAIN ACCEPTANCE PENDING |


| 2026-12-22 | CHG-076 | AUD-002 — gói quyết định domain acceptance | Tạo DOC-050 gom sáu quyết định D-01..D-06: authority hierarchy/versioning; trạng thái 14 boundary reviews; bảo toàn special data classes; nguyên tắc ưu tiên validator; trình tự measurement/cohort; tiếp tục khóa OVR/G10 và runtime binding. Các phương án đều là khuyến nghị mặc định chờ project owner review; không tự chuyển trạng thái nghiệm thu hoặc thay đổi 88 thuộc tính. | AWAITING PROJECT OWNER REVIEW |


| 2026-12-22 | CHG-077 | AUD-002 — khởi động validator coverage | Ghi nhận duyệt D-01..D-06; tạo inventory 88 thuộc tính `validator_backlog.csv` theo W0=6 pilot hiện hữu, W1=21 thuộc tính gameplay cốt lõi, W2=55 baseline còn lại, W3=6 thuộc tính lớp đặc biệt cần gate riêng. Bổ sung kiểm tra backlog vào registry validator, thêm test an toàn cho ID/coverage/wave/OVR/runtime và cập nhật README. Tạo DOC-051. Không tuyên bố đã triển khai validator cho 82 thuộc tính còn thiếu; không đổi data class, không mở OVR/runtime. | IMPLEMENTATION PLAN — CI VERIFICATION PENDING |


| 2026-12-22 | CHG-078 | AUD-002 — harden W0 pilot validator | Ràng buộc measure_id thuộc đúng attribute_id cho sáu pilot; kiểm tra measured_at ISO-8601 có timezone; từ chối raw value NaN/Infinity và numerator/denominator không hữu hạn hoặc boolean. Bổ sung bốn unit tests. GitHub Actions xác nhận 43/43 unit tests PASS; structural validator xác nhận registry 88/88, brief coverage 88/88, overlap 14/14 và backlog 88/88 (W0=6, W1=21, W2=55, W3=6). Không có xác nhận empirical validity. | CI PASS — LOGICAL/STRUCTURAL ONLY |


| 2026-12-22 | CHG-079 | AUD-002 — W1-A measurement contract design | Tạo DOC-052 cho 11 thuộc tính W1 thuộc nhóm kỹ thuật/tương tác bóng: TECH_02/03/04/06/07/08/09/11 và BALL_01/02/03. Đặc tả candidate event windows, eligible opportunities, raw observables, controls, fixtures và causal attribution; ghi rõ unresolved units/thresholds và overlap TECH_02–BALL_01/BALL_02. Không tạo measure ID chính thức, không đặt score/anchor, không bật OVR/runtime. | CANDIDATE — DOMAIN/MEASUREMENT REVIEW REQUIRED |


| 2026-12-22 | CHG-080 | AUD-002 — W1-B measurement contract design | Tạo DOC-053 cho 10 thuộc tính còn lại của W1: PHY_02/03, ATTACK_01/02/04/05, DEF_01/02, GK_01/03. Đặc tả raw observables, event windows, eligible opportunities, controls, fixtures, actor-observation envelope và causal attribution. Ghi nhận các điểm chưa chốt về protocol, đơn vị, opportunity và phân biệt construct. Không tạo measure ID chính thức, không thay data class/OVR/runtime. | CANDIDATE — DOMAIN/MEASUREMENT REVIEW REQUIRED |


| 2026-12-22 | CHG-081 | AUD-002 — W1 source consistency audit | Tạo DOC-054, đối chiếu 21 W1 IDs giữa backlog, DOC-052/053 và AUD-002 V2.1 sheet 27. Xác nhận 21/21 coverage, 0 duplicate; 16/21 matrix rows còn generic/underspecified và phát hiện hai mismatch rõ giữa construct và method text ở ATTR_PHY_02 (maximum velocity vs movement efficiency/cost) và ATTR_ATTACK_04 (run timing vs physical maintenance/cost). Đề xuất sửa nhưng không thay workbook/measure ID/score/OVR/runtime. | AUDIT COMPLETE — SOURCE CORRECTIONS PENDING OWNER REVIEW |


| 2026-12-22 | CHG-082 | AUD-002 — đề xuất sửa source matrix PHY_02/ATTACK_04 | Tạo DOC-055 với wording thay thế đề xuất cho raw measures, method, event/opportunity và controls của ATTR_PHY_02 và ATTR_ATTACK_04. Giữ nguyên ID/data class/direction; không chỉnh workbook canonical trước khi project owner duyệt rõ ràng. | CHANGE PROPOSAL — OWNER REVIEW REQUIRED |


| 2026-12-22 | CHG-083 | AUD-002 — áp dụng hiệu chỉnh nguồn PHY_02/ATTACK_04 | Người dùng duyệt DOC-055. Tạo workbook AUD-002 V2.2 mới; sửa ma trận đo sheet 27 cho ATTR_PHY_02 (vận tốc chạy đỉnh) và ATTR_ATTACK_04 (độ lệch thời điểm khởi chạy), giữ nguyên ID/định nghĩa/data class/value direction và khóa OVR/G10/runtime. V2.1 được bảo toàn. Tạo DOC-056; chưa có empirical validation/DB integration. | ĐÃ GHI NHẬN |


| 2026-12-22 | CHG-084 | AUD-002 — DOC-057 W1 measurement gap resolution | Tạo DOC-057 với candidate operational protocols cho 14 thuộc tính W1 còn generic/underspecified sau khi loại hai mismatch đã được sửa trong DOC-056: TECH_02/03/04/08/09/11, BALL_01/03, PHY_03, ATTACK_01/02/05, DEF_01 và GK_03. Bổ sung raw observables, event windows, eligible-opportunity/exclusion rules, controls, fixtures và construct boundaries. Đăng ký DOC-057 trong DOC-009. Không tạo formal measure IDs, không thay workbook, data class, taxonomy, score, OVR/G10 hoặc runtime binding; chờ domain/measurement review. | CANDIDATE — REVIEW REQUIRED |

| 2026-12-22 | CHG-085 | AUD-002 — DOC-058 cross-contract review và DOC-059 owner decision pack | Đối chiếu 14 candidate protocols DOC-057 với định nghĩa domain và measurement matrix trong workbook AUD-002 V2.1 (39 sheet). Phát hiện overlap mang tính blocker giữa ATTR_TECH_02 và ATTR_BALL_01; thêm gap cần làm rõ cho TECH_08/09/11, PHY_03, ATTACK_02/05, DEF_01, GK_03 và chi tiết TECH_03. Tạo DOC-058 và gói quyết định DOC-059; đăng ký cả hai trong DOC-009. Không sửa workbook, source definitions, data class, measure IDs, scoring, OVR/G10 hoặc runtime. V2.2 binary chưa có trong Project để kiểm tra độc lập. | AUDIT COMPLETE — OWNER DECISION REQUIRED |
| 2026-12-22 | CHG-086 | DEC-027 và DOC-060 — quyết định tạm thời TECH_02/BALL_01, chỉnh lý W1 | Project owner chọn Option C: giữ nguyên định nghĩa/ID TECH_02 và BALL_01, ghi nhận overlap chưa giải quyết, không scoring độc lập cho đến khi có bằng chứng. Ghi DEC-027 vào QLDA-002; cập nhật DOC-059 trạng thái đã ghi nhận quyết định; tạo DOC-060 checklist chỉnh lý các protocol W1 còn gap; cập nhật DOC-009. Không sửa workbook/source definitions/schema/measure IDs/validators/OVR/G10/runtime. | ĐÃ GHI NHẬN — QUYẾT ĐỊNH TẠM THỜI |
| 2026-12-22 | CHG-087 | DOC-061/DOC-062 — hợp nhất protocol ứng viên W1 và đặc tả fixture | DOC-061 hợp nhất 14 protocol theo DOC-057/058/060, áp dụng DEC-027 cho TECH_02/BALL_01; DOC-062 thiết kế fixture positive/negative/boundary/confound và expected classification cho 14 thuộc tính. Đăng ký DOC-061/062 trong DOC-009. Không tạo formal measure IDs/validator, không sửa workbook/source definitions/schema/scoring/OVR/G10/runtime. | CANDIDATE + TEST DESIGN ONLY |
| 2026-12-22 | CHG-088 | AUD-002 — DOC-063 W1 fixture data schema | Tạo DOC-063 v0.1.0, đề xuất cấu trúc JSON có phiên bản cho fixture W1: provenance, opportunity/event identity, raw observations, annotations, expected structural assertions, uncertainty, controlled states và cross-record integrity. Đối chiếu kiến trúc hiện hữu: validator Python/CI đang bao phủ sáu W0 pilot và registry/backlog 88 thuộc tính, chưa triển khai 14 fixture W1. Ghi rõ không tái sử dụng nhầm W0 validator như bằng chứng W1; không sửa code, workflow, workbook, source definitions, score/OVR/G10 hoặc runtime. Đăng ký DOC-063 trong DOC-009. | SCHEMA DESIGN PROPOSAL — CHỜ REVIEW |

| 2026-12-22 | CHG-089 | AUD-002 — sửa thiếu coverage fixture BALL_03 trong DOC-062 | Đối chiếu danh sách 14 attribute IDs của DOC-061 với ma trận fixture DOC-062 phát hiện thiếu nhóm ATTR_BALL_03 (Che chắn bóng). Cập nhật DOC-062 v0.2.0, bổ sung SH-01..SH-05 cho pressure eligibility, exposed-ball loss, no-opportunity, intentional release và interrupted/invalid attribution; đánh số lại các nhóm phía sau. Cập nhật DOC-009 và QLDA-004. Không thay đổi DOC-061/source definitions/workbook/scoring/OVR/G10/runtime; chưa chạy validator W1. | TEST DESIGN CORRECTION — CHỜ REVIEW |

| 2026-12-22 | CHG-092 | AUD-002 — DOC-063 schema v0.3.0 | Sau rà soát khả năng thực thi, bổ sung controlled_vocabulary_refs và measurement_dictionary_refs; yêu cầu từng event type và observation variable trỏ đến đúng phiên bản vocabulary/dictionary. Đây là metadata provenance bổ sung, không tạo production vocabulary hoặc validator. Cập nhật DOC-063 và các ví dụ fixture liên quan. | SCHEMA DESIGN v0.3.0 — CHỜ REVIEW |
| 2026-12-22 | CHG-094 | AUD-002 — DOC-063 schema v0.4.0 / PHY_03 censoring-denominator semantics | Rà soát DOC-061/062 cho thấy một boolean denominator duy nhất chưa phân biệt eligible-opportunity cohort với endpoint assessability. Nâng DOC-063 v0.4.0: thay bằng denominator_memberships có scope/ID/rule version; thêm endpoint_assessments; cho phép opportunity PARTIAL với endpoint state khác nhau. AG-05 giữ trong eligible cohort, stabilization endpoint CENSORED và không vào complete-case assessable denominator; các endpoint đã quan sát vẫn ASSESSED. Cập nhật 3 fixture, README, DOC-065; fetch lại và kiểm tra thủ công 3/3 parse + consistency PASS. Đây là schema/fixture proposal, không phải phương pháp estimand được domain owner duyệt, validator/CI hay scientific validation. | SCHEMA DESIGN v0.4.0 — CHỜ REVIEW |
| 2026-12-22 | CHG-093 | AUD-002 — PHY_03 synthetic fixture vertical slice / DOC-065 | Tạo ba JSON fixture tổng hợp AG-01/AG-03/AG-05 cho PHY_03 PREPLANNED và DOC-065 ghi nhận review. Fetch lại từ GitHub, 3/3 parse JSON và qua kiểm tra cấu trúc giới hạn: unique IDs, resolved observation refs, versioned synthetic vocabulary/dictionary refs và expected namespaces. Đây không phải W1 validator/CI, không phải domain approval hoặc empirical test. Mọi số liệu/label đều synthetic; source workbook provenance explicit unavailable. Không sửa code/CI, source/workbook, scoring, OVR/G10 hoặc runtime. | MANUAL STRUCTURAL REVIEW — CHƯA PHÊ DUYỆT ĐO LƯỜNG |
| 2026-12-22 | CHG-091 | AUD-002 — DOC-063 schema v0.2.0 | Nâng DOC-063 từ v0.1.0 lên v0.2.0 sau mapping audit DOC-064: tách expected_execution khỏi expected_assessment; phân định fixture execution status với opportunity/assessment state; hoàn thiện extension ứng viên cho đủ 14 attribute IDs (TECH_03/04, BALL_03, ATTACK_01 và các nhóm còn lại); thêm quy tắc extension versioning, evidence/adjudication và tách pre-action evidence khỏi downstream outcomes. Đồng bộ JSON envelope example và đăng ký danh mục. Đây vẫn là schema proposal; không tạo JSON fixture, validator/CI, production contract, thresholds/scoring, sửa workbook/source hoặc mở OVR/G10/runtime. | SCHEMA DESIGN v0.2.0 — CHỜ REVIEW |
| 2026-12-22 | CHG-090 | AUD-002 — DOC-064 fixture-to-schema mapping audit | Kiểm kê trực tiếp DOC-062 v0.2.0: 67 scenario rows/13 fixture groups/14 attribute IDs (TECH_02 + BALL_01 dùng chung theo DEC-027). Đối chiếu với DOC-063 v0.1.0, phát hiện prose scenario chưa có event/opportunity/observation/provenance/expected assertion records đủ để chạy máy; lập inventory extension theo từng attribute và các rủi ro denominator, hindsight, duplicate event, attribution, censoring. Tạo DOC-064; không tạo giả 67 JSON, không sửa validator/CI/workbook/source/scoring/runtime. | MAPPING AUDIT — CHỜ REVIEW |

| 2026-12-22 | CHG-095 | AUD-002 — DOC-066 W1 JSON Schema/validator implementation plan | Tạo DOC-066 xác định kiến trúc W1 additive, tách JSON Schema khỏi semantic validation, ma trận test cho DOC-063 v0.4.0/DEC-027, compatibility gate bảo toàn W0 và dependency decision gate. Chỉ ghi nhận kế hoạch; chưa thêm dependency, schema, validator, test hoặc CI. Không thay đổi source/workbook, domain decisions, scoring, OVR/G10 hay runtime. | IMPLEMENTATION PLAN — CHỜ REVIEW |

| 2026-12-22 | CHG-096 | AUD-002 — triển khai W1 JSON Schema/semantic validator và CI | Triển khai schema Draft 2020-12 candidate, dependency jsonschema pin riêng cho W1, W1 semantic validator, CLI và tests; bổ sung endpoint_id cho denominator ENDPOINT_ASSESSABLE ở 3 fixture PHY_03 và đối chiếu expected-vs-actual assessment. Bảo toàn W0; cập nhật workflow để chạy W0 + W1 + CLI fixture. GitHub Actions run 51004438026 SUCCESS gồm W0 unit tests, registry validator, W1 tests và 3 fixture PHY_03. Tạo DOC-067; cập nhật DOC-065/066, DOC-009 và QLDA-004. Kết quả chỉ là structural/semantic CI trên synthetic slice; DOC-063 và domain/measurement approval vẫn chờ review; không xác minh V2.2, không tạo DB/production vocabulary, không mở scoring/OVR/G10/runtime; DEC-027 giữ nguyên. | IMPLEMENTATION CANDIDATE — TECHNICAL CI PASS; CHỜ DOMAIN/PRODUCTION REVIEW |

| 2026-12-22 | CHG-097 | AUD-002 — rà soát khoảng trống triển khai W1 và siết timestamp UTC | Đối chiếu semantic validator/schema với DOC-063 v0.4.0, lập DOC-068 gồm 10 gap về assertion/evidence, actor visibility, chronology, endpoint-denominator consistency, raw/derived observations, estimand refs, DEC-027 và source/vocabulary provenance. Sửa validator để timestamp event/observation phải xác định UTC tường minh; bổ sung 4 negative tests cho timestamp thiếu timezone và offset khác UTC. GitHub Actions run mới được kích hoạt, chờ kết quả xác nhận. Chưa tuyên bố DOC-063 full conformance hoặc production approval; không tạo ground truth, không thay source/workbook/scoring/OVR/G10/runtime. | ENGINEERING GAP AUDIT — UTC GUARD CI PASS (RUN 51004992650); CHỜ DOMAIN/MEASUREMENT REVIEW |

| 2026-12-22 | CHG-098 | AUD-002 — W1 chronology and event-graph integrity | Bổ sung semantic checks cho thứ tự parent-event/child-event, phát hiện chu trình trong parent-event graph và bảo đảm annotation evidence window không đảo thứ tự thời gian. Thêm 3 negative tests. GitHub Actions run [51005254533](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51005254533) SUCCESS; cả 9 bước chính hoàn tất, gồm W0, registry 88 thuộc tính, W1 schema/semantic và CLI ba fixture PHY_03. DOC-068 được cập nhật; vẫn còn gap actor-visible evidence, assertion semantics, endpoint consistency, raw/derived lineage, estimand/provenance và DEC-027. | STRUCTURAL GUARDS IMPLEMENTED — CI PASS; CHỜ DOMAIN/MEASUREMENT REVIEW |

| 2026-12-22 | CHG-099 | AUD-002 — W1 assertion contract checks | Siết JSON Schema: comparison_mode chỉ nhận EXACT, SET_MEMBERSHIP, REFERENCE_EQUALITY, MUST_BE_ABSENT; bổ sung trường evidence_refs/adjudication_ref tùy chọn. Semantic validator kiểm tra assertion ID không trùng trong từng namespace và các evidence/adjudication refs đã khai báo phải trỏ tới record tồn tại. Bổ sung 3 negative tests (mode không hợp lệ, evidence dangling, assertion ID trùng). GitHub Actions [run #40](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51006400931) SUCCESS trên commit 7d4b023; toàn bộ 9 bước chính thành công, gồm W0, registry, W1 schema/semantic và 3 fixture PHY_03. DOC-068 cập nhật GAP-02: còn thiếu phân loại assertion nào bắt buộc evidence và kiểm tra semantic target paths. | ASSERTION STRUCTURE GUARDS IMPLEMENTED — CI PASS; CHỜ DOMAIN/MEASUREMENT REVIEW |

| 2026-12-22 | CHG-100 | AUD-002 — W1 endpoint/raw observation state consistency | Semantic validator hiện đối chiếu assessment_state giữa endpoint_assessment và raw observation được endpoint tham chiếu; mismatch bị từ chối. Bổ sung 1 negative test. GitHub Actions [run #42](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51006545488) SUCCESS trên commit 219fa3f; đủ 9 bước chính (W0, registry 88 thuộc tính, W1 schema/semantic, 3 fixture PHY_03). DOC-068 cập nhật GAP-05: còn cần hoàn thiện các tổ hợp state/denominator và provenance định nghĩa mẫu số. | ENDPOINT STATE GUARD IMPLEMENTED — CI PASS; CHỜ DOMAIN/MEASUREMENT REVIEW |


| 2026-12-22 | CHG-101 | AUD-002 — DOC-069 cognition visibility và DEC-027 shared first-touch contract audit | Đối chiếu DOC-061/062/063 với W1 schema/validator. Xác nhận actor-visible cognition và shared TECH_02/BALL_01 đã có nguyên tắc nghiệp vụ nhưng extension JSON chưa định nghĩa đủ field/type/requiredness/enum/reference paths để triển khai validator an toàn. Tạo DOC-069 ghi rõ gap và contract clarification cần có; không tự suy diễn schema, không tạo ground truth, không thay đổi scoring/OVR/G10/runtime hoặc source workbook. Đăng ký DOC-069 trong catalog. | ENGINEERING CONTRACT AUDIT — IMPLEMENTATION MAPPING REQUIRED |

| 2026-12-22 | CHG-102 | AUD-002 — DOC-070 typed extension contract proposal | Tạo đề xuất cấu trúc có kiểu và semantic invariants cho actor-view/cue/detection/decision của ATTACK_05/DEF_01 và shared reception track của TECH_02/BALL_01 theo DEC-027. Tách perception, decision, execution, outcome; đề xuất chống hindsight, occlusion eligibility, duplicate reception/event/denominator, unavailable intent và independent score output. Field/state đều đánh dấu candidate; chưa sửa schema v0.4.0, validator, fixtures hoặc CI vì cần domain review trước khi khóa contract. Đăng ký DOC-070 trong catalog. | ENGINEERING CONTRACT PROPOSAL — DOMAIN REVIEW REQUIRED |

| 2026-12-22 | CHG-103 | AUD-002 — DOC-071 typed extension traceability review | Đối chiếu DOC-070 từng nhóm với DOC-061/062/063. Xác nhận DOC-062 gồm 67 scenario rows trên 13 fixture groups, bao phủ 14 attribute IDs; TECH_02/BALL_01 là một shared group theo DEC-027, không phải thiếu nhóm. Lập mapping field-level cho ATTACK_05, DEF_01 và shared first-touch; ghi rõ các gap về partial occlusion, view basis, response timeout, false-alarm opportunities, action-set, timestamp semantics, shared denominator và score-output namespace. 11 fixture groups còn lại nằm ngoài DOC-070 scope. Không sửa schema/code/fixtures/CI; DOC-063 v0.4.0 giữ nguyên. | ENGINEERING TRACEABILITY REVIEW — CONTRACT NOT FROZEN |

| 2026-12-22 | CHG-104 | AUD-002 — DOC-071 executable schema/validator cross-check | Kiểm tra trực tiếp JSON Schema Draft 2020-12 và W1 semantic validator: xác nhận namespace hiện có cho actor/event/opportunity/observation/annotation, versioned vocabulary/dictionary và scoped denominator_memberships. Xác nhận extensions hiện chỉ là object mở; validator chưa đọc extension, actor-view/cue/detection/decision, shared reception, hindsight leakage hoặc score outputs; schema cũng chưa có canonical score-output namespace. Bổ sung DOC-071 §8 để định ranh giới triển khai an toàn. Không sửa schema/code/fixtures/CI; không tạo field path giả. | ENGINEERING CROSS-CHECK — EXTENSION NOT IMPLEMENTED |

| 2026-12-22 | CHG-105 | AUD-002 — DOC-072 typed extension decision register | Lập bảng quyết định field-level cho cognition và DEC-027. Phân loại S (safe structural), R (representation), D (domain decision), O (owner/architecture). Chốt các quy tắc cấu trúc có nguồn: tái sử dụng actor/event/opportunity/observation/annotation IDs, event-backed chronology, scoped denominator_memberships, extension_id/version/protocol_ref, evidence/adjudication refs, shared first-contact event/opportunity, pair attribute IDs và intent declaration. Giữ mở partial occlusion, cue taxonomy, timeout, false-alarm exposure, feasible action set, reachability/lifecycle/horizon và score-output namespace. Bổ sung DOC-070 §9 để đồng bộ common envelope. Không sửa schema/code/fixtures/CI. | ENGINEERING DECISION REGISTER — DOMAIN SEMANTICS OPEN |

| 2026-12-22 | CHG-106 | AUD-002 — W1 schema v0.5.0 typed extension draft | Tạo artifact riêng `schemas/aud002_w1/fixture.schema.v0.5.0.draft.json`, giữ nguyên executable `fixture.schema.json` v0.4.0. Draft bổ sung typed structural shapes cho ATTACK_05, DEF_01 và shared_first_touch; yêu cầu extension_id/version/protocol_ref; dùng canonical actor/event/opportunity/observation references; hỗ trợ non-cue opportunity cho DA-03 và intent declaration có điều kiện. Vocabularies visibility/cue/action/timeout/reachability vẫn để mở; chưa nối CLI/validator/CI. Tạo DOC-073 mô tả phạm vi và promotion gates. | ADDITIVE DRAFT ONLY — NOT APPROVED / NOT IN CI |

| 2026-12-22 | CHG-107 | AUD-002 — v0.5.0 draft schema structural validation | Bổ sung điều kiện schema: response_state=DETECTED bắt buộc detection_event_id theo DOC-072 COG-06. Tạo bộ test draft độc lập, kiểm tra Draft 2020-12 meta-schema, envelope tương thích, positive/negative cognition, non-cue opportunity, shared pair và intent declaration. GitHub Actions run [#46](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51010067117) SUCCESS. Bổ sung tiếp baseline-diff guard để xác nhận required fields và toàn bộ $defs hiện hữu của v0.4.0 không bị thay đổi; GitHub Actions run [#47](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51010169008) SUCCESS. Không đưa draft vào CLI/semantic validator, không đổi production schema v0.4.0. | DRAFT STRUCTURAL TESTS + BASELINE PRESERVATION — CI PASS |

| 2026-12-22 | CHG-108 | AUD-002 — v0.5.0 draft semantic reference/chronology harness | Tạo `draft_v050_semantic_validator.py` tách biệt production v0.4.0. Bổ sung guard về actor identity, dangling refs cho actor-view/cue/non-cue/detection/decision, detection/decision không trước cue onset, chống hindsight evidence, shared opportunity/first-contact identity và thứ tự observation incoming/contact/post-contact. 8 kiểm tra semantic draft mới cùng pipeline cũ đã PASS tại GitHub Actions [run #50](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51010896928). Run #49 từng FAIL do test fixture khai báo sai tình huống wrong-opportunity; đã sửa fixture và run #50 PASS. Không thay production CLI/validator/schema v0.4.0. | DRAFT-ONLY SEMANTIC GUARDS — CI PASS; DOMAIN RULES OPEN |

| 2026-12-22 | CHG-109 | AUD-002 — v0.5.0 draft decision/uniqueness guards | Mở rộng draft-only semantic harness: kiểm tra ID duy nhất cho actor-view/cue/detection/decision/non-cue trong từng namespace; detection không trước non-cue opportunity; decision cue/event/evidence refs, actor identity và decision không trước cue onset. Bổ sung test positive/negative. GitHub Actions [run #52](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51011171685) SUCCESS; 44 W1 tests pass, registry 88 thuộc tính và 3 fixture PHY_03 đều pass. Không thay production v0.4.0 CLI/validator. Feasible-action-set semantics vẫn mở vì chưa có namespace chuẩn. | DRAFT-ONLY SEMANTIC GUARDS — CI PASS; DOMAIN/ARCHITECTURE GATES OPEN |


| 2026-12-22 | CHG-110 | AUD-002 — DOC-074 W1 scenario coverage matrix and gap audit | Đối chiếu toàn bộ 67 scenario rows thuộc 13 fixture groups/14 attribute IDs trong DOC-062 với schema v0.4.0, v0.5.0 draft, fixture JSON, validator, tests và CI evidence. Tạo DOC-074 cùng coverage_matrix.csv. Phân loại 3 row executable (AG-01/03/05), 17 row typed draft partial (FT/ES/DA) và 47 row design-only/no row-specific executable coverage. Giữ nguyên production v0.4.0, DEC-027, source definitions, scoring, OVR/G10 và runtime. | ENGINEERING COVERAGE AUDIT — NOT DOMAIN APPROVAL |


| 2026-12-22 | CHG-111 | AUD-002 — xác minh CI sau coverage matrix DOC-074 | Kiểm tra workflow run #53 (51011837145) được kích hoạt bởi thay đổi coverage CSV. Job SUCCESS ở compileall, W0 unit tests, registry 88 thuộc tính, W1 schema/semantic tests (44 tests) và CLI ba fixture PHY_03. Làm rõ run này chỉ xác nhận pipeline hiện hữu không bị phá vỡ; không kiểm thử trực tiếp 67 dòng matrix, không tăng scenario fixture coverage. Cập nhật DOC-074 v0.1.1 và QLDA-004. | CI PASS — COVERAGE INVENTORY ONLY |


| 2026-12-22 | CHG-112 | AUD-002 — bổ sung AG-04 synthetic multi-endpoint fixture | Tạo fixture tổng hợp AG-04 cho trường hợp thời gian hoàn thành nhanh nhưng độ lệch đường chạy vượt mức dung sai fixture-only; thêm test xác nhận course_completion_time và route_deviation có observation ID/đơn vị độc lập, không có composite score. Giữ schema/CLI production v0.4.0 và toàn bộ ngưỡng/domain semantics chưa duyệt. | ADDITIVE SYNTHETIC FIXTURE — CI PASS |
| 2026-12-22 | CHG-113 | AUD-002 — xác minh AG-04 qua GitHub Actions run #55 | Run #55 (51012504940) SUCCESS: compileall, W0 tests, registry 88 thuộc tính, 45 W1 tests và CLI bốn fixture PHY-03 đều pass. DOC-074/coverage matrix cập nhật 4 executable, 17 typed-draft partial, 46 design-only; không coi đây là domain/empirical validation. | TECHNICAL CI PASS — DOMAIN APPROVAL PENDING |


| 2026-12-22 | CHG-114 | AUD-002 — bổ sung AG-02 reactive cue synthetic fixture | Tạo fixture AG-02 với cue bất ngờ, cue visibility annotation, cue/movement event timestamp riêng và latency observation độc lập; thêm semantic test, không gộp latency với preplanned execution, không thêm score/threshold. | ADDITIVE SYNTHETIC FIXTURE — CI PASS |
| 2026-12-22 | CHG-115 | AUD-002 — xác minh AG-02 qua GitHub Actions run #58 | Run #58 (51013259235) SUCCESS: compileall, W0 tests, registry 88 thuộc tính, 46 W1 tests và CLI năm fixture PHY-03 đều pass. DOC-074/coverage matrix cập nhật 5 executable, 17 typed-draft partial, 45 design-only; visibility/occlusion domain approval vẫn pending. | TECHNICAL CI PASS — DOMAIN APPROVAL PENDING |
| 2026-12-22 | CHG-116 | AUD-002 W1 — shared first touch | Bổ sung guard draft v0.5 cho canonical event/opportunity ID và denominator membership; thêm 3 kiểm thử âm tổng hợp; giữ nguyên production v0.4.0; GitHub Actions run #61 SUCCESS. Chưa giải quyết alias ID của cùng tiếp xúc vật lý, reachability, lifecycle hoặc post-contact horizon. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-117 | AUD-002 W1 — FT reachability evidence | Bổ sung semantic guard cho annotation adjudication: tham chiếu phải tồn tại, target trùng opportunity, evidence-window event hợp lệ và không đảo thứ tự; thêm 2 kiểm thử âm tổng hợp. Không phán quyết reachability thực tế; production v0.4.0 không đổi. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-118 | AUD-002 W1 — FT dedup assertion | Bổ sung kiểm tra tham chiếu annotation khử trùng lặp: phải tồn tại, target đúng first-contact event, evidence-window resolve và không đảo thời gian; thêm 2 kiểm thử âm tổng hợp. CI #69 SUCCESS. Chưa phát hiện alias vật lý giữa các ID khác nhau; production v0.4.0 không đổi. | ĐÃ GHI NHẬN |
| 2026-12-22 | CHG-119 | AUD-002 W1 — source event identity | Bổ sung cặp source_system_id + source_event_id trong schema draft; kiểm tra đủ cặp và chống trùng trong cùng namespace, cho phép trùng ID cục bộ giữa các nguồn khác nhau. 3 test tổng hợp; CI #74 SUCCESS. Chưa giải quyết alias tiếp xúc vật lý xuyên nguồn. | ĐÃ GHI NHẬN |

| 2026-12-22 | CHG-120 | AUD-002 W1 — hardening source-event identity | Draft semantic validator từ chối `source_system_id`/`source_event_id` rỗng hoặc chỉ có whitespace; thêm 1 negative test tổng hợp. Không trim/normalize ID nguồn, không thay production v0.4.0, không giải quyết cross-source physical alias, không tăng scenario coverage. | DRAFT-ONLY STRUCTURAL GUARD — CI VERIFIED #81 |

| 2026-12-22 | CHG-121 | AUD-002 W1 — shared reception phase integrity | Draft semantic validator từ chối cùng observation ID xuất hiện ở nhiều phase incoming/contact/post-contact, kể cả khi thiếu timestamp; thêm 1 negative test tổng hợp. Không định nghĩa reception lifecycle/horizon; production v0.4.0, scoring, OVR/G10 và runtime không đổi. | DRAFT-ONLY STRUCTURAL GUARD — CI PENDING |

| 2026-12-22 | CHG-122 | AUD-002 W1 — reception phase-reference uniqueness | Draft semantic validator từ chối observation ID bị lặp trong cùng phase list incoming/contact/post-contact, đồng thời giữ guard chống trùng chéo phase; thêm negative test tổng hợp. GitHub Actions run #81 (51019361773) SUCCESS trên W0, registry 88 thuộc tính, W1 schema/semantic tests và năm fixture PHY_03 CLI. Không đổi production v0.4.0, domain approval, coverage, scoring, OVR/G10 hoặc runtime. | DRAFT-ONLY STRUCTURAL GUARD — CI VERIFIED |

| 2026-12-22 | CHG-123 | AUD-002 W1 — CC-05 tracking dropout và coverage matrix | Sửa annotation reference của fixture CC-05; xác minh TECH_03 CLI qua GitHub Actions #128; cập nhật DOC-074 v0.2.2 và coverage CSV lên 8/67 executable, 17 typed-draft partial, 42 design-only; GitHub Actions #129 xác nhận pipeline pass sau cập nhật CSV. Không thay production v0.4.0, scoring, OVR/G10 hoặc runtime. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-124 | AUD-002 W1 — hoàn tất fixture Close Control CC-02 và CC-04 | Bổ sung CC-02 tách ball-player proximity khỏi playable-envelope exit/control loss; bổ sung CC-04 opponent challenge pre-emption dưới dạng INELIGIBLE/NOT_ASSESSED, loại khỏi eligible cohort. Thêm hai focused tests; CI #133 SUCCESS; coverage CSV/DOC-074 cập nhật 10/67 executable, 17 typed-draft partial, 40 design-only. Không thêm threshold, score, OVR/G10 hay gameplay binding; domain approval vẫn pending. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-125 | AUD-002 W1 — hoàn tất TECH_04 Dribbling DR-01..DR-05 | Bổ sung năm fixture take-on: bypass+retain, bypass+loss, defender ineligible, pass/no-attempt và foul/contact interruption. DR-05 outcome được biểu diễn CENSORED với observation_id=null theo contract v0.4.0; sửa tên fixture để test helper resolve đúng. CI #144 xác nhận DR-01..04; CI #151 SUCCESS xác nhận DR-05 và toàn bộ TECH_04 CLI. DOC-074 lên v0.2.3; coverage CSV 15/67 executable (22.4%), 17 typed-draft partial, 35 design-only. Không sửa production schema, threshold, scoring, OVR/G10 hoặc gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-126 | AUD-002 W1 — hoàn tất TECH_08 Through Ball TB-01..TB-05 | Bổ sung năm fixture và năm focused tests: corridor/run/trajectory hợp lệ, release pace không phù hợp, receiver chạy muộn, defender interception/access và không có corridor khả thi. Thêm TECH_08 CLI vào GitHub Actions; sửa dictionary-reference metadata sau CI phát hiện thiếu status. CI #164 SUCCESS trên toàn pipeline, gồm TECH_08 CLI. DOC-074 v0.2.4; coverage 20/67 executable (29.9%), 17 typed-draft partial, 30 design-only. Không đổi production schema, threshold, scoring, OVR/G10 hoặc gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-127 | AUD-002 W1 — hoàn tất TECH_09 Crossing CR-01..CR-05 | Bổ sung năm fixture và năm focused tests: open-play cross, receiver không thể contest, set-piece stratum, cut-back stratum và blocked-before-release. Thêm TECH_09 CLI vào CI; GitHub Actions #172 SUCCESS toàn pipeline, bao gồm TECH_09 CLI. DOC-074 v0.2.5; coverage 25/67 executable (37.3%), 17 typed-draft partial, 25 design-only. Không đổi production schema, threshold, scoring, OVR/G10 hoặc gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-128 | AUD-002 W1 — hoàn tất TECH_11 Finishing FN-01..FN-05 | Bổ sung năm fixture và focused tests: target intent khai báo trước strike, target intent unavailable, keeper save tách khỏi execution, goal sau keeper error/deflection không đổi execution descriptor, defender block trước shooter contact. Thêm TECH_11 CLI vào CI; GitHub Actions #181 SUCCESS toàn pipeline gồm TECH_11 CLI. DOC-074 v0.2.6; coverage 30/67 executable (44.8%), 17 typed-draft partial, 20 design-only. Không thay production schema, threshold, scoring, OVR/G10 hoặc gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-129 | AUD-002 W1 — hoàn tất BALL_03 Shielding SH-01..SH-05 | Bổ sung năm fixture và focused tests: eligible pressure + retained possession, close proximity nhưng đối thủ có clear access và thắng bóng, opponent không thể reach nên ineligible, intentional pass release và tracking dropout làm attribution partial. Thêm BALL_03 CLI vào CI; GitHub Actions #189 SUCCESS toàn pipeline gồm BALL_03 CLI. DOC-074 v0.2.7; coverage 35/67 executable (52.2%), 17 typed-draft partial, 15 design-only. Không đổi production schema, threshold, scoring, OVR/G10 hoặc gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-130 | AUD-002 W1 — hoàn tất ATTACK_01 Attacking Positioning AP-01..AP-04 | Bổ sung bốn fixture và focused tests: multiple feasible choices, same endpoint/different path, fixed set-piece no-choice, useful position/no reception. Position-quality endpoint giữ UNAVAILABLE do chưa có approved versioned rubric; không tự tạo score. Thêm ATTACK_01 CLI vào CI; GitHub Actions #196 SUCCESS toàn pipeline. DOC-074 v0.2.8; coverage 39/67 executable (58.2%), 17 typed-draft partial, 11 design-only. Không đổi production schema, scoring, OVR/G10 hoặc gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-131 | AUD-002 W1 — hoàn tất ATTACK_02 Off-ball Movement OM-01..OM-05 | Bổ sung năm fixture và focused tests: short lane-opening movement, long run without additional option, decoy run/team-space creation, two-runner shared space with unresolved allocation, stationary HOLD_SUPPORT. Thêm ATTACK_02 CLI vào CI; GitHub Actions #204 SUCCESS toàn pipeline. DOC-074 v0.2.9; coverage 44/67 executable (65.7%), 17 typed-draft partial, 6 design-only. Không tạo utility score, allocation weight, OVR/G10 hay gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-132 | AUD-002 W1 — hoàn tất GK_03 Catching GK-01..GK-06 | Bổ sung sáu scenario fixture/test; GK-05 negative fixture được semantic validator reject khi catchability ground truth phụ thuộc eventual catch result; GK-03 safe punch không bị tính là failed catch; GK-06 giữ ambiguity. Thêm semantic guard và GK_03 CLI vào CI; GitHub Actions #214 SUCCESS toàn pipeline. DOC-074 v0.3.0; coverage 50/67 executable (74.6%), 17 typed-draft partial, 0 design-only. Không thêm catch threshold, keeper score, OVR/G10 hoặc gameplay. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-133 | AUD-002 W1 — CI #243 xác minh 16 typed-draft scenario rows | Bổ sung 16 fixture v0.5 draft cho FT-01..04/06..07, ES-01..05, DA-01..05; thêm row-specific schema/semantic tests vào CI. GitHub Actions #243 SUCCESS trên draft test và toàn bộ W0/W1/production CLI steps. FT-05 được đánh dấu DRAFT_TYPED_BLOCKED: schema hiện yêu cầu first_contact_event_id nên không thể mô tả trung thực opponent deflection trước player contact; không tạo fixture giả. Coverage không đổi: 50 production executable, 16 draft fixture-backed, 1 draft blocked, 0 design-only. Production v0.4.0, scoring, OVR/G10 và gameplay không đổi. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-134 | AUD-002 W1 — đặc tả hướng xử lý FT-05 no-player-contact | Ghi nhận proposal additive v0.5 draft: contact_state, reception_terminal_event_id, first_contact_event_id có điều kiện, contact observations có điều kiện; liệt kê positive/negative semantic tests. FT-05 tiếp tục blocked, không tạo fixture cho tới khi schema/harness và domain/estimand semantics được làm rõ. Không đổi schema production v0.4.0. | DESIGN PROPOSAL — IMPLEMENTATION PENDING |

| 2026-12-22 | CHG-135 | AUD-002 W1 — triển khai conditional contact state cho FT-05 | Schema v0.5.0 draft bổ sung CONTACTED/NO_PLAYER_CONTACT/UNRESOLVED và reception_terminal_event_id; first_contact_event_id chỉ bắt buộc khi CONTACTED. FT-04 được sửa để không gán nhầm terminal event thành player contact; FT-05 có fixture opponent deflection trước player contact. UNKNOWN eligibility/NOT_ASSESSED giữ nguyên. GitHub Actions #246 SUCCESS trên W1 schema/semantic, 17 draft fixtures và toàn bộ production CLI steps. Production v0.4.0 không đổi. | TECHNICAL CI PASS — DOMAIN/MEASUREMENT REVIEW PENDING |

| 2026-12-22 | CHG-136 | Tạo C++ Simulation Core M0 và CI build/test | Bổ sung CMake C++20 library, Vec2/PlayerMotionState/MovementInput/MovementConfig, semi-implicit Euler integrator với explicit acceleration/speed caps, validation và replay tests; thêm workflow C++ Simulation Core. GitHub Actions #1 SUCCESS trên Configure/Build/CTest. Đây là kernel chuyển động 2D engine-independent, chưa phải locomotion bóng đá hoàn chỉnh hay Unreal project. | PORTABLE C++ M0 BUILD/TEST PASS — UNREAL INTEGRATION PENDING |

| 2026-12-22 | CHG-137 | C++ Simulation Core — bổ sung heading và bounded turn | PlayerMotionState có headingRadians; MovementInput nhận desiredHeadingRadians optional; MovementConfig có maxTurnRateRadiansPerSecond; simulator xử lý shortest angular path, turn-rate cap và finite validation. Thêm tests wrap-boundary, turn-rate limit, missing target và invalid heading. GitHub Actions C++ Simulation Core #2 SUCCESS. Chưa có braking/traction/animation/ball/Unreal integration. | C++ KINEMATIC SLICE CI PASS — GAMEPLAY CALIBRATION PENDING |

| 2026-12-22 | CHG-138 | C++ Simulation Core — bổ sung bounded braking/deceleration | MovementInput thêm brakingIntensity [0,1], MovementConfig thêm maxBrakingDeceleration; braking giảm tốc theo intensity × deceleration × dt, giữ hướng vận tốc và clamp ở 0 để không tự đảo chiều. Tests full/partial braking, stop-without-reversal và invalid-input. GitHub Actions C++ Simulation Core #3 SUCCESS. Không mô hình hóa traction/friction hoặc tuning cầu thủ thật. | C++ KINEMATIC SLICE CI PASS — PHYSICS CALIBRATION PENDING |

| 2026-12-22 | CHG-139 | C++ Simulation Core — thêm ball motion kernel 3D | Bổ sung Vec3, BallMotionState/Config/Simulator, semi-implicit free-flight dưới gravity và ground-plane response với restitution/tangential retention. Đăng ký BallMotionTests thành executable riêng trong CTest. GitHub Actions C++ Simulation Core #5 SUCCESS; cả player và ball test executable đều chạy qua CTest. Chưa có spin/drag/rolling resistance/player contact/kick/trap. | BALL KINEMATIC/IMPACT SLICE CI PASS — PHYSICS VALIDATION PENDING |

| 2026-12-22 | CHG-140 | Ball Motion Kernel — bổ sung rolling deceleration | Thêm rollingDeceleration tường minh; tách resting contact khỏi impact để tránh gravity gây bounce giả lặp lại, giảm tốc ngang theo deceleration × dt và clamp tại 0. Không áp dụng ma sát lăn khi bóng đang bay. GitHub Actions C++ Simulation Core #6 SUCCESS; Configure/Build/CTest đều pass. | BALL ROLLING SLICE CI PASS — PHYSICS VALIDATION PENDING |

| 2026-12-22 | CHG-141 | Ball Motion Kernel — xuất contact event | Thêm BallMotionStepResult và stepWithEvents() để báo groundImpact/restingContact tách biệt; giữ nguyên step() trả BallMotionState để tương thích API hiện tại. Tests phân loại impact, resting contact và airborne/no-contact. GitHub Actions C++ Simulation Core #7 SUCCESS; Configure/Build/CTest đều pass. | CONTACT EVENT SLICE CI PASS — GAMEPLAY INTEGRATION PENDING |

| 2026-12-22 | CHG-142 | Ball Motion Kernel — bổ sung contact geometry và ground-plane edge case | GroundImpactEvent ghi nhận contact point/normal, incoming/outgoing velocity và normal velocity change; phân loại va chạm khi bóng đến đúng mặt phẳng sân. GitHub Actions C++ Simulation Core #9 SUCCESS. Đây là dữ liệu vận tốc, không phải physical impulse. | CONTACT GEOMETRY CI PASS — PHYSICS VALIDATION PENDING |
| 2026-12-22 | CHG-143 | Ball Motion Kernel — generic impulse response | Thêm applyImpulse(state, impulse, mass), cập nhật velocity theo impulse/mass, giữ nguyên position; validate mass/state/impulse và overflow. Unit tests kiểm tra mass scaling, zero impulse và invalid inputs. Generic interface chưa phải kick/trap model, chưa có tuning hoặc calibration. | IMPLEMENTED — CI PENDING |

| 2026-12-22 | CHG-144 | Portable collision query primitives | Thêm CollisionFilter mutual category/mask predicate; SphereCollider/CapsuleCollider; sphere-sphere và sphere-capsule overlap/touch query trả normal, contact point và penetration; deterministic fallback cho degenerate geometry; thêm CTest suite. Chỉ narrow-phase query, chưa có response/CCD/world manager. GitHub Actions #14 SUCCESS: Configure/Build/CTest pass. | ENGINEERING SLICE CI PASS — PHYSICS VALIDATION PENDING |

| 2026-12-22 | CHG-145 | Swept sphere CCD query | Bổ sung sweepSphereAgainstSphere() tính earliest time-of-impact cho sphere chuyển động tuyến tính so với sphere đứng yên; trả timeFraction và ContactGeometry; xử lý initial overlap, stationary miss, exact tangency và invalid inputs. GitHub Actions #17 SUCCESS: Configure/Build/CTest pass. Đây là continuous query, chưa phải collision response hay CCD world orchestration. | ENGINEERING SLICE CI PASS — WORLD INTEGRATION PENDING |

| 2026-12-22 | CHG-146 | Swept sphere versus capsule CCD | Mở rộng CCD từ sphere target sang capsule đứng yên: kiểm tra cylinder body và hai spherical end caps, chọn earliest hit; initial overlap được xử lý trước; degenerate capsule được hỗ trợ qua endpoint query. Tests cover cylinder crossing, end-cap crossing, initial overlap và miss. GitHub Actions #21 SUCCESS: Configure/Build/CTest pass. | ENGINEERING SLICE CI PASS — WORLD INTEGRATION PENDING |

| 2026-12-22 | CHG-147 | Correct capsule CCD miss fixture | GitHub Actions #20: Configure/Build PASS; CTest caught that the intended miss fixture at y=3.0 was exactly tangent to the endpoint cap (combined radius 1.0), so the implementation correctly returned a hit. Corrected the fixture to y=3.1; GitHub Actions #21 SUCCESS. No production algorithm change in this correction. | FIXTURE CORRECTED — CI PASS |

| 2026-12-22 | CHG-148 | Normal collision impulse and positional correction | Thêm resolveNormalImpulse() cho normal impulse của một contact, dùng inverse mass và restitution do caller cung cấp; separating pair/static pair no-op. Thêm computePositionalCorrection() trả offsets mass-weighted với penetration slop và correction percentage caller-supplied. Tests bao phủ momentum, elastic/inelastic, static, separating, slop và invalid inputs. GitHub Actions #27 SUCCESS: Configure/Build và toàn bộ CTest 3/3 pass. | ENGINEERING SLICE CI PASS — MULTI-CONTACT/GAMEPLAY PENDING |

| 2026-12-22 | CHG-149 | Collision response CI include fix | Run #26 exposed that the expanded collision test file did not include CollisionResponse.h and therefore could not see the new API declarations. Added the missing include and required using declarations; run #27 passed Configure/Build/CTest 3/3. | TEST INTEGRATION FIX — CI PASS |

| 2026-12-22 | CHG-150 | Coulomb tangential friction impulse | Bổ sung resolveFrictionImpulse(): tách vận tốc tiếp tuyến khỏi normal component, tính impulse theo inverse mass và clamp theo frictionCoefficient × normalImpulseMagnitude; caller cung cấp hệ số, không hardcode vật liệu. Tests cover Coulomb clamp, unconstrained case, normal velocity preservation, zero impulse/static pair và invalid coefficient. GitHub Actions #34 SUCCESS: Configure/Build/CTest 3/3 pass. | ENGINEERING SLICE CI PASS — MATERIAL CALIBRATION PENDING |

| 2026-12-22 | CHG-151 | Friction test declaration import fix | Run #33 exposed a missing using declaration for resolveFrictionImpulse in CollisionTests.cpp. Added the declaration; GitHub Actions #34 SUCCESS. No production algorithm change. | TEST INTEGRATION FIX — CI PASS |


## CHG-152 — Ball–Player Capsule Contact Response (2026-12-22)

- Added `BallPlayerContact.h/.cpp` to orchestrate sphere–capsule contact query, normal impulse, Coulomb-limited friction using post-normal velocities, and mass-weighted positional correction.
- Added a dedicated CTest executable with coverage for approaching overlap, no contact, separating contact, static player, tangential friction, and invalid coefficients.
- All collider dimensions, inverse masses and response/correction coefficients remain caller supplied; no gameplay calibration is claimed.
- CI verification for the latest commit is pending. See DOC-081.


## CHG-153 — Ball–Player Contact CI verification (2026-12-22)

- GitHub Actions [C++ Simulation Core run #39](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51042057508) SUCCESS on commit `181cb5858c944cd15a46caceba66404138f8d634`.
- CMake Configure, warning-as-error Build, and all CTest suites passed, including the dedicated `ball_player_contact_tests`.
- Run #38 exposed a multi-character newline literal in the new test output; corrected the test literal, and run #39 verified the correction. No production collision algorithm change was needed for this test-fixture fix.
- DOC-081 and DOC-009 registry updated. Empirical gameplay validation and collider/material calibration remain open.


## CHG-154 — Kick, Pass and Trap Action Primitives (2026-12-22)

- Added `BallInteraction.h/.cpp` with kick/pass impulse actions and a velocity-relative trap response.
- Kick/pass share the same impulse-to-velocity primitive; their direction and magnitude are caller supplied. Pass targeting/assistance is not part of this layer.
- Trap retention is caller supplied in [0,1]; no physical calibration is claimed.
- Added dedicated `ball_interaction_tests`; CI verification pending. See DOC-082.


## CHG-155 — Kick, Pass and Trap CI verification (2026-12-22)

- GitHub Actions [C++ Simulation Core run #43](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51042536070) SUCCESS on commit `6bacfe5578188b3f19179011009dac00adb3b4e7`.
- CMake Configure, warning-as-error Build and all CTest suites passed, including `ball_interaction_tests`.
- Kick/pass use the same impulse primitive with caller-supplied impulse and ball mass. Trap uses caller-supplied relative-velocity retention. No empirical calibration or gameplay targeting is claimed.
- DOC-082 and document registry updated.


## CHG-156 — Contact-Gated Ball–Foot Actions (2026-12-22)

- Added `BallFootAction.h/.cpp`: builds the ball sphere from its current position and caller-supplied radius, then queries contact against a caller-supplied spherical foot proxy.
- Kick/pass/trap candidate response is applied only on overlap or exact touch; separated foot/ball pairs preserve the original ball state and do not apply the action.
- Added dedicated `ball_foot_action_tests` for overlap, no-contact rejection, exact touch, contact-normal orientation and invalid radius.
- Foot proxy geometry, impulse/mass, trap retention and all physical tuning remain caller supplied. No animated foot rig, swing mechanics or empirical calibration is claimed.
- GitHub Actions [C++ Simulation Core run #47](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51043351727) SUCCESS on commit `852603d3f2ebcbce25e8d226135396a77fb35f71`.
- CMake Configure, warning-as-error Build and all CTest suites passed, including `ball_foot_action_tests`. See DOC-083.


## CHG-157 — Capsule Foot Contact Proxy (2026-12-22)

- Replaced the spherical foot proxy in `BallFootActionInput` with a caller-positioned `CapsuleCollider` and switched the gate to the existing sphere/capsule contact query.
- The capsule segment can represent an elongated foot/ankle contact region while keeping dimensions and world-space endpoints caller supplied.
- Extended tests with contact along the capsule segment and normal orientation. Existing overlap, separation and exact-touch cases now run through the capsule query.
- GitHub Actions [run #51](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51047311802) SUCCESS on commit `9e24b23f35fda612d43ec1efe4999359205059b5`.
- CMake Configure, warning-as-error Build and all CTest suites passed, including the capsule-based `ball_foot_action_tests`.
- Runs #48–#50 exposed an incorrect normal-direction expectation in the new test's centerline-degenerate geometry; the fixture was moved off the capsule axis and corrected to expect the resulting +Y normal. Run #51 confirms the corrected test. No production collision algorithm change was required for this test correction.
- The proxy remains geometric only; no limb animation, foot orientation solver or empirical calibration is claimed. DOC-083 and the document registry record the verified result.

## CHG-158 — Swept Ball–Foot Contact-Gated Actions (2026-12-22)

- Added `applySweptBallFootAction()`: sweep a ball sphere from caller-supplied start to end position against a stationary capsule foot proxy using the existing sphere/capsule CCD query.
- On hit, the earliest normalized time-of-impact is returned and kick/pass/trap is evaluated at the interpolated ball impact position. On miss, the candidate action is rejected, velocity is preserved and ball position advances to the supplied end position.
- Added fast pass-through and clear-miss tests to `ball_foot_action_tests`.
- GitHub Actions [run #52](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048068611) SUCCESS on implementation commit `f2503fb03d8563e1346a317a6e74a1ba6ea6cb85`; [run #53](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048098387) SUCCESS on test commit `7facf5b273f25690ea94e48a13a3f68615f736e7`.
- CMake Configure, warning-as-error Build and all CTest suites passed. Moving/rotating foot, accelerated ball paths and empirical calibration remain outside scope. See DOC-084.

## CHG-159 — Translating Capsule Continuous Collision Detection (2026-12-22)

- Added `sweepSphereAgainstTranslatingCapsule()` using relative motion: the sphere path is transformed by subtracting the capsule's linear displacement, then queried against the capsule's start pose. The contact point is transformed back to world space at time of impact.
- Extended `SweptBallFootActionInput` with caller-supplied `footDisplacement`, supporting a translating foot capsule and moving ball over the same normalized step.
- Added tests for a translating foot reaching a stationary ball and a translating foot moving away without false contact.
- GitHub Actions [run #54](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048487893) SUCCESS on commit `3dde28f10e610da508408e502e76402afe00ce66`; [run #55](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048518569) SUCCESS on commit `21f7c8cd6f6fa3e1302c46369c222601d2a1108f`. Configure, warning-as-error Build and all CTest suites passed.
- Added a guard test rejecting non-finite foot displacement. GitHub Actions [run #56](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51048752156) SUCCESS on commit `f0c83c207d882216c85af2972fdcbc021ae24954`; Configure, warning-as-error Build and all CTest suites passed.
- Capsule rotation/deformation and empirical calibration remain outside scope. See DOC-085.

## CHG-160 — Swept Ball–Player Contact Response (2026-12-22)

- Added `resolveSweptBallPlayerContact()`, combining sphere-versus-translating-capsule CCD with the existing normal impulse and Coulomb friction primitives.
- Supports a fast-moving ball crossing a stationary player capsule and a translating player capsule reaching a stationary ball. Body velocities are caller supplied and must correspond to the same simulation interval as capsule displacement.
- Returns earliest hit, normal/friction responses and resulting velocities. A miss preserves both body velocities. No positional correction is performed at the zero-depth TOI; caller owns post-impact remainder integration.
- GitHub Actions [run #57](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049189116) SUCCESS on implementation commit `523bc0642d8f45fedbc9005fa422df10189b8941`; [run #58](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049231462) SUCCESS on test commit `2a6ce8e7ff701caf3a22e048758a45ba007491b2`. CMake Configure, warning-as-error Build and all CTest suites passed.
- Added a swept-impact friction test confirming tangential friction is applied after the normal impulse and transfers tangential velocity. GitHub Actions [run #59](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049532245) SUCCESS on commit `a3872e518baa0343086088f1675107742f69681f`; Configure, warning-as-error Build and all CTest suites passed.
- Added a static-player restitution test; GitHub Actions [run #60](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51049704538) SUCCESS on commit `6670f0684bd902f52f93c839881d0cdb6eaf945e`. Configure, warning-as-error Build and all CTest suites passed.
- Multi-contact solving, angular response, rotating/deforming capsules, post-impact integration and empirical calibration remain outside scope. See DOC-086.

## CHG-161 — World-Step Contact Scheduling Proposal (2026-12-22)

- Added DOC-087 as an architecture proposal for sequencing motion prediction, earliest-TOI selection, contact response, remaining-step advancement and deterministic contact events.
- The proposal explicitly leaves timestep policy/units, entity ID/tie policy, simultaneous-contact handling, iteration budget, 2D-to-3D player capsule mapping and event schema open.
- No runtime coordinator or physical defaults were implemented. The proposal must be reviewed before the next integration layer is coded.


## CHG-162 — Phê duyệt và triển khai World-Step Coordinator V1 (2026-12-22)

- Người dùng duyệt DOC-087; phạm vi runtime V1 được ghi tại DOC-088.
- Thêm WorldStepInput/WorldPlayerBody/WorldStepResult và stepWorld(): một ball sphere với N capsule cầu thủ, collision filtering, earliest TOI, tie-break theo stable player ID, normal/friction response, advance phần thời gian còn lại và contact event output.
- Bắt buộc caller cung cấp duration, restitution, friction và max contact iterations. Khi budget cạn, trả trạng thái cùng remaining time; zero-time contact không có response được suppress để tránh lặp.
- CMake đăng ký WorldStep.cpp và world_step_tests. GitHub Actions #73 SUCCESS trên commit `4a53d7007b76ab947ce7f6e5e2a31190eb43b40e`; các kiểm thử bao phủ earliest contact/remainder, tie-break, filter, budget và duplicate ID.
- Bổ sung stable ball ID vào event contract; CI #74 và #75 SUCCESS sau khi bổ sung stable ball ID vào event contract; kiểm thử assertion riêng cho ball ID cũng SUCCESS tại #76. Configure, warning-as-error Build và 7/7 CTest suites đều pass. Không đánh dấu toàn bộ integration là CI green cho đến khi các run này hoàn tất.
- Giới hạn: linear translation, không force integration, rotation/angular response, simultaneous manifold, pitch/goal, rig mapping hoặc empirical calibration. Xem DOC-088.


## CHG-163 — World-Step Determinism and Free-Flight Test Coverage (2026-12-22)

- Added an input-order permutation test confirming equal-time player contacts are resolved by stable ascending player ID, with identical contact time and resulting ball position.
- Added a free-flight test confirming all player capsules advance for the full remaining interval and elapsed + remaining time conserves the requested duration.
- GitHub Actions [run #77](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51053534334) SUCCESS on commit `16163e28143460052506b3a02ad2158e5c8204cb`. Configure, warning-as-error Build and all seven CTest suites passed.
- Test-only change: no production physics behavior, constants, gameplay bindings or calibration changed.


## CHG-164 — World-Step Static-Body and Input-Ownership Regression Tests (2026-12-22)

- Added a static-player collision regression: zero inverse mass preserves player velocity while an elastic ball response reflects the ball.
- Added caller-input immutability checks for ball geometry, ball velocity, player geometry and player velocity.
- Added elapsed + remaining time conservation assertions for both completed and contact-budget-limited steps.
- GitHub Actions [run #78](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51053994416) SUCCESS on commit `642a55d82cb5faf9071feb040c96c7e014792e4e`; Configure, warning-as-error Build and 7/7 CTest suites passed.
- Test-only change; no production physics constants, behavior, data attributes or calibration changed.


## CHG-165 — Generic Sphere-Plane Continuous Collision Detection (2026-12-22)

- Added caller-defined `PlaneCollider` using the unit-normal equation dot(normal, point) = offset.
- Added a continuous sphere-plane sweep query returning normalized time of impact, plane contact point, plane normal and initial-overlap penetration. Supports arbitrary plane orientation.
- Added validation for non-unit normals, invalid radii and numeric overflow; regression tests cover crossing, initial overlap (including sphere center behind the plane), miss, orientation and invalid inputs.
- GitHub Actions #79, #80 and #81 SUCCESS for implementation and test commits. CI #82 SUCCESS after numeric-overflow hardening; CI #83 SUCCESS after adding deep-initial-penetration coverage. Both passed Configure, warning-as-error Build and all 7 CTest suites.
- This is a collision geometry primitive only. It is not yet scheduled by World-Step, and does not add gravity integration, ground response, pitch bounds or gameplay calibration.


## CHG-166 — World-Step static-plane scheduling extension (2026-12-22)

- Extended `WorldStepInput` with an optional static infinite `PlaneCollider`.
- World-Step compares plane and player-capsule TOIs, resolves the earliest contact, advances the remainder, and records typed target events. Exact plane/player TOI ties choose the plane; exact player/player ties continue to use ascending player ID.
- Static-plane normal/friction response uses inverse mass 0 and the existing caller-supplied world restitution/friction; no ground-specific calibration constants were introduced.
- Tests cover plane bounce/remainder advancement, mixed plane/player tie ordering, and invalid plane normal. CI #84 and #85 SUCCESS; CI #86 caught an incorrect test fixture expectation (player impact occurred first); fixture corrected and CI #87 SUCCESS. Configure, warning-as-error Build and 7/7 CTest suites passed.
- Scope remains an infinite static plane only; gravity, rolling deceleration, finite pitch bounds, goal geometry and full gameplay are not implied.


## CHG-167 — Constant-acceleration free-flight primitive (2026-12-22)

- Added `integrateConstantAcceleration(state, acceleration, dt)` using exact constant-acceleration kinematics in all three axes. Kept the existing semi-implicit Euler + single-ground-plane BallMotionSimulator behavior unchanged.
- Tests cover analytic position/velocity, partition invariance, zero-duration identity, invalid inputs and overflow rejection.
- CI #90 caught incorrect expected Y/Z positions in the test fixture (implementation/build succeeded); corrected expected values and CI #91 SUCCESS. Configure, warning-as-error Build and all 7/7 CTest suites passed.
- The primitive is collision-agnostic and is not yet integrated into World-Step. Acceleration-aware TOI and contact scheduling remain a separate next milestone; do not claim gravity-aware world collisions yet.


## CHG-168 — Accelerated sphere-plane continuous collision query (2026-12-22)

- Added `sweepAcceleratedSphereAgainstPlane`, solving the quadratic signed-clearance equation for a sphere under constant acceleration against a static plane.
- The query selects the earliest non-negative root within the requested duration, reports initial overlap at time zero, and returns contact geometry on the plane.
- Tests cover gravity-driven impact, two-root trajectory, moving-away miss, initial overlap, invalid duration and invalid plane normal.
- CI #92 SUCCESS: Configure, warning-as-error Build and all 7/7 CTest suites passed.
- This remains a standalone geometry primitive. World-Step still uses linear segment sweeps; no accelerated player-capsule TOI or gravity-aware event loop is claimed.


## CHG-169 — Accelerated plane CCD edge-case regression (2026-12-22)

- Bổ sung test nghiệm kép tiếp tuyến (discriminant bằng 0), bảo đảm truy vấn không bỏ sót tiếp xúc lướt.
- Bổ sung test gia tốc bằng 0 cho kết quả TOI và điểm tiếp xúc tương đương linear sphere-plane sweep.
- CI #95 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Chỉ mở rộng regression coverage; không thay đổi runtime behavior hay tuyên bố tích hợp World-Step.


## CHG-170 — Accelerated plane CCD interval-boundary regression (2026-12-22)

- Bổ sung kiểm thử tiếp xúc đúng tại biên cuối khoảng thời gian (`timeFraction = 1`).
- Bổ sung kiểm thử `duration = 0`: chỉ báo tiếp xúc đã tồn tại tại thời điểm đầu, không dự đoán một va chạm tương lai.
- CI #96 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Không thay đổi runtime production; accelerated plane CCD vẫn chưa được tích hợp vào World-Step.


## CHG-171 — Near-linear accelerated plane TOI regression (2026-12-22)

- Bổ sung test quỹ đạo có gia tốc rất nhỏ nhưng khác 0, xác nhận bộ giải quadratic vẫn giữ được nghiệm va chạm hữu hạn sớm nhất.
- CI #97 SUCCESS: Configure, warning-as-error Build và 7/7 CTest suites PASS.
- Chỉ mở rộng regression coverage; không thay đổi runtime production và chưa tích hợp World-Step.

## CHG-172 — Guarded accelerated ball World-Step (2026-12-22)

- Added WorldStepInput.ballAcceleration and integrated exact constant-acceleration advancement with accelerated static-plane TOI when there are no player capsules.
- The plane impulse now uses the ball velocity evaluated at contact time. Remaining time is advanced after impact and later rebound contacts can be scheduled in the same step.
- Added explicit rejection for accelerated steps containing players and for initially resting contact under inward acceleration; curved ball-player CCD and a resting-contact constraint solver are not available yet.
- Regression covers two impacts in one step, time conservation, impact-time impulse and unsupported-input guards.
- CI #98 caught a final-position regression; corrected contact-time response. CI #99 SUCCESS: Configure, warning-as-error Build and 7/7 CTest suites PASS.


## CHG-173 — Contact manifold replay and certified geometry regression hardening (2026-12-22)

- Added a 101-sample independent reconstruction regression for sphere-versus-translating-capsule contact surface points and normals across the certified time interval. Corrected the test's floating comparison condition after CI #218; production enclosure code and caller tolerances were not changed.
- Added an oblique three-contact PGS regression for bitwise-identical repeated replay, input permutation invariance, stable iteration/residual and input-aligned accumulated impulses.
- CI #219 (run 51091627888) SUCCESS: GCC, Clang and MSVC. CI #220 (run 51092435510) SUCCESS: GCC, Clang and MSVC.
- Test evidence only; no production solver semantics, World-Step scheduling, physics constants, player attributes, calibration or gameplay behavior changed. World-Step multi-contact integration remains open.


## CHG-174 — DOC-096 World-Step certified multi-contact adapter proposal (2026-12-22)

- Added DOC-096 defining a transactional integration contract for accelerated multi-player contact clusters: gather without mutation, certify TOI cluster and shared-time geometry, solve normal PGS, then commit atomically.
- The proposal keeps mixed static-plane/player clusters fail-closed, disables multi-contact friction, preserves existing single-contact/non-accelerated paths, and requires caller-supplied tolerances rather than inventing product tuning values.
- Documentation only. No World-Step production code or runtime behavior changed. The proposal awaits explicit Project Owner approval before implementation.


## CHG-175 — DOC-096 Phase-1 accelerated multi-player World-Step adapter (2026-12-22)

- Project Owner duyệt DOC-096; bổ sung WorldStepManifoldConfig để caller cung cấp temporal hull width, geometry tolerances, PGS iteration budget và residual tolerance. Không thêm default vật lý.
- Nối adapter vào accelerated World-Step: gather certified player/plane TOI không mutate; earliest-cluster gate; từ chối mixed plane/player; shared-time geometry enclosure; normal-only PGS; atomic commit; phát event theo stable target identity với cùng absolute time bracket.
- Multi-contact friction bị tắt; single-contact và non-accelerated paths giữ nguyên. Thiếu manifold config không bật adapter.
- Bổ sung kiểm thử hai cầu thủ đồng thời, ba cầu thủ đồng thời, permutation invariance, geometry failure không commit, mixed static-plane/player cluster fail-closed, hai dynamic player với normal xiên khác nhau, PGS không hội tụ và contact budget không đủ. Phát hiện và sửa việc zero-time manifold không impulse có thể phát lại event trùng sau commit; hiện nhóm contact đó được bỏ qua ở thời điểm hiện tại mà không tạo event/advance time.
- Fixture simultaneous cluster được đặt tại một shared TOI thực sự; fixture mixed plane/player được chỉnh lại để hai bề mặt tiếp xúc cùng thời điểm.
- GitHub Actions [run 51094280389](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51094280389) SUCCESS: GCC, Clang, MSVC và 11/11 CTest suites.
- GitHub Actions [run 51095178623](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51095178623) SUCCESS trên commit 6ac22db1fea9c202ec1d86065d3cbf2c2ac05978: GCC, Clang, MSVC và 11/11 CTest suites.
- GitHub Actions [run 51096408548](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51096408548) SUCCESS trên commit d3e6490c6f6be6b44513aba3c486593eb3a41e6f: GCC, Clang, MSVC và 11/11 CTest suites, gồm cả oblique dynamic manifold và zero-time duplicate-event guard.
- GitHub Actions [run 51096903181](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51096903181) SUCCESS trên commit 46206b4d2296d07ccefe730055144bd7f12ce4e4: GCC, Clang, MSVC và 11/11 CTest suites; xác nhận solver failure/contact-budget rejection không commit trạng thái một phần.
- GitHub Actions [run 51097324439](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51097324439) SUCCESS trên commit 7554a020783fd624a44747bcdba56bfd859195d0: GCC, Clang, MSVC và 11/11 CTest suites; bổ sung regression ba cầu thủ cùng tác động bóng.
- GitHub Actions [run 51097724705](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51097724705) SUCCESS trên commit 5f78690bf32dda3825830cbc19468b0407eac27a: GCC, Clang, MSVC và 11/11 CTest suites; hoàn thiện pre-commit zero-time suppression để cả thao tác cập nhật tập ignored-contact cũng diễn ra trước world-state commit.
- Chưa phải gameplay/production acceptance; mixed plane/player vẫn fail-closed, friction manifold, persistent support, world-scale tuning và calibration tiếp tục mở.


## CHG-176 — DOC-097 Certified persistent capsule support proposal (2026-12-22)

- Cập nhật DOC-094: DOC-096 phase 1 đã tích hợp accelerated impact manifold vào World-Step; các khoảng trống còn lại là persistent capsule support, multi-contact friction và gameplay calibration.
- Tạo DOC-097 đề xuất persistent support cho bóng gia tốc với prescribed translating player capsules. Phase đầu giới hạn inverseMass = 0, không xoay, không multi-contact friction; dynamic player support và mixed plane/player support tiếp tục fail-closed.
- Quy trình đề xuất: gather support snapshot → certified geometry enclosure → support acceleration projection → certify proposed interval → atomic commit → re-query. Mọi geometry/solver/time tolerance phải do caller cung cấp; không tự thêm default tuning.
- DOC-097 đang chờ Project Owner duyệt; chưa có runtime code hoặc behavior change cho persistent capsule support.


## CHG-177 — DOC-097 persistent player support phase 1 (2026-12-22)

- Project Owner duyệt phạm vi DOC-097: chỉ prescribed translating player capsules có `inverseMass == 0`; không dynamic support, multi-contact friction, positional correction hoặc angular response.
- Thêm `WorldStepPersistentSupportConfig` với max support interval, relative normal-speed tolerance, certified geometry tolerances, solver residual tolerance và iteration budget do caller cung cấp.
- Nối persistent support vào `stepWorld`: gather initial contacts → certify initial geometry/normal speed → solve support acceleration trên toàn normal set → certify toàn proposed interval trong capsule reference frame → atomic commit ball/capsule/time. Không phát impact event cho resting support.
- Fail-closed cho dynamic player support khi cần lực đỡ, mixed plane/player support, geometry enclosure failure, solver non-convergence và contact-budget exhaustion; các trường hợp này không commit trạng thái/thời gian của interval đang xét.
- Bổ sung regression cho support đơn, prescribed capsule translation, multi-support, dynamic/mixed rejection, geometry failure, solver failure và contact budget.
- GitHub Actions [run 51100671211](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51100671211) SUCCESS trên commit `3f91138ee97fb05f50e62aac05abda13309fa2a6`: GCC, Clang, MSVC; 11/11 CTest suites pass.
- Phần chưa làm: dynamic player acceleration/reaction, multi-contact friction, capsule rotation/angular response, positional correction và gameplay calibration.


## CHG-178 — Persistent support fail-closed refinements (2026-12-22)

- Làm chặt gate cho manifold có nhiều target đang touching: nếu bất kỳ target đồng thời nào không thuộc kinematic resting-support scope thì không commit support interval.
- Mixed static-plane/player support được fail-closed cả khi plane đang có inward normal velocity hoặc inward acceleration; không chỉ xét trường hợp resting velocity.
- Initial separating touch không được gán support acceleration. Nếu accelerated CCD chưa chứng nhận được chuyển động tách ra, World-Step giữ nguyên trạng thái/thời gian và trả NumericalUncertainty.
- Giữ chứng nhận proposed interval trong capsule reference frame để tránh interval dependency widening với ball/target cùng vận tốc.
- GitHub Actions [run 51101664533](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51101664533) SUCCESS trên commit `e041110dc63e3018046724848750d3d06e6e65b4`: GCC, Clang, MSVC; 11/11 CTest suites pass.


## CHG-179 — DOC-098 coupled dynamic support proposal (2026-12-22)

- Tạo DOC-098 để thiết kế persistent support cho dynamic player mà không coi cầu thủ như vật cản bất động.
- Đề xuất coupled unilateral normal acceleration solver: support force tác động đồng thời lên ball và player theo inverse mass, giữ external player acceleration do caller cung cấp và kiểm tra momentum change của internal support force.
- Đề xuất mở rộng certified geometry sang capsule translational acceleration và relative acceleration frame; atomic commit toàn bộ body state/time.
- Friction, positional correction, angular response và articulated/animation reaction tiếp tục ngoài phạm vi.
- DOC-098 đang chờ Project Owner duyệt; chưa có runtime implementation hoặc behavior change cho dynamic player support.


## CHG-180 — DOC-098 approval and coupled dynamic support implementation candidate (2026-12-22)

- Project Owner approved all six DOC-098 principles. Recorded approval in DOC-098; no change to main or merge of dependent PRs.
- Created branch `feat/doc098-coupled-dynamic-support` and Draft PR #4 targeting `feat/doc094-resting-contact-manifold`.
- Added deterministic coupled unilateral support-acceleration PGS. Ball and target receive equal/opposite internal support-force contributions scaled by inverse mass; contact features sharing a target identity share one acceleration state.
- Added caller-supplied player external acceleration and integrated coupled persistent support into World-Step for initial certified contacts. Proposed intervals are certified in each capsule's translating frame; all body/time state is precomputed before atomic commit.
- Added tests for dynamic-player reaction, player external acceleration, two players pressing the ball from opposite sides, target state consistency, input permutation, zero effective mass and unsupported accelerated-player motion.
- Accelerated player motion outside an initial certified support set and mixed plane/player support remain fail-closed. No friction, capsule rotation, angular response, positional correction or articulated reaction.
- CI run 51103493732 SUCCESS on solver-only commit `e1364e865f29741cf4f8655c7ba724db6d91fa3c` (GCC/Clang/MSVC). CI run for intermediate World-Step commit `5eaadb1b1f5de07304d24465c010beb99de822b7`: GCC and MSVC Build/Test SUCCESS; Clang was still running at last inspection. Latest multi-player test commit `b309246c9d7d4434ce742b584ac35901a8af1b69` GitHub Actions run 51104098923 SUCCESS on commit `b309246c9d7d4434ce742b584ac35901a8af1b69`: GCC, Clang and MSVC Build PASS; 11/11 CTest suites PASS.
- An earlier run failed because an obsolete test still expected dynamic-player support to be rejected; the test was updated to assert the approved coupled behavior. That stale failure is superseded by later commits and is not the latest branch result.
- PR #4 remains Draft and unmerged. Runtime acceptance awaits latest GCC/Clang/MSVC CI and review.


## CHG-181 — DOC-099: đề xuất CCD với player tăng tốc và chuyển trạng thái support/impact (2026-12-22)

- Tạo DOC-099 v0.1.0 trên nhánh `proposal/doc099-accelerated-target-ccd` từ nhánh DOC-098.
- Ghi nhận giới hạn hiện tại: World-Step fail-closed khi player có external acceleration nằm ngoài support set hoặc khi cần xử lý tiếp va chạm với target tăng tốc.
- Đề xuất relative-frame CCD bằng vận tốc/gia tốc tương đối; tích phân target tới TOI, giải impulse bằng vận tốc tức thời và giữ external acceleration sau impact.
- Đề xuất mở rộng multi-contact shared-time geometry và state transition support → separation → impact, kèm atomic commit và fail-closed invariants.
- Chỉ là hồ sơ chờ duyệt; không thay đổi mã runtime, không bật tính năng, không sửa/merge PR #4.
- DOC-099 commit: `22c37ad8b74734a04080d08b41a2f768d54170ff`.


## CHG-182 — Owner duyệt DOC-099 và triển khai Phase A CCD mục tiêu tăng tốc (2026-12-22)

- Project Owner duyệt toàn bộ 6 nguyên tắc DOC-099; phạm vi triển khai được giới hạn theo phase.
- Thêm API `sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified` cho sphere và capsule cùng có constant translational acceleration.
- CCD sử dụng relative velocity/acceleration, interval polynomial enclosure và certified first-root isolation; contact geometry được dựng tại capsule pose tương ứng representative TOI.
- Bổ sung test cho target acceleration gây impact, triệt tiêu gia tốc chung và tương đương chuyển động tương đối tuyến tính. Sửa expected analytic TOI theo phương trình tương đối: capsule acceleration -4 m/s² cho TOI sqrt(0.5) s trong fixture.
- Chưa tích hợp World-Step, chưa tuyên bố phase A hoàn tất trước khi CI GCC/Clang/MSVC chạy xong. Phase B–E chưa bắt đầu.
- PR #5 cập nhật từ hồ sơ proposal-only thành implementation candidate; PR #4 và `main` không bị sửa/merge.


## CHG-183 — DOC-099 Phase A CI PASS và tích hợp Phase B candidate (2026-12-22)

- GitHub Actions [run 51109270614](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51109270614) SUCCESS trên commit `caf19be92f5ec734bcb48e00b7695e9bdd12c920`: GCC, Clang và MSVC; xác nhận Phase A accelerated sphere/capsule CCD độc lập.
- Bắt đầu nối Phase B vào World-Step: cho phép một player có prescribed translational acceleration; dùng accelerated-target CCD trong hệ quy chiếu tương đối; tích phân capsule và vận tốc target tới TOI; giải impulse bằng target velocity tại TOI.
- Free-flight player được tích phân constant acceleration chính xác; external acceleration vẫn được giữ trong state để tiếp tục tác động sau impulse.
- Bổ sung test cho accelerated player free-flight và target acceleration tự gây impact. Run 51110920980 phát hiện regression do gate Phase B chặn nhầm DOC-098 dynamic persistent support; đã điều chỉnh gate để nhánh support cũ tiếp tục hoạt động. Đồng thời loại bỏ một nhánh so sánh TOI dư thừa.
- GitHub Actions [run 51111260492](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51111260492) SUCCESS trên commit `6851dd86bbb260232610d60a0225823c026f7c16`: GCC, Clang, MSVC và 11/11 CTest suites trên mỗi compiler. Phase B được đánh dấu hoàn tất ở mức implementation candidate.
- Multi-player accelerated manifold, mixed-target acceleration cluster và support/separation transition sau impact vẫn fail-closed/ngoài phase này. Không thêm friction/angular/rotation hoặc tuning.
- PR #5 vẫn Draft; PR #4 và `main` không bị merge hoặc sửa.

- Phase A–B đã đạt CI; bắt đầu chuẩn bị Phase C (shared-time manifold với nhiều capsule tăng tốc). Chưa bật Phase C runtime cho đến khi geometry/TOI/solver contract được mở rộng và kiểm thử độc lập.


## CHG-184 — DOC-099 Phase C shared-time manifold cho nhiều target tăng tốc (2026-12-22)

- Mở rộng `CertifiedContactGeometry` để dựng capsule target pose bằng constant translational acceleration trong cùng event-time interval.
- Bổ sung `capsuleAcceleration` vào `SharedGeometryCandidate`; shared geometry coordinator kiểm tra finite-state và chứng nhận từng contact tại một shared TOI thuộc common intersection.
- World-Step Phase C gather accelerated sphere/capsule TOI cho nhiều player; normal manifold dùng vận tốc từng target tại shared TOI; capsule/body states của toàn bộ player được precompute và kiểm tra finite trước atomic commit.
- External acceleration tiếp tục được giữ nguyên sau impact; các target cùng ID giữ một body state; mixed static-plane/player manifold và uncertain temporal cluster tiếp tục fail-closed.
- Bổ sung regression hai player cùng tăng tốc trong một manifold: stable ID ordering, shared event time/brackets, impulse, external acceleration preservation và time conservation.
- GitHub Actions [run 51112201798](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51112201798) SUCCESS trên commit `5600dff59f2fb016bf0baa4c0c478106f1a506fd`: GCC, Clang, MSVC; 11/11 CTest suites trên mỗi compiler.
- Phase D (support → separation → impact transitions) và Phase E (full regression/review) chưa triển khai. PR #5 Draft; PR #4 và `main` không bị merge hoặc sửa.


## CHG-185 — DOC-099 Phase D support/impact/separation transitions (2026-12-22)

- Accelerated-target CCD phân loại initial touching bằng certified relative normal speed/acceleration: inward motion tạo zero-time impact; outward/non-inward motion với outward/non-inward acceleration trả NoHit theo supporting-plane proof; trường hợp có khả năng reimpact nhưng chưa chứng nhận được trả Uncertain.
- Persistent-support adapter không giữ một contact đang lao vào như support; chuyển trường hợp đó sang accelerated impact CCD. Khi contact đang tách và chứng minh được không tái va chạm trong interval, World-Step tiếp tục free-flight; không tạo event lặp.
- Bổ sung tests cho initial-touch impact, certified separation, possible reimpact fail-closed, persistent-support → impact → separation, accelerated-manifold permutation và deterministic replay 4 lần.
- GitHub Actions [run 51113478346](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51113478346) SUCCESS trên commit `1d8a28c78be636720c96ad051a4f3e0e6e341215`: GCC, Clang, MSVC; 11/11 CTest suites trên mỗi compiler.
- Phase A–D hiện có implementation candidate và CI PASS. Phase E vẫn cần tổng regression/scope audit/documentation consistency/review. PR #5 Draft; PR #4 và `main` không bị merge hoặc sửa.


## CHG-186 — DOC-099 Phase E audit hardening (2026-12-22)

- Loại bỏ suppression của positive zero-time manifold impact: sau impact, accelerated CCD phải phân loại lại từng target; certified separation tiếp tục free-flight, possible reimpact trả Uncertain thay vì bị bỏ qua trong toàn bộ remaining interval.
- World-Step free-flight và single-contact commit precompute/validate finite ball/player poses và velocities trước khi mutate state; reserve event storage trước commit để tránh partial state update.
- Thêm regression cho zero-time manifold impact có acceleration hướng reimpact: hai impact event được commit, nhưng phần thời gian còn lại được giữ nguyên khi reimpact chưa chứng nhận.
- Phase D baseline [run 51113478346](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51113478346) SUCCESS; audit hardening [run 51114683562](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51114683562) SUCCESS trên GCC, Clang, MSVC; 11/11 CTest suites mỗi compiler.
- Đã rà soát 12 file thay đổi trong PR #5; phạm vi không mở rộng sang friction/angular/rotation/mixed plane-player manifold/gameplay tuning. DOC-099 owner approval đã ghi nhận; PR #5 vẫn Draft do phụ thuộc PR #4. Không merge PR #4/#5 và không sửa `main`.


## CHG-187 — DOC-099 Phase E final validation and review candidate (2026-12-22)

- Hoàn tất scope audit cho 12 tệp PR #5; xác nhận Phase A–D implementation candidate, Phase E atomic/zero-time/replay checks, docs catalogue/change log và PR body nhất quán.
- Latest full CI [run 51115100747](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51115100747) SUCCESS trên GCC, Clang, MSVC; 11/11 CTest suites mỗi compiler.
- DOC-099 được đánh dấu Phase A–E CI PASS và PR #5 Draft review candidate. PR #5 vẫn phụ thuộc PR #4; cả hai PR vẫn open Draft, không merge. `main` không bị sửa.
- Out-of-scope được giữ nguyên: mixed static-plane/player manifold, capsule rotation, angular response, friction nâng cao, positional correction, gameplay tuning.


## CHG-188 — DOC-100 proposal: scenario-based football physics validation (2026-12-22)

- Sau khi DOC-099 hoàn tất Phase A–E implementation candidate và CI, tạo DOC-100 proposal để kiểm chứng bằng scenario bóng đá thay vì chỉ dựa vào unit/CTest.
- Đề xuất SI units, fixture contract, reference oracle độc lập, scenario single/multi-player, support/separation/reimpact, timestep/robustness sweep và calibration report.
- Ghi rõ fixture tổng hợp chưa phải gameplay calibration; không tự đặt kích thước cơ thể, vận tốc/gia tốc hay tolerance khi chưa có nguồn/decision.
- Chỉ thay đổi tài liệu: chưa sửa runtime/World-Step, chưa thêm gameplay tuning, chưa tích hợp UE5/Unity.
- DOC-100 chờ Project Owner duyệt sáu nguyên tắc tại Mục 6; PR #6 Draft được tạo trên nền PR #5. PR #4/#5 vẫn open Draft; `main` không bị sửa.


## CHG-189 — DOC-100 Phase A fixture contract (2026-12-22)

- Project Owner duyệt sáu nguyên tắc DOC-100; ghi nhận decision record tại Mục 6.
- Thêm ScenarioFixture contract dùng SI cố định: ball/player initial state, duration, stable IDs, deterministic seed, provenance, calibration status và reference metadata.
- Validation từ chối duration/geometry/motion/inverse mass không hợp lệ, duplicate player IDs, synthetic fixture tự nhận empirical calibration và reference metadata thiếu method/error bound.
- Thêm ScenarioFixtureTests và đăng ký CTest target riêng.
- Phase A chưa được coi là PASS cho đến khi CI GCC/Clang/MSVC hoàn tất. Chưa có runtime/World-Step change, chưa triển khai oracle hay gameplay scenario.


## CHG-190 — DOC-100 Phase A CI pass (2026-12-22)

- Phase A fixture contract passed [CI run 51117331056](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51117331056).
- GCC, Clang và MSVC đều build thành công; 12/12 CTest suites pass trên mỗi compiler.
- Fixture schema có SI contract, deterministic seed, stable player IDs, provenance/calibration/reference metadata; empirical calibration bắt buộc traceable evidence; synthetic fixture bị khóa ở NotGameplayCalibrated.
- DOC-100 được cập nhật Phase A PASS; bắt đầu Phase B independent analytic 1D oracle. Phase C chưa mở.


## CHG-191 — DOC-100 Phase B analytic oracle candidate (2026-12-22)

- Thêm analytic one-dimensional TOI oracle độc lập với production interval CCD, giải clearance polynomial bậc hai bằng long-double và stable quadratic roots.
- Xử lý initial penetration, inward touch, separating touch có later reimpact, no-hit, grazing root, invalid input và near-degenerate discriminant fail-closed.
- Oracle cung cấp estimated floating-point error bound cho root có điều kiện tốt; tài liệu/API nói rõ đây không phải interval certificate.
- Thêm cross-check 1D analytic TOI với accelerated sphere/capsule certified CCD.
- CI Phase B [run 51118051666](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51118051666) đang chạy GCC/Clang/MSVC; chưa đánh dấu PASS.


## CHG-192 — DOC-100 Phase B independent analytic oracle CI pass (2026-12-22)

- Phase B analytic 1D TOI oracle đã vượt CI [run 51121053533](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51121053533): GCC, Clang và MSVC đều build thành công; 13/13 CTest suites pass trên mỗi compiler.
- Oracle dùng nghiệm giải tích long-double và stable quadratic roots; kiểm thử initial penetration/touch, reimpact, no-hit, grazing, invalid input và near-degenerate fail-closed. Error bound được ghi rõ là ước lượng floating-point, không phải interval certificate.
- Cross-check với accelerated sphere/plane CCD dùng quỹ đạo có vận tốc ban đầu và gia tốc; đây là đối chiếu implementation, không biến production CCD thành oracle độc lập.
- DOC-100 được cập nhật Phase A–B PASS; bắt đầu Phase C scenario fixtures đại diện bóng đá. Fixture synthetic tiếp tục gắn nhãn NotGameplayCalibrated; không thay đổi runtime/World-Step hoặc gameplay tuning.
