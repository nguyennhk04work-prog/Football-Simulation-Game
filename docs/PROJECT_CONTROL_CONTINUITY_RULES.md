# PROJECT CONTROL — CONTINUITY & HANDOFF OPERATING RULES

- Project: Pitch's Legends / Football Simulation Game
- Repository: https://github.com/nguyennhk04work-prog/Football-Simulation-Game
- Canonical handoff: docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md
- Active documentation branch: docs/project-control-master-handoff-20261226
- Authority: project owner instruction, effective 2026-12-26 (UTC+7)

## 1. Mandatory per-response synchronization

After **every user-facing assistant response that advances, reports, reviews, decides, or changes project work**, the active Project Control session MUST directly update the canonical Master Handoff on GitHub.

This is a standing operating rule, not an optional end-of-session task.

The update must preserve continuity by recording, as applicable:
- What the user asked and what was concluded or done.
- Current project/workstream status and any status changes.
- Decisions, approvals, constraints and rejected approaches.
- Exact repository, branch, PR, base, HEAD SHA and dependency state when relevant.
- Tests, CI run IDs, results and the exact commit tested.
- Evidence, limitations, unresolved questions, risks and blockers.
- Next action and the point from which the next session must continue.
- Timestamp/time zone and whether each item is verified, user-reported, proposed or unverified.

Do not append empty or repetitive boilerplate. Update the relevant existing section or add a concise dated entry so the handoff remains readable and historically traceable. Preserve prior history; do not silently erase or rewrite earlier evidence.

## 2. Required write-and-verify sequence

For each applicable response:
1. Fetch the latest canonical handoff from GitHub immediately before editing.
2. Reconcile the current conversation with the latest GitHub evidence and existing handoff.
3. Update the canonical handoff directly on the designated documentation branch, using the latest file/blob SHA.
4. Read the updated file back from GitHub and verify that the new content is present.
5. Report the GitHub file link and commit SHA in the user-facing response.

Never claim an update succeeded until GitHub confirms the write and read-back verification.

## 3. Failure / unavailable GitHub access

If GitHub tools, credentials, repository access, network or write permissions are unavailable:
- Do not pretend the handoff was updated.
- Clearly tell the user that synchronization failed and why, if known.
- Preserve the exact update as a ready-to-apply handoff block in the response.
- Mark the canonical handoff as **OUT OF SYNC** until a later session successfully writes and verifies it.
- On the next opportunity, synchronize the outstanding update before continuing new project work.

## 4. Cross-session and cross-account recovery

The canonical handoff and this rules file are the continuity source for a fresh ChatGPT session or a different ChatGPT account. A new session must:
1. Read this rules file first.
2. Read the complete latest canonical Master Handoff.
3. Verify current repository/PR/branch/CI state rather than treating old handoff data as live.
4. Continue from the recorded next action without asking the owner to repeat settled context.
5. Preserve all approvals, architecture decisions, safety constraints and governance restrictions.
6. Continue the per-response synchronization rule.

The owner should be able to resume work by supplying the repository and canonical handoff links plus the standard continuation command; no reliance on hidden chat memory or prior account history is permitted.

## 5. Scope and governance

- This rule applies to Project Control and every specialist session contributing project decisions, implementation, testing, review or status.
- Specialist sessions must synchronize their material results to the same canonical handoff, either directly when authorized or by providing a precise update for Project Control to commit before the next project response.
- Do not create competing "latest" handoffs unless the owner explicitly changes the canonical location.
- Keep updates on the designated documentation branch / approved PR. Do not merge, write to main, force-push, rewrite history, delete branches or change approved decisions without explicit owner authorization.
- A handoff records state; it does not itself approve a design, merge code, or establish acceptance.
- Distinguish DESIGN, APPROVAL, IMPLEMENTATION, TEST/CI, UNREAL BUILD, RUNTIME and ACCEPTANCE.

## 6. Canonical continuation instruction

```text
PITCH'S LEGENDS — CONTINUE PROJECT WITH CONTINUITY SYNC

Trước khi làm việc, đọc docs/PROJECT_CONTROL_CONTINUITY_RULES.md và toàn bộ docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md trên GitHub.

Đối chiếu trạng thái GitHub hiện tại, tiếp tục đúng next action đang dang dở. Không yêu cầu tôi nhắc lại quyết định đã có. Sau MỖI phản hồi có nội dung công việc, báo cáo hoặc quyết định dự án, phải cập nhật trực tiếp Master Handoff trên GitHub, đọc lại để xác minh và báo commit SHA. Nếu không thể đồng bộ, phải báo OUT OF SYNC và giữ bản cập nhật chờ ghi; không được giả vờ đã cập nhật.

Bảo toàn mọi quyết định đã duyệt, Option A interval-authoritative và các giới hạn governance. Không merge PR, sửa main, force-push hay thay đổi quyết định nếu chưa được tôi cho phép rõ ràng. Cuối mỗi phiên, bảo đảm handoff đã đồng bộ và ghi rõ next action.
```

END OF OPERATING RULES
