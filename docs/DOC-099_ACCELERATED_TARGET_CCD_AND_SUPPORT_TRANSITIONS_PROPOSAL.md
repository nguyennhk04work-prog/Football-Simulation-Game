# DOC-099 — Va chạm chứng nhận với mục tiêu tăng tốc và chuyển trạng thái tì đỡ

- **Mã tài liệu:** DOC-099
- **Phiên bản:** 0.1.0
- **Trạng thái:** OWNER ĐÃ DUYỆT — PHASE A ĐÃ CÓ IMPLEMENTATION CANDIDATE; CHỜ CI
- **Ngày:** 2026-12-22
- **Phụ thuộc:** DOC-095 (certified contact geometry), DOC-096 (accelerated CCD/impact), DOC-097 (persistent support), DOC-098 (coupled dynamic persistent support)
- **Nhánh hồ sơ:** `proposal/doc099-accelerated-target-ccd`
- **Mục tiêu:** Cho phép World-Step tiếp tục mô phỏng chính xác khi cầu thủ có gia tốc tịnh tiến, kể cả khi bóng và cầu thủ cùng chuyển động có gia tốc; xử lý chuyển tiếp giữa persistent support và impact mà không bỏ qua gia tốc mục tiêu.

## 1. Vấn đề hiện tại

DOC-098 đã đưa coupled dynamic support vào World-Step candidate và CI đã đạt. Tuy nhiên, phạm vi hiện tại còn fail-closed trong các trường hợp:
- Cầu thủ có external acceleration nhưng không thuộc tập support đang được chứng nhận.
- Bóng rời trạng thái persistent support và cần tiếp tục CCD với cầu thủ đang tăng tốc.
- Va chạm mới xảy ra với một capsule có gia tốc prescribed.
- Sau impact, cần tiếp tục tích phân cả vận tốc sau xung lực và gia tốc ngoài của từng body.

Đây là giới hạn an toàn có chủ đích của DOC-098, không phải lỗi được phép che giấu bằng cách coi cầu thủ đứng yên hoặc chỉ có vận tốc không đổi.

## 2. Mục tiêu phase

1. CCD sphere-versus-capsule với cả hai phía có gia tốc tịnh tiến không đổi trong một đoạn thời gian.
2. Tích phân vị trí và vận tốc của ball/player tới cùng một certified TOI.
3. Giải xung lực impact bằng vận tốc tức thời tại TOI; bảo toàn external acceleration sau impact.
4. Hỗ trợ nhiều capsule cùng chạm trong một temporal cluster, dùng chung hệ quy chiếu tương đối và solver manifold xác định.
5. Chuyển trạng thái rõ ràng giữa:
   - persistent support còn được chứng nhận;
   - tách tiếp xúc (separation);
   - impact mới;
   - trạng thái không thể chứng nhận (fail-closed, trả lại thời gian chưa xử lý).
6. Giữ atomic commit: không cập nhật một phần vị trí/vận tốc/thời gian/event nếu bất kỳ chứng nhận hoặc solver gate nào thất bại.

## 3. Mô hình toán học đề xuất

Với ball có trạng thái `(x_b, v_b, a_b)` và player capsule `(x_p, v_p, a_p)`, trong một đoạn hằng gia tốc:

- Vị trí tương đối: `r(t) = (x_b - x_p) + (v_b - v_p)t + 0.5(a_b - a_p)t²`.
- Vận tốc tương đối tại TOI: `v_rel(t) = (v_b - v_p) + (a_b - a_p)t`.

CCD có thể dùng biến đổi Galilean sang hệ quy chiếu capsule: capsule đứng yên, sphere có vận tốc ban đầu tương đối và gia tốc tương đối. Đây là cách tái sử dụng polynomial root isolation hiện có, nhưng phải được kiểm chứng độc lập và không được chỉ thay tham số mà bỏ qua việc cập nhật trạng thái thế giới.

Tại TOI:
- Tích phân ball và tất cả player tới cùng một thời điểm.
- Impact solver nhận vận tốc ball/player tại TOI.
- Xung lực nội bộ thay đổi vận tốc tức thời theo inverse mass; không ghi đè external acceleration.
- Phần thời gian còn lại bắt đầu từ trạng thái sau impact với gia tốc ngoài vẫn còn hiệu lực.

## 4. Phạm vi đề xuất

### 4.1 CCD đơn mục tiêu
- Thêm API certified hoặc wrapper có contract rõ ràng cho sphere gia tốc tương đối với capsule gia tốc.
- Chứng nhận root bracket, normal/contact geometry và finite-state.
- Không dùng broadphase xấp xỉ làm bằng chứng không-va-chạm.

### 4.2 World-Step integration
- Mọi candidate player CCD dùng relative velocity/acceleration.
- Tích phân capsule bằng `x + vt + 0.5at²`; cập nhật vận tốc bằng `v + at`.
- Impact impulse dùng target velocity tại TOI.
- Tiếp tục external acceleration sau impact; nếu contact tiếp tục nén thì chuyển về support solver khi đủ điều kiện.

