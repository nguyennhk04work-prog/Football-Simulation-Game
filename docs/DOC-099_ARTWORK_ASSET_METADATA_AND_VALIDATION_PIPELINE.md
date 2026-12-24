# DOC-099 — Artwork Asset Metadata Contract and Validation Pipeline

- **Mã:** DOC-099
- **Phiên bản:** 1.1.0
- **Trạng thái:** PROTOTYPE IMPLEMENTATION CONTRACT — CHƯA CÓ PIPELINE RUNTIME
- **Ngày:** 2026-12-24
- **Phụ thuộc:** DOC-095, DOC-097, DOC-098 và PSCIS.

## 1. Mục tiêu và phạm vi

Định nghĩa metadata ổn định cho artwork Player/Manager và pipeline kiểm tra trước khi đưa ảnh vào Card Seasons. Game hiện được phát triển cho mục đích cá nhân; không yêu cầu rights-clearance, license dossier hoặc licensing approval làm điều kiện chặn prototype. Project owner tự chịu trách nhiệm đánh giá và xử lý nếu phát sinh vấn đề. Đây không phải kết luận miễn trừ pháp lý.

Pipeline vẫn ghi source reference khi có thể để truy xuất, sửa asset và thay thế nguồn; source metadata không phải approval gate.

## 2. Nguyên tắc bắt buộc

- Ảnh cầu thủ phải là ảnh thật; DOC-095 quyết định thứ tự chọn.
- Không AI-generate hoặc thay thế face/body/pose cầu thủ thật.
- Artwork không phải identity key, không phải dữ liệu simulation và không tạo Player/Manager mới.
- Một subject có thể có nhiều artwork theo Season Profile/Card Variant.
- Asset ID ổn định, độc lập với file path, URL, tên cầu thủ và thứ tự trong collection.
- Không silently substitute ảnh của người khác khi asset lỗi.
- Thiếu source metadata không làm asset prototype bị loại tự động.

## 3. Metadata contract

Ví dụ JSON tối thiểu:

```json
{
  "schemaVersion": "1.0.0",
  "assetId": "player-artwork-000001",
  "revision": 1,
  "assetKind": "player_photo",
  "subject": {
    "subjectType": "player",
    "subjectId": "player-id",
    "seasonProfileId": "player-season-profile-id",
    "cardVariantId": "card-variant-id"
  },
  "source": {
    "sourceUrl": null,
    "sourceLabel": null,
    "photographer": null,
    "capturedAt": null,
    "notes": null
  },
  "file": {
    "path": "artwork/players/player-artwork-000001.webp",
    "format": "webp",
    "width": 1200,
    "height": 1800,
    "colorSpace": "sRGB",
    "checksumSha256": "replace-with-real-checksum"
  },
  "composition": {
    "aspectRatio": 0.666667,
    "focalPoint": {"x": 0.5, "y": 0.42},
    "cropRect": {"x": 0.0, "y": 0.0, "width": 1.0, "height": 1.0},
    "subjectScale": 1.0
  },
  "presentation": {
    "renditions": ["thumbnail", "card", "hero"],
    "backgroundTreatment": "cutout"
  },
  "validation": {
    "sourceIdentityReviewed": false,
    "momentReviewed": false,
    "doc095Reviewed": false,
    "visualQaPassed": false
  },
  "status": "draft"
}
```

Các giá trị ví dụ là placeholder, không phải asset thật. Không commit source URL hoặc checksum giả như dữ liệu đã xác minh.

## 4. Field definitions

### Identity mapping
- `assetId`: immutable logical asset identifier.
- `revision`: tăng khi nội dung file/composition thay đổi có ý nghĩa.
- `subjectType`: player hoặc manager.
- `subjectId`: canonical PSCIS identity ID.
- `seasonProfileId`: profile mà artwork mô tả, nếu có.
- `cardVariantId`: variant cụ thể, nếu asset được chọn riêng cho variant.

### Source notes
- `sourceUrl`, `sourceLabel`, `photographer`, `capturedAt`, `notes` là field truy xuất tùy khả năng.
- Có thể null khi không biết/không có.
- Không yêu cầu license ID, territory, commercial-use flag, expiry date hoặc legal approval để asset prototype hợp lệ.

### File
- Path tương đối trong asset repository, không phải identity.
- Format, dimensions, color space và SHA-256 phải phản ánh file thực tế ở bước validation.
- Checksum được validator tính, không tin giá trị do metadata author nhập.

### Composition
- `composition.mode`: `isolated_cutout` hoặc `contextual_group`; nếu không khai báo, validator coi là `isolated_cutout` để giữ tương thích metadata cũ.
- `isolated_cutout` dùng quy tắc cutout một chủ thể, nền alpha.
- `contextual_group` cho phép giữ đồng đội/người khác và bối cảnh trong ảnh biểu tượng; cầu thủ mục tiêu phải nổi bật rõ ràng.
- Với `contextual_group` ở trạng thái approved/imported, bắt buộc review `primarySubjectDominant=true` và `supportingPeopleRelevant=true`.
- Focal point normalized trong khoảng [0,1].
- Crop rect normalized trong khoảng [0,1], width/height dương và không vượt biên.
- Contextual group review là xác nhận thủ công về bố cục, không phải kết quả nhận diện thị giác tự động.
- Mỗi asset/variant có focal point riêng; không áp dụng một crop anchor chung cho toàn bộ cầu thủ.

