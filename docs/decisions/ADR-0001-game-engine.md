# ADR-0001: Lựa chọn game engine

- **Trạng thái:** Open — chưa quyết định.
- **Ngày:** 2026-12-22.
- **Phạm vi:** game bóng đá 3D offline trên PC.

## Bối cảnh
Cần engine xử lý sân 3D, nhiều nhân vật, animation/IK, vật lý bóng–cầu thủ, AI tình huống, camera thể thao và profiling. Chọn quá sớm có thể khóa kiến trúc trước khi kiểm chứng.

## Ứng viên
**Unreal Engine:** prototype Character Movement, animation, IK, physics bóng, AI/debug, hiệu năng đủ cầu thủ và build PC.

**Unity:** prototype character controller, animation, IK, physics bóng, AI/debug, hiệu năng và build PC.

## Tiêu chí
| Tiêu chí | Câu hỏi |
|---|---|
| Gameplay feel | Chạy, dừng, xoay, xử lý bóng có hợp lý? |
| Ball physics | Bóng nhất quán qua nhiều tình huống? |
| Animation | Blend và IK phù hợp bóng đá? |
| AI | Debug/mở rộng AI cá nhân và đội? |
| Performance | Frame time đạt mục tiêu trong trận đầy đủ? |
| Tooling | Workflow phù hợp khả năng phát triển? |
| Offline PC | Build và save/load offline đáp ứng? |
| Maintainability | Dễ kiểm thử, mở rộng, bảo trì? |

## Quy trình
1. Tạo prototype tương đương trên ứng viên.
2. Đo trên cùng phần cứng và số lượng nhân vật.
3. Test chuyền sệt/bổng, sút, bóng bật, tranh chấp.
4. Test AI chọn vị trí, hỗ trợ, áp sát, giữ cự ly.
5. So sánh chi phí, ổn định và debug.
6. Chốt bằng ADR mới, ghi rõ lý do và trade-off.

## Hệ quả tạm thời
Gameplay/domain giữ engine-agnostic; chưa thêm mã engine-specific, ngôn ngữ, runtime plugin hay định dạng asset vào quyết định chính thức.