### 4.3 Multi-contact
- Mở rộng shared-time geometry để tính target acceleration trong cùng relative frame.
- Cluster nhiều player contacts theo certified time brackets.
- Giữ stable ordering theo target ID/feature ID và permutation invariance.
- Mixed static-plane/player cluster tiếp tục fail-closed ở phase đầu, trừ khi có proposal/approval riêng.

### 4.4 Support transition
- Xác định điều kiện separation từ certified signed-gap/relative-normal-velocity enclosure.
- Không phát impact event cho persistent support thuần túy.
- Khi support mất hiệu lực và có impact mới, phát event đúng một lần với absolute TOI bracket.
- Không tự suy diễn support chỉ từ khoảng cách gần bằng 0.

## 5. Bất biến bắt buộc

1. Không bỏ qua external acceleration của bất kỳ player nào.
2. Không tích phân cùng một gia tốc hai lần qua các lần lặp World-Step.
3. Không dùng vận tốc trước TOI để giải impact nếu target đang tăng tốc.
4. Internal impulse bảo toàn tổng động lượng tuyến tính trong sai số solver, với hệ kín và không có external impulse.
5. Kinematic target (`inverseMass == 0`) không nhận thay đổi vận tốc do impulse.
6. Feature của cùng một player chia sẻ một trạng thái body duy nhất trong manifold.
7. Input order không làm thay đổi kết quả ngoài sai số cho phép.
8. Elapsed + remaining luôn bằng duration được yêu cầu.
9. Bất kỳ uncertainty/iteration limit nào cũng giữ nguyên phần thời gian chưa xử lý.
10. Commit vị trí, vận tốc, event và clock là nguyên tử.

## 6. Kiểm thử bắt buộc

- CCD một chiều có nghiệm giải tích khi ball và capsule cùng gia tốc.
- No-hit được chứng nhận khi khoảng cách tương đối tăng.
- Grazing/tangent và root bracket sát biên thời gian.
- Player acceleration làm thay đổi TOI so với giả định capsule vận tốc không đổi.
- Impact dùng đúng target velocity tại TOI.
- External acceleration tiếp tục sau impact, không bị mất hoặc cộng hai lần.
- Một support tách ra rồi ball va chạm lại.
- Support chuyển sang separation mà không phát event giả.
- Hai hoặc nhiều player tăng tốc cùng tạo contact cluster.
- Input permutation và stable IDs.
- Kinematic/dynamic mixed targets; effective inverse mass bằng 0 fail-closed.
- Geometry uncertainty, solver non-convergence, budget exhaustion không partial commit.
- Regression toàn bộ DOC-095/096/097/098.
- GCC, Clang, MSVC warning-as-error và toàn bộ CTest suites pass.

## 7. Ngoài phạm vi

- Capsule rotation, articulated limbs, foot-ground contact và animation rig.
- Angular impulse/spin, rolling, Magnus, friction model nâng cao.
- Deformable bodies, player-player collision, goalkeeper rig.
- Positional correction/penetration recovery tổng quát.
- Mixed static-plane/player manifold.
- Gameplay tuning hoặc khẳng định độ chân thực thực nghiệm.

## 8. Rủi ro và cách khóa

- **Double integration:** lưu rõ trạng thái đầu đoạn và chỉ commit một lần sau khi toàn bộ candidate được giải.
- **Sai vận tốc tại TOI:** mọi body phải được tích phân tới cùng bracket/representative time trước impact solve.
- **Sai geometry manifold:** geometry phải được chứng nhận trong relative frame với acceleration tương đối.
- **Chuyển trạng thái lặp:** dùng state classification tách support/separation/impact; có zero-time suppression theo stable feature IDs.
- **Solver coupling:** gom mọi feature cùng target body, không nhân bản inverse mass/body state.
- **False no-hit:** chỉ chấp nhận NoHit từ certified root isolation; Uncertain phải trả về caller.

## 9. Phân kỳ triển khai đề xuất

- **Phase A:** unit-level accelerated-target CCD + geometry tests, chưa thay đổi World-Step.
- **Phase B:** World-Step single-player accelerated CCD/impact và free-flight integration.
- **Phase C:** multi-player shared-time manifold có target acceleration.
- **Phase D:** support-to-separation-to-impact transition, stress/permutation tests.
- **Phase E:** CI đa compiler, regression, docs và review candidate.

Mỗi phase phải có commit riêng và kết quả CI trước khi chuyển phase tiếp theo.