### Validation
- Các boolean chỉ ghi nhận review thực sự đã thực hiện.
- Không tự set true chỉ vì asset có metadata.
- DOC-095 review phải đánh giá tuần tự: đúng người/khoảnh khắc; biểu tượng; pose; chất lượng tổng thể.

## 5. Validation pipeline

1. **Discover:** thu thập candidate ảnh thật, ghi nguồn nếu có.
2. **Identity check:** xác minh đúng cầu thủ/HLV.
3. **Moment check:** xác minh đúng mùa, trận đấu, thành tích hoặc câu chuyện variant muốn khắc họa.
4. **DOC-095 review:** đánh giá đúng thứ tự ưu tiên.
5. **Composition:** xác định crop/focal point; ưu tiên nửa thân hoặc toàn thân.
6. **Image integrity:** xác nhận không AI-replace face/body/pose; hậu kỳ không làm sai lệch sự thật.
7. **Technical validation:** format, dimensions, color profile, alpha, file size, decode và checksum.
8. **Mapping validation:** subject/profile/variant IDs tồn tại trong catalog tương ứng.
9. **Rendition generation:** thumbnail/card/hero, không kéo giãn; giữ master source.
10. **Import staging:** đưa vào staging, chạy validator và tạo report.
11. **Runtime registration:** bind qua assetId trong presentation read model.
12. **Regression:** collection, detail, missing asset, low-effects và memory checks.

Không có bước rights clearance hoặc license approval như blocker của prototype cá nhân.

## 6. Validation rules

Hard errors:
- Thiếu assetId, subjectType hoặc subjectId.
- assetId trùng nhưng checksum/nội dung khác mà không tăng revision.
- File không decode được.
- Dimensions <= 0 hoặc file rỗng.
- Focal point/crop rect ngoài normalized bounds.
- Crop rect width/height <= 0.
- Player asset bị đánh dấu AI-generated face/body/pose.
- Asset mapping trỏ tới identity không tồn tại.
- CardVariant mapping không tương thích subject type.

Warnings:
- Không có sourceUrl/sourceLabel.
- Không có photographer/capturedAt.
- Chưa hoàn thành DOC-095 review.
- Độ phân giải thấp hơn rendition target.
- Crop làm chủ thể quá nhỏ hoặc cắt mất hành động.
- Metadata chưa khai báo rendition.
- Ảnh quá giống một asset khác (duplicate/perceptual duplicate review).

Source metadata warnings không block prototype ingestion nếu file và identity đã hợp lệ; ảnh chưa qua kiểm tra đúng người/khoảnh khắc vẫn không được đánh dấu approved-for-card.

## 7. Asset states

- draft
- candidate
- reviewed
- approved_for_prototype
- imported
- unavailable
- rejected

State `approved_for_prototype` chỉ xác nhận đạt tiêu chí nội bộ của project, không hàm ý legal clearance, commercial rights hoặc third-party endorsement.

## 8. Storage and naming

- Lưu master source và renditions tách biệt.
- Đề xuất path: `artwork/{players|managers}/{assetId}/`.
- Không nhúng tên cầu thủ vào asset ID.
- Không overwrite master âm thầm; tăng revision.
- Giữ checksum và provenance note.
- Không lưu ảnh binary lớn trong JSON metadata.
- Có thể dùng Git LFS hoặc asset storage riêng khi dung lượng repository trở thành vấn đề; quyết định sau khi đo dung lượng thực tế.

## 9. Runtime contract

Presentation chỉ nhận:
- assetId
- requested rendition
- focal point/crop metadata
- availability state
- resolved texture/streaming handle từ asset service.

Không truyền file path vào Domain. Không dùng URL làm persistent key. Không để card component tự tìm ảnh bằng tên cầu thủ.

## 10. Acceptance criteria

- JSON metadata parse được.
- Schema validation và semantic validation tách biệt.
- Asset ID ổn định và revision-aware.
- File checksum được tính từ binary thực tế.
- DOC-095 review có trace.
- Thiếu source note chỉ tạo warning.
- Asset hỏng/mất có fallback trung tính.
- Không substitute sai người.
- Không có rights clearance gate trong prototype workflow.
- Chưa đánh dấu pipeline implemented cho tới khi validator, tests và import integration thực sự tồn tại và chạy được.

## 11. Deliverables còn lại

- JSON Schema file.
- CLI validator.
- Unit tests và fixture set.
- Image dimension/color/alpha inspection.
- Duplicate detection.
- Rendition generator.
- Unreal import adapter.
- Asset catalog/read model integration.
- Collection/detail runtime tests.