### Tiến độ sau phê duyệt
- **Phase A — CI PASS:** API `sweepAcceleratedSphereAgainstAcceleratedCapsuleCertified` đã được thêm vào `CertifiedCollision.h/.cpp`. Mô hình dùng relative velocity và relative acceleration, chứng nhận root bracket bằng interval isolation, tạo contact geometry tại representative TOI và fail-closed khi input/arithmetic/geometry không đủ chắc chắn.
- **Phase A tests:** kiểm thử target acceleration gây impact, acceleration triệt tiêu trong relative frame và trường hợp relative velocity tương đương chuyển động tuyến tính. GitHub Actions [run 51109270614](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51109270614) SUCCESS trên GCC, Clang và MSVC.
- **Phase B — CI PASS:** World-Step dùng accelerated-target CCD cho một player có prescribed translational acceleration; cập nhật capsule position và target velocity đến TOI; impact solver nhận vận tốc tức thời tại TOI; free-flight tích phân player theo constant acceleration. Multi-player accelerated manifold và persistent-support transition vẫn fail-closed; post-impact touching/separation transition được giữ cho Phase D.
- **Phase B tests added:** free-flight exact kinematics và accelerated-target impact/TOI bracket/impact impulse.
- **Phase C — CI PASS:** mở rộng shared geometry candidate để mang theo capsule acceleration; interval geometry dựng target pose bằng `x + vt + 0.5at²`; World-Step gather accelerated-target CCD cho nhiều player, yêu cầu common TOI intersection và temporal hull trong caller tolerance, dùng target velocity tại shared TOI để giải normal manifold, precompute/validate toàn bộ body state trước atomic commit. External acceleration được giữ nguyên sau impulse.
- **Phase C tests:** hai accelerated targets cùng một shared-time manifold, stable ID order, certified absolute time brackets, nonzero impulses, external-acceleration preservation và remainder conservation. GitHub Actions [run 51112201798](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51112201798) SUCCESS trên GCC, Clang và MSVC; 11/11 CTest suites trên mỗi compiler.
- **Phase D — CI PASS:** phân loại initial touching trong accelerated-target CCD theo relative normal velocity/acceleration: inward normal velocity tạo zero-time impact; outward/non-inward velocity cùng non-inward normal acceleration chứng nhận separation; trường hợp outward nhưng gia tốc có thể kéo trở lại contact trả Uncertain. Persistent-support adapter chuyển inward touch sang impact CCD thay vì coi là support; separation được phép tiếp tục free-flight khi supporting-plane proof hợp lệ.
- **Phase D tests:** initial-touch impact, certified separation, possible reimpact fail-closed; persistent-support → zero-time impact → separation; accelerated-manifold input permutation và deterministic replay (4 lần). GitHub Actions [run 51113478346](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51113478346) SUCCESS trên GCC, Clang và MSVC; 11/11 CTest suites trên mỗi compiler.
- **Phase E — AUDIT PASS / REVIEW CANDIDATE:** full GCC/Clang/MSVC CI, regression checks, atomic-state audit, zero-time reimpact audit, accelerated-manifold permutation/replay, catalogue/change-log consistency và scope audit đã hoàn tất. Latest head [run 51115100747](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51115100747) SUCCESS; 11/11 CTest suites trên mỗi compiler.
- **Review boundaries:** PR #5 vẫn Draft và phụ thuộc PR #4; chưa merge bất kỳ PR nào, chưa sửa `main`. Mixed static-plane/player manifold, capsule rotation, angular response, friction mở rộng, positional correction và gameplay tuning vẫn ngoài DOC-099. Sau khi giữ nguyên DOC-098 persistent-support path và loại bỏ nhánh so sánh TOI dư thừa, commit code hiện tại là `6851dd86bbb260232610d60a0225823c026f7c16`; GitHub Actions [run 51111260492](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51111260492) SUCCESS trên GCC, Clang và MSVC; 11/11 CTest suites pass trên mỗi compiler.

## 10. Quyết định Project Owner

**Decision record:** Project Owner đã duyệt toàn bộ 6 nguyên tắc dưới đây ngày 2026-12-22. Không còn approval gate nào trong phạm vi DOC-099:
1. Dùng hệ quy chiếu tương đối (relative velocity và relative acceleration) để chứng nhận CCD sphere-capsule khi cả hai body cùng tăng tốc tịnh tiến.
2. Tích phân player capsule theo constant acceleration và cập nhật target velocity tại TOI trước khi giải impact.
3. Giữ external acceleration liên tục qua impact; impulse chỉ thay đổi vận tốc tức thời.
4. Mở rộng shared-time geometry/manifold cho nhiều target acceleration.
5. Bổ sung state transition rõ ràng giữa support, separation và impact; mọi uncertainty vẫn fail-closed.
6. Giữ các hạng mục ngoài phạm vi tại Mục 7.

**Trạng thái quyết định:** Project Owner đã duyệt toàn bộ 6 nguyên tắc trong cuộc trao đổi ngày 2026-12-22. Phase A–C đã có implementation candidate và vượt qua CI GCC/Clang/MSVC. Phase A–D đã có implementation candidate và vượt qua CI GCC/Clang/MSVC. Phase E (tổng kiểm thử, tài liệu, scope audit và review candidate) vẫn mở.
