# MASTER HANDOFF HISTORY — PART 02


## 150. User yêu cầu chạy test và chuyển Unreal nếu ổn — xác minh CI hiện có (2026-12-26, UTC+7)

- Người dùng yêu cầu: chạy test; nếu ổn thì chuyển sang kiểm tra Unreal Engine.
- Đã truy vấn lại GitHub trực tiếp cho PR #111 và exact head SHA `f7668f2b8e0c2e23d3d34fe6939bfc0bc99dcd3b`.
- PR #111 vẫn OPEN, Draft=true, unmerged; head không đổi.
- Pull-request workflow run duy nhất trên exact SHA: run `51966943208`, workflow `C++ Simulation Core`, completed / success.
- Job `build-and-test` ID `160672781992`: Set up, checkout, install numerical dependency, Configure, Build, Test đều completed / success. Trước đó log/test report của run này xác nhận 46/46 tests passed.
- Không có CI failure để rerun; GitHub Actions connector hiện có chỉ hỗ trợ rerun failed jobs/job, không có thao tác rerun workflow đã thành công. Không tạo commit rỗng hay thay đổi source chỉ để kích hoạt CI giả tạo.
- **Quyết định gate:** C++ CI gate hiện PASS trên exact HEAD; theo yêu cầu người dùng, chuyển sang Unreal Gate 1 dạng chẩn đoán build. Điều này KHÔNG có nghĩa DOC-120 Section 10 coverage gaps đã được đóng; các khoảng trống audit ở Section 148 vẫn còn, và kết quả Unreal build không thay thế các test tích hợp còn thiếu.
- Unreal Gate 1 giới hạn nghiêm ngặt: ghi lại cấu hình ban đầu; chỉ đổi Unreal Integration Tool Engine scope → Project scope nếu giao diện phiên bản hiện tại thực sự hỗ trợ; không cài lại Unreal/Visual Studio, không đổi thiết lập khác; chạy đúng một lần `Development_Editor x64`; nếu UI không có lựa chọn scope thì dừng, không tự tìm cách lách. Ghi lại kết quả build và mọi lỗi đầu tiên; hoàn nguyên thay đổi cấu hình nếu cần theo trạng thái ban đầu.
- Chưa có quyền truy cập trực tiếp desktop/Visual Studio/Unreal Editor trong lượt này; cần người dùng thao tác theo hướng dẫn từng bước hoặc chuyển sang phiên có Computer Use/Unreal desktop access. Chưa có Unreal build result, không được ghi PASS.


## Section 151 — Unreal Gate 1 stopped because Project-scope option is absent

Date: 2026-12-26

Session 07 (Unreal Engine & Match Presentation) reported that the current Visual Studio Unreal Build Tool Configuration interface does not provide an Engine-scope to Project-scope option.

Project Control decision: STOP Gate 1 at this point. Do not run the planned one-time Development_Editor x64 build under the existing approval, because the approved configuration condition could not be satisfied. No configuration was changed; no extension was installed, removed, or disabled; no manual configuration edit was attempted; no Unreal build was run.

Ownership remains: Session 07 performs Unreal UI/build operations only when an approved path exists; Project Control coordinates, tracks evidence, maintains the Master Handoff, and does not duplicate desktop operations. Any alternative Unreal build path or configuration change requires a new explicit decision before execution.

This is a blocked/held Gate 1, not an Unreal Build PASS or FAIL. C++ Simulation Core CI #1348 remains independently PASS 46/46 on exact PR #111 HEAD; it does not establish Unreal build/runtime acceptance.


## Section 152 — Approved parallel work: prepare Unreal Gate 1B and continue PR #111 test-gap closure

Date: 2026-12-26

User explicitly approved both workstreams.

### Unreal Gate 1B — preparation only, no build yet

- Gate 1 remains held because the current Visual Studio Unreal Build Tool Configuration UI has no Engine-scope → Project-scope option.
- Session 07 owns all Unreal/desktop inspection and execution. Project Control coordinates and records evidence; do not duplicate desktop operations here.
- Approved next preparation: assess whether a single Development_Editor x64 build can be attempted using the existing, unchanged configuration. Before execution, report the exact target/configuration, confirm no settings/extensions/installations will be changed, and identify the expected output/log location and stop condition.
- This approval is for preparation/proposal only. No build is authorized yet. A new explicit user approval is required before the one-time build attempt.
- If a build cannot be attempted without changing configuration or expanding scope, stop and report; do not use manual edits, alternate undocumented flags, reinstallations, or extension changes.

### C++ / PR #111 — current evidence and work boundary

- Re-fetched PR #111 metadata: OPEN, Draft, unmerged; exact head remains f7668f2b8e0c2e23d3d34fe6939bfc0bc99dcd3b, base remains PR #110 head 95f5b3fabd366ce18e6f5867755a3cb45486fdd3.
- Re-fetched GitHub check-runs for that exact head: check build-and-test completed with conclusion success (run 51966943208, job 160672781992). This corroborates the previously recorded C++ CI PASS 46/46; it is not Unreal or MatchRuntime acceptance.
- Re-read coordinator source IntervalAuthoritativeWorldStep.h (blob 6ef07a9043aa87f98e3d3c7357bfc62425186970), coordinator tests (blob 81dba6fb7296af38e91fac8f926250a118cdb146), and DOC-120 (blob 694f5ae5a726ec810b2dfc1cc4704b34c265820e) at that exact head.
- Existing coordinator tests include a two-capsule repeated-contact regression, two-plane/event-family cases, interval-duration and acceleration cases, one-pass plane no-rehit token, budget exhaustion, initial zero-time plane rejection, and analytic TOI enclosure checks.
- DOC-120 Section 10 coverage is still not complete. Remaining evidence gaps from the prior matrix audit include: mixed capsule+plane in one candidate set; whole-set Uncertain poisoning; overlap/touch TOI fail-closed behavior; proof that every collider is re-queried after response; simultaneous player/player and ball/plane handling; comprehensive transactional rollback/failure injection; repeated post-response zero-time sequence; explicit static-plane exclusion from dynamic body storage; full NoEvent inventory proof; and independent analytic containment across position, velocity, TOI, normal, impulse, and remaining time.
- Next C++ action: design/add focused coordinator-level tests for the highest-risk missing contracts, preserving strict Option A semantics. Do not weaken assertions, fixtures, root certification, fail-closed behavior, or thresholds. Work on a new commit/branch in the existing PR #111 stack; do not merge or change PR state. Run CI on the exact new HEAD and verify results before claiming PASS.

### Governance

No Unreal build, configuration change, extension operation, PR merge, PR state change, or main-branch change was performed as part of this approval/update. Any source implementation remains subject to exact-head CI and Master Handoff fetch-back verification.


## Section 153 — PR #113 mixed-inventory regression submitted; CI queued; Gate 1B prep scope

Date: 2026-12-26

### C++ implementation/test progress

- Created branch work/ccd-worldstep-mixed-capsule-plane-tests-20261226 from exact PR #111 HEAD f7668f2b8e0c2e23d3d34fe6939bfc0bc99dcd3b.
- Added one coordinator-level test to Tests/FootballSimCore/IntervalAuthoritativeWorldStepTests.cpp: testMixedCapsuleAndPlaneCandidateSetResolvesCertifiedPlaneEvent. It places a distant, linked static capsule and a static plane in the same eligible inventory, expects the capsule query not to create an event, expects the plane event to retain ID/target/contact geometry and enclose analytic t=0.25, checks the ball separates after response, retains the capsule, and closes the full one-second time ledger.
- Test file blob fetch-back verified: df509f069226756295279cb409e71cb1aa941b29; commit 408adb3d1157c1141c691be34ba7fdb4ed7e8b2a.
- Opened PR #113 as OPEN / Draft / unmerged, stacked on PR #111 branch work/ccd-interval-worldstep-coordinator-20261226. URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/113. One test file changed; no production source, thresholds, root certification, or fail-closed semantics changed.
- C++ Simulation Core CI run #1349 is queued for exact head 408adb3d1157c1141c691be34ba7fdb4ed7e8b2a (run ID 51973754726; job ID 160694335495). Do not claim PASS until the run completes and its tested SHA is confirmed.
- This test addresses one mixed-inventory gap only. DOC-120 Section 10 remains incomplete; PR #113 must remain Draft and unmerged pending exact-head CI and broader matrix coverage.

### Unreal Gate 1B preparation handoff

- User approved preparation only, not execution. Session 07 must inspect/confirm the exact existing Development_Editor x64 target and whether one build can be attempted without changing the current Engine-scope configuration.
- Preparation report must state: (1) exact project/target/configuration selected; (2) confirmation that no configuration, extension, installation, or manual file edit will be changed; (3) expected build output/log location; (4) stop condition on first build failure or any request to change scope/settings.
- No build command may be executed until the user separately approves the proposed one-time attempt. If unchanged configuration cannot support it, remain BLOCKED and report; do not improvise alternate flags or manual edits.
- Session 07 remains execution owner; Project Control coordinates and records, and must not duplicate local Unreal/Visual Studio actions.

### Governance

No Unreal build or configuration action occurred. PR #113 is Draft and unmerged. No merge, main-branch change, test weakening, or production-source modification occurred.


## Section 154 — PR #113 CI progressed from queued to build in progress

Date: 2026-12-26

- Rechecked Actions run #1349 (ID 51973754726) on exact head 408adb3d1157c1141c691be34ba7fdb4ed7e8b2a. Run status is in_progress; job 160694335495 is in_progress.
- Install numerical dependency and Configure steps completed successfully. Build is currently in_progress; Test has not started. No conclusion/PASS is available yet.
- Keep PR #113 Draft and unmerged. Recheck this exact run/head after completion; inspect logs and test summary before recording any result.


## Section 155 — Session 07 Gate 1B preparation report: target and log directory located

Date: 2026-12-26 (UTC+7)

### User-reported local inspection

- Visual Studio solution is open.
- The configuration selector contains `Development_Editor`; the platform selector contains `x64`. This confirms the requested pair is selectable/visible in the current IDE UI, but no build was started.
- The Visual Studio Unreal Build Tool Configuration page was inspected. Session 07 reports that it contains status/configuration sections (Unreal Engine Test Adapter status, Unreal Engine Naming Convention Checker status, HLSL support for Unreal Engine projects, and Unreal Build Tool Configuration) but no Engine-scope → Project-scope selector.
- No scope switch, extension install/removal/disable, manual configuration edit, or build was performed during this inspection.
- Project folder `F:\Football-Simulation-Game\Saved\Logs` exists.
- User reports two files in that folder: `UnrealVersionSelector-2026.12.25-13.20.06` and `FootballSim`.
- The contents, extensions, timestamps, and relevance of those two files to a future Build output have not been inspected. Therefore this directory is a candidate location only; it is not yet verified that the complete Visual Studio/UBT build log (from beginning through first error and exit status) will be saved there.

### Gate 1B preparation assessment

- Requested build target/configuration: `Development_Editor x64` — visible/selectable in Visual Studio according to user inspection.
- Configuration-change requirement: none identified for selecting the pair; Engine-scope → Project-scope option is absent. No settings/extensions/installations will be changed under the proposed path.
- Candidate log location: `F:\Football-Simulation-Game\Saved\Logs\`; complete-log capture method and exact output filename still need to be confirmed before execution.
- Stop condition: stop without running if the selected target requires any configuration/extension/installation/manual file change; if any unexpected prompt or scope expansion appears; or immediately after the one authorized build attempt reports failure. Preserve the complete output from build start through final status/first error for review.
- **No build was run. No build PASS/FAIL is claimed.**
- This is a preparation report only. The one-time build remains unauthorized until the project owner reviews this report and explicitly approves execution.

### Project Control decision requested

Review whether the visible `Development_Editor x64` selection under unchanged settings is acceptable for one controlled build attempt. Before authorizing it, require Session 07 to establish a reliable full-log capture method; do not infer that the presence of files under `Saved/Logs` guarantees the next Visual Studio build will be recorded there.



## Section 156 — Project Control review of Gate 1B preparation and PR #113 CI failure

Date: 2026-12-26

### Gate 1B decision

- Reviewed Session 07 Section 155 report: Visual Studio solution opens; `Development_Editor` and `x64` are selectable; no Engine-scope → Project-scope option; no configuration/extension changes; `Saved/Logs` exists at `F:\Football-Simulation-Game\Saved\Logs` and contains two observed files, but neither file has been inspected and no complete build-output capture has been validated.
- Project Control considers the target selection and unchanged-configuration route suitable to propose for one controlled build attempt. However, do not execute yet: reliable capture of complete Build Output (from start to final result, including first error and exit status) must be established first.
- Session 07 is asked to prepare/verify a no-configuration-change capture procedure, preferably using the Visual Studio Build Output pane's Build source and saving/copying the complete output to a uniquely named text log. Confirm whether the UBT/Unreal log is also emitted under Saved/Logs and identify its exact filename only after inspecting it. Do not alter project/engine settings, extensions, installations, or files to enable logging.
- After the capture method is demonstrated/confirmed, Project Control will present the exact one-time `Development_Editor x64` attempt for explicit final user approval. Until then, no build is authorized. On approval: one attempt only; stop on first failure; preserve logs; no automatic repair or second attempt.

### PR #113 CI result — important update

- Rechecked Actions run #1349, run ID `51973754726`, exact head `408adb3d1157c1141c691be34ba7fdb4ed7e8b2a`.
- Run completed with conclusion `failure`. Job `160694335495`: Install numerical dependency PASS; Configure PASS; Build PASS; Test FAIL. This is a test failure, not a compile/build failure.
- The CI check-run API confirms `build-and-test` completed/failure on the exact SHA. Detailed failing assertion/output has not yet been recovered from the available GitHub log endpoint; do not guess the cause. Next step is inspect the failing test output/log, identify whether the new regression's assumptions or an existing test exposed a defect, and fix only the actual cause without weakening assertions or physics guarantees.
- PR #113 remains OPEN / Draft / unmerged. No rerun or source change has been made after this failure. Do not claim PR #113 CI PASS.

### Governance

No Unreal build/configuration action, PR merge/state change, main-branch change, or test weakening was performed. This section records a proposal and a verified CI failure; neither is an acceptance sign-off.


## Section 157 — PR #113 mixed-inventory test: analytic-time assertion corrected

Date: 2026-12-26 (UTC+7)

### CI #1349 failure diagnosis

- Retrieved full job log for run #1349 (run ID 51973754726; job ID 160694335495), exact tested HEAD before correction: 408adb3d1157c1141c691be34ba7fdb4ed7e8b2a.
- Install dependency, Configure, and Build passed. CTest reported 45/46 passed; the only failing executable was `interval_authoritative_worldstep_tests`, with assertion: `mixed inventory plane event encloses the analytic impact time`.
- Inspected the new mixed capsule/plane test. Ball center starts at z=2, velocity z=-2, static plane is z=1, and ball radius is 0.25. The sphere-plane contact occurs when its center reaches z=1.25, so the analytic time is (2.0 - 1.0 - 0.25) / 2.0 = 0.375 seconds, not 0.25 seconds. A pre-existing plane test using radius 0.5 and the same plane/trajectory independently uses t=0.25, consistent with the geometry.
- Diagnosis: incorrect expected analytic time in the newly added test assertion. No evidence from this failure indicates a production physics defect. The capsule is at x=5 and remains a distant NoHit candidate in this scenario.

### Corrective change

- Updated only the new test's expected time from 0.25 to 0.375 in `Tests/FootballSimCore/IntervalAuthoritativeWorldStepTests.cpp`.
- No production source, solver, thresholds, assertions other than the incorrect expected value, fail-closed behavior, or fixtures were changed.
- Source update commit: `3cb336502345ce57f954be5848b6687fd6a23c7a`.
- New file blob: `9ecdc5242141a38df154fc69abe309b6195c257b`; fetched the branch file back and verified both the corrected assertion and exact blob SHA.
- The corrected commit is on PR #113's existing branch. A workflow run was not yet returned at the time of this handoff update; exact-head CI remains pending and no PASS is claimed.
- PR #113 remains OPEN / Draft / unmerged. Do not merge or mark ready. If CI fails again, inspect the exact failing output before any further edit.

### Unreal Gate 1B

- No new Session 07 evidence has been received in this update. Gate 1B remains at the previously recorded state: complete Build Output capture method/log verification pending; no build authorized or run.

### Governance

No Unreal build/configuration action, PR merge/state change, main-branch change, or test weakening was performed.


## Section 157 — PR #113 CI #1349 failure diagnosis and follow-up validation

Date: 2026-12-26 (UTC+7)

### CI #1349 exact failure evidence

- Workflow run ID: `51973754726`; job ID: `160694335495`; run number: `1349`.
- Tested pull-request merge ref resolved to merge commit `79c313e265b6dad6b7421759b8c1bde016a2383a`, incorporating PR head `408adb3d1157c1141c691be34ba7fdb4ed7e8b2a` into base `f7668f2b8e0c2e23d3d34fe6939bfc0bc99dcd3b`.
- Install dependency PASS; Configure PASS; Build PASS; Test FAIL. CTest reports 45/46 passed. Sole failing executable: `interval_authoritative_worldstep_tests`.
- Exact assertion: `mixed inventory plane event encloses the analytic impact time`.

### Root cause isolated in regression fixture expectation

- Inspected `Tests/FootballSimCore/IntervalAuthoritativeWorldStepTests.cpp` at failed tested head `408adb3d1157c1141c691be34ba7fdb4ed7e8b2a`, blob `df509f069226756295279cb409e71cb1aa941b29`.
- The new mixed capsule/plane test calls `movingBody(0,0,2,0,0,-2)` without an explicit radius. The helper default radius is `0.25`; with plane z=1 and initial ball center z=2, the analytic impact time is (2 - 1 - 0.25)/2 = 0.375 seconds, not 0.25 seconds.
- The failed revision asserted containment of 0.25 seconds. This is a test-fixture expected-value error, not evidence of a production physics defect. No production source, solver tolerance, root witness, or fail-closed rule needs changing for this finding.
- Inspected current PR #113 head `3cb336502345ce57f954be5848b6687fd6a23c7a` on branch `work/ccd-worldstep-mixed-capsule-plane-tests-20261226`. The follow-up revision already corrects the analytic expected time to `0.375L`; the same regression and its other assertions remain present. This follow-up is distinct from the failed CI #1349 tested head.

### Follow-up CI

- New exact-head workflow run #1350, run ID `51974890200`, was found for current PR head `3cb336502345ce57f954be5848b6687fd6a23c7a`.
- At this handoff update, run #1350 is `in_progress`; no PASS/FAIL conclusion is available. Recheck the run and confirm the tested SHA before recording its outcome.
- PR #113 remains OPEN / Draft / unmerged. DOC-120 Section 10 remains incomplete; this mixed-inventory test closes only one specific coverage gap.

### Unreal Gate 1B

- Session 07's Section 155 report remains the basis. Project Control's Section 156 decision remains unchanged: first verify a reliable full Build Output capture and inspect existing Saved/Logs candidates; only then present the one-time build for separate explicit user approval.
- No Unreal build has been authorized or run; no configuration, extension, installation, or project file was changed.

### Governance

No production-source change, threshold relaxation, assertion weakening, PR merge, PR state change, or main-branch change was made by this Project Control audit. The corrected test expectation exists on the PR follow-up head and awaits exact-head CI validation.


## Section 158 — Session 07 Gate 1B log-capture check remains blocked; PR #113 CI #1350 PASS

Date: 2026-12-26 (UTC+7)

### Session 07 report received

- Visual Studio Output window's `Show output from` list currently exposes GitHub Copilot, Package Manager, Source Control – Git, and Tests; no Build source is available.
- Context menu has no Copy All command. Ctrl+A/Ctrl+C was attempted but did not establish that complete build output could be captured.
- Existing files under `F:\Football-Simulation-Game\Saved\Logs` were inspected. `FootballSim` records UnrealBuildTool startup, ValidatePlatforms, and QueryTargets. `UnrealVersionSelector-2026.12.25-13.20.06` records project-path resolution, solution generation, QueryTargets data generation, Rules Assemblies compilation, and Query Target Info writing. Neither file demonstrates complete output from a Development_Editor x64 build.
- No build was run; no configuration, extension, installation, or project file was changed.

### Project Control decision

- Gate 1B remains BLOCKED pending a verified full-log capture route. Do not run the build yet.
- Session 07's next preparation task is read-only inspection of the generated solution/project build invocation and available native logging destinations/options. Determine whether the existing Visual Studio/Unreal build path can write a complete, uniquely named text log (including build start, first error, and final exit status) without changing project/engine/IDE configuration or installing tools.
- Do not execute a build merely to discover logging behavior. Do not invent command-line flags or substitute a different build target. Report the exact proposed capture mechanism and where the file will be written; Project Control will review it before presenting a final one-time build approval to the user.
- If no reliable no-configuration-change capture path can be demonstrated, remain BLOCKED and return with the limitation. No alternate scope or manual config edits are authorized.

### PR #113 CI #1350 result

- Rechecked workflow run #1350, ID `51974890200`, job `160697895129`, exact PR head `3cb336502345ce57f954be5848b6687fd6a23c7a`.
- Install dependency PASS; Configure PASS; Build PASS; Test PASS. CTest explicitly reports `100% tests passed out of 46`; test #45 `interval_authoritative_worldstep_tests` and test #46 `interval_static_plane_contact_transaction_tests` both passed.
- The mixed capsule/static-plane regression now passes after correcting its analytic expected impact time to 0.375 seconds. This validates the new regression on this exact head; it does not complete DOC-120 Section 10.
- PR #113 remains OPEN / Draft / unmerged. No merge or PR state change.

### Governance

No Unreal build/configuration action, PR merge, main-branch change, production-source change, threshold relaxation, or test weakening occurred. Gate 1B awaits a verified logging method and separate explicit user authorization for the one-time build.


## Section 159 — Owner approval granted for one controlled Unreal Gate 1B build

Date: 2026-12-26 (UTC+7)

### Explicit owner decision

- The project owner explicitly approved Project Control's proposed scope in the conversation dated 2026-12-26.
- Session 07 is now AUTHORIZED to execute exactly one controlled build attempt for the existing FootballSim Unreal project, using the already inspected Visual Studio configuration: target `FootballSimEditor`, platform `Win64`, configuration `Development`, architecture `x64` (Visual Studio selection `Development_Editor x64`).
- This approval supersedes the previous "awaiting final approval" blocker in Section 158, but only for this single attempt.

### Execution constraints

1. Preserve the current project, engine, Visual Studio, extension, and build configuration unchanged.
2. Execute exactly one Build. Do not run Rebuild, Clean, a second Build, or a separate exploratory UnrealBuildTool invocation.
3. Immediately after completion, preserve copies of both existing log destinations:
   - `F:\\UE_5.9\\Engine\\Intermediate\\Build\\Unused\\FootballSim.log`
   - `C:\\Users\\ADMIN\\AppData\\Local\\UnrealBuildTool\\Log.txt`
4. Use filenames that include the actual build date and start time, for example `Gate1B_Build_YYYYMMDD_HHMM_FootballSim.txt` and `Gate1B_Build_YYYYMMDD_HHMM_UBT.txt`. The timestamp must be the actual run's local start time; do not reuse the report date/time as a fabricated run timestamp.
5. Verify both saved copies contain the relevant invocation and final result; record the first error (if any), final result, and exit code. Preserve originals/copies before any subsequent UBT activity can overwrite them.
6. If the attempt fails, stop immediately. Do not repair, alter settings, or retry. Report the evidence to Project Control.

### Current status and ownership

- AUTHORIZED: one controlled Build attempt under the exact scope above.
- NOT YET RUN: this approval is not evidence that the build has started or completed.
- Session 07 owns all local Visual Studio/Unreal execution and log preservation. Project Control must not duplicate local actions or claim a result before receiving and reviewing Session 07's evidence.
- No permission is granted to change source code, Boost, Unreal Engine, Visual Studio, extensions, project settings, PR state, or repository branches as part of this build approval.



## Section 160 — Gate 1B one-time Unreal Engine 5.9 build attempt completed; FootballSim failed

Date: 2026-12-26 (UTC+7)

### Session 07 report — USER-REPORTED local execution

- Session 07 reports that the single owner-authorized Visual Studio Build attempt was run at 23:54 on branch `integration/gameplay-runtime-reconcile-20261224`, local checkout commit `615495a15ac356f9ed145169a85cb9e97fb1cbc7`.
- Reported selected configuration: `Development_Editor x64`; UBT target `FootballSimEditor Win64 Development`.
- Reported solution summary: 0 successful, 9 failed, 68 up-to-date, 1 skipped; elapsed 10,746 seconds.
- FootballSim failed during UnrealBuildTool Module Rules processing with the VisualStudioTools missing/wrong ModuleRules type error in UE5Rules.
- Reported UBT result: `Failed (RulesError)`; MSBuild error MSB3073; Build.bat exited with code 8.
- Session 07 reports that the failure occurred before ordinary FootballSim C++ compilation.
- Other solution project failures were also reported (UnrealCanvasApp, DotNetPerforceLib, EventLoopUnitTests, IoStoreOnDemandTests, ChaosTestHarness, LiveLinkHub). Their relationship to the FootballSim RulesError is unverified and they must be triaged separately.
- Session 07 reports saving two log copies: `Gate1B_Build_20261226_2354_FootballSim.txt` and `Gate1B_Build_20261226_2354_UBT.txt`. Their byte-level contents and completeness have not yet been independently inspected by Project Control. Multiple UBT processes may complicate attribution of the shared UBT log; correlate timestamps, command lines, target, process and final result before relying on it as a per-target trace.
- Session 07 reports no second Build, Clean, Rebuild, source edit, extension/configuration change, commit, main change, or PR #54/#61 action.

### Project Control assessment

- Gate 1B is CLOSED as an execution attempt and recorded as TECHNICAL FAILURE; it is not a PASS.
- The owner-authorized one-attempt allowance is consumed. No further Build, Rebuild, Clean, standalone UBT diagnostic execution, or retry is authorized by Section 159.
- The reported VisualStudioTools RulesError is the primary FootballSim blocker. The exact cause is NOT YET ESTABLISHED. Do not attribute it conclusively to FootballSimEditor.Target.cs, the Unreal Integration Tool, an Engine installation defect, or a plugin until the Rules assembly, plugin/module discovery and exact source of the VisualStudioTools rule reference are inspected.
- PR #61 remains unmerged and must not be changed as part of diagnosis. No source changes or PR state changes are authorized.

### Next authorized work — read-only diagnosis only

Session 07 may perform read-only inspection and report:
1. Verify both saved log copies exist, their sizes/timestamps, and their first/last sections. Extract the exact FootballSim UBT command, first RulesError occurrence, stack trace, process/timestamp correlation and final exit code. Do not start UBT again.
2. Inspect the installed UE 5.9 Engine's existing plugin descriptors and Build.cs/Target.cs/Rules assembly references for the exact module/rule name VisualStudioTools. Identify which file or plugin requests it, where it is expected to be discovered, and whether the matching source/rules type exists in this Engine installation.
3. Inspect the generated solution/project metadata and current Visual Studio Unreal Integration Tool/extension installation state without changing it. Record exact versions, scope and paths using read-only UI/details.
4. Compare the current local Source/FootballSimEditor.Target.cs and relevant project files against exact repository commit `615495a15ac356f9ed145169a85cb9e97fb1cbc7`; report any local divergence without modifying files.
5. Separate the FootballSim root failure from the six other reported project failures. Do not infer causation from the aggregate Visual Studio error count.

### Prohibited until a new explicit owner approval

- No Build, Rebuild, Clean, UBT/UHT invocation, Editor launch intended as a diagnostic, or retry.
- No source/config/Engine/Boost/Visual Studio/extension/plugin installation or removal, scope change, generated-file cleanup, or environment-variable change.
- No PR merge, PR status change, branch retarget, main change, or source commit.
- After the read-only report, Project Control will review the evidence and propose a specific remediation. A new build attempt requires a separate explicit owner approval.

### Evidence status

This section records the Session 07 report as USER-REPORTED. The named local log files have not been uploaded into the repository or independently read by Project Control in this update. Do not describe the underlying logs as independently verified until their contents are provided and reviewed.


## Section 161 — Project Control approves continued read-only investigation of VisualStudioTools RulesError

Date: 2026-12-27 (UTC+7)

### Session 07 report received — USER-REPORTED local investigation

- Session 07 confirms the single authorized Gate 1B attempt failed for target `FootballSimEditor` during UBT Module Rules processing.
- Direct error: UBT expected a Module Rules type named `VisualStudioTools` in `UE5Rules`, but could not find a matching type deriving from UnrealBuildTool's `ModuleRules`. Result: `Failed (RulesError)`; Build.bat exit code 8.
- Session 07 reports no direct `VisualStudioTools` declaration in `FootballSim.uproject`, `FootballSimCore.Build.cs`, or the repository search performed. The Engine/plugin installation may still contain the reference.
- Visual Studio Installed Extensions reportedly contains ML.NET Model Builder 2022 18.0.0.26, NuGet MCP Server 1.4.3.33, and RARE Test Adapter for Unreal Engine 18.13.1095.40849. Unreal Visual Studio Integration Tool was not found in that Installed list. This does not establish whether the Integration Tool exists elsewhere or whether it caused the RulesError.
- Session 07 reports no FootballSim-specific stack trace in the inspected logs; the 23:54:10 UBT log was attributed to LiveLinkHub, not FootballSim. The other solution project failures remain separate/unresolved; EventLoopUnitTests, IoStoreOnDemandTests and ChaosTestHarness lack individual logs in the report.
- Session 07 identifies prior source commit `a73892cb...` as the relevant code baseline, while the owner-confirmed local checkout commit was `615495a15ac356f9ed145169a85cb9e97fb1cbc7`. Full local-vs-GitHub checkout comparison has not been independently completed.

### Project Control decision — READ-ONLY investigation approved

- APPROVED: one further read-only investigation on the user's existing Unreal Engine 5.9 installation, limited to identifying the exact source of the `VisualStudioTools` module/rules reference and checking whether the matching ModuleRules type exists in the installed Engine/plugin files.
- The investigation may search existing Engine plugin directories and descriptors, inspect relevant `.Build.cs`, `.uplugin`, `.Target.cs`, Rules assembly metadata and generated solution metadata, and inspect existing Visual Studio extension installation details through read-only UI/file metadata.
- The investigation must identify the exact requesting file/plugin/module, exact reference location, expected rules assembly/discovery path, and whether the matching source/type is present or absent. If the reference cannot be found, report the searched roots, file types, search method and limitations; do not infer a cause.
- Compare the relevant local project files with repository commit `a73892cb...` and/or the owner-confirmed commit `615495a15ac356f9ed145169a85cb9e97fb1cbc7`, explicitly naming which commit each comparison uses. Do not assume the two commits are interchangeable.
- Keep the six other solution project failures separate from the FootballSim RulesError. Do not claim they share a cause.

### Hard limits — no repair and no execution

- NO Build, Rebuild, Clean, UBT, UHT, Unreal Editor launch, or any command that triggers project generation, rules compilation, target discovery or build execution.
- NO source, project, Engine, plugin, extension, Visual Studio, Boost, environment-variable or generated-file changes.
- NO extension installation/removal, enable/disable, scope change, or manual configuration edits.
- NO Git commit, PR creation/update/merge/state change, branch retarget, or main-branch change.
- The single Gate 1B build authorization in Section 159 remains consumed. This Section 161 does not authorize another build or any repair.
- Any proposed remediation must be returned to Project Control with exact evidence and await a separate explicit owner decision before changes or another Build.

### Status

Gate 1B remains FAILED and CLOSED. Root cause remains UNRESOLVED pending the approved read-only investigation. No repair is approved.


## Section 162 — Gate 1B Rules Assembly investigation: second read-only phase approved

Date: 2026-12-27 (UTC+7)

### Session 07 second read-only report — USER-REPORTED findings

- The Engine installation contains `F:\\UE_5.9\\Engine\\Plugins\\VisualStudioTools\\VisualStudioTools.uplugin`, `Source\\VisualStudioTools\\VisualStudioTools.Build.cs`, its header, and reported plugin DLLs. The descriptor reports plugin version 2.8, EngineVersion 5.9.0, Installed=true, and an Editor/Win64 module named `VisualStudioTools`.
- The Build.cs declares `public class VisualStudioTools : ModuleRules`; its filename and class name match the descriptor module name.
- Generated `UE5Rules.csproj` reportedly includes `VisualStudioTools.Build.cs` as a Compile item at line 1943. This proves inclusion in the generated project file, not successful compilation or presence of the type in a particular output assembly.
- Two local `UE5Rules.dll` files were found and reportedly have different SHA256 values:
  - `Engine\\Intermediate\\Build\\BuildRules\\UE5Rules.dll`: `F1513F27377E6DFC599B6AA71378AF36CEB4850E51A5990761BEB305391B5DF9`.
  - `Engine\\Intermediate\\Build\\BuildRulesProjects\\UE5Rules\\bin\\Development\\net10.0\\UE5Rules.dll`: `F899C490572DCA8782339C58FC776A9247CC023A1DA30EBC4FE193895EBCE48E`.
- The reported creation times differ (25/12/2026 11:13 and 26/12/2026 23:48 respectively). Hash/time differences establish distinct files, not corruption or which one was loaded by the failed FootballSim invocation.
- Existing UBT log contains `Skipping ... BuildRules\\UE5Rules.dll: File is installed` and currently identifies a LiveLinkHub target, not FootballSim. It cannot establish which assembly was loaded during the failed FootballSim attempt.
- Reflection inspection from PowerShell failed to load .NET 10 / UnrealBuildTool dependencies. This is an inconclusive inspection-method failure, not evidence that either DLL is corrupt or lacks the type.
- Repository inspection reportedly found no direct VisualStudioTools declaration in FootballSim project/target/core Build.cs files. No full local Engine-vs-pristine-UE-5.9 comparison has been performed.
- Root cause remains unresolved. All local findings above are recorded as USER-REPORTED; Project Control has not independently accessed the user's Engine filesystem.

### Project Control assessment

- The simple hypotheses “plugin absent”, “module descriptor absent”, “Build.cs absent”, and “Build.cs omitted from generated UE5Rules.csproj” are not supported by the new report.
- The two different Rules DLL hashes are a high-priority lead, but are not proof of a stale, corrupt, or incorrect assembly.
- The generated project Compile item is not proof that the class was compiled into either DLL.
- The current UBT log is not attributable to the failed FootballSim target. The exact assembly used in that historical invocation may be impossible to prove retrospectively unless a contemporaneous diagnostic log or build artifact recorded its path.
- Do not treat PowerShell ReflectionTypeLoadException as a UBT failure or as evidence of a damaged DLL.

### Project Control decision — second READ-ONLY phase approved

APPROVED: continue read-only investigation, limited to the following:

1. Establish the UBT Rules assembly resolution path from existing Engine/UBT source, configuration and generated metadata without invoking UBT. Determine the intended distinction between the installed Engine Rules assembly under `Intermediate\\Build\\BuildRules` and the generated Rules project output under `Intermediate\\Build\\BuildRulesProjects`. Do not assume the path selected for one target applies to the historical FootballSim invocation without evidence.
2. Inspect assembly metadata using an already-installed, compatible read-only metadata tool (for example, an existing IL disassembler or metadata inspection utility) if available. Record the assembly identity, target framework/runtime metadata, referenced assemblies, and whether the fully qualified type `VisualStudioTools` is present in EACH DLL. Do not install tools or attempt to force-load dependencies through an incompatible PowerShell runtime.
3. Trace the generated `UE5Rules.csproj` inputs and existing build outputs: compile item, output path, timestamps, associated `obj` metadata, and any existing compiler response/build logs. Do not regenerate, compile, clean, or alter these files.
4. Determine whether the two DLLs correspond to distinct intended build contexts/configurations or whether there is evidence of stale/mismatched output. State evidence and uncertainty separately.
5. Recover the historical FootballSim assembly path only if a preserved contemporaneous log/artifact explicitly records it. If not available, mark it UNRECOVERABLE from current evidence; do not infer it from the later LiveLinkHub log.
6. Compare the local Engine installation against an independently available UE 5.9 baseline only if a second local installation or existing trusted manifest/file inventory is already available. Do not run Launcher Verify, repair, reinstall, download, or modify Engine files.
7. Keep Visual Studio Integration Tool installation status as a separate question. The presence of the Engine plugin does not prove the IDE extension is installed, and the missing entry in Manage Extensions does not prove the Engine plugin is absent or establish causation.

### Hard limits — unchanged

- NO Build, Rebuild, Clean, UBT, UHT, Unreal Editor launch, project generation, rules compilation, target discovery or command that triggers any of these.
- NO deletion, renaming, copying over, regeneration or modification of either Rules DLL, generated project files, intermediate files, plugin files, Engine files, project files, environment variables or Visual Studio configuration.
- NO tool installation, extension installation/removal/enable/disable, scope changes, Engine verification/repair/reinstall, or downloads.
- NO source edits, commits, PR operations, merges, branch retargeting or main changes.
- No remediation or new Build is approved. Any repair proposal must identify exact files, expected effects, rollback approach and verification plan, then await separate explicit owner approval.

### Status

Gate 1B remains FAILED and CLOSED. The investigation is approved to continue read-only only. The historical FootballSim RulesError root cause remains UNRESOLVED; no repair and no further Build are authorized.


## Section 163 — Gate 1B Rules Assembly investigation Round 2 completed; root cause remains unconfirmed

Date: 2026-12-27 (UTC+7)

### Session 07 Round 2 report — USER-REPORTED local findings

- Session 07 reports completion of the second read-only investigation under Section 162. No Build, Rebuild, Clean, UBT, UHT, or file modification was performed.
- UBT source inspection reportedly identifies the installed Engine Rules assembly paths:
  - `Engine\\Intermediate\\Build\\BuildRules\\UE5Rules.dll`
  - `Engine\\Intermediate\\Build\\BuildRules\\UE5ProgramRules.dll`
  The exact assembly loaded during the historical failed FootballSim invocation remains UNRECOVERABLE from preserved evidence.
- Session 07 reports that `Engine\\Build\\InstalledBuild.txt` exists, is 6 bytes, and contains `UE_5.9`. The inspected source in `EpicGames.Build/Unreal.cs` classifies the Engine as installed when this marker exists and treats files under the Engine directory as installed.
- Session 07 reports that `DynamicCompilation.cs` skips compilation when `Unreal.IsFileInstalled(OutputAssemblyPath)` is true, and the inspected LiveLinkHub UBT log explicitly records skipping the installed `UE5Rules.dll` and `UE5ProgramRules.dll`. That log belongs to LiveLinkHub, not FootballSim; it does not prove which assembly FootballSim loaded.
- Two installed Rules manifests reportedly exist under `Engine\\Intermediate\\Build\\BuildRules`. `UE5RulesManifest.json` (345,654 bytes; created 2026-12-25 11:12:59) records source paths under `D:\\build\\++UE5\\Sync\\Engine\\Source\\...`, EngineVersion `5.9.0`, and contains no `VisualStudioTools` or `VisualStudioBlueprintDebuggerHelper` string.
- In contrast, the existing generated `UE5Rules.csproj` reportedly includes both `VisualStudioTools.Build.cs` and `VisualStudioBlueprintDebuggerHelper.Build.cs` as Compile items. The Engine plugin descriptor and Build.cs were previously reported present and correctly named in Section 162.
- The two `UE5Rules.dll` files previously reported in Section 162 have different SHA256 values and creation times. This establishes different file contents, but not which DLL is correct, whether either contains the requested type, or which one FootballSim loaded.
- Session 07 reports that direct type inspection remains unavailable because the existing Reflection attempt could not resolve .NET 10 / UnrealBuildTool dependencies. No new runtime or inspection tool was installed.
- Session 07 reports that other Visual Studio solution project failures remain separate from the FootballSim RulesError; no common cause is established.

### Project Control assessment

- Round 2 is ACCEPTED as completed within the approved READ-ONLY scope of Section 162.
- The manifest discrepancy is a materially stronger lead: the installed Rules manifest does not list the VisualStudioTools Build.cs sources, while the plugin is present and the later generated Rules project includes those sources.
- Together with the InstalledBuild marker and UBT's installed-file skip logic, this supports the hypothesis that the installed Rules assembly may not reflect the current Engine plugin Rules sources and that UBT may skip rebuilding that assembly.
- This remains a HYPOTHESIS, not a confirmed root cause. The manifest is a source-file manifest, not a direct inventory of compiled types. The historical FootballSim assembly path is UNRECOVERABLE; the inspected skip log is for LiveLinkHub. The type contents of both DLLs remain unverified.
- Do not state that either DLL is corrupt, that the Engine is damaged, or that the Visual Studio IDE integration extension caused the error. Keep the IDE extension question separate from the Engine plugin/Rules assembly evidence.
- No further read-only investigation is required under Round 2's current scope unless Project Control identifies a narrowly defined, non-invasive evidence source that could materially resolve the remaining uncertainty.

### Project Control decision and authorization boundary

- Gate 1B remains FAILED and CLOSED. The one-time Build authorization in Section 159 remains consumed. Gate 1B is NOT REOPENED.
- Round 2 is CLOSED as a completed read-only investigation. No remediation, Engine modification, Rules DLL/manifest regeneration, Launcher Verify/Repair, tool installation, UBT/UHT invocation, Editor launch, or additional Build is authorized.
- Preserve `InstalledBuild.txt`, both Rules DLLs, both manifests, `BuildRulesProjects`, and the VisualStudioTools plugin exactly as they are.
- Any future remediation proposal must first specify the exact files and operations, technical rationale, expected effects, rollback plan, and a verification plan that does not weaken project standards. It must be presented for separate explicit owner approval before any change or new Build.
- No source changes, commits to product branches, PR changes, merges, branch retargeting, or main-branch changes are authorized by this section.

### Status

Gate 1B: FAILED — CLOSED — NOT REOPENED.
READ-ONLY Round 2: COMPLETED — ACCEPTED.
Root cause: NOT CONFIRMED.
Historical FootballSim Rules assembly: UNRECOVERABLE.
Remediation / new Build: NOT AUTHORIZED.


## Section 164 — Option A feasibility addendum reviewed; one read-only staging-capacity check authorized

Date: 2026-12-27 (UTC+7)

### Session 07 Addendum — USER-REPORTED assessment

- Session 07 completed the Option A feasibility addendum in PLAN ONLY scope. No staging folder was created, no source was downloaded, no BuildGraph/UBT/UHT/Build/Editor was run, and no Engine, Project, Visual Studio, or Git state was changed.
- Option A (a separate official UE 5.9 Installed Build) remains the preferred direction, conditionally feasible. Option B (a separate Source Build) remains fallback. Option C (directly replacing Rules DLLs in the current Installed Engine) is not preferred.
- The current Engine's exact source revision/changelist remains unknown. EngineVersion 5.9.0 and manifest source-root path do not establish the exact revision or an equivalent official source checkout. No substitute revision is proposed.
- Epic documentation supports BuildGraph and Engine/Build/InstalledEngineBuild.xml as the official Installed Build process, but the exact script/filter conditions and VisualStudioTools plugin inclusion behavior have not been verified against the matching source revision.
- UBT Rules Assembly source collection and InstalledEngineFilters package inclusion are separate mechanisms. A plugin appearing in a generated UE5Rules.csproj does not prove that the type is present in the installed Rules DLL; package filters do not by themselves prove Build.cs inclusion.
- Staging path proposed: F:\\UE_5.9_Remediation\\ with separate Source, BuildWorkspace, LocalBuilds, Verification and Backup areas. This is a proposal only; no directory exists by authorization.
- Free space on drive F: has not been measured. Source, intermediate, package, backup and temporary capacity requirements remain unquantified.
- Project migration must be tested on a separate project copy. FootballSim.uproject and the current Engine association must remain unchanged until separately approved.
- A compatible preinstalled assembly metadata inspection tool has not yet been identified. The prior PowerShell Reflection failure remains inconclusive; no new tool is to be installed.
- Session 07 proposed separate authorization gates for source acquisition, Installed Build generation, package verification, project association, and one later FootballSimEditor Build.

### Project Control review

- Addendum is ACCEPTED as a feasibility assessment, not as proof that Option A will resolve the RulesError.
- Option A remains CONDITIONALLY ACCEPTED as the preferred plan; Option B remains fallback; Option C remains excluded from the preferred path.
- Exact source revision, plugin inclusion, staging capacity, independent project association, and compatible type-verification tooling remain unresolved.
- No remediation, source acquisition, staging creation, BuildGraph, UBT/UHT, Engine/Project modification, migration, or Build is authorized.
- Gate 1B remains FAILED — CLOSED. The one-time Build authorization remains consumed.

### Narrow authorization — READ-ONLY drive capacity check

Session 07 is authorized to execute exactly this read-only PowerShell command once:

```powershell
Get-Volume -DriveLetter F | Select-Object DriveLetter,FileSystem,Size,SizeRemaining
```

Limits:
- Read volume metadata only; no file or directory creation.
- Do not download source, create staging, invoke BuildGraph/UBT/UHT/Build, or launch the Editor.
- Do not change Engine, Project, Visual Studio, environment, registry, Git, branches, PRs, or main.
- Return the exact output to Project Control, then stop. Further metadata inspection requires a separate decision if needed.

### Status

Option A: CONDITIONALLY ACCEPTED — PLAN ONLY.
Option B: FALLBACK.
Option C: NOT PREFERRED.
Drive F capacity: NOT YET MEASURED.
Remediation / source acquisition / BuildGraph / migration / FootballSim Build: NOT AUTHORIZED.
Gate 1B: FAILED — CLOSED.


## Section 165 — READ-ONLY drive F capacity measurement received

Date: 2026-12-27 (UTC+7)

### Session 07 report — USER-REPORTED local measurement

- Session 07 reports the one authorized read-only command completed and no further operations were performed.
- Drive F: filesystem NTFS; total capacity 380.6 GiB; free capacity 102.6 GiB; used capacity 278.0 GiB.
- Session 07 reports Engine and Project unchanged; Rules DLLs and manifests preserved; no Build, UBT, or UHT executed.
- The measurement is accepted as the reported capacity snapshot. Project Control has not independently queried the user's local volume.

### Project Control assessment

- 102.6 GiB free is useful planning evidence but does NOT establish that Option A fits.
- Required capacity remains unknown for source checkout, BuildGraph workspace, intermediate/compiler outputs, Installed Build package, plugin/prerequisite components, temporary files, verification artifacts and backup.
- Do not infer a reliable total or a safety margin from current free space alone.
- Do not create a staging directory or perform a trial download/build to estimate capacity.

### Decision

- READ-ONLY capacity measurement: COMPLETED — ACCEPTED AS USER-REPORTED.
- Option A: CONDITIONALLY ACCEPTED — PLAN ONLY; storage feasibility UNCONFIRMED.
- No further local operation is authorized by this section.
- No source acquisition, staging creation, BuildGraph, UBT/UHT, Build, Editor launch, Engine/Project/Registry/Visual Studio change, or Git/PR/main action is authorized.
- Gate 1B remains FAILED — CLOSED. Remediation and any new FootballSim Build remain NOT AUTHORIZED.

### Next decision point

Project Control will not request further local work until a defensible, revision-specific storage estimate and the remaining source-revision/plugin-inclusion feasibility evidence are available. Any new read-only inspection must be separately scoped and approved.


## Section 166 — Visual Studio 2026 component inventory received

Date: 2026-12-28 (UTC+7)

### User-reported local state

- Visual Studio 2026 is installed and currently in use.
- Reported IDE version: 18.13.2; reported build: 59910168.
- In Visual Studio Installer, the user reports these selections are checked:
  - Desktop development with C++ workload.
  - Game development with C++ workload.
  - MSVC v14.50 toolset.
  - Windows 11 SDK 10.0.26100.9457.
  - .NET SDK (exact SDK version not yet identified).
  - .NET 10 Runtime.
  - C++ Clang compiler for Windows.
- These are USER-REPORTED Installer selections. Project Control has not independently inspected the local machine, compiler binaries, installed SDK paths, or build environment.

### Project Control assessment

- The reported selections are a useful preliminary inventory for UE 5.9 development with Visual Studio 2026.
- This inventory does not prove that UBT discovers or uses the selected MSVC/SDK/.NET components, and does not prove that an Unreal target builds.
- The exact .NET SDK version remains unverified; the user only confirmed a generic `.NET SDK` component is checked. Do not equate that with a verified .NET 10 SDK installation.
- The inventory does not resolve the prior `VisualStudioTools – RulesError`. That investigation concerns Unreal Engine Rules Assembly/plugin discovery and remains separate from IDE workload selection.
- No further Installer changes are requested. Do not install/uninstall components, rebuild Rules assemblies, run UBT/UHT, launch the Editor, or run another Build under this record.

### Status

Visual Studio 2026: INSTALLED / IN USE — USER-REPORTED.
Reported version/build: 18.13.2 / 59910168.
Installer component inventory: PRELIMINARILY CONFIRMED BY USER; not independently verified.
UE 5.9 toolchain discovery/build: NOT VERIFIED.
Gate 1B RulesError: UNRESOLVED; Gate 1B remains FAILED — CLOSED.
New Unreal Build / remediation: NOT AUTHORIZED.


## Section 167 — UE 5.9 / Visual Studio 2026 compatibility review

Date: 2026-12-28 (UTC+7)

### Public Epic documentation review

- Epic UE 5.9 Release Notes specify Windows recommended Visual Studio 2026; minimum Visual Studio 2022 v17.14 or newer; recommended MSVC 14.50; default Windows SDK 10.0.26100.0; and .NET 10.0 for Visual Studio 2026.
- Epic Setting Up Visual Studio compatibility table specifies UE 5.9 with Visual Studio 2026 18.0 or later. It specifically directs Visual Studio 2026 18.10+ users to add the v14.50 LTSC toolset component `Microsoft.VisualStudio.Component.VC.14.50.18.0.x86.x64`.
- The same Epic setup page lists MSVC 14.44.35211 or later as minimum, 14.50.35723 or later as recommended, and Windows SDK 10.0.22621.0 as minimum / 10.0.26100 or newer as recommended. It lists LLVM Clang 18.1.8 minimum and 20.1.8 preferred.
- Sources reviewed: Epic UE 5.9 Release Notes; Epic Setting Up Visual Studio Development Environment for C++ Projects in Unreal Engine (UE 5.9 documentation).

### Comparison with USER-REPORTED local state

- Visual Studio 2026 version 18.13.2 / build 59910168 is above Epic's stated 18.0 minimum and 18.10 threshold.
- User reports MSVC v14.50 selected, Windows SDK 10.0.26100.9457 selected, .NET SDK selected, .NET 10 Runtime selected, C++ Clang selected, and both Desktop development with C++ and Game development with C++ workloads selected.
- On reported component selections, the VS/SDK/MSVC setup is directionally aligned with UE 5.9 recommendations. The exact installed .NET SDK version and Clang version remain unverified. The selected Clang component alone does not establish the installed LLVM version.
- This comparison uses user-reported Installer selections; Project Control has not independently inspected the local machine or compiler binaries.

### Project Control assessment

- Keep Visual Studio 2026. Do not downgrade, uninstall, reinstall, or add Visual Studio 2022 for this general Windows development path.
- No further Visual Studio Installer changes are presently justified by the evidence.
- A read-only verification of installed .NET SDK and Clang versions may be considered as a separate narrowly scoped local task. It must not invoke UBT, UHT, BuildGraph, Build, Editor, or change installed components.
- Correct IDE/toolchain versions do not establish that UBT discovers them, and do not address the prior `VisualStudioTools – RulesError` by themselves.
- The RulesError remains a separate Engine Rules Assembly/plugin-discovery investigation. Gate 1B remains FAILED — CLOSED; its one-time Build authorization remains consumed.
- Section 165's stop condition remains in force: no further local operation is authorized merely by this compatibility review. Any new read-only local check requires a separately scoped authorization.

### Status

Visual Studio 2026 compatibility with UE 5.9: DOCUMENTED AS SUPPORTED.
User-reported VS/MSVC/SDK selections: PRELIMINARILY ALIGNED.
Exact .NET SDK / Clang versions: NOT VERIFIED.
UBT toolchain discovery: NOT VERIFIED.
VisualStudioTools RulesError: UNRESOLVED.
New Unreal Build / remediation: NOT AUTHORIZED.


## Section 168 — Narrow READ-ONLY .NET SDK and LLVM Clang version check authorized

Date: 2026-12-28 (UTC+7)

### Owner approval

- Project owner explicitly approved Session 07 to perform one narrowly scoped READ-ONLY local check of exactly two installed tool versions:
  1. Actual installed .NET SDK version(s).
  2. Actual installed LLVM Clang version.
- This authorization is limited to version discovery using existing local command-line metadata/version reporting. No installation, removal, modification, configuration change, or repair is authorized.

### Required execution boundaries

- Read-only queries only; capture exact command(s) and complete relevant output.
- Do not invoke UnrealBuildTool (UBT), UnrealHeaderTool (UHT), BuildGraph, Build, Rebuild, Clean, or launch Unreal Editor.
- Do not compile, generate project files, restore packages, download files, or install tools.
- Do not change Visual Studio Installer selections, environment variables, PATH, registry, Engine, Project, generated/intermediate files, Git branches, commits, PRs, or main.
- Do not inspect unrelated components or expand scope. If the installed version cannot be identified with already available commands, report NOT VERIFIED and stop; do not install a tool or try a workaround.
- After the two version checks, return exact output and stop. Further local work requires separate approval.

### Project Control assessment

- The purpose is to replace the user's preliminary Installer component selections with exact version evidence for .NET SDK and LLVM Clang.
- This check does not test UBT discovery, compile any Unreal target, resolve the VisualStudioTools RulesError, or reopen Gate 1B.
- Gate 1B remains FAILED — CLOSED. The previous one-time Build authorization remains consumed. No new Unreal Build or remediation is authorized.

### Status

Owner approval: GRANTED — narrow READ-ONLY version checks only.
.NET SDK version: PENDING Session 07 report.
LLVM Clang version: PENDING Session 07 report.
All other local operations: NOT AUTHORIZED.
Gate 1B: FAILED — CLOSED.
New Unreal Build / remediation: NOT AUTHORIZED.


## Section 169 — READ-ONLY .NET SDK and LLVM Clang checks completed

Date: 2026-12-28 (UTC+7)

### Session 07 report — USER-REPORTED local findings

- Session 07 reports that both checks authorized by Section 168 were completed, with no configuration or software changes, and Session 07 stopped afterward as required.
- .NET SDK:
  - One SDK version was listed: `11.0.101`.
  - Reported installation directory: `C:\\Program Files\\dotnet\\sdk`.
  - No .NET 10 SDK was reported in the SDK listing.
- LLVM Clang:
  - `Get-Command clang` did not find a command.
  - `C:\\Program Files\\LLVM\\bin\\clang.exe` was not found.
  - `C:\\Program Files (x86)\\LLVM\\bin\\clang.exe` was not found.
  - The searched common Visual Studio 2026 LLVM locations did not contain `clang.exe`.
  - The search scope was limited; complete absence of LLVM Clang on the machine is NOT established.
- These are USER-REPORTED local results. Project Control has not independently queried the machine.

### Project Control assessment

- Epic UE 5.9 documentation identifies .NET 10.0 for the Visual Studio 2026 toolchain. The reported SDK 11.0.101 is not the documented .NET 10 SDK version, so the local SDK inventory is NOT CONFIRMED as aligned with the UE 5.9 reference setup.
- This version mismatch alone does not establish that SDK 11 is incompatible with every UE 5.9 operation, nor does it establish the cause of the historical `VisualStudioTools – RulesError`. No causal link is proven.
- Epic's UE 5.9 Visual Studio setup documentation identifies LLVM Clang 18.1.8 as the minimum and 20.1.8 as preferred. Because no executable was found in the searched locations, the installed Clang version remains NOT VERIFIED. Do not state that Clang is certainly absent from the entire machine.
- The earlier Installer checkbox for the C++ Clang component (Section 166) is not proof that a usable `clang.exe` is installed or discoverable.
- No installation, removal, configuration change, PATH edit, or further local search is authorized by this report.

### Decision and status

- Section 168's two READ-ONLY checks: COMPLETED — ACCEPTED AS USER-REPORTED.
- .NET SDK 11.0.101: REPORTED; not the .NET 10 version specified in the UE 5.9 reference documentation; compatibility/cause NOT DETERMINED.
- LLVM Clang: NOT FOUND in searched locations; global absence NOT ESTABLISHED; version NOT VERIFIED.
- Session 07: STOPPED after the two authorized checks, as required.
- No further local checks, installs, removals, configuration changes, UBT/UHT/BuildGraph/Build/Editor operations, or remediation are authorized.
- Gate 1B remains FAILED — CLOSED. Its one-time Build authorization remains consumed. The `VisualStudioTools – RulesError` root cause remains UNCONFIRMED.
- Any next local action requires a new, narrowly scoped Project Control proposal and explicit owner approval.


## Section 170 — Project Control review: Option A technical feasibility and next gates

Date: 2026-12-28 (UTC+7)

### Owner authorization and scope

- The project owner approved Project Control to proceed with the next-step evaluation.
- This review was limited to public Epic documentation and existing project handoff evidence. No Session 07 local operation was requested or performed by Project Control.
- No source was acquired, no staging directory was created, and no Engine, Project, Visual Studio, registry, environment, or Git product branch was changed.

### Epic documentation findings

- Epic's UE 5.9 Installed Build Reference Guide describes an Installed Build as a packaged, precompiled Engine distribution and identifies BuildGraph with `Engine/Build/InstalledEngineBuild.xml` as the official creation process. A Source Build is the input to that process.
- Epic's UE 5.9 BuildGraph documentation confirms that BuildGraph executes graph nodes and integrates with UnrealBuildTool, AutomationTool and the Editor. Therefore, generating an Installed Build is a substantial Engine build workflow, not a read-only repair or a narrow Rules DLL refresh.
- Epic's Installed Build Reference Guide states that module `RuntimeDependencies` contribute files to the package and that `InstalledEngineFilters.xml` controls additional included/excluded package files. This is package-content control; it is not evidence that a plugin's `Build.cs` type was compiled into `UE5Rules.dll`.
- Epic's Installed Build documentation explains that a non-Launcher Installed Build can be registered through a shared identifier in the Windows registry, and that a foreign project's `EngineAssociation` identifies its Engine. Opening an unassociated project may prompt for an Engine and update the `.uproject`. Therefore, project association is a separate state-changing gate and must be tested on a copy, not the live FootballSim project.
- Public sources reviewed:
  - Epic, Installed Build Reference Guide (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/installed-build-reference-guide-for-unreal-engine?application_version=5.9
  - Epic, How to Use BuildGraph (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/how-to-use-buildgraph-for-unreal-engine?lang=en-US
  - Epic, BuildGraph (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/buildgraph-for-unreal-engine?lang=en-US
  - Epic, Create an Installed Build (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/create-an-installed-build-of-unreal-engine?application_version=5.9
  - Epic, Building Unreal Engine from Source (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/building-unreal-engine-from-source?application_version=5.9

### Cross-check against current evidence

- The current local Engine's exact source revision/changelist remains unknown. The reported EngineVersion 5.9.0 and manifest source-root path do not identify an exact source commit or Perforce changelist.
- The existing local `UE5Rules.csproj` reportedly lists the VisualStudioTools Build.cs files, while the installed Rules manifest reportedly does not. This discrepancy is a lead, not proof of the final DLL's compiled type contents.
- The historical FootballSim invocation's exact Rules DLL remains UNRECOVERABLE. The previously inspected UBT skip log belongs to LiveLinkHub, not FootballSim.
- Neither the official Installed Build documentation nor the available local evidence establishes that the relevant VisualStudioTools plugin is included in the Rules Assembly for the matching UE 5.9 source revision. That must be verified from the exact source revision and then from the generated assembly before Option A can be considered technically validated.
- The existing drive F measurement (102.6 GiB free) is USER-REPORTED and insufficient to establish storage feasibility. No revision-specific estimate exists for source checkout, BuildGraph intermediates, Engine package, temporary outputs and safety margin.
- The reported .NET SDK 11.0.101 is not the .NET 10.0 version identified by Epic's UE 5.9 Visual Studio 2026 guidance. This mismatch is not proven to cause the RulesError and does not, by itself, justify changing installed components.
- LLVM Clang remains NOT VERIFIED because the limited search did not find the executable; global absence is not established. No Clang installation is authorized or presently justified by this RulesError investigation.

### Project Control decision

- Option A remains the preferred direction only as a CONDITIONAL PLAN. It is NOT YET APPROVED FOR EXECUTION and is not proven to resolve the RulesError.
- Option B (separate Source Build) remains fallback if a clean, exact UE 5.9 source revision and reproducible Rules Assembly path cannot be established for Option A.
- Option C (directly replacing Rules DLLs/manifests in the current Installed Engine) remains NOT PREFERRED and is excluded from the current path.
- The next decision gate is documentary/source feasibility only: establish a reproducible UE 5.9 source revision and verify, from that exact revision, the plugin's eligibility for the Rules Assembly. Separately establish a defensible storage estimate. No local action is required for this gate unless a later proposal specifies and receives approval for a narrowly scoped inspection.
- If those prerequisites cannot be proven without touching the current Engine, stop and reassess Option B rather than improvising against the current Installed Engine.

### Authorization boundaries and status

- This review does NOT authorize source acquisition/download, directory creation, BuildGraph, UBT, UHT, Engine compilation, Rules Assembly generation, package generation, registry edits, project association changes, Editor launch, or any FootballSim Build.
- Any future source acquisition, Installed Build generation, package/type verification, project-copy association test, and FootballSimEditor Build must each have a separate explicit authorization with scope, impact, rollback and stop conditions.
- The live FootballSim project and current `F:\\UE_5.9` Engine must remain unchanged.
- Gate 1B remains FAILED — CLOSED. Its one-time Build authorization remains consumed. The historical `VisualStudioTools – RulesError` root cause remains UNCONFIRMED.

### Status

Option A: CONDITIONALLY ACCEPTED — PLAN ONLY; technical feasibility not yet proven.
Option B: FALLBACK.
Option C: NOT PREFERRED.
Source revision: UNRESOLVED.
Rules Assembly plugin inclusion: UNVERIFIED.
Storage feasibility: UNVERIFIED.
Project association/migration: NOT TESTED; no live project change.
Remediation / source acquisition / BuildGraph / Engine build / FootballSim Build: NOT AUTHORIZED.
Gate 1B: FAILED — CLOSED.


## Section 171 — UE 5.9 plugin Rules source documentation cross-check

Date: 2026-12-28 (UTC+7)

### Additional Epic documentation review

- Epic's UE 5.9 Plugins documentation states that plugins containing Source folders and `.Build.cs` files are added to generated project files, and that plugin code is automatically compiled by UBT when compiling the game project.
- Epic's UE 5.9 Module Properties documentation states that each `.Build.cs` declares a class deriving from `ModuleRules`; UBT compiles these files and constructs the rules objects to determine the compile environment.
- These statements explain the normal plugin/module rules mechanism. They do NOT establish that the current installed Engine's precompiled `UE5Rules.dll` contains the `VisualStudioTools` type, nor that the matching Installed Build pipeline includes this particular plugin Rules source in its Engine Rules Assembly. That remains a required verification gate.
- Public sources:
  - Epic, Plugins in Unreal Engine (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/plugins-in-unreal-engine?application_version=5.9
  - Epic, Module Properties (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/module-properties-in-unreal-engine?application_version=5.9

### Feasibility conclusion

- Public documentation confirms the official Installed Build workflow and general plugin Rules compilation behavior, but does not identify the exact source changelist/commit corresponding to the user's existing Installed Engine.
- The current evidence does not permit a defensible exact-revision storage estimate or a guarantee that `VisualStudioTools` will enter the generated Engine Rules Assembly.
- Therefore Option A cannot advance from PLAN ONLY to execution approval yet. Do not acquire a generic `5.9` source snapshot and assume it matches the existing Engine or will resolve the error.
- The safe next gate is to establish the intended source provenance/revision and a version-specific storage estimate before any source download or staging operation. If the exact revision cannot be established, Project Control must explicitly decide whether a clean official UE 5.9 release source tree is acceptable as a separate Engine baseline; it must not be described as an exact reproduction of the current Launcher/Installed Engine.
- No local operation is authorized by this documentation review.

### Status

General plugin Rules mechanism: DOCUMENTED.
VisualStudioTools type in a generated Installed Engine Rules Assembly: UNVERIFIED.
Exact matching UE 5.9 source revision: UNRESOLVED.
Version-specific storage estimate: UNAVAILABLE.
Option A: CONDITIONAL PLAN ONLY — NOT APPROVED FOR EXECUTION.
Gate 1B: FAILED — CLOSED.


## Section 172 — UE 5.9 source provenance identification research

Date: 2026-12-28 (UTC+7)

### Epic documentation findings

- Epic's UE 5.9 versioning documentation states that `Engine/Build/Build.version` is the authoritative file for the build's version metadata.
- Relevant fields include `MajorVersion`, `MinorVersion`, `PatchVersion`, `Changelist`, `CompatibleChangelist`, `IsLicenseeVersion`, `IsPromotedBuild`, `BranchName`, and `BuildId`.
- Epic documents `Changelist` as the build's source changelist; `BranchName` identifies the source branch; `BuildId` tags Engine/modules for binary compatibility. `BranchName` alone is descriptive and does not establish binary compatibility.
- Epic states that UE 5.9 and later source is available from the public Unreal Engine GitHub repository. Its source-code documentation distinguishes the official `release` branch (current official release) from `ue5-main` (active development, potentially ahead/unstable). A moving branch is not an immutable source revision.
- Epic's release announcement confirms UE 5.9 became available on Launcher and GitHub on 2026-12-10.
- Public sources:
  - Epic, Versioning of Assets and Packages (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/versioning-of-assets-and-packages-in-unreal-engine?application_version=5.9
  - Epic, FBuildVersion API (UE 5.9): https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Core/FBuildVersion
  - Epic, Source Code Access on GitHub: https://www.unrealengine.com/ue-on-github
  - Epic, Downloading Source Code (UE 5.9): https://dev.epicgames.com/documentation/unreal-engine/downloading-source-code-in-unreal-engine
  - Epic, UE 5.9 Released (2026-12-10): https://forums.unrealengine.com/t/unreal-engine-5-9-released/2880274

### Project Control assessment

- The existing Engine's reported `EngineVersion 5.9.0` and InstalledBuild marker `UE_5.9` are insufficient to identify its exact source revision.
- A read-only inspection of the existing `F:\\UE_5.9\\Engine\\Build\\Build.version` could provide the next evidence: changelist, compatible changelist, branch, build ID and promotion/licensee flags. It must not run UBT/UHT or alter any file.
- Even with those fields, an exact Git commit match is not automatic: Epic's Perforce changelist and public Git commit are different identifiers unless a reliable mapping is established. The values can still identify the intended branch/build lineage and help determine whether the official UE 5.9 release branch is an acceptable separate baseline.
- No source should be downloaded and no staging directory should be created until the owner reviews that metadata and separately approves source acquisition.
- This research does not establish a version-specific disk estimate or prove VisualStudioTools Rules Assembly inclusion.

### Authorization and status

- This section records public documentation research only; it does not authorize local inspection or any other local operation.
- Next proposed gate: one narrowly scoped READ-ONLY query of the existing Engine `Build.version` file only, with exact output returned to Project Control. No other files, directories, registry, environment, Git, UBT/UHT, BuildGraph, Build, Editor, or configuration changes.
- If approved and the metadata is insufficient to identify a reliable source lineage, stop and ask the owner to decide whether a clean official UE 5.9 release source tree is acceptable as a separate Engine baseline.
- Option A remains CONDITIONAL PLAN ONLY. Option B remains fallback. Option C remains NOT PREFERRED.
- Gate 1B remains FAILED — CLOSED; no new Unreal Build or remediation is authorized.


## Section 173 — Existing UE 5.9 Build.version evidence and source-lineage assessment

Date: 2026-12-28 (UTC+7)

### Session 07 READ-ONLY result — USER-REPORTED

The owner supplied the result of the exact one-file READ-ONLY inspection authorized after Section 172. Session 07 reports it completed and stopped without further local work.

File: `F:\\UE_5.9\\Engine\\Build\\Build.version`

| Field | Reported value |
|---|---|
| MajorVersion | 5 |
| MinorVersion | 9 |
| PatchVersion | 0 |
| Changelist | 61469031 |
| CompatibleChangelist | 0 |
| IsLicenseeVersion | 0 |
| IsPromotedBuild | 1 |
| BranchName | `++UE5+Release-5.9` |
| BuildId | Not included in the supplied report; UNKNOWN |

These are USER-REPORTED local findings, not independently queried by Project Control. Do not infer the missing BuildId.

### Epic documentation cross-check

- Epic UE 5.9 versioning documentation confirms that Engine version metadata is read from `Engine/Build/Build.version`.
- It states that `Changelist` may be manually defined or set by build systems; `BranchName` is descriptive and does not itself affect compatibility; `CompatibleChangelist=0` is common for local builds, while public binary builds often use a nonzero compatibility floor; and `IsLicenseeVersion` / `IsPromotedBuild` have distinct meanings.
- Epic's UE 5.9 GitHub source repository is public. Its `release` branch represents the current official release, whereas `ue5-main` is active development and may be ahead or unstable.
- Epic's Issues site explains that internal Perforce CLs are sometimes mapped to GitHub SHAs, but that mapping is not always possible. Therefore, Perforce CL 61469031 must not be presented as a Git commit or assumed to map to a particular public Git SHA.
- Public evidence:
  - https://dev.epicgames.com/documentation/unreal-engine/versioning-of-assets-and-packages-in-unreal-engine?application_version=5.9
  - https://dev.epicgames.com/documentation/unreal-engine/downloading-source-code-in-unreal-engine?lang=en-US
  - https://issues.unrealengine.com/about
  - https://github.com/UnrealEngine/UnrealEngine

### Project Control assessment

- The reported values establish a substantially more specific source lineage: UE 5.9.0, Epic release branch `++UE5+Release-5.9`, Perforce changelist 61469031, promoted build, non-licensee build.
- They do NOT establish an exact Git commit corresponding to CL 61469031. Public GitHub's moving `release` branch is not an immutable exact-match snapshot. The repository's UE 5.9 source history must be examined for a reliable CL-to-commit mapping before claiming exact reproduction.
- `CompatibleChangelist=0` does not contradict the reported promoted status by itself; Epic documentation treats these as separate fields. Do not alter either value.
- The missing BuildId is a remaining metadata gap. It matters to module binary compatibility, but it does not by itself identify the source commit.
- A publicly surfaced Epic forum report independently displays Engine Version `5.9.0-61469031+++UE5+Release-5.9`, consistent with the supplied version tuple. This is corroborative context, not an official source-revision mapping and not proof that it is the same local installation.
- This result makes a clean official UE 5.9 `release` source tree a plausible separate baseline for Option A, but not an exact reconstruction of the installed build unless the changelist mapping and plugin Rules inclusion are proven.
- No source download, staging directory creation, storage estimate, BuildGraph, UBT/UHT, Engine build, project association, or FootballSim Build is authorized by this result.

### Decision and next gate

- Option A remains the preferred conditional direction, but execution is NOT APPROVED.
- Option B remains fallback; Option C remains not preferred.
- Next documentary gate: inspect the public UE 5.9 release branch history and metadata for an explicit mapping to CL 61469031, and inspect the matching revision's Installed Build scripts / Rules source collection to determine whether VisualStudioTools Build.cs is included in the Engine Rules Assembly. If no reliable mapping exists, label the proposed source tree as a separate official UE 5.9 release baseline, not an exact replica.
- Before any source acquisition, prepare a defensible storage estimate and obtain separate owner approval. The existing 102.6 GiB free-space report remains USER-REPORTED and insufficient by itself.
- Session 07's latest authorization is complete and consumed. No further local checks are authorized by this section.

### Status

Build.version read: COMPLETED — USER-REPORTED.
UE lineage: UE 5.9.0 / Epic Release-5.9 / CL 61469031.
Exact public Git commit mapping: UNVERIFIED.
BuildId: NOT PROVIDED / UNKNOWN.
VisualStudioTools Rules Assembly inclusion: UNVERIFIED.
Option A: CONDITIONAL PLAN ONLY — NOT APPROVED FOR EXECUTION.
Gate 1B: FAILED — CLOSED.


## Section 174 — UE 5.9 CL 61469031 public commit mapping and Rules Assembly source mechanism

Date: 2026-12-28 (UTC+7)

### Exact public Git commit evidence

- GitHub commit search in the official public repository `UnrealEngine/UnrealEngine` returned:
  - Commit: `7b39cf63171ea29a66955ed5fb61c9861cf92a9f`
  - Commit message explicitly contains: `[CL 61469031 by Ryan Hummer in 5.9 branch]`
  - Commit date: 2026-12-08 19:16:34 -0500.
  - Commit URL: https://github.com/UnrealEngine/UnrealEngine/commit/7b39cf63171ea29a66955ed5fb61c9861cf92a9f
- This is direct public evidence linking the reported local CL 61469031 to a Git commit in the official UE repository. It resolves the previous uncertainty about whether any public mapping could be found.
- Important metadata nuance: the pinned commit's public `Engine/Build/Build.version` reports UE 5.9.0 but `Changelist: 0`, `BranchName: UE5`, and `IsPromotedBuild: 0`. This differs from the user's reported installed Build.version tuple. The commit message is the explicit CL mapping evidence; do not use the normalized public Build.version file to claim that every metadata field matches the installed binary distribution.
- Exact source commit candidate for the CL: ESTABLISHED by explicit commit message. Full binary/package identity with the installed Launcher Engine: NOT ESTABLISHED.

### Rules Compiler mechanism at the pinned commit

- Retrieved `Engine/Source/Programs/UnrealBuildTool/Configuration/Rules/RulesCompiler.cs` from the exact commit above.
- `CreateEngineRulesAssembly()` calls `Plugins.ReadEnginePlugins(Unreal.EngineDirectory)` to enumerate Engine plugins, separates Marketplace plugins, then passes the regular Engine plugin list into `CreateEngineRulesAssemblyInternal()`.
- `CreateEngineRulesAssemblyInternal()` calls `FindModuleRulesForPlugins()`, which searches each enumerated Engine plugin's `Source` directory for module Rules files and adds those files to the Engine Rules Assembly's module-file map.
- The Engine Rules Assembly output path is explicitly:
  `Engine/Intermediate/Build/BuildRules/UE5Rules.dll`.
- The same code sets the assembly read-only when `Unreal.IsEngineInstalled() || bUsePrecompiled` is true. Prior local evidence reports `InstalledBuild.txt` exists and UBT's installed-file check skips rebuilding the existing Rules DLL.
- This establishes the normal source mechanism: a plugin discovered as an Engine plugin, with a Source directory containing its `.Build.cs`, is included as an input to the Engine Rules Assembly. The Installed Build file filters are package filters; they do not define this Rules source-discovery mechanism.

### Cross-check with the local Session 07 evidence

- Session 07 previously reported that the current local Engine contains `F:\\UE_5.9\\Engine\\Plugins\\VisualStudioTools\\VisualStudioTools.uplugin` and `Source\\VisualStudioTools\\VisualStudioTools.Build.cs`, and that the generated `UE5Rules.csproj` lists the Build.cs file as a Compile item.
- Session 07 also reported that the installed `UE5RulesManifest.json` does not list either VisualStudioTools Rules source file.
- A read of the pinned public commit's Git tree and path checks did not find an `Engine/Plugins/VisualStudioTools` directory at that commit. This is consistent with the plugin being added to the local Engine distribution separately from the public source snapshot, but does not establish who/what installed it or the exact installation time.
- Combined with the installed marker and the reported skip of the installed `UE5Rules.dll`, the leading explanation is now materially stronger: the precompiled installed Rules Assembly may have been produced before or without this separately present plugin's Rules source, while the current generated Rules project sees the added plugin. A project build then asks the parent Engine Rules Assembly for `VisualStudioTools`, but the loaded installed DLL may not contain that type.
- This remains a STRONG HYPOTHESIS, not a proven reconstruction of the historical FootballSim process: the exact DLL loaded by the failed FootballSim invocation remains unrecoverable, and no compatible metadata inspection of the DLL's contained types has yet succeeded.

### Consequences for Option A

- The exact source commit associated with CL 61469031 is now identified, so the earlier source-lineage gate is substantially resolved.
- A clean source checkout at `7b39cf63171ea29a66955ed5fb61c9861cf92a9f` would be a defensible source baseline for that CL. However, because the VisualStudioTools plugin path is absent from that public commit, building an Installed Engine from this source alone is NOT sufficient to guarantee the plugin's Rules type will be present.
- Before Option A can be approved for execution, the plugin's provenance/source must be established and a controlled way to include its Rules source in the Engine Rules Assembly must be demonstrated from the exact pinned source. Do not assume copying the plugin into a clean source tree is enough without confirming plugin discovery, build/package integration and resulting assembly type.
- The pinned `InstalledEngineBuild.xml` includes `InstalledEngineFilters.xml` for package file selection. That filter is not a substitute for proving Rules Assembly source inclusion.
- No source download, directory creation, BuildGraph, UBT/UHT, compilation, Engine/project modification, registry change, project association, or FootballSim Build is authorized by this research.

### Status

CL 61469031 → public Git commit: ESTABLISHED — `7b39cf63171ea29a66955ed5fb61c9861cf92a9f` (explicit commit-message mapping).
Installed binary/package identity with this source commit: NOT ESTABLISHED.
VisualStudioTools in the pinned public source tree: NOT FOUND at the checked path/tree.
Rules Compiler normal Engine-plugin source discovery: VERIFIED FROM PINNED SOURCE.
Installed UE5Rules.dll contains VisualStudioTools type: UNVERIFIED.
Historical FootballSim-loaded DLL: UNRECOVERABLE.
Root-cause explanation: STRONG HYPOTHESIS, NOT PROVEN.
Option A: CONDITIONAL PLAN ONLY — NOT APPROVED FOR EXECUTION.
Gate 1B: FAILED — CLOSED.


## Section 175 — Microsoft VisualStudioTools 2.8 provenance and Engine Rules integration

Date: 2026-12-28 (UTC+7)

### Official plugin source and version match

- Identified the upstream project as `microsoft/vc-ue-extensions`, described by Microsoft as the Unreal Engine plugin for Visual Studio.
- At upstream commit `f4d0df48bc327827b3827ffbe798c11bc0a97fd8`, commit message is `Update VersionName from '2.7' to '2.8' (#66)`, dated 2026-03-24.
- The exact upstream `VisualStudioTools.uplugin` at that commit has `VersionName: 2.8`, `FriendlyName: Visual Studio Integration Tools`, `MarketplaceURL: com.epicgames.launcher://ue/marketplace/product/362651520df94e4fa65492dbcba44ae2`, and declares the `VisualStudioTools` and `VisualStudioBlueprintDebuggerHelper` Editor modules.
- The current local Session 07 report independently states the Engine plugin descriptor also has VersionName 2.8 and the same Marketplace product identity. This strongly identifies the local plugin as the Microsoft Visual Studio Integration Tools Marketplace distribution. Exact local package/source-file identity is not established because local file hashes were not compared to upstream package contents.
- Upstream Build.cs at this commit declares `public class VisualStudioTools : ModuleRules`; source blob SHA `541557757d45bb4fe136e972ba01e66f22189699`.
- Upstream README explicitly says the plugin can be installed in Engine or Project scope. The Marketplace Readme describes installing it through Epic Games Launcher using “Install to Engine”; source-build users may install manually.
- Microsoft Learn distinguishes the Visual Studio IDE component from the Unreal Engine plugin. The IDE component is installed in Visual Studio; the Unreal Engine plugin is a separate artifact installed to the Engine or Project. Therefore absence of an extension in VS Manage Extensions does not imply the Engine plugin is absent or invalid.

### Upstream packaging/build mechanism

- Upstream `build.proj` at commit `f4d0df48bc327827b3827ffbe798c11bc0a97fd8` invokes:
  `RunUAT.bat BuildPlugin -Plugin=<VisualStudioTools.uplugin> -TargetPlatforms=Win64 -Package=<OutputPath> -Unversioned`.
- Upstream `Scripts/Package-Plugin.ps1` runs MSBuild with the Engine path, adds `EnabledByDefault=true` to the packaged descriptor, and creates a Marketplace ZIP named by plugin version and Engine version.
- These are packaging/build instructions, not proof of the exact installation operation performed on this local machine.
- Upstream Marketplace Readme states the plugin is distributed through Epic Games Launcher and can be installed to an Engine version. This matches the local descriptor's Marketplace product identity and Installed=true state reported by Session 07.

### Combined root-cause analysis

- Epic UBT source at the pinned UE 5.9 CL commit discovers Engine plugins, finds their `Source/*.Build.cs` module rules, and normally compiles those into `Engine/Intermediate/Build/BuildRules/UE5Rules.dll`.
- Local Session 07 evidence: Engine is marked Installed; UBT's installed-file check skipped the existing `BuildRules/UE5Rules.dll`; local VisualStudioTools plugin is present and the generated `UE5Rules.csproj` lists its Build.cs as a Compile input; installed `UE5RulesManifest.json` reportedly does not list the plugin's Rules source.
- This gives a coherent mechanism: the Marketplace plugin was installed into an already Installed Engine after its precompiled Engine Rules Assembly was created. The generated project metadata can see the new plugin source, but normal UBT build resolution treats the existing Engine Rules DLL as installed/read-only and reuses it rather than compiling the new Rules type into it. UBT then cannot resolve `VisualStudioTools` from the loaded `UE5Rules` assembly and emits the observed RulesError.
- This is now the LEADING ROOT-CAUSE HYPOTHESIS with direct supporting evidence for each mechanism. It is not fully proven: the exact historical FootballSim-loaded DLL remains unrecoverable and no successful compatible type inspection of that DLL has been completed. Do not describe it as confirmed root cause.

### Remediation implications

- Do NOT rebuild the existing `UE5Rules.dll` in place as an ad hoc fix.
- Do NOT assume creating a clean Installed Build from Epic source alone will include VisualStudioTools, because the plugin is a separately distributed Microsoft Marketplace artifact and is absent from the pinned Epic source tree.
- A valid Option A package must explicitly integrate the matching Microsoft VisualStudioTools plugin source into the Engine Rules Assembly generation before the final Engine is marked/treated as Installed, and must verify the type exists in the final `UE5Rules.dll`, alongside plugin binaries and descriptor.
- The exact compatible Microsoft plugin source/package for UE 5.9 must be pinned. The upstream 2.8 commit is identified, but the Marketplace binary package may contain generated binaries/metadata not identical to a raw repository checkout.
- Need establish whether the pinned upstream 2.8 source is compatible with UE 5.9 CL 61469031 and whether its plugin Build.cs can be included in the Installed Build's Engine Rules Assembly in a reproducible pipeline. No source download, package install, BuildGraph, UBT/UHT, compile, Engine/project change, registry change or FootballSim Build is authorized.
- Keep VS IDE component status separate. User previously reported VS 2026 and relevant workloads/components selected; those facts do not establish the Engine plugin's Rules type in the precompiled Engine Rules DLL.

### Status

Microsoft plugin provenance: STRONGLY IDENTIFIED — `microsoft/vc-ue-extensions`, upstream 2.8 commit `f4d0df48bc327827b3827ffbe798c11bc0a97fd8`.
Local package exact content identity: NOT VERIFIED.
Plugin's separate Marketplace distribution / Engine install path: VERIFIED FROM MICROSOFT DOCUMENTATION.
Installed Engine Rules DLL contains `VisualStudioTools`: UNVERIFIED.
Leading root-cause hypothesis: Marketplace plugin installed after precompiled Installed Engine Rules Assembly; STRONG, NOT PROVEN.
Option A: CONDITIONAL PLAN ONLY — NOT APPROVED FOR EXECUTION.
Gate 1B: FAILED — CLOSED.


## Section 176 — Microsoft BuildPlugin package versus Engine Rules Assembly; remediation design correction

Date: 2026-12-28 (UTC+7)

### Pinned Microsoft 2.8 source findings

- Reviewed Microsoft `microsoft/vc-ue-extensions` at upstream commit `f4d0df48bc327827b3827ffbe798c11bc0a97fd8`.
- `build.proj` invokes:
  `RunUAT.bat BuildPlugin -Plugin=<VisualStudioTools.uplugin> -TargetPlatforms=Win64 -Package=<OutputPath> -Unversioned`.
- `Scripts/Package-Plugin.ps1` invokes MSBuild with that BuildPlugin target, then sets `EnabledByDefault=true`, copies Config, and zips package contents while excluding Binaries and Intermediate from the zip's top-level selection.
- This is a plugin-package build pipeline. It does not invoke the Engine's `InstalledEngineBuild.xml`, and does not itself establish that the destination Engine's precompiled `UE5Rules.dll` has been regenerated to include the `VisualStudioTools` ModuleRules type.
- Pinned Microsoft README states a plugin may be installed in Engine or Project scope; for Engine scope it places the built plugin under `Engine/Plugins` and then instructs the user to rebuild the game project. Marketplace Readme separately documents Epic Games Launcher “Install to Engine” or manual source-distribution installation.
- The plugin source has `Source/VisualStudioTools/VisualStudioTools.Build.cs` and a second module Rules file for `VisualStudioBlueprintDebuggerHelper`. The descriptor declares both Editor modules. The plugin is separately distributed, not part of the pinned Epic UE 5.9 source snapshot.
- These sources establish Microsoft's supported packaging and installation paths, but do not document a mechanism that refreshes an already-installed Engine's precompiled Engine Rules Assembly.

### Consequence for the current failure

- The current leading hypothesis remains consistent with the evidence: VisualStudioTools was installed as a separately distributed Engine plugin after the Installed Engine's Engine Rules Assembly was produced; UBT sees the Engine as Installed and skips rebuilding the installed `UE5Rules.dll`; the Rules type is consequently unavailable to the assembly that UBT uses.
- A separate public Epic Developer Community report for Fab plugin 0.0.22 describes the same failure pattern on Launcher/Installed Engines: newly added plugin module Rules file absent from `UE5RulesManifest.json`, UBT skips installed `UE5Rules.dll`, and emits the same “Expecting to find a type ... in UE5Rules” RulesError. This is corroborating precedent, not proof about this local installation.
- Important correction: “Install the plugin at Engine scope and rebuild the game project” is Microsoft's general supported workflow, but it is not sufficient evidence that this particular Installed Engine can absorb a newly added ModuleRules type into its precompiled `UE5Rules.dll`. Do not repeat the old one-build test or treat a simple plugin reinstall as a fix.
- A clean Epic Installed Build created without Microsoft plugin source would still omit this separately distributed plugin's Rules source. Option A must be revised to include the pinned compatible Microsoft plugin source in the Engine source tree before the Engine Rules Assembly is generated, and must verify the final package contains (a) the plugin descriptor/source/binaries as required and (b) the `VisualStudioTools` type in the final `UE5Rules.dll` / matching manifest.
- The final Engine package must be checked for licensing/distribution compliance and for whether the plugin's own precompiled binaries are compatible with the exact UE 5.9 CL. The Microsoft upstream 2.8 source commit is identified, but the Marketplace binary package and exact local plugin payload have not been hash-matched.

### Revised remediation design — plan only

1. Preserve `F:\UE_5.9` and `F:\Football-Simulation-Game` unchanged.
2. Use a separate clean UE 5.9 source workspace only after source revision/provenance and storage feasibility gates are approved.
3. Integrate the pinned Microsoft 2.8 plugin source under the source Engine's `Engine/Plugins` before any Installed Build / Engine Rules Assembly generation. Do not merely copy it into the final Installed Engine after packaging.
4. Inspect the exact revision's `InstalledEngineBuild.xml`, `InstalledEngineFilters.xml`, UBT Rules source collection, and generated manifest to verify plugin source is discovered and retained. Package filters and Rules Assembly source collection are separate gates.
5. BuildGraph / UBT compilation, Installed Build creation, verification, Engine registration, project association, and any later FootballSimEditor build remain separate owner-approval gates. The previous one-time Gate 1B build authorization is consumed; no build or remediation is authorized here.
6. Before any build, prepare an exact plugin-source pin, source revision, required storage estimate, package inclusion list, rollback/stop conditions, and a compatible read-only method to verify the final Rules DLL type and assembly dependencies.
7. Do not modify the old Engine's DLL, manifests, plugin files, VS configuration, project association, or repository branches as a workaround.

### Status

Microsoft 2.8 BuildPlugin package workflow: VERIFIED FROM PINNED UPSTREAM SOURCE.
Microsoft Marketplace Engine-install path: VERIFIED FROM PINNED UPSTREAM SOURCE.
BuildPlugin alone refreshes Installed Engine UE5Rules.dll: NOT ESTABLISHED; do not assume.
Installed Engine post-install RulesError pattern: CORROBORATED by a separate Epic community report; local historical DLL still not identified.
Leading root-cause hypothesis: STRONG, NOT PROVEN.
Revised Option A: CONDITIONAL PLAN ONLY — must integrate Microsoft plugin source before Engine Rules Assembly generation.
Source acquisition, staging, BuildGraph, UBT/UHT, Engine build, project association, and FootballSim Build: NOT AUTHORIZED.
Gate 1B: FAILED — CLOSED.

## Section 177 — Microsoft VisualStudioTools 2.8 / UE 5.8+ compatibility caveat

Date: 2026-12-28 (UTC+7)

### New public evidence

- Microsoft's GitHub Releases page identifies the upstream v2.8 release with short commit f4d0df4; its release notes describe a version bump to 2.8 and other changes. This matches the full upstream commit pin already recorded in Section 176 (f4d0df48bc327827b3827ffbe798c11bc0a97fd8).
- An Epic Developer Community report dated 2026-06-22 documents a UE 5.8 user offered VisualStudioTools plugin version 2.8 and encountering a compile error because VisualStudioToolsBlueprintBreakpointExtension.cpp includes BlueprintGraphClasses.h. The user-reported workaround was to install at Project scope and replace that include with K2Node_CallFunction.h; this is community evidence, not an official Microsoft remediation.
- A follow-up in the same Epic thread dated 2026-08-13 reports a Microsoft upstream change titled Fix VisualStudioTools compilation for UE5.8 target had been merged to the repository's main branch. A later third-party technical article (updated November 2026) states that the September 2026 source change is not present in the v2.8 release tag. Treat the latter as secondary corroboration, not authoritative release engineering evidence.
- Microsoft upstream v2.8 is therefore not automatically a safe source pin for UE 5.9 merely because its plugin descriptor says VersionName 2.8 or because the installed plugin reports the same version. Need inspect the exact later compatibility-fix commit and its parent/release history, then verify whether it supports UE 5.9 specifically. Do not silently substitute current main for the Marketplace payload or assume backward compatibility.
- The compatibility caveat is separate from the Rules Assembly issue: fixing a C++ include may resolve a plugin compilation error but does not prove that the VisualStudioTools ModuleRules type is present in the Installed Engine's precompiled UE5Rules.dll.

### Remediation plan update

1. Pin the exact Microsoft source commit containing the UE5.8 compatibility fix, and inspect its diff and version history.
2. Determine from source changes whether that commit is compatible with UE 5.9 CL 61469031; version-name 2.8 alone is insufficient.
3. Keep the Marketplace package, upstream v2.8 tag, and post-v2.8 main-branch source as three distinct artifacts until hashes/content are matched.
4. Include the selected compatible source in the separate Engine source workspace before Rules Assembly generation only after the compatibility and licensing gates pass.
5. Do not modify the existing Engine plugin or project to try the community workaround; no local operation or build is authorized.

### Status

Microsoft v2.8 release pin: IDENTIFIED.
UE5.8 compile-compatibility issue affecting a v2.8-distributed plugin: COMMUNITY-REPORTED.
Post-v2.8 upstream compatibility fix: REPORTED MERGED; exact commit and UE5.9 compatibility still to be verified.
Installed local plugin exact payload identity: NOT VERIFIED.
Option A: CONDITIONAL PLAN ONLY — NOT APPROVED FOR EXECUTION.
Gate 1B: FAILED — CLOSED.
## Section 178 — Exact Microsoft UE5.8 compatibility-fix commit identified

Date: 2026-12-28 (UTC+7)

- GitHub commit search identified the Microsoft upstream fix commit: 210da975ec7dddcb05082890bd98987bef0ef08d, message: Fix VisualStudioTools compilation for UE5.8 target, authored 2026-07-18.
- The merge commit is eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98, dated 2026-09-21, merge PR #70 from theRTC204/fix/ue58-compat. GitHub reports a verified signature for the merge commit.
- The GitHub compare endpoint shows the fix is six commits ahead of the v2.8 release pin f4d0df48bc327827b3827ffbe798c11bc0a97fd8, with that v2.8 commit as merge base. The merge changes exactly one line in Source/VisualStudioTools/Private/VisualStudioToolsBlueprintBreakpointExtension.cpp: replaces include BlueprintGraphClasses.h with K2Node_CallFunction.h.
- Therefore the precise compatibility change is now pinned and its scope is narrow. It addresses a plugin C++ include/build issue; it does not change VisualStudioTools.Build.cs or establish inclusion of the VisualStudioTools ModuleRules class in an Installed Engine's UE5Rules.dll.
- This source fix postdates the v2.8 release tag. The local plugin reports VersionName 2.8, but the local source file's include line/hash has not been read in this session and no local read is currently authorized. We cannot claim whether the installed local payload includes the fix.
- The commit message specifically targets UE 5.8. It is not yet proof of complete compatibility with UE 5.9 CL 61469031. Need inspect surrounding plugin source/API changes and validate the selected pin against UE 5.9 before any source integration.

### Decision

- For plan design, retain both candidate source pins as distinct: v2.8 release f4d0df48bc327827b3827ffbe798c11bc0a97fd8, and post-release UE5.8 fix merge eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98.
- Do not use the v2.8 release pin as an assumed UE5.9-compatible source package without validation.
- Do not use the post-release merge pin as an assumed UE5.9-compatible package without validation.
- No local inspection, source acquisition, staging, Engine/Project modification, BuildGraph, UBT/UHT, compile, or FootballSim Build is authorized.

Exact fix commit: IDENTIFIED.
Exact fix diff: ONE INCLUDE REPLACEMENT.
UE 5.9 compatibility: NOT YET ESTABLISHED.
Local plugin payload includes fix: UNKNOWN.
Gate 1B: FAILED — CLOSED; Option A remains PLAN ONLY.
## Section 179 — UE 5.9 API evidence for Microsoft's VisualStudioTools include fix

Date: 2026-12-28 (UTC+7)

### Pinned Microsoft source inspection

- Read Microsoft vc-ue-extensions at merge commit eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98.
- Source/VisualStudioTools/Private/VisualStudioToolsBlueprintBreakpointExtension.cpp includes K2Node_CallFunction.h and uses UK2Node_CallFunction::GetTargetFunction() in the implementation.
- VisualStudioTools.Build.cs lists BlueprintGraph in PrivateDependencyModuleNames, so the replacement header's owning module is already declared as a private dependency in this pinned source.
- The merge changes the include from BlueprintGraphClasses.h to K2Node_CallFunction.h; it does not change the Build.cs dependency list, plugin descriptor, or ModuleRules class declaration.
- The merge pin's VisualStudioTools.uplugin still identifies VersionName 2.8 and declares VisualStudioTools and VisualStudioBlueprintDebuggerHelper Editor modules.

### UE 5.9 API cross-check

- Epic's UE 5.9 API documentation for UK2Node_AddComponent identifies UK2Node_CallFunction as its base class in the BlueprintGraph module. This confirms that the class family remains part of the UE 5.9 API surface.
- Epic's UE 5.9 API documentation also lists other BlueprintGraph types deriving from UK2Node_CallFunction. The public 5.9 API pages do not, by themselves, prove the exact physical header contents in the local Engine installation or compile the complete Microsoft plugin.
- Epic's UE 5.8 API documentation explicitly gives the include path K2Node_CallFunction.h for UK2Node_CallFunction. The UE 5.9 API confirms the class hierarchy remains present, but this research did not obtain an exact 5.9 page for UK2Node_CallFunction itself.
- Therefore the include replacement is strongly plausible for UE 5.9 and the BlueprintGraph dependency is already present. Full plugin compatibility with UE 5.9 CL 61469031 remains UNVERIFIED; other plugin APIs, compiler behavior, and the exact local payload remain outside this source-level check.

### Separate issue boundaries

- This API/include fix addresses a plugin C++ header compilation issue.
- The original FootballSim RulesError concerns UBT resolving a ModuleRules type in UE5Rules. Fixing the C++ include does not regenerate or populate the Installed Engine's precompiled UE5Rules.dll.
- The Rules Assembly source-discovery and Installed Build package-inclusion gates remain separate and must both be proven for any revised Option A.

### Decision

- Keep merge commit eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98 as the better source candidate than the v2.8 release tag for the specific UE5.8 include defect, but do not yet designate it as UE 5.9-certified.
- Do not change the existing local plugin or project and do not use Project-scope installation as an unapproved workaround.
- No local inspection, source acquisition, staging, Engine/Project modification, BuildGraph, UBT/UHT, compile, or FootballSim Build is authorized.

Microsoft include fix: SOURCE-VERIFIED.
BlueprintGraph Build.cs dependency: PRESENT.
UE 5.9 BlueprintGraph class family: DOCUMENTED.
Complete UE 5.9 CL 61469031 plugin compatibility: NOT VERIFIED.
Rules Assembly remediation: SEPARATE, NOT RESOLVED.
Option A: CONDITIONAL PLAN ONLY. Gate 1B: FAILED — CLOSED.
## Section 180 — Separate Installed Build package filters from UBT Rules Assembly source discovery

Date: 2026-12-28 (UTC+7)

### Official UE 5.9 documentation findings

- Epic's UE 5.9 Installed Build Reference Guide identifies Engine/Build/InstalledEngineBuild.xml as the BuildGraph script used to create an Installed Build.
- The same guide states that RuntimeDependencies declared in module Build.cs files are automatically collated for Installed Build packaging, while additional required files and exclusion patterns are handled by Engine/Build/InstalledEngineFilters.xml.
- This establishes the role of InstalledEngineFilters.xml as a package file inclusion/exclusion mechanism. It does not establish that adding a plugin's Build.cs source or a .uplugin descriptor to the package filters causes UBT to compile that Build.cs into UE5Rules.dll.
- Epic's Create an Installed Build guide describes the operation as a substantial BuildGraph process that invokes the Installed Build workflow; it is not a read-only or single-target repair.

### Specific VisualStudioTools packaging caveat

- An Epic Developer Community UE 5.8 report dated 2026-07-31 documents missing UHT-generated *Classes.h files in Installed Build output, including BlueprintGraphClasses.h referenced by VisualStudioTools. The report says explicit InstalledEngineFilters.xml patterns can include such generated files, while also noting that this may mask the underlying cause.
- This is a distinct failure mode from the FootballSim RulesError. Missing generated C++ headers can cause plugin C++ compilation to fail after rules discovery; a missing VisualStudioTools ModuleRules type in UE5Rules.dll prevents UBT from resolving the plugin's rules class earlier in the rules-assembly phase.
- Do not treat a filter entry for BlueprintGraphClasses.h as a fix for the missing ModuleRules type, and do not treat adding VisualStudioTools.Build.cs to a package filter as proof that it entered the Rules Assembly.

### Rules Assembly evidence boundary

- Existing local evidence, as reported by Session 07, says the generated UE5Rules.csproj listed VisualStudioTools.Build.cs as a Compile item, while the installed UE5RulesManifest.json source list did not list VisualStudioTools or VisualStudioBlueprintDebuggerHelper.
- The current local Engine is marked Installed, and the contemporaneous UBT log for LiveLinkHub recorded that the installed UE5Rules.dll was skipped as an installed file. That log is not from FootballSim and cannot identify the exact DLL loaded in the failed FootballSim attempt.
- Historical FootballSim Rules Assembly path remains UNRECOVERABLE. It is therefore not established whether the failure used the installed BuildRules UE5Rules.dll or another generated Rules Assembly output.
- The pinned Epic source commit is identified as CL 61469031, but the EpicGames/UnrealEngine source files at that private-access commit were not retrievable through the current GitHub connection during this research turn. Do not claim direct reinspection of its exact InstalledEngineBuild.xml, InstalledEngineFilters.xml, or RulesCompiler.cs in this turn.

### Revised plan implications

1. Treat Rules source discovery/compilation, Installed Build package inclusion, and generated UHT header packaging as three separate verification gates.
2. For a future clean Engine source workspace, prove that the Microsoft plugin's two .Build.cs files are discovered and compiled into the intended UE5Rules assembly before packaging.
3. Separately prove that the final Installed Build contains the plugin descriptor, required source or precompiled plugin binaries, runtime dependencies, and any required generated UHT headers.
4. Verify the final UE5Rules.dll actually contains the fully qualified VisualStudioTools ModuleRules type and references the expected UnrealBuildTool identity; verify manifest and package contents independently.
5. Do not assume a change to InstalledEngineFilters.xml alone can create a missing rules type.

### Authorization and status

No local inspection, source acquisition, staging, Engine/Project modification, BuildGraph, UBT/UHT, compilation, or FootballSim Build is authorized by this research.

Rules Assembly source discovery: NOT YET PROVEN FOR THE PINNED UE 5.9 SOURCE.
Installed Build package filters: ROLE DOCUMENTED; EXACT PINNED XML NOT REINSPECTED.
Generated UHT header packaging caveat: COMMUNITY-REPORTED FOR UE 5.8.
Historical FootballSim loaded Rules DLL: UNRECOVERABLE.
Option A: CONDITIONAL PLAN ONLY — NOT APPROVED FOR EXECUTION.
Gate 1B: FAILED — CLOSED.
## Section 181 — Rules source discovery and verification gates for a future Engine workspace

Date: 2026-12-28 (UTC+7)

### Confirmed build-system principles

- Epic UE 5.9 Module Properties documentation states that each `.Build.cs` declares a class deriving from `ModuleRules`, and UBT compiles those C# files and constructs the rules objects. This confirms that a plugin's `.Build.cs` is executable build-rule source, not merely IDE metadata.
- Epic UE 5.9 UBT documentation describes UBT as the build orchestrator and each module's `.Build.cs` as the source of module build configuration.
- Epic UE 5.9 project-file documentation explicitly distinguishes generated IDE project files from the actual UBT build inputs: UBT locates source through module and target build files; project/solution files are not required for compilation.
- Therefore, the presence of `VisualStudioTools.Build.cs` in a generated `.csproj` is useful evidence that the generated rules-project input set included the file, but it is not by itself proof that the installed `BuildRules/UE5Rules.dll` was rebuilt from that input set or contains the resulting type.

### Case-specific evidence reconciliation

- Session 07 reported that the generated `UE5Rules.csproj` includes `VisualStudioTools.Build.cs` and `VisualStudioBlueprintDebuggerHelper.Build.cs` as Compile items.
- Session 07 also reported that the installed `UE5RulesManifest.json` source list did not include either plugin rules file, and that the installed `BuildRules/UE5Rules.dll` was skipped as an installed file in a UBT log for LiveLinkHub.
- These observations are consistent with a stale/prebuilt installed rules assembly being reused after the separately distributed Microsoft plugin was added to Engine/Plugins. They do not conclusively prove it: the historical FootballSim Rules Assembly path and the exact assembly loaded during that failure are unrecoverable.
- The generated `.csproj` and installed manifest may represent different generation moments or different build contexts. Do not assume they describe the same assembly input set.

### Future verification protocol — no execution authorized

Before any Engine build is considered, a separately authorized verification package must establish all of the following:

1. **Source inventory:** exact Epic Engine source commit/CL and exact Microsoft plugin source commit; record plugin descriptor, both `.Build.cs` files, and all source modifications.
2. **Discovery input:** inspect the matching UBT source and generated rules source manifest/project to prove both plugin `.Build.cs` files are included in the Engine Rules Assembly input set.
3. **Compilation output:** inspect the actual resulting `UE5Rules.dll` with a compatible, already-installed metadata tool; prove the fully qualified `VisualStudioTools` type exists and derives from the exact `UnrealBuildTool.ModuleRules` assembly identity. Do not use the previous incompatible PowerShell reflection approach.
4. **Assembly provenance:** record DLL path, hash, assembly identity, target framework/runtime metadata, referenced assemblies, timestamp, and the manifest/project inputs that produced it.
5. **Installed package:** separately verify the final package contains the plugin descriptor, required plugin binaries/source, runtime dependencies, and required UHT-generated headers. Package filters are not a substitute for rules-source discovery.
6. **Project association:** only on a disposable copy, prove the project can select the candidate Engine without changing the live `FootballSim.uproject`, registry association, or current `F:\UE_5.9` installation.
7. **Game target test:** only after gates 1–6 pass and a new explicit owner authorization, request one separately scoped `FootballSimEditor Win64 Development x64` build. This is not included in any prior build authorization.

### Decision

- The leading hypothesis remains that the installed Engine Rules Assembly predates the separately installed Microsoft plugin, but this is a hypothesis supported by multiple observations, not a proven historical cause.
- The clean Engine workspace must integrate the pinned Microsoft plugin source before Rules Assembly generation, not merely copy a prebuilt plugin package into an already-installed Engine.
- Option A remains conditional plan only. Option B remains fallback. Option C (direct replacement of current installed Rules DLL) remains rejected/not preferred.
- No local inspection, source acquisition, staging, Engine/Project modification, BuildGraph, UBT/UHT, compilation, or FootballSim Build is authorized.

Gate 1B: FAILED — CLOSED. Option A: PLAN ONLY — NOT APPROVED FOR EXECUTION.

## Section 182 — Option A/B storage feasibility and Microsoft plugin compatibility limits

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Public-documentation research and handoff update only. No local-machine operations.

### Microsoft Visual Studio Tools plugin

- The Microsoft repository README states the plugin is intended for Engine or Game-project source trees, describes building it against an Engine path, placing the built plugin under Engine/Plugins or Project/Plugins, and rebuilding the game project. It describes testing against UE 4.27 and UE 5.0+, but does not certify every UE 5.9 patch/revision or the exact Epic CL 61469031.
- The README's general Engine-install workflow does not establish that adding the plugin to an already-installed Engine regenerates that Engine's precompiled BuildRules/UE5Rules.dll. This remains distinct from building the plugin binaries and rebuilding a game target.
- Therefore the Microsoft post-v2.8 fix pin previously identified (eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98) remains a candidate source pin, not a fully certified UE 5.9-compatible release. The narrow BlueprintGraph include correction is not a substitute for the separate Rules Assembly type-presence verification.
- Public source: Microsoft vc-ue-extensions README, https://github.com/microsoft/vc-ue-extensions (reviewed 2026-12-28).

### Storage feasibility

- Epic UE 5.9 Installed Build documentation confirms this is a substantial packaging workflow: compile the Engine with tools and Editor, run tests, and deploy the Installed Build. The documented script enables multiple target platforms by default; HostPlatformOnly is an available narrowing option. Standalone DDC is enabled by default and can be disabled when not required.
- Epic documentation does not publish a reliable numeric disk-space estimate for this exact UE 5.9 source revision, plugin pin, Windows-only configuration, and proposed workspace layout.
- A third-party historical UE5 Installed Build account reports a source workspace growing to roughly 500 GB and output around 200 GB. This is anecdotal, older, and not an authoritative UE 5.9 sizing basis; it must not be presented as the expected size for this project.
- Session 07 previously reported 102.6 GiB free on F:. This remains user-reported and was not rechecked. The available evidence is insufficient to conclude that Option A fits, and insufficient to prove a precise minimum. Do not create a staging directory or start acquisition/build on the strength of this free-space figure.
- Option B (source Engine build) does not eliminate the large source/intermediate/build footprint; it avoids packaging a full Installed Build but still requires a substantial Engine source workspace and compilation. No reliable project-specific numeric estimate has been established for either option.

### Decision and next gate

- Option A remains the preferred technical direction only conditionally; Option B remains a fallback, not a low-storage workaround; Option C remains rejected/not preferred.
- Before any source acquisition or staging, produce a defensible, revision- and target-specific storage budget covering source checkout, intermediates, compiler outputs, DDC, package/output, temporary space, and safety margin. The budget must distinguish authoritative measurements from estimates and must not assume the historical anecdote is a requirement.
- Also confirm the exact Microsoft plugin source pin is suitable for the pinned Epic UE 5.9 source revision. If compatibility cannot be demonstrated, stop and treat it as an unresolved dependency rather than guessing.
- No source download, staging folder creation, BuildGraph, UBT/UHT, Engine build, plugin build, project association, FootballSim build, or local inspection is authorized by this section.

**Gate 1B:** FAILED — CLOSED.  
**Option A:** PLAN ONLY — NOT APPROVED FOR EXECUTION.  
**Option B:** FALLBACK PLAN ONLY.  
**Option C:** NOT PREFERRED.


## Section 183 — Microsoft upstream pin and storage gate reassessment

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Public source/documentation research and handoff update only.

### Microsoft plugin upstream status

- Queried the Microsoft `vc-ue-extensions` public repository at the time of this review. Its protected `main` branch points to `eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98`; GitHub compare reports that same commit as the merge base for `eaa20e73...main`, i.e. no commits ahead of this pin at review time.
- The commit is the merge of PR #70, titled “Fix VisualStudioTools compilation for UE5.8 target”, dated 2026-09-21. Its signature is GitHub-verified.
- The Microsoft README at this pin says the plugin source was tested with UE 4.27 and UE 5.0+, and instructs users to build the plugin against an Engine path, install it at Engine or Project scope, and rebuild the game project. It does not explicitly certify UE 5.9 / Epic CL 61469031.
- The pinned `VisualStudioTools.Build.cs` declares `VisualStudioTools : ModuleRules` and lists `BlueprintGraph` as a private dependency. This supports the source-level structure already reviewed, but does not establish that a specific UE 5.9 compiler/API set successfully builds all plugin code.
- The candidate pin is therefore the latest public Microsoft upstream state found, and preferable to the v2.8 release tag for evaluation because it contains the UE5.8 include fix. It is still **NOT CERTIFIED** for the exact UE 5.9 Engine revision. No newer upstream commit was available to resolve this uncertainty.
- Sources: https://github.com/microsoft/vc-ue-extensions/tree/main ; https://github.com/microsoft/vc-ue-extensions/commit/eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98 ; https://github.com/microsoft/vc-ue-extensions/releases/tag/v2.8

### Storage and build-scope reassessment

- Epic UE 5.9 Installed Build documentation confirms the process compiles the Engine, tools and Editor, runs tests, and deploys a standalone package. Its defaults include multiple platform targets and a standalone DDC; options exist to restrict to the host platform and disable DDC. These options can reduce work and output, but do not supply a numeric disk budget.
- Epic's example Installed Build command itself includes a clean BuildGraph workflow. It is not a narrow repair of one Rules DLL and must be separately authorized.
- A third-party UE5 Installed Build report describes approximately 500 GB source/workspace growth plus approximately 200 GB output. This is historical anecdotal evidence, not an authoritative estimate for UE 5.9 or this exact Windows-only configuration. It is a strong warning against treating 102.6 GiB free on F: as adequate, but must not be used as an exact forecast.
- Epic's UE 5.9 source-build documentation explains the source-build workflow but provides no reliable numeric storage estimate for this project. Option B therefore cannot be represented as a guaranteed low-disk alternative to Option A.
- Epic Launcher installation UI may show required space for selected prebuilt components; that value is not a valid substitute for source-build peak space, intermediate files, BuildGraph workspace, and final package.

### Decision

- Microsoft pin `eaa20e73...`: latest public upstream candidate found; UE 5.9 compatibility remains unverified.
- Option A: still conditional preferred direction, but **storage feasibility not established**.
- Option B: fallback only; storage feasibility not established.
- Option C: direct replacement of the current installed Rules DLL remains not preferred.
- The reported 102.6 GiB free on F: is not accepted as sufficient. Do not download source, create staging, or start BuildGraph/UBT/UHT/Engine compilation on that basis.
- Next gate must be a non-destructive, documented capacity plan using exact component selection and a conservative peak-space budget. If no suitable separate volume is available, stop and reassess rather than trying to squeeze the build into F:.
- No local operations, source acquisition, staging, BuildGraph, UBT/UHT, compilation, project association, or FootballSim build are authorized.

**Gate 1B:** FAILED — CLOSED.  
**Option A:** PLAN ONLY — NOT APPROVED FOR EXECUTION.  
**Option B:** FALLBACK PLAN ONLY.  
**Option C:** NOT PREFERRED.


## Section 184 — Community precedent for VisualStudioTools RulesError and safe interpretation

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Public-source research only. No local changes or remediation authorized.

### New corroborating reports

- Epic Developer Community thread “VisualStudioTools Plugin Not Detected When Installed to Engine” (UE 5.5.4, 2025-11-12) reports the same missing VisualStudioTools type in UE5Rules error when the plugin was installed at Engine scope. The reporter says moving/copying the plugin into the project Plugins directory allowed the build to run.
- Epic Developer Community thread “vs2022 integration tool error” (2025-04-18; later replies through 2026) reports the same RulesError and discusses both Engine-level vs Project-level placement and removing the VisualStudioTools integration/plugin as possible workarounds. Reports are user experiences, not official diagnosis.
- A separate UE 5.7 / Visual Studio 2026 discussion (2025-11-27) reports the same error. This shows the error is not unique to the current UE 5.9 installation, but does not prove the same root cause across versions.
- Microsoft README at the pinned upstream source says the plugin can be installed at Engine or Game-project scope, and recommends Engine scope when multiple projects share an Engine. It also says its source/instructions were tested on UE 4.27 and UE 5.0+, but does not explicitly certify the exact UE 5.9 CL 61469031.

### Interpretation

- These reports support a plausible alternative remediation path: evaluate Project-scope plugin placement so its ModuleRules are discovered in project context rather than relying on the prebuilt Installed Engine Rules Assembly.
- This is only a hypothesis/possible workaround. Community reports do not prove it is safe for FootballSim, do not prove which rules assembly UBT would load for this project, and do not establish that it preserves the approved project/plugin configuration.
- It must not be attempted on the live project without a separately approved, isolated-copy test plan. Do not copy/move/delete/disable the Engine plugin, edit FootballSim.uproject, regenerate project files, or launch/build anything under current authorization.
- This alternative does not replace the Engine-workspace plan; it is a potentially smaller-scope diagnostic/remediation branch that should be compared against Option A before any future execution approval.

### Decision update

- Leading historical hypothesis remains that the Engine-level Microsoft plugin was added after the Installed Engine Rules Assembly was generated and the installed rules assembly was reused. Still not proven for the historical FootballSim build.
- Project-scope plugin placement is now a documented candidate alternative, not an approved action.
- Before any implementation, design a disposable project-copy experiment with exact plugin source pin, exact Engine association, plugin descriptor state, and an explicit way to verify which Rules Assembly resolves the class. It must not touch the live FootballSim project or current Engine.
- Gate 1B remains FAILED/CLOSED. No local checks, plugin movement, project edits, source acquisition, BuildGraph, UBT/UHT, compilation, Editor launch, or FootballSim build is authorized.

**Gate 1B:** FAILED — CLOSED.  
**Option A:** PLAN ONLY — NOT APPROVED FOR EXECUTION.  
**Project-scope plugin path:** CANDIDATE ONLY — NOT APPROVED FOR EXECUTION.  
**Option B:** FALLBACK PLAN ONLY.  
**Option C:** NOT PREFERRED.


## Section 185 — Corrected VisualStudioTools workaround evidence and isolated test design

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Public-source review and documentation only.

### Correction to Section 184

- The Epic Developer Community thread \`vs2022 integration tool error\` (opened 2025-04-18) reports the exact RulesError. A reply dated 2026-01-20 describes uninstalling the integration from the Engine, installing it to the Project, then reopening the project so the plugin can rebuild. This is an individual UE 5.7.1 / VS 2022 report, not official Microsoft/Epic guidance and not a verified UE 5.9 result.
- The same thread's earlier reply recommends copying the plugin into \`Engine/Plugins/Marketplace\`, and if that fails removing the plugin entry from \`.uproject\`. A separate UE5.1 community thread reports that Marketplace-folder placement worked for one user, while other users report Project-scope placement or removing the \`.uproject\` entry. Results are inconsistent and context-dependent.
- Therefore Section 184's phrase “Project-scope plugin placement” must be read as a candidate workaround only, not a proven or generally recommended fix. The reports do not establish whether the operative factor is plugin discovery, Marketplace categorization, duplicate Engine/Project plugin resolution, generated rules assembly context, or stale binaries.
- Microsoft's own troubleshooting page documents plugin enablement requirements and Editor-target use, but does not prescribe any fix for the \`UE5Rules\` ModuleRules error.

### Candidate paths to compare — no execution authorized

1. **Project-scope isolated copy:** On a disposable copy of FootballSim, use a pinned Microsoft plugin source and project-local plugin directory; avoid duplicate active copies with the same plugin name. Determine the exact plugin enablement state and verify which Rules Assembly UBT loads. This requires an explicit separate approval before any file copy, descriptor edit, project generation or build.
2. **Engine Marketplace-folder placement:** Community users report moving the plugin under \`Engine/Plugins/Marketplace\`. This still changes the Engine and is not safe to try against \`F:\\UE_5.9\` under current authorization. It is not established whether this path would refresh or bypass the existing installed Rules DLL.
3. **Disable/remove integration for a diagnostic copy:** Community users report removing the VisualStudioTools plugin entry or uninstalling the integration from Engine scope. This may remove Visual Studio Code Lens/test-discovery functionality and does not establish that the underlying Engine Rules Assembly is repaired. Only consider on a disposable project copy with explicit approval.
4. **Fresh Engine workspace (Option A/B):** Retain as fallback if project-scope/isolated plugin discovery cannot be demonstrated without changing the installed Engine.

### Required proof for any future isolated experiment

- Start from an immutable copy of the project at a recorded Git commit; do not alter live \`F:\\Football-Simulation-Game\`.
- Record the Engine path/Build.version, plugin source commit, descriptor and enablement state.
- Ensure there is only one active VisualStudioTools plugin candidate in the test context, or explicitly document how UBT resolves duplicates.
- Capture the exact UBT command/log and identify the Rules Assembly path and manifest used by the test.
- Verify the fully-qualified \`VisualStudioTools\` ModuleRules type in the assembly UBT actually loads, or otherwise provide a clear successful rules-resolution trace.
- Only then evaluate C++ build success. A successful plugin compile alone is not enough if the original RulesError was not directly resolved.
- Keep all results confined to the disposable copy; no project association, Engine registration, live project edit, or main-branch change.

### Decision

- No workaround has been proven safe for the live project.
- Project-scope, Engine Marketplace-folder placement, and disabling integration are three distinct candidate experiments; do not conflate them.
- No local file operation, plugin movement/copy/deletion, descriptor change, project generation, UBT/UHT, Editor launch, build, or Engine modification is authorized.
- Gate 1B remains FAILED/CLOSED. Option A/B remain plans only.

**Gate 1B:** FAILED — CLOSED.  
**Project-scope path:** CANDIDATE — NOT APPROVED.  
**Engine Marketplace path:** CANDIDATE — NOT APPROVED.  
**Disable-integration path:** DIAGNOSTIC CANDIDATE — NOT APPROVED.  
**Option A/B:** PLAN ONLY — NOT APPROVED.


## Section 186 — UBT assembly order changes the safety requirements for Project-scope workaround

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Public-source technical review and documentation only.

### New technical finding

- Epic UE 5.9 Plugins documentation confirms project plugins with Source and .Build.cs are compiled by UBT when compiling the game project; project plugins are discovered from the project's Plugins directory. This establishes project-plugin participation in the project build, but the docs do not specify the exact Rules Assembly DLL path/name.
- An Epic Developer Community UE 5.4.3 troubleshooting log includes a stack trace showing RulesCompiler.CreateEngineRulesAssembly(...) before RulesCompiler.CreateProjectRulesAssembly(...) during project-file generation. This is community-posted diagnostic evidence, not a source-code audit of the exact UE 5.9 CL 61469031, but it illustrates the ordering risk.
- A separate technical explanation of UBT plugin rules assembly behavior describes project plugin .Build.cs files being compiled together into a Project Rules Assembly. This is secondary/community documentation, not an Epic primary source.
- Therefore Project-scope placement can plausibly move the plugin's rules source into project context, but it does not automatically bypass a failing Engine Rules Assembly if the same plugin remains active under Engine/Plugins. UBT may fail while constructing Engine Rules Assembly before it reaches Project Rules Assembly.
- The exact UE 5.9 CL 61469031 behavior and output assembly path still require source-level confirmation or a controlled trace. Do not present the project assembly path/name as proven from current public docs alone.

### Revised implications

1. A valid Project-scope experiment must ensure the Engine-scope VisualStudioTools plugin is not discovered/loaded by the test Engine, while the project-scope plugin is discovered for the disposable project.
2. Merely copying a second plugin directory into a project's Plugins folder while leaving the same Engine plugin active is not a valid isolation strategy. It risks duplicate plugin/module rules and still leaves the original Engine RulesError path intact.
3. Do not rename, delete, move, disable, or otherwise alter F:\UE_5.9\Engine\Plugins\VisualStudioTools or any current Engine files.
4. A safe experiment therefore needs a separate test Engine context without the Engine-level Microsoft plugin (for example, an independent clean Engine installation/workspace) plus a disposable project copy with the plugin at Project scope. That test context itself requires storage feasibility and explicit approval; no such Engine or copy is currently authorized or created.
5. If an independent Engine context cannot be made available, Project-scope testing is not presently safe under the no-touch-current-Engine constraint. Reassess Option A/B or seek a separately approved disposable Engine strategy rather than attempting a shortcut.

### Required verification sequence

- Verify from the exact UE 5.9 source revision which rules files are collected into Engine Rules Assembly and Project Rules Assembly, and their output paths.
- Confirm test Engine plugin discovery excludes the Engine-scope VisualStudioTools descriptor.
- Confirm project plugin discovery includes exactly one project-scope VisualStudioTools descriptor and both expected Build.cs files.
- Capture the UBT log identifying Engine Rules Assembly creation, Project Rules Assembly creation, output DLL paths, manifest inputs, and any compile/load errors.
- Verify the type exists in the exact assembly that UBT loads for the project.
- Only after rules discovery succeeds may the plugin's C++ compilation be evaluated.

### Decision

- Option D is technically plausible but has a stricter isolation requirement than previously stated.
- A project plugin copy alongside the still-active Engine plugin is not approved and is not recommended as a test.
- No local operation, Engine modification, plugin movement/copy/deletion, project descriptor edit, project generation, UBT/UHT, Editor launch, or Build is authorized.
- Gate 1B remains FAILED/CLOSED. Options A/B/D remain planning candidates only.

**Gate 1B:** FAILED — CLOSED.  
**Option D:** CANDIDATE — REQUIRES SEPARATE TEST ENGINE — NOT APPROVED.  
**Option A/B:** PLAN ONLY — NOT APPROVED.


## Section 187 — Rules Assembly order: primary documentation and exact-revision evidence boundary

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Public-source research and documentation only.

### Findings

- Epic UE 5.9 Plugins documentation states that UBT discovers plugin descriptors in Engine and Project plugin search paths; plugin descriptors are discovered automatically by UBT. It also states that project plugins with Source/.Build.cs are compiled when compiling the game project.
- The same Epic documentation defines a strict dependency hierarchy: Engine modules/plugins are higher-level than Project modules/plugins; Engine modules cannot depend on Project modules. This supports treating Engine and Project plugin discovery as separate scopes, not interchangeable locations.
- An Epic Community UE 5.8.4 build log shows the following UBT timeline in one real run: EngineRulesPlugins, EngineRulesFetchDirs, EngineRulesAssembly, ProgramRulesAssembly, ProjectRulesAssembly, then CreateTargetRules. This is strong runtime-log evidence that Engine Rules Assembly initialization precedes Project Rules Assembly in that reported run. It is not a source-code proof for UE 5.9 CL 61469031.
- Another Epic Community stack trace shows CreateProjectRulesAssembly() being invoked through project-file generation, but it does not by itself establish Engine-vs-Project order.
- A direct fetch of the pinned Epic UE 5.9 CL 61469031 RulesCompiler.cs from the public GitHub endpoints attempted in this research was unavailable (404). Therefore exact-revision source-level confirmation remains OPEN. Do not claim that the exact CL source was re-read in this round.
- Epic's public UE 5.9 docs establish plugin discovery paths and project plugin compilation, but do not specify the exact Rules Assembly DLL filenames/output paths or prove the full ordering for CL 61469031.

### Consequence for Option D

- The user's correction is accepted: placing a second VisualStudioTools copy under Project/Plugins while leaving the Engine-scope copy active is not a valid isolation test. If Engine Rules Assembly fails first, UBT may never reach Project Rules Assembly.
- A valid Option D experiment must run against a separate test Engine context in which the Engine-scope VisualStudioTools descriptor is absent from UBT's discovered Engine plugin set, while exactly one pinned plugin copy is discoverable under the disposable Project/Plugins directory.
- The existing F:\\UE_5.9 Engine plugin must not be renamed, deleted, moved, disabled, or otherwise changed. The live FootballSim project must not be edited.
- A separate test Engine context is a prerequisite, not an approved action. No Engine source acquisition, Engine installation/copy, project copy, plugin copy, project descriptor change, project generation, UBT/UHT, Editor launch, or Build is authorized.

### Next documentary gate

1. Obtain an accessible copy of the exact UE 5.9 CL 61469031 RulesCompiler.cs and RulesAssembly.cs from an authoritative source, or a trusted local source snapshot already available without executing UBT.
2. Verify CreateEngineRulesAssembly() and CreateProjectRulesAssembly() call order and the exact output assembly paths for Engine and Project scopes.
3. Trace how Engine plugins are enumerated and how project plugin .Build.cs files are assigned to the Project Rules Assembly.
4. Only after this source-level trace, decide whether Option D is technically viable on a separate Engine baseline or whether Option A must be revisited.

### Decision

- User's Option D isolation correction is technically well-founded and incorporated.
- Engine Rules Assembly before Project Rules Assembly is supported by an Epic Community UBT log and is consistent with the known UBT architecture; exact UE 5.9 CL 61469031 source-level proof remains pending.
- Option D remains CANDIDATE — separate test Engine required — NOT APPROVED.
- Option A remains conditional fallback; no source acquisition or build authorization.
- Gate 1B remains FAILED/CLOSED.

**Gate 1B:** FAILED — CLOSED.  
**Option D:** CANDIDATE — SEPARATE TEST ENGINE REQUIRED — NOT APPROVED.  
**Option A/B:** PLAN ONLY — NOT APPROVED.


## Section 188 — Distinguish UBT session timeline from per-target Rules Assembly selection

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Public-source research and documentation only.

### New distinction

- An Epic Community UE 5.8.4 UBT log records a session timeline in this order: EngineRulesPlugins, EngineRulesFetchDirs, EngineRulesAssembly, ProgramRulesAssembly, ProjectRulesAssembly, CreateTargetRules. This proves that order in that specific run, not necessarily for every target invocation or every UBT mode.
- A publicly indexed excerpt of `CreateTargetRulesAssembly(ProjectFile, ...)` shows a branch: if `ProjectFile != null`, call `CreateProjectRulesAssembly(...)`; otherwise call `CreateEngineRulesAssembly(...)`, with an optional Enterprise fallback. This is an older/community-reproduced source excerpt, not verified against UE 5.9 CL 61469031. It demonstrates why the session timeline must not be generalized into a universal per-target call order.
- Epic UE 5.9 documentation confirms that plugin descriptors are discovered from Engine and Project plugin search paths; project plugins containing Source/.Build.cs are compiled by UBT as dependencies of the game project. It does not disclose exact Rules Assembly construction calls or output DLL names.
- Epic UE 5.9 docs also state the dependency hierarchy: Project modules may depend on Engine modules, but Engine modules cannot depend on Project modules. This supports separate scopes but does not identify which exact RulesAssembly instance compiles a given plugin Build.cs in CL 61469031.

### Implications for the investigation

- The observed UE 5.8.4 timeline remains a warning that Engine Rules Assembly initialization can precede Project Rules Assembly during a project-generation/build session.
- It is not yet proven that every FootballSimEditor invocation must first create Engine Rules Assembly before creating Project Rules Assembly. That depends on the actual UE 5.9 call path and any prior Engine-target enumeration within the selected mode.
- Option D remains unsafe if the Engine-scope plugin is still discoverable and the actual invocation attempts to construct Engine Rules Assembly before reaching the Project Rules Assembly. The duplicate Project plugin copy alone cannot be relied on to bypass that failure.
- The test Engine isolation requirement remains unchanged until exact CL source proves otherwise: do not touch the current Engine plugin or live project.

### Exact-revision research status

- Exact UE 5.9 CL 61469031 `RulesCompiler.cs` and `RulesAssembly.cs` have not yet been obtained from an authoritative, accessible source in this research round.
- The previously identified Git commit mapping to CL 61469031 remains known, but public source retrieval at the expected Epic GitHub raw paths returned 404. Do not claim source-level verification from that failed retrieval.
- Next research must obtain the exact source through an authorized/accessible repository endpoint or other trusted existing source snapshot, then trace separately: (a) project-file generation target enumeration, (b) project Editor target construction, (c) Engine plugin collection, (d) Project plugin collection, (e) parent RulesAssembly relationship, and (f) actual assembly output paths.

### Decision

- Corrected the prior blanket wording: Engine-before-Project is confirmed for the cited UBT session log, but not proven as a universal per-target call sequence for UE 5.9 CL 61469031.
- Option D remains a candidate requiring isolation from the Engine-scope plugin unless exact source analysis demonstrates a safe project-only path.
- No local inspection, file operation, plugin movement/copy/deletion, project edit, project generation, UBT/UHT, Editor launch, Build, source acquisition, or Engine modification is authorized.
- Gate 1B remains FAILED/CLOSED. Option A/B/D remain plans only.

**Gate 1B:** FAILED — CLOSED.  
**Option D:** CANDIDATE — EXACT UBT PATH NOT YET PROVEN — NOT APPROVED.  
**Option A/B:** PLAN ONLY — NOT APPROVED.


## Section 189 — Exact UE 5.9 CL 61469031 RulesCompiler source confirms parent-first dependency

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Pinned public source inspection only; no local operations.

### Exact source pin and files

- Epic public UnrealEngine/UnrealEngine commit: `7b39cf63171ea29a66955ed5fb61c9861cf92a9f`, previously mapped to UE 5.9 CL 61469031.
- `Engine/Source/Programs/UnrealBuildTool/Configuration/Rules/RulesCompiler.cs`, blob `62f14ae07a18d1062a95bc2216e0e0e6fa83b030`.
- `Engine/Source/Programs/UnrealBuildTool/ProjectFiles/ProjectFileGenerator.cs`, blob `ff0e8ed8a7547d6d8d6b270529fe6bd3c51b8038`.
- Exact source files were retrieved successfully from the pinned commit in this round; prior 404 was due to using the wrong repository path/endpoint, not absence of source.

### Direct source findings

1. `RulesCompiler.CreateEngineRulesAssembly()` lines 71–105 calls `Plugins.ReadEnginePlugins(Unreal.EngineDirectory)` at lines 85–95. Non-Marketplace Engine plugins are collected into `EnginePlugins`; the method then calls `CreateEngineRulesAssemblyInternal(...)` at line 97. This means the Engine-scope VisualStudioTools plugin under the normal Engine/Plugins path participates in Engine Rules Assembly discovery.
2. `CreateEngineRulesAssemblyInternal()` lines 195–200 constructs the Engine Rules DLL at `<EngineRoot>/Intermediate/Build/BuildRules/UE5Rules.dll` (AssemblyPrefix `UE5`, from `ProjectFileGenerator.EngineRulesAssemblyName`).
3. `CreateProjectRulesAssembly()` lines 285–401 first creates its parent by calling `CreateEngineRulesAssembly(...)` at line 298. Only after that returns does it begin Project Rules Assembly creation and project plugin discovery.
4. Project plugins are enumerated separately by `Plugins.ReadProjectPlugins(MainProjectDirectory)` at line 328, plus any `AdditionalPluginDirectories` at lines 330–336.
5. The Project Rules DLL path is `<ProjectRoot>/Intermediate/Build/BuildRules/<ProjectFileBaseName>ModuleRules.dll` at line 391. If project module/target files or project plugins exist, a child RulesAssembly is constructed at lines 392–399 with `Parent: Parent`; otherwise the Project Rules Assembly resolves to the parent Engine assembly.
6. `ProjectFileGenerator.cs` lines 1765–1774 independently confirms Generate Project Files compiles Engine Rules Assembly first, then iterates game projects and calls CreateProjectRulesAssembly. Its target discovery path around lines 3383 onward also explicitly creates Engine Rules Assembly before project-target processing.

### Technical conclusion

- For the exact UE 5.9 CL 61469031 source pin, Project Rules Assembly construction unconditionally obtains the Engine Rules Assembly as its parent before collecting Project plugins. The user's concern is confirmed at source level, not merely inferred from a UE 5.8 log.
- Therefore adding VisualStudioTools only under Project/Plugins while leaving the same failing Engine-scope plugin discoverable cannot bypass the Engine Rules Assembly failure. The parent assembly must be created first.
- A valid Option D test requires a separate test Engine context where the problematic Engine-scope VisualStudioTools plugin is not discovered, while the pinned plugin is present only in the disposable Project/Plugins location.
- The Engine Rules DLL path and Project Rules DLL path are now source-confirmed. The source does not prove which DLL was historically loaded in the failed local FootballSim run; that remains unrecoverable from current evidence.
- This source trace does not yet establish whether Marketplace-folder placement would isolate plugin rules into `MarketplaceRules.dll` sufficiently to avoid the original Engine Rules error; this is a separate path and must not be assumed safe without further source analysis.

### Authorization and decision

- Option D's separate test Engine prerequisite is CONFIRMED.
- Do not alter `F:\\UE_5.9`, its Engine plugin, or the live FootballSim project.
- No source acquisition, Engine copy/install, project copy, plugin copy, project descriptor edit, project generation, UBT/UHT, Editor launch, or Build is authorized.
- Gate 1B remains FAILED/CLOSED. Option D is still a candidate only; Option A remains fallback planning only.

**Gate 1B:** FAILED — CLOSED.  
**Option D:** SOURCE-LEVEL PREREQUISITE CONFIRMED — SEPARATE TEST ENGINE REQUIRED — NOT APPROVED.  
**Option A/B:** PLAN ONLY — NOT APPROVED.


## Section 190 — Marketplace Rules Assembly isolation is conditional, not a standalone fix

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Pinned UE 5.9 source inspection and reconciliation with previously recorded local evidence; no local operations.

### Exact UE 5.9 CL 61469031 source findings

- `RulesCompiler.cs` at pinned Epic commit `7b39cf63171ea29a66955ed5fb61c9861cf92a9f`, blob `62f14ae07a18d1062a95bc2216e0e0e6fa83b030`, enumerates Engine plugins and partitions those under `<Engine>/Plugins/Marketplace` into `MarketplacePlugins` (lines 80–95).
- UBT creates the ordinary Engine Rules Assembly first using `EnginePlugins` at line 97.
- Only after that does it create `MarketplaceRules.dll` through `CreateMarketplaceRulesAssembly(...)` at lines 99–102.
- `CreateMarketplaceRulesAssembly()` creates a Marketplace scope whose parent is the Engine scope and outputs `<Engine>/Intermediate/Build/BuildRules/MarketplaceRules.dll` (lines 243–273). Marketplace plugin Build.cs files are assigned to this Marketplace assembly, not ordinary `UE5Rules.dll`.
- Therefore Marketplace placement can isolate the plugin's ModuleRules type from ordinary UE5Rules source collection, but it does not eliminate the prerequisite that the ordinary Engine Rules Assembly must first be created successfully.

### Installed Engine complication

- In the same pinned source, `CreateMarketplaceRulesAssembly()` receives `bReadOnly = Unreal.IsEngineInstalled() || bUsePrecompiled`, just like the Engine Rules Assembly.
- Previously recorded Session 07 read-only findings establish that `F:\\UE_5.9\\Engine\\Build\\InstalledBuild.txt` exists and contains `UE5_9`; UBT's `IsFileInstalled()` classifies files under EngineDirectory as installed when that marker exists.
- Previously recorded Session 07 evidence from `DynamicCompilation.cs` shows `RequiresCompilation()` returns false immediately for an installed output path and logs `Skipping ...: File is installed`, before checking whether the output DLL exists or whether its manifest/source list is current.
- Thus a newly introduced Marketplace plugin on the current Installed Engine may still fail to produce a fresh `MarketplaceRules.dll`: UBT may skip dynamic compilation because the output path is classified as installed. This is a source-based risk inference; the actual local existence/content of `MarketplaceRules.dll` has not been inspected under current authorization.
- If a valid matching precompiled MarketplaceRules.dll already exists and contains the plugin rules type, Marketplace placement may work. No evidence currently establishes that such a matching assembly exists in the local Engine.

### Decision impact

- Marketplace placement is not a safe workaround to attempt in the current Installed Engine and is not approved.
- A separate test Engine context would need to satisfy both conditions: (1) ordinary Engine Rules Assembly is generated without VisualStudioTools in its ordinary Engine plugin set; and (2) MarketplaceRules.dll can actually be compiled or is already verified to contain the exact plugin rules type. Merely placing the plugin under Marketplace in the existing Installed Engine does not establish either condition.
- Option D (Project scope) still requires separate test Engine isolation because Project Rules Assembly has Engine Rules Assembly as parent.
- Option A (fresh Installed Build with plugin source integrated before Rules Assembly generation) remains a conditional fallback; no source acquisition or Build is authorized.

### Evidence boundaries and authorization

- Confirmed from pinned source: Marketplace plugin partition, ordinary Engine assembly first, Marketplace assembly parent relationship and output path.
- Reconciled from prior user-reported local evidence: InstalledBuild marker, `IsFileInstalled` behavior, dynamic compilation skip behavior.
- Unknown: whether local `MarketplaceRules.dll` exists, its hash/type inventory, whether a matching plugin rules type is present, and exact historical FootballSim load path.
- No local file inspection, plugin movement, copy/delete/rename, Engine or project modification, source acquisition, BuildGraph, UBT/UHT, Editor launch, compilation, or FootballSim build is authorized.

**Gate 1B:** FAILED — CLOSED.  
**Marketplace placement:** CONDITIONAL TECHNICAL PATH — NOT A FIX BY ITSELF — NOT APPROVED.  
**Option D:** SEPARATE TEST ENGINE REQUIRED — NOT APPROVED.  
**Option A/B:** PLAN ONLY — NOT APPROVED.


## Section 191 — Project-scope duplicate plugin can shadow Engine plugin for project targets; separate Engine is not yet proven mandatory

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Exact UE 5.9 CL 61469031 pinned source trace; no local operations. This section qualifies the stronger conclusion in Sections 186/189.

### Exact source evidence

Pinned Epic commit: `7b39cf63171ea29a66955ed5fb61c9861cf92a9f`.

1. `RulesCompiler.cs` blob `62f14ae07a18d1062a95bc2216e0e0e6fa83b030`:
   - `CreateProjectRulesAssembly()` calls `CreateEngineRulesAssembly()` to construct the parent (line 298), then discovers Project plugins (lines 326–336), and constructs the Project Rules Assembly (lines 389–399).
   - This establishes parent-first construction, but not eager validation of every module's rules type.
2. `RulesAssembly.cs` blob `a449147437a6b703d4c658a55b671e99b53b4375`:
   - Constructor compiles/loads the assembly and builds the module-name map (lines 176–213); it does not eagerly call `GetModuleRulesTypeInternal()` for every module.
   - `CreateModuleRules()` checks the current assembly's `ModuleNameToModuleFile` first; it delegates to `Parent.CreateModuleRules()` only if the module name is absent locally (lines 496–511).
   - The missing-type RulesError is thrown only when the selected assembly is asked to create that module's rules object and its compiled assembly does not contain the class (lines 551–556).
   - `EnumeratePluginsInternal()` returns child plugins followed by parent plugins (lines 1054–1063).
3. `Plugins.cs` blob `944d484dc225a58455dcd032b5321aa3ac851010`:
   - `PluginType` order is Engine < Project < External < Mod; source comment explicitly says higher-valued types take precedence on name collisions (lines 32–56).
   - `ToFilteredDictionary()` selects a Project plugin over an Engine plugin with the same name (lines 275–301).
   - `FilterPlugins()` uses this filtered dictionary (lines 304–314).
4. `UEBuildTarget.cs` blob `4701df47f62f5c091b860265b133027bb41ae2a4`:
   - A project target gets its `RulesAssembly` from `RulesCompiler.CreateTargetRulesAssembly(Descriptor.ProjectFile, ...)` (lines 1376–1393), which chooses the Project Rules Assembly for a non-null project file.
   - Plugin module enumeration uses `RulesAssembly.EnumeratePlugins().Select(x => x.ChoiceVersion)` (lines 5606–5609), so the Project plugin wins over the Engine plugin of the same name.
   - Module rules type lookup uses the target's RulesAssembly (line 5651); module creation calls `RulesAssembly.CreateModuleRules()` (line 5687 and helper around 7385–7388).

### Revised technical interpretation

- The Engine Rules Assembly is indeed constructed first and becomes the Project assembly's parent. However, the constructor does not eagerly fail merely because the Engine DLL lacks the `VisualStudioTools` class.
- For a normal project target, UBT uses the Project Rules Assembly. If a same-named `VisualStudioTools` plugin is present under `Project/Plugins`, the Project plugin has higher plugin-type priority, its module Build.cs is included in the Project Rules Assembly, and the child assembly's local module mapping takes precedence over the parent mapping.
- Therefore, a Project-scope copy may be able to shadow the Engine-scope plugin for the FootballSim project target, despite parent-first assembly construction. This is a source-supported workaround hypothesis, not a tested result.
- This does not guarantee Generate Project Files succeeds: project-file generation may separately enumerate Engine/Program targets that use Engine/Program Rules Assemblies without the Project child override. That path must be assessed separately from direct `FootballSimEditor` target construction.
- It also does not prove the exact RulesError invocation in the historical local build used the project child assembly. Historical FootballSim UBT trace/loaded assembly path remains unrecoverable.

### Revised decision / next safe gate

- Downgrade “separate test Engine required for every Project-scope test” from confirmed to **not proven**.
- Promote a disposable-project Project-scope shadow test as a plausible, lower-cost candidate, subject to exact plugin source pin, project plugin descriptor, source compatibility, and target path validation.
- Any experiment must use a disposable copy of FootballSim and a separate Project/Plugins copy of the plugin; do not touch the live project or Engine plugin.
- Before any experiment, obtain separate owner approval for creating the disposable copy, adding the plugin to that copy, generating project files (if needed), and a single scoped target Build. These are distinct permissions; none is granted here.
- No local copy, plugin install, descriptor edit, project generation, UBT/UHT, Editor launch, Build, or Engine modification is authorized.

**Gate 1B:** FAILED — CLOSED.  
**Project-scope shadowing:** SOURCE-SUPPORTED CANDIDATE — NOT TESTED — NOT APPROVED.  
**Separate test Engine:** NOT PROVEN MANDATORY FOR A DIRECT PROJECT TARGET; may still be required for Engine/Program target workflows.  
**Option A/B:** PLAN ONLY — NOT APPROVED.


## Section 192 — Microsoft plugin candidate pin after UE5.8 include fix; UE5.9 compatibility remains unverified

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Pinned upstream repository inspection only; no local operations.

### Upstream source pin

- Repository: `microsoft/vc-ue-extensions`.
- Current `main` was compared with merge commit `eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98`; GitHub compare reports `identical`, ahead 0, behind 0.
- Merge commit title: `Fix VisualStudioTools compilation for UE5.8 target`, PR #70, merged 2026-09-21; commit diff changes one include in `Source/VisualStudioTools/Private/VisualStudioToolsBlueprintBreakpointExtension.cpp` from `BlueprintGraphClasses.h` to `K2Node_CallFunction.h`.
- v2.8 release tag pin: `f4d0df48bc327827b3827ffbe798c11bc0a97fd8`.
- `eaa20e73...` is a post-v2.8 source pin, not the v2.8 tag. Current upstream main is exactly that post-fix pin as of this inspection.

### File-level comparison v2.8 vs post-fix pin

The following blobs are identical at v2.8 and `eaa20e73...`:
- `Source/VisualStudioTools/VisualStudioTools.Build.cs`: `541557757d45bb4fe136e972ba01e66f22189699`.
- `Source/VisualStudioBlueprintDebuggerHelper/VisualStudioBlueprintDebuggerHelper.Build.cs`: `260b324adec8df8d3e420af8e76973601fee875d`.
- `VisualStudioTools.uplugin`: `7ae3561efde51e6c2845b1763b09e88e56e7c5dd`.

The `VisualStudioTools` Build.cs declares `VisualStudioTools : ModuleRules`, uses `BlueprintGraph` as a private dependency, and uses the `UE_5_6_OR_LATER` macro to select the warning-setting API. The descriptor declares two Editor modules (`VisualStudioTools`, `VisualStudioBlueprintDebuggerHelper`) and supports Win64. These files being unchanged means the post-v2.8 fix is a narrow C++ header correction, not a change to the ModuleRules declaration or plugin module structure.

### Compatibility assessment for UE 5.9 CL 61469031

- The post-v2.8 fix replaces an include of `BlueprintGraphClasses.h` with `K2Node_CallFunction.h`; this directly addresses the reported UE5.8 header compilation issue.
- The fix commit is explicitly titled for UE5.8. Microsoft README says the plugin source has been tested with UE 4.27 and 5.0+, but does not publish a tested UE5.9/CL61469031 matrix.
- UE5.9 API documentation references `UK2Node_CallFunction`, and the plugin Build.cs already declares `BlueprintGraph`; this makes the include/dependency pairing plausible for UE5.9, but is not a compile test against the exact engine revision.
- No source evidence proves all plugin C++ APIs compile against UE5.9 CL 61469031. No source evidence proves prebuilt plugin binaries are compatible with this Engine.
- User-reported local plugin `VersionName 2.8` does not identify whether its source payload includes post-v2.8 commit `eaa20e73...`; version string and Marketplace ID are unchanged. Local include hash/source revision remains unknown.

### Recommended candidate and limits

- If a disposable Project-scope shadow experiment is later authorized, the best source candidate to evaluate is pinned Microsoft commit `eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98` (the post-v2.8 UE5.8 header fix), not blindly the v2.8 tag.
- This is a candidate for compatibility testing, not an approved installation and not a claim of UE5.9 support. The experiment must separately verify Rules assembly shadow selection and compile the plugin against exact UE 5.9 CL 61469031.
- No source acquisition, plugin copy/install, project copy, descriptor change, project generation, UBT/UHT, Editor launch, Build, or Engine modification is authorized.

**Plugin source candidate:** `eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98` — POST-v2.8 UE5.8 include fix — UE5.9 compatibility UNVERIFIED.  
**Project-scope shadowing:** SOURCE-SUPPORTED CANDIDATE — NOT TESTED.  
**Gate 1B:** FAILED — CLOSED.


## Section 193 — Project-file generation has a separate Engine Rules path; `-NoIntelliSense` is a source-supported mitigation candidate

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Exact UE 5.9 CL 61469031 source inspection only; no local operations.

### Pinned source and relevant code

- Epic source commit: `7b39cf63171ea29a66955ed5fb61c9861cf92a9f` (`[CL 61469031 by Ryan Hummer in 5.9 branch]`).
- `ProjectFileGenerator.cs`, blob `ff0e8ed8a7547d6d8d6b270529fe6bd3c51b8038`.
- `UEBuildTarget.cs`, blob `4701df47f62f5c091b860265b133027bb41ae2a4`.
- `Plugins.cs` was inspected in the same pinned source; it reads Engine plugins and Project plugins separately and filters duplicate plugin names by plugin type precedence (Project outranks Engine), consistent with Section 191.

### Direct project target vs Generate Project Files

1. Direct project target path remains the Section 191 result: a project target obtains a Project Rules Assembly; the Project-scope plugin duplicate is selected over the Engine plugin and local module mapping can shadow the parent mapping. This is a source-supported candidate, not a local test result.
2. Generate Project Files is materially different:
   - `ProjectFileGenerator.GenerateIntelliSenseData()` defaults to running when IntelliSense data is enabled and there are eligible targets.
   - `AddProjectsForAllTargets()` starts with `RulesCompiler.CreateEngineRulesAssembly(...)` and uses that Engine Rules Assembly for targets whose Target.cs files are under the Engine directory (lines ~3383–3491).
   - For an installed Engine that still contains Engine source, `ConfigureProjectFileGeneration()` sets `bIncludeEngineSource = true` (`bInstalledEngineWithSource` checks whether `Engine/Source` exists; lines ~2017–2038).
   - The Engine Editor target is added to IntelliSense target processing (lines ~1489–1494). `GenerateIntelliSenseData()` creates a `UEBuildTarget` for each supported IntelliSense target (lines ~2653–2667). `UEBuildTarget` enumerates plugins from that target's Rules Assembly and resolves each compiled plugin module's Rules type using the same Rules Assembly (lines ~5606–5687).
   - The Engine target has no FootballSim Project Rules Assembly child, so a project-scope duplicate cannot shadow the Engine plugin in that Engine-target path.
3. Therefore, when generating project files with the default IntelliSense path on an Installed Engine that retains Engine source, the Engine Rules Assembly can still be asked to resolve `VisualStudioTools`. A Project-scope duplicate alone is not established as sufficient for the full Generate Project Files workflow.

### `-NoIntelliSense` finding

- `ProjectFileGenerator.ConfigureProjectFileGeneration()` recognizes `-NOINTELLISENSE` and sets `bGenerateIntelliSenseData = false` (lines ~1953–1959).
- `GenerateIntelliSenseData()` then skips its `UEBuildTarget.Create(...)` / module enumeration and compile-environment simulation path.
- This is a source-supported candidate to avoid the separate Engine-target module Rules lookup during project-file generation while retaining project-file generation itself. It is not yet demonstrated end-to-end on this Engine installation; other project-generation stages still run and must be checked against the exact target invocation.
- `-NoIntelliSense` reduces generated IntelliSense metadata and is not equivalent to a normal full-featured project generation. Any future use must be explicitly disclosed and separately accepted.

### Updated experiment design and decision

- Keep two independent validation gates:
  A. Direct `FootballSimEditor` target Build using Project-scope duplicate plugin (tests shadowing + plugin compile).
  B. Generate Project Files using a separately approved invocation. If preserving full IntelliSense is required, a Project-scope duplicate alone may not cover Engine targets; investigate a separate Engine-side remediation or another supported isolation method. If reduced IntelliSense is acceptable, `-NoIntelliSense` is a candidate to test on a disposable project copy.
- Do not claim Option D solves Visual Studio Solution generation until Gate B passes.
- No `.uproject`/Engine association change, plugin copy, project generation, UBT/UHT, Editor launch, Build, source acquisition, or other local operation is authorized.

**Direct project target shadow:** SOURCE-SUPPORTED CANDIDATE — NOT TESTED.  
**Default Generate Project Files with IntelliSense:** ENGINE RULES PATH REMAINS — PROJECT DUPLICATE ALONE NOT PROVEN SUFFICIENT.  
**`-NoIntelliSense` mitigation:** SOURCE-SUPPORTED CANDIDATE — NOT TESTED; reduces IntelliSense metadata.  
**Gate 1B:** FAILED — CLOSED.


## Section 194 — Refined `-NoIntelliSense` boundary: Engine Rules Assembly is still constructed, but module enumeration is skipped

**Date:** 2026-12-28  
**Owner:** Project Control  
**Mode:** Exact UE 5.9 CL 61469031 source re-read; no local operations.

### Important precision added to Section 193

The `-NoIntelliSense` candidate must not be described as bypassing all Engine Rules Assembly work:

- `ProjectFileGenerator.AddProjectsForAllTargets()` unconditionally constructs `EngineRulesAssembly = RulesCompiler.CreateEngineRulesAssembly(...)` and uses it for Engine targets that have no matching game project (`ProjectFileGenerator.cs`, lines ~3383–3491).
- `-NoIntelliSense` disables `GenerateIntelliSenseData()` via `bGenerateIntelliSenseData = false` (argument parsing around lines ~1953–1959). That method contains the later `RulesCompiler.CreateTargetRulesAssembly(...)`, `UEBuildTarget.Create(...)`, and module/compile-environment processing path (around lines ~2585–2675).
- `RulesAssembly` construction itself does not eagerly resolve every plugin module's `ModuleRules` type (Section 191). The potential missing-type failure is encountered when a target asks the relevant RulesAssembly to create/resolve the module rules type.
- Therefore, source flow supports a narrower statement: `-NoIntelliSense` may avoid the Engine-target module enumeration path that would otherwise resolve `VisualStudioTools`, while it does **not** eliminate Engine Rules Assembly construction or every Engine target Rules operation.
- The exact failure point in the historical local Generate Project Files invocation is not available. It is not yet proven that the original user-visible failure arose specifically in IntelliSense module enumeration.

### Experiment guardrails

- Do not run `GenerateProjectFiles.bat` with `-NoIntelliSense` on the original project or Engine as a diagnostic.
- A future test must use an independently approved disposable project copy and explicitly record the exact UBT arguments, Engine/project paths, generated output paths, logs and resulting IntelliSense limitations.
- If the invocation fails before IntelliSense generation, stop; do not escalate to BuildGraph, Engine DLL replacement, or additional builds without a new approval.

**`-NoIntelliSense`:** SOURCE-SUPPORTED MITIGATION CANDIDATE WITH NARROWER SCOPE — NOT TESTED.  
**Engine Rules Assembly construction:** STILL OCCURS.  
**Historical Generate Project Files failure stage:** UNRECOVERABLE / NOT ESTABLISHED.  
**Gate 1B:** FAILED — CLOSED.


## Section 195 — Session 07 execution runbook for Option D (PLAN ONLY; no local authorization)

**Date:** 2026-12-28  
**Owner:** Project Control  
**Recipient:** Session 07 — Unreal Engine & Match Presentation  
**Purpose:** Prepare a controlled, disposable-copy experiment for Project-scope shadowing without touching the original Engine or project.

### A. Non-negotiable invariants

- Preserve original Engine `F:\UE_5.9` and original project `F:\Football-Simulation-Game` byte-for-byte; do not change `.uproject`, Engine association, plugin files, Engine intermediates, Rules DLLs, Visual Studio settings, or Git working tree.
- Do not reuse the consumed Gate 1B authorization. Gate 1B remains FAILED/CLOSED.
- No BuildGraph, UBT, UHT, Generate Project Files, Editor launch, Build, Rebuild, Clean, or plugin installation is authorized by this runbook.
- No PR, branch, commit, merge, main, or source repository changes.
- Stop on unexpected path resolution, existing destination collision, insufficient disk, missing exact plugin source, or any indication that a command would target the original project/Engine.
- Report evidence and exact paths; do not describe a proposed step as completed.

### B. Required evidence before requesting any execution gate

1. Read-only record the original project identity: `.uproject` path, project folder, current Git branch/HEAD and dirty status (if available), and a file inventory/hash of the project descriptor and relevant plugin directories. Do not modify or stage files.
2. Read-only record Engine identity from `F:\UE_5.9\Engine\Build\Build.version`: CL must match the owner-reported `61469031`; record EngineVersion, BranchName and BuildId. If CL differs, stop and return to Project Control.
3. Confirm available free space on the intended staging volume and estimate copy size from actual folder sizes. Do not create the staging directory yet.
4. Confirm the exact pinned Microsoft source commit `eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98` can be obtained and its repository/commit identity verified. Do not substitute the v2.8 tag or floating `main`. Do not download or install before a separate source-acquisition approval.
5. Identify the current solution/project-generation entry point and whether an existing `.sln` can be used for a direct target build without regenerating project files. Read-only inspection only.

### C. Proposed disposable layout (not created)

Use a clearly separate root, subject to disk/path confirmation, e.g. `F:\PL_OptionD_Test\`:

- `ProjectCopy\` — complete working copy of FootballSim, preserving the original project content and Git metadata only if needed for diagnosis; never point operations back to the original.
- `PluginSource\vc-ue-extensions\` — exact pinned Microsoft source checkout, stored separately before copying only the required plugin directory into the disposable project's `Plugins` folder.
- `Evidence\` — before/after inventories, hashes, logs, command lines and results.

Do not place the test plugin under `F:\UE_5.9\Engine\Plugins`. Do not overwrite or reuse an existing Project plugin with the same name; if one exists in the project copy, stop and report before any replacement.

### D. Execution gates — each requires separate owner approval

**Gate 0 — Create isolated copies (copy-only).** After approval, create the staging root, copy the project to `ProjectCopy`, verify the copied `.uproject` and key source/config files by hash, and verify the original hashes remain unchanged. No plugin source download, descriptor edits, project generation or build.

**Gate 1 — Acquire and stage pinned plugin source.** After separate approval, obtain exact commit `eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98`, verify commit SHA and relevant file hashes against the public repository, then place the plugin only in `ProjectCopy/Plugins/VisualStudioTools` (or the exact plugin folder name established by its descriptor). Confirm both module Build.cs files and `.uplugin` are present. Do not enable/change descriptor entries unless a later approval explicitly includes that exact edit.

**Gate 2 — Direct project target test.** After separate approval, use the already-existing generated solution if viable; otherwise stop and request a separate project-generation gate. Run exactly one approved target/configuration/platform command against the disposable `.uproject`, with explicit absolute paths. Capture full command, stdout/stderr, UBT log, exit code, first causal error and final result. This gate tests Project Rules Assembly shadow selection and plugin compilation; it does not validate Generate Project Files. Stop on first failure; no retry or repair.

**Gate 3 — Generate Project Files test.** Separate approval required. First decide whether reduced IntelliSense is acceptable. If not, do not use `-NoIntelliSense`; report that Project-scope shadow alone is not established to solve Engine-target IntelliSense processing. If accepted, test only on the disposable project using the exact supported generator entry point and `-NoIntelliSense`; capture command/logs and disclose that IntelliSense metadata is reduced. Do not assume the argument is forwarded by Windows Explorer shell integration; establish the actual invocation mechanism before execution. One attempt only unless separately approved.

**Gate 4 — Acceptance review.** Project Control reviews the evidence. A successful direct target build does not imply Gate 3 passed; successful project-file generation with `-NoIntelliSense` does not imply full IntelliSense support. No promotion to original project/Engine without a new written plan and explicit approval.

### E. Mandatory report format from Session 07

For each gate report: `APPROVED SCOPE`, `ACTUAL ACTION`, `EXACT PATHS`, `EXACT COMMAND`, `START/END TIME`, `EXIT CODE`, `FIRST ERROR`, `FINAL RESULT`, `LOG LOCATIONS`, `BEFORE/AFTER HASH CHECK`, `ORIGINAL ENGINE/PROJECT UNCHANGED?`, `DEVIATIONS`, `STOP/CONTINUE RECOMMENDATION`. Distinguish directly observed local evidence from assumptions.

### Current authorization state

- This section authorizes planning and read-only preflight evidence gathering only.
- Gate 0 copy creation: NOT AUTHORIZED.
- Gate 1 plugin source acquisition/copy: NOT AUTHORIZED.
- Gate 2 direct target Build: NOT AUTHORIZED.
- Gate 3 Generate Project Files: NOT AUTHORIZED.
- Gate 4 promotion to original Engine/project: NOT AUTHORIZED.

**Option D:** SELECTED AS THE EXPERIMENTAL DIRECTION; NOT IMPLEMENTED.  
**Gate 1B:** FAILED/CLOSED; its one-time Build authorization remains consumed.


## Section 196 — VSS discovery outcome and evidence-based feasibility review (HOLD; no further local actions)

**Date:** 2026-12-28  
**Owner:** Project Control  
**Scope:** Reconcile Session 07's partial VSS read-only discovery with Microsoft documentation. Research only; no local commands, snapshot operations, configuration changes, or project/Engine/Git changes.

### A. Session 07 evidence received

- Windows 11 Pro, build 26300, 64-bit.
- Volume F: is NTFS and Healthy; free space reported as 110,253,936,640 bytes (~102.67 GiB).
- VSS service and swprv were reported Stopped / Manual in the earlier read-only discovery. This is an observed service state only; it is not by itself evidence that VSS is broken.
- Registered provider: Microsoft Software Shadow Copy Provider 1.0, type System.
- Ten VSS writers were listed: eight Stable and two Waiting for completion; no Last error was reported.
- The two Waiting for completion writers were MSSearch Service Writer and WMI Writer.
- `vssadmin list shadowstorage /for=F:` returned “No items found that satisfy the query.”
- By explicit stop instruction, `vssadmin list shadows` was not run. Existing shadow copies therefore remain UNKNOWN.
- No Visual Studio-specific writer appeared in the reported writer list. This does not establish that no other application writer exists outside the report, but there is no evidence of a Visual Studio writer participating in this machine's VSS writer set.

### B. Documentation findings

1. Microsoft documents that a shadow-storage association links the source volume to the volume that stores its diff area. The empty result for F: establishes only that this query found no matching association; it does not prove snapshot creation is impossible. No association is to be added or resized under this section.
2. Microsoft VSS documentation identifies both Stable and Waiting for completion as writer states that can be considered stable and ready for the next backup. Accordingly, the reported two Waiting for completion writers, with Last error absent, are not independently a VSS failure.
3. VSS writers make their own persistent application data quiescent and stable for backup. Microsoft states that when no applicable writers participate, a shadow copy can still be created, but the data is crash-consistent. Since no Visual Studio writer was reported, application-consistency for Visual Studio's in-memory/editor-managed state cannot be claimed. A filesystem snapshot alone must not be represented as a Visual Studio-aware backup.
4. A VSS requester is an application using the VSS API, notably IVssBackupComponents, to coordinate writers and request/manage shadow copies. A proper requester workflow is therefore required; a command that merely exposes a volume snapshot is not a substitute for writer coordination.
5. Microsoft documents DiskShadow as available only on Windows Server, not Windows client. The target machine is Windows 11 Pro, so DiskShadow must not be proposed as the local requester path. A purpose-built VSS API requester would be the technically relevant class of tool, but no requester is selected, installed, or authorized.
6. Microsoft documentation describes diff-area minimum sizing and management, but the current report does not provide enough evidence to select a safe storage configuration or estimate snapshot retention. The reported 102.67 GiB free space is not proof that a snapshot of the project volume will fit safely; changed blocks on the volume and the duration of the snapshot matter.

### C. Current technical conclusion

- VSS is NOT proven unavailable.
- VSS snapshot feasibility on F: is NOT yet established.
- Application-consistency for Visual Studio is NOT established and must not be promised.
- Crash-consistent snapshot semantics are the conservative assumption if no relevant Visual Studio writer participates.
- Shadow Storage configuration and existing snapshots remain unknown/incompletely inspected.
- The absence of a matching F: association is an information gap, not authorization to create one.
- The existing live-project Gate B failure remains unchanged. VSS research does not convert Gate B to PASS and does not authorize bypassing the failed manifest by excluding `.vs` or `.suo`.

### D. Corrected tooling note

Do not propose DiskShadow for this Windows 11 client. If VSS is reconsidered later, Project Control must first evaluate a documented requester using the Windows VSS API and define its exact behavior: writer participation, snapshot context, source volume, diff-area handling, snapshot exposure/read-only access, cleanup, error handling, and evidence capture. Tool availability and Windows build compatibility must be verified before any installation or execution.

### E. Authorization and stop conditions

- VSS operations: HOLD / STOPPED.
- No `vssadmin list shadows`, no further VSS query, no requester invocation, no snapshot create/read/expose/delete, no shadow-storage add/resize, no service start/stop, no registry changes, and no tool installation.
- No Robocopy, copy staging, project/Engine/Git modification, Generate Project Files, UBT/UHT, BuildGraph, Build, or Editor launch.
- Gate A: insufficient evidence.
- Gate B: FAILED.
- Gate C: NOT APPROVED.
- Snapshot creation: NOT APPROVED.
- Existing shadow copies: UNKNOWN.

**Decision:** Research-only continuation completed. Preserve all current holds. Any future local VSS action requires a new, explicit, narrowly scoped owner approval after the requester design and storage-risk assessment are documented.

### Public Microsoft references

- Requesters: https://learn.microsoft.com/en-us/windows/win32/vss/requestors
- Writers: https://learn.microsoft.com/en-us/windows/desktop/VSS/writers
- Determining Writer Status: https://learn.microsoft.com/en-us/windows/win32/vss/determining-writer-status
- VShadow writer-state notes: https://learn.microsoft.com/en-us/windows/win32/vss/vshadow-tool-and-sample
- VSS service overview / DiskShadow platform availability: https://learn.microsoft.com/windows-server/storage/file-server/volume-shadow-copy-service
- vssadmin list shadowstorage: https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/vssadmin-list-shadowstorage
- VSS diff-area minimum size: https://learn.microsoft.com/en-us/windows/win32/backup/registry-keys-for-backup-and-restore


## Section 197 — Parallel product-development workstream while Unreal/VSS is on HOLD

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Project Control  
**Status:** WORKSTREAM PLAN / PROPOSAL; no new product requirement or implementation authorization.

### A. Decision boundary

The VSS / Gate B / Unreal environment workstream remains blocked/held as recorded in Section 196 and the preceding Gate 1B / Option D sections. This hold does not require the entire product-design effort to stop.

Parallel work is permitted only where it does not require touching the original local Project or Engine, running Unreal/UBT/UHT/BuildGraph/Build, copying files, changing Git working trees, or weakening any acceptance gate. Work may include research, requirements analysis, system specifications, data contracts, scenario matrices, acceptance criteria, and documentation drafts. Any code implementation, repository feature branch changes, data import, or local execution must follow its own existing authorization and review path.

### B. Canonical product baseline reviewed

Project Control re-read the repository README and the following canonical documents:
- `docs/ROADMAP.md` (DOC-005 v1.1.12, PROPOSAL)
- `docs/GAMEPLAY_SYSTEMS.md` (DOC-002 v1.0.2, baseline design)
- `docs/TECHNICAL_ARCHITECTURE.md` (DOC-003 v1.0.3)
- `docs/PROTOTYPE_PLAN.md` (DOC-007 v1.0.1, PROPOSAL)
- `docs/AI_NHAN_THUC_CAU_THU.md` (DOC-012 v1.0.1)
- `docs/PSCIS_PLAYER_DNA.md` (DOC-011 v1.0.1)
- `docs/DATA_MODEL.md` (DOC-004 v1.0.5)
- `docs/QUY_CHE_QUAN_LY_DU_AN.md` (QLDA-001)
- `docs/SO_DANG_KY_QUYET_DINH.md` (QLDA-002)

Confirmed product constraints relevant to parallel work:
- Offline-first, simulation-first; presentation does not decide match outcomes.
- Domain/Simulation remain separated from Unreal Presentation through adapters.
- Player and Manager identities remain stable; seasonal profiles are separate.
- PSCIS four-layer model and nine Player DNA groups are approved at concept/taxonomy level; physical schema and detailed attribute definitions remain open.
- DEC-021 approves perception-limited player AI, scanning, decisions from manager tactics + Player DNA + situation, and causally grounded errors. Algorithms, thresholds, scan frequency/range and benchmarks remain pending prototype.
- The project remains pre-production. C++ simulation-core slices and CI are not a playable match or Unreal integration.

### C. Recommended parallel portfolio

**Track A — Platform preservation and Unreal recovery (existing blocked track):**
Continue only approved research and evidence review. VSS remains STOPPED. No snapshot, copy, plugin acquisition, Generate Project Files, UBT/UHT or Build without separate approval.

**Track B — AI Perception design (recommended first product track):**
Use approved DEC-021 / DOC-012 to prepare a prototype-independent scenario matrix and telemetry contract. Do not invent numeric thresholds or claim implementation. Candidate scenarios:
1. Occluded opponent: player must not react to an opponent outside valid perception unless a valid teammate communication/event supplies the information.
2. Pre-reception scan: a scan updates memory and can improve a subsequent decision when there is enough time and a useful view.
3. Body orientation / line of sight: turning, view cone and obstruction change which observations can be acquired; do not assume omniscient awareness.
4. Stale memory: previously observed objects may move; estimates must become uncertain/stale rather than silently remain exact.
5. Valid teammate information: shared information must carry source, timestamp/age and confidence; invalid or stale reports must not become ground truth.
6. Perception/decision latency: delayed observation can produce a reasonable but outdated action; separate perception delay from prediction, choice and execution error.
7. Reproducibility: record scenario ID, seed, input state, observations, belief updates, chosen action, confidence and outcome so the same case can be replayed sufficiently for debugging.

For each scenario, the draft should specify setup, what the player can legitimately observe, forbidden information, expected qualitative behavior, telemetry, failure examples and acceptance evidence. Numeric FOV, scan intervals, memory decay, confidence thresholds and scoring weights remain unset until prototype measurements.

**Track C — Data foundation review:**
Prepare a gap/constraint review for PSCIS and Player DNA: identity/profile/variant/inventory boundaries, versioning, provenance, missingness, evidence, and migration invariants. Do not select UUIDv7 vs ULID, database technology, physical SQL types or gameplay weights without evidence/approval.

**Track D — Match rules and referee design:**
Build a requirements matrix for match clock, ball in/out, goals, offside, fouls, advantage, cards, penalties, restarts and stoppage time. Separate rule facts from implementation decisions; defer edge-case adjudication to a documented rules baseline.

**Track E — Match Presentation design:**
Specify camera states, replay triggers, HUD information hierarchy, animation-to-simulation synchronization and broadcast transitions. Enforce that presentation consumes authoritative simulation events and cannot alter simulation outcomes.

**Track F — Career/offline progression design:**
Define SaveProfile slots, season lifecycle, squad registration, fixtures, manager tenure, transfer/injury history and versioned save/migration requirements. Keep card economy and Box Draw behind their approved design/economic gates.

### D. Parallelization and collision controls

- One product-design workstream may advance at a time in this Project Control session; other tracks remain queued unless a specialist session is assigned.
- Prefer AI Perception design first because its high-level principles are already approved and the remaining work can be expressed as measurable scenarios without an Unreal build.
- Do not edit the same canonical document from multiple sessions concurrently. Project Control reconciles specialist outputs before updating canonical documents.
- Design artifacts are proposals until owner approval; documentation does not mean implementation or acceptance.
- C++ Simulation Core implementation and PR work remain governed by their own branch/PR/CI evidence and DOC-120 coverage. Do not use this parallel plan to imply new code authorization or completion.
- Any Unreal-dependent experiment must use the separately approved disposable-copy gates in Section 195.

### E. Next proposed deliverable

Prepare **AI Perception Scenario & Telemetry Specification — draft**, linked to DOC-012 / DEC-021, with the seven scenario families above, qualitative acceptance criteria, required logs and explicit unresolved parameters. Keep it as a draft for owner review; do not modify production code or the original Project.

**Decision:** Parallel design work is recommended and may proceed as research/specification. First priority is AI Perception scenario design. Implementation and local operations remain separately gated.


## Section 198 — Correction: use the existing six-session organization; no new specialist sessions

**Date:** 2026-12-28 (UTC+7)  
**Status:** GOVERNANCE CORRECTION; no session creation or scope expansion approved.

Project Control re-read `docs/PROJECT_CONTROL_CONTINUITY_RULES.md` and the complete canonical Master Handoff, especially Section 2. The prior reply incorrectly proposed creating new sessions 08 and 09 and presented workstream names that did not match the approved session register. That proposal is withdrawn.

The existing organization decision dated 2026-12-25 establishes these six sessions:
- **01 — Project Control & Game Director:** central authority, assignment, dependency/risk control, reconciliation and acceptance coordination.
- **02 — Game Architecture & System Design:** system boundaries, interfaces, architecture, state/event/data contracts, save/version/migration and engine adapters.
- **03 — Football Simulation & Match AI:** ball/player simulation, match runtime, individual/team/goalkeeper AI, football rules/referee, scenarios and telemetry.
- **04 — Football Data Intelligence:** UFDIS, source acquisition/provenance, parsing, validation, publication, run lifecycle, recovery and audit.
- **05 — Season Card & Player Database:** player/manager identity, seasonal profiles, card families/variants, inventory, artwork metadata and identity crosswalk.
- **07 — Unreal Engine & Match Presentation:** UE 5.9 environment/integration, build pipeline, actors, pitch/goal/ball/player representation, Blueprint, animation, camera, HUD and profiling.

Sessions **06 — Career Mode & Club Management**, **08 — Game UI/UX & Product Experience**, and **09 — QA, Integration & Acceptance** were explicitly not required to open initially. Their necessary work must be coordinated within the existing sessions for now. Do not create additional sessions or imply a separate chat exists without explicit owner approval.

The parallel-work plan must therefore assign work to the existing sessions, not invent new session numbers:
- AI Perception / match AI → Session 03, coordinated with Session 02 for architecture contracts.
- PSCIS / Player DNA / player-card data boundaries → Session 05, coordinated with Session 02; UFDIS ingestion/provenance → Session 04.
- Match rules/referee → Session 03.
- Match Presentation / Unreal integration → Session 07, with Session 02 architecture coordination; current local Unreal/VSS gates remain HOLD.
- Career Mode / Club Management → requirements and domain design coordinated through Sessions 01 and 02 until the owner authorizes opening Session 06.
- QA and acceptance requirements → coordinated by Session 01 and the relevant specialist; no new Session 09.

The continuity rule applies to specialist sessions: material results must be synchronized to this same canonical Master Handoff, directly only when authorized, otherwise supplied precisely to Session 01 for commit. Do not create competing handoffs or edit the same canonical document concurrently.

**Correction:** The previous suggestion to open Sessions 08/04/05/06 as separate chats is withdrawn where it conflicts with the approved register. Continue using the six existing sessions and their approved scopes.


## Section 199 — Parallel development execution plan using the approved six-session register

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control & Game Director  
**Status:** COORDINATION PLAN; design/research only unless a separate existing authorization applies.

### A. Organization and boundaries

Use only the six approved sessions: 01, 02, 03, 04, 05 and 07. Do not create Sessions 06, 08 or 09. Session 01 coordinates dependencies, review and integration. Sessions 02–05 may advance in parallel within their established scopes. Session 07 remains under all existing local Unreal/VSS HOLD restrictions; non-invasive design review does not authorize local Project/Engine/Git operations.

### B. First work package by session

- **02 — Game Architecture & System Design:** review system boundaries, interfaces, authoritative state/events, data contracts, save/version/migration rules and Unreal adapter boundaries. Deliverable: Architecture & Interface Gap Report, identifying canonical contracts, consumers, dependencies, unresolved decisions and compatibility risks.
- **03 — Football Simulation & Match AI:** prepare the AI Perception Scenario & Telemetry Specification linked to DOC-012 / DEC-021; separately inventory gameplay simulation and rules/referee requirements. Deliverable: scenario matrix with setup, legitimate/forbidden observations, expected qualitative behavior, telemetry, failure cases and acceptance evidence. Do not invent numeric thresholds pending prototype evidence.
- **04 — Football Data Intelligence:** review UFDIS source acquisition, provenance, parsing, validation, publication, run lifecycle, recovery and audit. Deliverable: UFDIS Pipeline & Data Quality Gap Report, including source-to-output lineage, failure/retry behavior, quality checks and unresolved policy decisions.
- **05 — Season Card & Player Database:** review player/manager identity, seasonal profiles, identity crosswalk, card families/variants, inventory and artwork metadata. Deliverable: Player Data & Season Card Schema Proposal, preserving stable identity vs season-specific profile boundaries and marking unapproved physical schema choices as open.
- **01 — Project Control:** coordinate Career Mode / Club Management requirements with Session 02, including season lifecycle, squads, fixtures, manager tenure, transfers, injuries, offline saves and migration. This does not create Session 06 or approve economy/monetization design.
- **07 — Unreal Engine & Match Presentation:** remain HOLD for VSS, copying, plugin acquisition, local Project/Engine/Git changes, Generate Project Files, UBT/UHT, BuildGraph, Build and Editor operations. Only non-invasive presentation/system design review may proceed if it does not conflict with existing stop instructions.

### C. Dependency order and parallelism

1. Sessions 02, 03, 04 and 05 start with independent document/evidence reviews in parallel; no implementation is implied.
2. Session 02 publishes a draft contract map early. Session 03 uses it for simulation/event boundaries; Sessions 04 and 05 coordinate source provenance and player identity/crosswalk boundaries without allowing either to redefine the other's ownership.
3. Session 03, 04 and 05 complete their domain specifications in parallel, recording unresolved cross-domain dependencies rather than blocking on every open question.
4. Session 01 integrates Career requirements and cross-session findings, checks contradictions against approved decisions and canonical docs, and submits any new product decisions for owner approval.
5. Session 07's technical track remains separately gated. Product design progress must not be represented as Unreal integration, playable runtime, test/CI PASS or acceptance.

### D. Handoff and collision controls

Each specialist reports objective, source documents/decision IDs, evidence vs assumptions, proposed changes, edge cases, dependencies, risks, acceptance evidence and unresolved decisions to Session 01. Do not edit the same canonical document concurrently or create competing handoffs. Project Control reconciles specialist outputs before updating canonical documents. Any implementation, repository feature-branch change, data import or local execution must follow its own existing authorization and review path. Do not weaken fail-closed or acceptance gates.

### E. Immediate next action

Issue the first work package to Sessions 02, 03, 04 and 05; ask each to begin with a read-only review of its canonical documents and return the specified draft report. Session 01 concurrently coordinates the Career requirements outline. Keep Session 07's technical HOLD unchanged.

**Decision:** Parallel design/research work proceeds through the existing approved sessions. First outputs are independent gap reports and specifications; integration and approval remain centralized in Session 01.


## Section 200 — Common assignment handoff issued for Sessions 02–05 and restricted Session 07

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control & Game Director  
**Status:** ASSIGNMENT PACKAGE PUBLISHED; design/research only. No implementation or local technical authorization added.

### A. Common handoff document

Published `docs/PARALLEL_WORKSTREAM_HANDOFF_2026-12-28.md` on the approved documentation branch. It is the common, copy-ready assignment package for Sessions 02, 03, 04, 05 and 07. It contains each session's mission, canonical reading list, scoped tasks, deliverables, boundaries/prohibitions, dependencies, reporting format and start sequence.

### B. Assignment summary

- **Session 02 — Game Architecture & System Design:** Architecture & Interface Gap Report; system responsibility map; draft state/event/data contract catalogue; dependency and compatibility risk register. Coordinate contract boundaries with 03, 04 and 05.
- **Session 03 — Football Simulation & Match AI:** AI Perception Scenario & Telemetry Specification linked to DOC-012 / DEC-021; Match Rules & Referee Requirements Matrix; qualitative scenario/acceptance evidence. No invented numeric perception or AI parameters.
- **Session 04 — Football Data Intelligence:** UFDIS Pipeline & Data Quality Gap Report; source-to-publication lifecycle; provenance/validation proposal; failure/recovery and audit checklist. Locate canonical UFDIS documents from repository index; no guessed filenames or data import.
- **Session 05 — Season Card & Player Database:** logical Player Data & Season Card Schema Proposal; PSCIS entity/lifecycle map; Player DNA attribute dictionary template; identity crosswalk and invariant proposal. Preserve stable identity / seasonal profile / card variant / inventory boundaries.
- **Session 07 — Unreal Engine & Match Presentation:** design-only Match Presentation Design Review may proceed if non-invasive. VSS, copy, plugin acquisition, local Project/Engine/Git changes, Generate Project Files, UBT/UHT, BuildGraph, Build, Editor and runtime operations remain HOLD / prohibited absent new explicit owner authorization.
- **Session 01:** Career Mode / Club Management requirements coordination, dependency resolution, cross-session review and canonical integration.

### C. Execution order

Sessions 02–05 start independent read-only reviews in parallel. Session 02 sends an early contract/dependency map. Sessions 03–05 continue domain specifications while recording unresolved dependencies. Session 07 remains technically held. Session 01 consolidates all outputs and raises new decisions for owner approval.

### D. Reporting and governance

All sessions use the report format in the common handoff: scope, canonical sources, evidence vs inference vs proposal, actual deliverables, dependencies, risks, owner decisions and next action. Specialists return material to Session 01; do not concurrently edit canonical documents or create competing handoffs. This package does not authorize production code, feature-branch changes, data import, local operations, PR merge, main changes, Unreal build/runtime or acceptance. Existing fail-closed and evidence gates remain intact.

### E. GitHub publication evidence

- Common handoff path: `docs/PARALLEL_WORKSTREAM_HANDOFF_2026-12-28.md`.
- Common handoff creation commit: `9687bd1431aa30cbe3381d192bea6950866238fd`.
- Master Handoff updated using the latest fetched blob SHA; fetch-back verification required before reporting success.

**Next action:** Owner uses the common handoff link to assign the respective section to existing Sessions 02, 03, 04, 05 and 07. Session 01 receives each report and performs integration. No new sessions are opened.


## Section 201 — Session 05 workstream accepted and baseline review started

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 05 — Season Card & Player Database  
**Status:** READ-ONLY BASELINE REVIEW STARTED; no schema implementation or canonical domain-document edits.

### A. Assignment accepted

Session 05 accepts the common assignment in `docs/PARALLEL_WORKSTREAM_HANDOFF_2026-12-28.md`. Scope: logical Player Data & Season Card Schema Proposal; PSCIS entity/lifecycle boundaries; Player DNA attribute-dictionary template and open-definition register; identity crosswalk, duplicate-resolution, provenance and invariant proposals; relevant Manager identity/profile/tenure boundaries; card-artwork metadata and rights separation. Coordination points: Session 02 (architecture/contracts), Session 04 (source provenance/identity crosswalk), Session 03 (DNA consumption semantics). All outputs remain draft/proposal until reviewed and approved.

### B. Canonical sources read in this kickoff

- `docs/PROJECT_CONTROL_CONTINUITY_RULES.md`: mandatory continuity and GitHub synchronization rules; specialists supply precise material to Session 01 unless directly authorized to edit canonical files.
- `docs/PSCIS_PLAYER_DNA.md` (DOC-011 v1.0.1): DEC-018 four-layer PSCIS; DEC-019 nine-group Player DNA taxonomy; DEC-020 Bronze/Silver/Gold specialty tiers; detailed attributes and quantitative effects remain open.
- `docs/DATA_MODEL.md` (DOC-004 v1.0.5): opaque stable internal IDs; player identity separated from season profile; shared CardVariant with XOR player/manager season-profile reference; CardInventory belongs to one SaveProfile; physical schema choices remain open.
- `docs/AI_NHAN_THUC_CAU_THU.md` (DOC-012 v1.0.1): Player DNA is one input to perception/decision/action; runtime MatchState and causal errors must not be conflated with season baseline.
- `docs/SO_DANG_KY_QUYET_DINH.md` (QLDA-002 v1.0.3): DEC-018 through DEC-020 approved; DEC-024 prioritizes verified data for five named leagues in 2026/27; DEC-025 establishes SS 26/27 as the initial card season; DEC-027 preserves unresolved overlap between ATTR_TECH_02 and ATTR_BALL_01 without independent scoring until evidence.
- Common workstream handoff and Master Handoff Sections 198–200.

### C. Initial baseline constraints recorded

1. Preserve the chain Player identity → Player Season Profile → Card Variant → Card Inventory; do not merge these entities or make card issuance create a new Player.
2. Keep Player and Manager identities stable; season/competition profiles and Manager Tenure are separately identified historical records.
3. Keep the shared CardVariant player/manager target XOR invariant and SaveProfile ownership of each inventory instance.
4. Treat the nine DNA groups as approved taxonomy only. Attribute definitions, units/scales, source/evidence, missingness, confidence, versioning and measurement semantics need explicit dictionary entries.
5. DOC-004 records AUD-002 logical additions through workbook V2.1: PlayerSeasonProfile/PlayerAttributeValue baseline; sparse PlayerCompetitionProfile deltas; MatchState runtime values; separate InjuryRiskProfile; sparse foot/action overrides; evidence/provenance entities; gameplay bindings default-off pending gates. The 88-attribute mapping and sheets 36–38 are referenced but have not yet been independently inspected in this kickoff.
6. DEC-027 must be preserved: ATTR_TECH_02 and ATTR_BALL_01 remain distinct source rows with unresolved overlap; no independent score/gameplay binding until controlled evidence.
7. No UUIDv7/ULID choice, SQL types, indexes, DDL, OVR formula, attribute weights, production schema, real-player data import or unverified likeness rights are authorized by this assignment.

### D. Next action

Continue read-only inspection of the latest Master Handoff and the referenced AUD-002/DOC-016 workbooks and related decision evidence; then produce the logical entity/relationship and lifecycle proposal, attribute dictionary template, identity-resolution/provenance rules, invariant/test matrix, dependency register and unresolved-decision list. Send the complete draft to Session 01 for reconciliation; do not edit canonical domain documents concurrently.


## Section 202 — Owner confirms parallel workstreams have been launched

**Date:** 2026-12-28 (UTC+7)  
**Status:** USER-REPORTED EXECUTION UPDATE; deliverables not yet verified.

The project owner confirms that four new working sessions have been created for the approved specialist roles (Sessions 02, 03, 04 and 05) and that Session 07's assignment has been updated using the common parallel-work handoff. This supersedes the earlier assumption that the owner still needed to create/open those four work sessions. No additional session numbers or roles are authorized by this confirmation.

### Current coordination state
- Sessions 02–05: launched by the owner; each is expected to execute the work package in `docs/PARALLEL_WORKSTREAM_HANDOFF_2026-12-28.md`. Actual progress and deliverables remain unverified until returned.
- Session 07: owner reports its task has been updated. Technical HOLD restrictions remain unchanged; only the design-only Match Presentation scope is available under the handoff.
- Session 01: await specialist reports, reconcile cross-session contracts and risks, coordinate Career Mode requirements, and maintain the canonical Master Handoff.

### Next action
As reports arrive, record each session's actual deliverable, source/decision references, evidence vs proposal, dependencies, unresolved decisions and next step. Do not mark any workstream complete based solely on launch or assignment.



## Section 203 — Workstream control plan and Session 01 technical recovery focus

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control & Game Director  
**Status:** CONTROL PLAN SET; specialist execution remains pending evidence.

### A. Workstream control matrix

| Session | Mission / scope | Required deliverables | Control gate |
|---|---|---|---|
| 01 — Project Control | Career Mode / Club Management requirements; cross-session coordination; technical issue register and integration | Career Mode Requirements; Integration & Decision Log; Technical Issue Register | Maintain owner decisions, dependencies, evidence and next action; integrate only reviewed outputs |
| 02 — Architecture | System boundaries, authoritative state, interfaces, data/event contracts, offline save/version/migration, Unreal adapters | Architecture & Interface Gap Report; Responsibility Map; draft Contract Catalogue; Dependency Register | Early architecture/contract map first, then complete gap report |
| 03 — Simulation & Match AI | AI perception, scenario/telemetry, match rules and referee requirements | Perception Scenario Matrix; Telemetry Specification; Match Rules & Referee Requirements Matrix | Preserve DEC-021; distinguish approved principles from unvalidated parameters |
| 04 — Football Data Intelligence | UFDIS acquisition-to-publication lifecycle, provenance, parsing, normalization, validation, audit, retry/recovery | UFDIS Pipeline & Data Quality Gap Report; Provenance/Validation Proposal; Failure & Recovery Matrix | Locate canonical UFDIS sources; no guessed document names or data import |
| 05 — Player Data & Season Card | PSCIS logical model, Player/Manager identity and seasonal profiles, DNA dictionary, card lifecycle, crosswalk, rights metadata | Player Data & Season Card Schema Proposal; Attribute Dictionary Template; Invariant/Test Matrix | Preserve approved entity boundaries and DEC-027; no physical schema or gameplay binding assumptions |
| 07 — Unreal & Match Presentation | Design-only camera/HUD/animation/replay/broadcast and telemetry dependency review | Match Presentation Design Review; Camera/HUD State Map; Presentation Dependency List | Design-only; all technical HOLD restrictions remain active |

### B. Common review gates

- **K0 — Baseline:** identify canonical sources, versions, decision IDs and scope.
- **K1 — Gap report:** enumerate issues with evidence, impact, severity and dependencies.
- **K2 — Proposal:** provide a traceable proposal; label approved facts, assumptions, options and decisions still requiring owner approval.
- **K3 — Cross-review:** check contract compatibility and contradictions with dependent sessions.
- **K4 — Integration:** Session 01 reconciles outputs, updates decision/dependency registers and escalates owner decisions.

A session is not complete merely because it has started or submitted a status message. Completion requires the named deliverable, source traceability, evidence/proposal separation, unresolved items and next action. Specialist sessions return drafts to Session 01; no parallel edits to canonical documents unless separately authorized.

### C. Dependency and reporting cadence

1. Session 02 sends its preliminary responsibility/contract/dependency map to Sessions 01, 03, 04 and 05 as soon as it is supportable.
2. Sessions 03, 04 and 05 continue independent domain analysis in parallel and record unresolved architecture dependencies rather than waiting for every answer.
3. Session 07 may complete only its non-invasive design review; it must not perform VSS, copy, plugin, local Project/Engine/Git, Generate Project Files, UBT/UHT, BuildGraph, Build, Editor or runtime actions.
4. Each specialist report to Session 01 must state: status; sources/versions/decision IDs; deliverable links or complete content; evidence vs inference vs proposal; dependencies; risks; owner decisions; next action.
5. Session 01 maintains a single tracker with per-session states: NOT STARTED / BASELINE REVIEW / DRAFT IN PROGRESS / SUBMITTED / CROSS-REVIEW / INTEGRATED. Status changes require an actual report or artifact.

### D. Session 01 returns to legacy technical issue recovery

Session 01 will resume the previously open Unreal technical blocker as a separate controlled track, without displacing workstream integration:

- **First technical target:** diagnose the prior UE 5.9 Development_Editor RulesError concerning the `VisualStudioTools` module/rules assembly and establish a source-backed remediation proposal.
- **Separate issues:** record the other previously observed Unreal build errors independently; do not assume they share the same root cause.
- **Evidence-first:** distinguish known facts, hypotheses, source-level analysis, proposed options and actions that have actually been tested. Do not claim the blocker fixed without a newly authorized exact-HEAD validation.
- **Current authorization boundary:** Gate 1B remains FAILED/CLOSED and its one-time build authorization is consumed. No build retry, UBT/UHT, BuildGraph, Generate Project Files, Editor/runtime operation, plugin install/configuration, local Project/Engine/Git modification or replacement of Rules DLL is authorized.
- **VSS remains STOPPED:** no further VSS queries or operations, shadow creation/read/exposure/deletion, shadow-storage changes, service changes, Robocopy or Project/Engine copy. Gate A evidence remains insufficient; Gate B failed; Gate C and snapshot creation are not approved.
- **Preservation:** keep the existing Project and Engine paths and dirty Git working tree unchanged. Any future test or remediation requiring local mutation must first receive explicit owner authorization with scope, rollback and evidence plan.

### E. Next actions

- Sessions 02–05 and 07: execute their assigned deliverables and return evidence-backed reports to Session 01.
- Session 01: maintain the tracker; start read-only/source-level analysis of the VisualStudioTools RulesError and keep other legacy blockers separately registered; continue Career Mode requirements and cross-session integration.
- No PR merge, main change, local technical operation or acceptance claim is authorized by this control plan.


## Section 204 — Session 05 execution alignment with parallel workstream gates

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 05 — Player Data & Schema Proposal  
**Status:** ACCEPTED; READ-ONLY DOMAIN REVIEW CONTINUES.

Session 05 acknowledges the project-wide workstream matrix, the K0–K4 completion gates, and the dependency order recorded in Section 203 and reiterated by Project Control. Its three required deliverables remain: (1) Player Data & Season Card Schema Proposal; (2) Attribute Dictionary Template; and (3) Invariant/Test Matrix.

Execution sequence:
- **K0:** verify canonical sources, versions, and applicable approved decisions before drafting.
- **K1:** document evidence-backed gaps, impact/severity, and dependencies.
- **K2:** prepare traceable proposals while separating approved facts, assumptions, options, and owner decisions still required.
- **K3:** cross-review contracts and contradictions with Sessions 02, 03, and 04.
- **K4:** submit the reviewed package to Session 01 for integration and owner-decision tracking.

Session 05 proceeds in parallel with Session 02; it will not block independent domain analysis while awaiting the architecture report. Unresolved interface questions will be explicitly logged as dependencies/assumptions and revisited during cross-review. Session 05 remains within its design/proposal scope: no physical schema implementation, gameplay/OVR binding activation, canonical domain-document edits, or unapproved data/rights decisions.

This alignment does not mark any gate or deliverable complete. Current status remains READ-ONLY DOMAIN REVIEW / DRAFT NOT YET SUBMITTED.


## Section 204 — UE 5.9 VisualStudioTools RulesError: source-level diagnosis

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control & Game Director  
**Status:** READ-ONLY SOURCE ANALYSIS; root-cause hypothesis high-confidence but not yet locally verified; no remediation or build authorized.

### A. Confirmed source facts

1. The prior one-time UE 5.9 Development_Editor attempt stopped at a UBT RulesError before normal FootballSim C++ compilation. Exact message: UBT expected a module rules type named `VisualStudioTools` in `UE5Rules`.
2. Microsoft `vc-ue-extensions` tag/commit `f4d0df48bc327827b3827ffbe798c11bc0a97fd8` (v2.8) was inspected directly:
   - `VisualStudioTools.uplugin` declares module name `VisualStudioTools`, Type `Editor`, Win64.
   - `Source/VisualStudioTools/VisualStudioTools.Build.cs` declares `public class VisualStudioTools : ModuleRules`.
   - The module descriptor name and ModuleRules class name therefore match in this exact source.
   - v2.8 descriptor says `Installed: false`, `EnabledByDefault: true`, `bExplicitlyLoaded: true`.
3. Microsoft troubleshooting documentation describes the plugin's purpose as Visual Studio invoking the plugin through Unreal Editor commandlet mode; it documents the Editor target and plugin enablement requirements. It does not identify the current RulesError as a Visual Studio component-installation problem.
4. Epic UE 5.9 documentation says modules are declared by `.Build.cs` classes deriving from `ModuleRules`; project plugins with source/`.Build.cs` are compiled by UBT as game-project dependencies.
5. The fetched committed `FootballSim.uproject` on `integration/gameplay-runtime-reconcile-20261224` (blob `2f77459d116b56cf12bb45af3f1acfbbebaacbd4`) does not contain a Plugins reference. This is the repository-tracked file at that ref only; the owner's local working copy was previously reported as modified to enable VisualStudioTools and must remain untouched. Do not treat the fetched committed version as proof of the current dirty local file.

### B. Leading root-cause hypothesis

**High-confidence hypothesis, not yet proven by direct inspection of the local Rules DLL/manifest:** the plugin is discovered as an Engine plugin under `F:\UE_5.9\Engine\Plugins\VisualStudioTools`, so UBT attempts to resolve its `Build.cs` type through the Engine Rules Assembly (`UE5Rules`). The Engine is an Installed Build. Prior evidence says UBT skipped recompilation of the installed `UE5Rules.dll` ("File is installed"), while the plugin's Build.cs being listed in a generated project file does not prove the compiled `UE5Rules.dll` contains the class. If the precompiled Engine Rules Assembly/manifest predates this externally added plugin, UBT cannot instantiate `VisualStudioTools : ModuleRules` and emits the observed RulesError.

This explains the exact assembly name in the error and is consistent with the earlier source-level observation that the Engine plugin's Build.cs appeared in generated `UE5Rules.csproj` but actual inclusion in the compiled DLL was not established.

### C. Candidate remediation paths — analysis only

- **D — project-scope plugin override (preferred low-impact candidate for a future isolated test):** place a complete v2.8 plugin source copy under the project's `Plugins/VisualStudioTools` so UBT discovers it at project scope and compiles its rules with project rules, while the project plugin overrides the same-name Engine plugin. Epic documents project plugin source compilation; community reports document same-name project plugin precedence. This remains untested for this exact UE 5.9 / VisualStudioTools combination. Do not copy or edit local files until explicitly authorized. Validate the full plugin descriptor, all modules, plugin dependencies, target platform restrictions, and which physical plugin path UBT actually selected.
- **A — clean UE 5.9 Installed Build with the plugin included when building the Engine:** structurally correct Engine-scope solution, but materially more expensive; plan-only and not authorized.
- **B — full source Engine build:** fallback if Installed Build cannot be produced; plan-only and not authorized.
- **C — replace/patch installed Engine Rules DLL:** not preferred; high integrity/rollback risk and not authorized.
- Do not assume changing `Installed` in the plugin descriptor, renaming module/class, disabling the plugin, moving it to Marketplace, or deleting the Engine copy is a safe fix without source evidence and a controlled test.

### D. Remaining verification gaps

1. Directly inspect `UE5RulesManifest.json` and the actual `UE5Rules.dll` to establish whether the `VisualStudioTools` Build.cs source/class is absent; this has not been verified.
2. Establish exactly which plugin descriptor path UBT selected in the failed run and whether the Engine plugin was the selected copy.
3. Verify the project-scope override behavior for this exact UE 5.9 Installed Build without changing the live Project/Engine.
4. After the RulesError is cleared, separately test whether v2.8's C++ source compiles against this UE 5.9 build. PR #70 only describes a fix for UE 5.8's removed generated-header include; it does not certify the full UE 5.9 compatibility matrix.
5. Keep other previously observed build errors (UnrealCanvasApp, unsupported test modules, LiveLinkHub Access denied) as separate issues; no common root cause established.

### E. Authorization and preservation

- Gate 1B remains FAILED/CLOSED; the prior one-time build authorization is consumed. No retry.
- VSS remains STOPPED. No VSS query or snapshot operation, Project/Engine copy, Robocopy, plugin download/install/configuration, local Project/Engine/Git change, Generate Project Files, UBT/UHT, BuildGraph, Build, Editor or runtime operation.
- Preserve current dirty working tree and the local modified `FootballSim.uproject`; do not restore, clean, stash, overwrite or commit it.
- Any future isolated project-scope test or Installed Build work requires explicit owner authorization, exact scope, separate test location, rollback plan and evidence requirements.

### F. Source references reviewed

- Microsoft v2.8 source tag: https://github.com/microsoft/vc-ue-extensions/tree/f4d0df48bc327827b3827ffbe798c11bc0a97fd8
- Microsoft v2.8 `VisualStudioTools.Build.cs`: https://github.com/microsoft/vc-ue-extensions/blob/f4d0df48bc327827b3827ffbe798c11bc0a97fd8/Source/VisualStudioTools/VisualStudioTools.Build.cs
- Microsoft v2.8 plugin descriptor: https://github.com/microsoft/vc-ue-extensions/blob/f4d0df48bc327827b3827ffbe798c11bc0a97fd8/VisualStudioTools.uplugin
- Microsoft troubleshooting: https://github.com/microsoft/vc-ue-extensions/blob/f4d0df48bc327827b3827ffbe798c11bc0a97fd8/Docs/Troubleshooting.md
- Epic UE 5.9 plugin documentation: https://dev.epicgames.com/documentation/unreal-engine/plugins-in-unreal-engine?application_version=5.9
- Epic UE 5.9 module properties: https://dev.epicgames.com/documentation/unreal-engine/module-properties-in-unreal-engine?application_version=5.9
- Microsoft PR #70 (UE 5.8 generated-header compatibility fix): https://github.com/microsoft/vc-ue-extensions/pull/70

**Next action:** continue read-only analysis of the Installed Build RulesAssembly lifecycle and exact UE 5.9 project-vs-engine plugin selection. No local remediation is executed or claimed.


## Section 205 — Reconciliation of Session 07's prior UE 5.9 investigation; restore exact continuation point

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control & Game Director  
**Status:** PRIOR SESSION 07 RESEARCH RE-READ; no new local operation; all holds preserved.

### A. Correction to Session 01's immediately preceding response

Session 01 previously repeated basic inspection of the Microsoft v2.8 plugin descriptor/Build.cs and described Project-scope override as the preferred next path without first reconciling Session 07's much deeper Sections 184–195. That response was incomplete and its recommendation overstated the current state. The v2.8 name/class match was already known and does not move the investigation forward. This section restores the actual continuation point; it does not erase prior history.

### B. What Session 07 had already established

1. **Sections 184–188 — evidence qualification and UBT scope:** Community reports show similar VisualStudioTools RulesError and inconsistent workarounds; they are not authoritative proof. Session 07 corrected the earlier simplistic assumption that a Project plugin copy necessarily bypasses Engine rules. It separated UBT session ordering from per-target Rules Assembly selection and required exact UE 5.9 source inspection.
2. **Section 189 — exact UE 5.9 source pin:** Epic source commit `7b39cf63171ea29a66955ed5fb61c9861cf92a9f` maps to CL 61469031. Exact `RulesCompiler.cs` and `ProjectFileGenerator.cs` were inspected. Engine Rules Assembly is created as the parent before Project Rules Assembly; the ordinary Engine Rules DLL path is `<EngineRoot>/Intermediate/Build/BuildRules/UE5Rules.dll`; Project Rules DLL path is `<ProjectRoot>/Intermediate/Build/BuildRules/<ProjectFileBaseName>ModuleRules.dll`. This alone does not prove eager type resolution.
3. **Section 190 — Marketplace route:** Marketplace plugins are assigned to a separate `MarketplaceRules.dll`, but ordinary Engine Rules Assembly is created first. On an Installed Engine, dynamic compilation may be skipped for installed output paths. Local MarketplaceRules.dll existence/content was not inspected. Marketplace placement is therefore conditional, not a standalone fix.
4. **Section 191 — direct project-target shadowing:** Exact `RulesAssembly.cs`, `Plugins.cs` and `UEBuildTarget.cs` inspection refined Section 189. RulesAssembly construction does not eagerly resolve every plugin module type. For a direct project target, Project plugin priority outranks Engine plugin on a same-name collision; the Project Rules Assembly's local module mapping takes precedence over the parent. Therefore Project-scope shadowing is a source-supported candidate for a direct FootballSimEditor target, but is untested and does not prove the historical failed invocation selected that path.
5. **Sections 193–194 — Generate Project Files is a separate gate:** Default project-file generation can enumerate Engine targets using Engine Rules Assembly without the Project child override. `-NoIntelliSense` may skip the later Engine-target IntelliSense module enumeration path, but it does not skip Engine Rules Assembly construction or all Engine rules work. It reduces IntelliSense metadata and is only an untested mitigation candidate. The exact stage of the historical local Generate Project Files failure is not established.
6. **Section 192 — source candidate:** Microsoft commit `eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98` is the post-v2.8 UE5.8 header-fix pin; it changes the relevant include, while the plugin descriptor and both Build.cs files remain identical to v2.8. UE 5.9 CL 61469031 C++ compatibility is still unverified. The v2.8 tag alone does not prove local plugin payload identity.
7. **Section 195 — Option D runbook:** Option D was selected as the experimental direction, but only a plan exists. Its required isolated layout, pinned source, hash evidence, one-attempt gates and exact report format are documented. Gate 0 copy, Gate 1 source acquisition/copy, Gate 2 direct target build, Gate 3 project-file generation and Gate 4 promotion each require separate owner approval. None is authorized.
8. **Section 196 — VSS:** Session 07's earlier read-only findings were reconciled. VSS remains STOPPED; snapshot feasibility and application-consistency are not established. No further VSS query or operation is permitted.

### C. Exact current position

| Item | Current state |
|---|---|
| Root cause of original RulesError | Strongly suspected stale/missing plugin ModuleRules type in Installed Engine Rules Assembly, but historical loaded DLL/path is not proven |
| Exact UE 5.9 UBT source analysis | Completed through pinned CL 61469031 source for RulesCompiler, RulesAssembly, Plugins, UEBuildTarget and ProjectFileGenerator |
| Direct FootballSimEditor Project-scope shadow | Source-supported candidate; not tested |
| Default Generate Project Files with IntelliSense | Project-scope duplicate alone not proven sufficient; separate Engine-target path remains |
| `-NoIntelliSense` | Narrow source-supported mitigation candidate; not tested; reduced IntelliSense metadata |
| Marketplace placement | Conditional path; not approved and not established for current Installed Engine |
| Microsoft plugin source | Candidate commit `eaa20e73...`; UE 5.9 C++ compatibility unverified |
| Option D runbook | Prepared in Section 195; plan only |
| Gate 1B | FAILED/CLOSED; one-time build authorization consumed |
| VSS / copy / local project-engine changes | STOPPED / NOT AUTHORIZED |

### D. Correct continuation sequence for Session 01

1. Do not repeat generic plugin descriptor/Build.cs inspection; it is already complete.
2. Reconcile the actual historical failing command/log, if that evidence already exists in the repository or prior handoff, against the exact UE 5.9 source call paths. Do not ask the owner to repeat evidence already recorded.
3. Review the Session 07 Section 195 runbook for any read-only preflight evidence already gathered. Clearly separate completed read-only evidence from the unapproved copy/build gates.
4. If the runbook's read-only prerequisites are complete, prepare a decision-ready approval request for Gate 0 only, stating exact storage estimate, destination, copy scope, hash/rollback evidence and the fact that no plugin source acquisition or build is included. Do not create the copy before approval.
5. Keep Gate 1, Gate 2, Gate 3 and Gate 4 separate. A Gate 2 success cannot imply Gate 3 success; `-NoIntelliSense` trade-off requires explicit acceptance.
6. Keep Option A (fresh UE 5.9 Installed Build with plugin source integrated before Rules Assembly generation) as a higher-cost fallback; Option B source Engine build is further fallback; Option C installed Rules DLL replacement remains rejected/not preferred.
7. No local action, VSS operation, copy, plugin acquisition, project/Engine modification, Generate Project Files, UBT/UHT, BuildGraph, Build, Editor/runtime test or Gate 1B retry is authorized by this reconciliation.

**Next action:** establish whether the read-only preflight evidence in Section 195 has already been completed and whether Gate 0 can be presented for owner approval. Do not restart the technical investigation from the v2.8 Build.cs check.


## Section 205 — Session 05 K0 baseline verification and initial K1 findings

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 05 — Player Data & Schema Proposal  
**Status:** K0 DOCUMENT BASELINE VERIFIED WITH SOURCE-ARTIFACT CAVEAT; K1 INITIAL GAP REGISTER OPEN.

### K0 — canonical sources and approved decisions verified

Read-only review on `docs/project-control-master-handoff-20261226` verified:
- DOC-003 `docs/TECHNICAL_ARCHITECTURE.md` v1.0.3; DOC-004 `docs/DATA_MODEL.md` v1.0.5; DOC-011 `docs/PSCIS_PLAYER_DNA.md` v1.0.1; DOC-012 `docs/AI_NHAN_THUC_CAU_THU.md` v1.0.1; QLDA-002 `docs/SO_DANG_KY_QUYET_DINH.md` v1.0.3.
- Assignment and gates: `docs/PARALLEL_WORKSTREAM_HANDOFF_2026-12-28.md` §5 and the common K0–K4 plan in Master Handoff §203.
- AUD-002 source review: `docs/AUD_002_RA_SOAT_TU_DIEN_THUOC_TINH_PLAYER_DNA.md` (DOC-016; front-matter says v1.14.0 while document metadata says v1.13.0, a version-label discrepancy to reconcile); DOC-017 through DOC-059 and DOC-067 through DOC-074 were reviewed for coverage, measurement, overlap, validator and typed-extension status.
- Artwork/presentation boundary: DOC-095 v1.0.0, DOC-096 v1.0.0, DOC-097 v1.0.0, DOC-098 v1.0.0 and DOC-099 v1.1.0.

Approved baseline preserved: DEC-018 PSCIS four layers; DEC-019 nine Player DNA groups; DEC-020 Bronze/Silver/Gold specialty principle; DEC-021 perception-limited AI; DEC-024 five-league 2026/27 data-verification priority; DEC-025 SS 26/27 initial card season; DEC-027 interim hold for separate scoring/binding of ATTR_TECH_02 and ATTR_BALL_01. DEC-003/004/005 govern Manager identity, Manager Season Profile and Manager Tenure. DOC-004 Q-001..Q-007 remain conceptual approval only; physical key/type/index/DDL/migration decisions remain open.

### Source-artifact caveat

Repository directory inspection found DOC-016 and the supporting DOC-017..074 reports plus machine-readable CSV staging/backlog files, but did not find the referenced AUD-002 V2.1/V2.2 XLSX binary or an independently accessible DOC-016 workbook attachment in this branch. DOC-017/049 record prior direct structural inspection of V2.1; DOC-058/072 explicitly state that V2.2 binary was not independently re-opened. Accordingly, Session 05 treats the documentary audit as evidence of prior inspection, not as a fresh binary re-audit. The CSV registry is staging-only, not a substitute for the workbook. The DOC-016 front-matter version mismatch is also recorded for reconciliation.

### K1 — initial evidence-backed gaps

1. **PSCIS logical-to-physical boundary:** four-layer model and conceptual storage mapping exist, but production PK/FK/check/unique/index/DDL, migration, import and DB integration/concurrency evidence remain absent. Impact: high; dependency: Session 02 architecture/persistence contracts.
2. **Player DNA contract readiness:** 88/88 source IDs/mapping/trace align structurally, but DOC-017/049 report only six pilot validators (6/88), 0/88 empirical validation, and no production DDL. DOC-019 identifies 53/88 generic/underspecified measurement rows. Impact: high; dependencies: Sessions 03 (consumer semantics) and 04 (provenance/validation).
3. **Measurement component authority:** DOC-018 registry remains staging, not a validated contract; do not mint formal measure IDs from generic descriptions. DOC-035..049 are candidate construct-boundary reviews, not empirical approval. Impact: high; dependency: domain/measurement review and Session 03.
4. **TECH_02/BALL_01:** preserve DEC-027 hold; no split/merge/reclassification, separate score, OVR contribution or gameplay binding without new controlled evidence and owner approval. Impact: critical for first-touch data semantics; dependencies: Session 03 and measurement review.
5. **Manager lifecycle:** identity, tenure and season-profile entities are conceptually approved, but multi-club same-season handling, profile-to-tenure cardinality, temporal overlap and detailed tactical-profile dictionary remain open. Impact: medium-high; dependency: Session 02 contracts and Session 01 Career/Club Management.
6. **Card ownership/lifecycle:** CardVariant shared Player/Manager model with profile-reference XOR and CardInventory ownership by exactly one SaveProfile are conceptual constraints; duplicate handling, acquisition provenance, status transitions, transfer/consume/discard and uniqueness semantics are not fully specified. Impact: high; dependencies: Session 02 save/application boundaries and Session 01 economy/Career integration.
7. **Artwork metadata vs rights:** DOC-095 and DOC-099 define presentation asset identity/provenance and prototype review rules; artwork is not player identity or simulation data. Keep source/provenance metadata separate from any legal/licensing decision. DOC-099 states no rights-clearance gate for the current personal prototype; do not reinterpret that as a legal conclusion or invent licensing fields as blockers. Impact: medium; dependency: Session 02 asset-service boundary.
8. **Version/source governance:** DOC-016 header version mismatch and absent current XLSX binary prevent a clean source-version lock for every measurement row. Impact: medium-high; dependency: Session 04/source artifact custody and Project Control.

### Next action

Continue K1 by converting the above into a severity/evidence/dependency register, then draft the logical schema and lifecycle tables, attribute dictionary template, identity crosswalk/duplicate-resolution proposal and invariant/test matrix. Keep all proposed details explicitly unapproved. Request the canonical AUD-002 V2.2 workbook (and the authoritative DOC-016 version decision) from Session 01 if direct row-level re-audit is required. No canonical domain document or workbook has been modified.

## Section 206 — Option D Gate 0 preflight readiness assessment

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control & Game Director  
**Mode:** GitHub handoff review and evidence reconciliation only; no local inspection or file operation.

### A. Assessment result

**Gate 0 is NOT READY for an execution approval request yet.** Section 195 defines the preflight evidence required before Gate 0. The current canonical handoff contains some historical identity/capacity facts, but not a complete, current, auditable preflight package. No Gate 0 copy authorization is inferred.

### B. Preflight checklist

| Required evidence from Section 195 | Evidence currently recorded | Assessment |
|---|---|---|
| Original project path and project identity | F:\\Football-Simulation-Game; prior record says dirty working tree | Known historically; no fresh preflight snapshot |
| Git branch, exact HEAD and dirty status | Branch integration/gameplay-runtime-reconcile-20261224; HEAD 615495a15ac356f9ed145169a85cb9e97fb1cbc7; dirty status and untracked files recorded | Useful baseline, but must be confirmed current before copy |
| Project descriptor and relevant plugin-directory inventory/hash | Local FootballSim.uproject previously reported modified; no complete Gate 0 before-hash inventory in Sections 195–205 | Missing |
| Engine identity from F:\\UE_5.9\\Engine\\Build\\Build.version | UE 5.9.0 / CL 61469031 / Installed Build marker UE5_9 recorded in prior Gate 0 discovery | Historical evidence; exact Build.version fields and current hash not reproduced in Section 195 |
| Destination-volume free space | F: previously reported 110,253,936,640 bytes (~102.67 GiB) free | Historical only; no fresh measurement |
| Actual project folder size and copy estimate | Prior Gate 0 record reports project approximately 971.5 MiB | Historical estimate; exclusions/inclusions and current size not reconciled |
| Exact Microsoft source commit identity | Candidate eaa20e73d1ba2f5ffa5c32cea063e3213c68ed98 reviewed and pinned in Sections 192/183 | Source identity established; acquisition is Gate 1, not part of Gate 0 |
| Existing solution/project-generation entry point | Prior local notes mention .slnx and .sln/generation uncertainty; no verified read-only determination whether an existing solution can support Gate 2 without generation | Missing |
| Destination collision check | Proposed root F:\\PL_OptionD_Test\\ only; no confirmation that it is absent | Missing; do not create or overwrite |

### C. Scope and storage interpretation

- Gate 0 is project-copy-only. It must not include plugin source acquisition, plugin placement, descriptor edits, project generation, UBT/UHT or Build.
- The reported project size (~971.5 MiB) is much smaller than the reported free space (~102.67 GiB), so a project-only copy appears plausible by rough arithmetic. This is not an execution-grade capacity guarantee because the measurements are historical, the exact copy scope (including .git, .vs, untracked files and generated artifacts) is not reconciled, and the destination may have changed.
- The large Installed Build / source Engine storage concerns in Sections 182–183 apply to Options A/B, not directly to the Gate 0 project-only copy. Do not conflate the two budgets.
- Gate 0 must preserve the dirty working tree exactly in the copy; no clean checkout, reset, stash, restore, or selective omission of .vs/.suo is permitted by this runbook. If the copy method cannot preserve all relevant source and metadata safely, stop and revise the runbook before approval.

### D. Authorization reconciliation

- Section 195 permits planning and read-only preflight evidence gathering only, with each execution gate separately approved.
- Later stop instructions and Sections 196/203 preserve the broader HOLD: no VSS, snapshot, copy, Robocopy, Project/Engine/Git modification, plugin acquisition, project generation, UBT/UHT, BuildGraph, Build, Editor or runtime operation.
- This assessment is based on existing GitHub records only. It does not perform or authorize fresh local inspection.
- Gate 0 copy creation remains NOT AUTHORIZED. Gate 1 plugin source acquisition/copy remains NOT AUTHORIZED. Gates 2 and 3 remain NOT AUTHORIZED. Gate 1B remains FAILED/CLOSED and cannot be reused.

### E. Next decision-ready step

Before asking the owner to approve Gate 0, obtain a narrowly scoped, read-only preflight report through an explicitly authorized channel, covering only:
1. Current project path, branch/HEAD/dirty status, descriptor hash and relevant plugin inventory/hash.
2. Current Engine Build.version fields and marker identity.
3. Current destination-volume free space, actual project-copy scope size, and whether F:\\PL_OptionD_Test\\ already exists.
4. Whether an existing solution can be used for a direct target test without Generate Project Files; inspect paths only, do not launch tools.
5. Exact proposed copy method and verification manifest, including preservation of dirty/untracked files and original before/after hashes.

If read-only local preflight is not separately authorized, stop here and request only that limited authorization; do not jump to Gate 0 execution.

**Gate 0 readiness:** NOT READY — PREFLIGHT GAPS REMAIN.  
**Gate 0 execution:** NOT AUTHORIZED.  
**Option D:** SELECTED EXPERIMENTAL DIRECTION — NO COPY OR TEST PERFORMED.


## Section 206 — Session 05 initial logical proposal skeleton (DRAFT / NOT APPROVED)

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 05  
**Status:** K2 SKELETON STARTED; REQUIRES SESSION 02/03/04 CROSS-REVIEW AND OWNER DECISIONS.

### A. Proposed logical entity groups

1. **Identity:** Player; Manager; PlayerSourceIdentity / ManagerSourceIdentity (source-system crosswalk records); IdentityEvidence; IdentityResolutionAudit. Canonical internal IDs remain opaque and stable. Source IDs are namespaced by source/provider and never promoted to canonical IDs without a resolution record.
2. **Seasonal domain:** Season; Competition; Club; PlayerSeasonProfile; PlayerCompetitionProfile (sparse delta/override only); ManagerTenure; ManagerSeasonProfile. Player/Manager identity survives season, club and tenure changes. Manager returning to a club creates a new tenure; a manager may require multiple concurrent tenures/profiles if source evidence and owner policy support multi-team seasons (open rule, not assumed unique per manager/season).
3. **DNA dictionary and values:** AttributeDefinition (stable attribute_id); AttributeDefinitionVersion (immutable operational definition); MeasurementContractVersion / MeasureComponent (only after domain approval); PlayerAttributeValue (season baseline, definition-version-bound); AttributeEvidence / ProvenanceRecord. Raw observation, normalized estimate, confidence/uncertainty and missingness remain distinct. No value is invented when absent.
4. **Specialized profile/state:** PlayerFootAbilityOverride (sparse foot × action); PlayerBodyProfile / LocomotionProfile (descriptive only); MatchState (time-scoped runtime state); InjuryRiskProfile (probability by type/horizon/exposure/model version); AttributeGameplayBinding (versioned, gated, default off). These are not interchangeable with baseline ability.
5. **Card lifecycle:** CardVariant; CardInventory; SaveProfile. CardVariant has exactly one subject profile reference: PlayerSeasonProfile XOR ManagerSeasonProfile. Each CardInventory instance belongs to exactly one SaveProfile and references exactly one CardVariant. Multiple instances are allowed unless a separately approved product rule restricts them.
6. **Presentation assets:** ArtworkAsset; ArtworkRevision; ArtworkRendition; ArtworkSubjectLink / validation review. Asset identity and file checksum are separate from Player/Manager identity; an asset may link to a season profile and/or variant. Artwork and presentation metadata never become simulation inputs by implication.

### B. Lifecycle proposal

- Identity is created/resolved independently from seasonal facts; corrections use audited merge/split events, never silent ID reuse.
- Seasonal profiles are versioned snapshots for a defined season scope. Historical versions are retained; a new season or corrected source does not mutate an already published card/inventory instance silently.
- Competition-specific differences are sparse overrides linked to the season baseline and must declare definition/version compatibility; absent override falls back to baseline only under an explicit compatible-version rule.
- CardVariant is a content/catalog definition derived from one seasonal profile; release/withdrawal state is distinct from ownership.
- CardInventory records each owned instance and its SaveProfile, acquisition source/time and lifecycle status. Ownership commands go through application/domain rules, not presentation writes.
- Artwork master is immutable; revisions/renditions are separate and trace to source and subject. Asset availability/review state is not a card ownership state.

### C. Attribute dictionary template — proposed fields

attribute_id, group_id, canonical_name, definition_version, operational_definition, in_scope, out_of_scope, near_neighbor_boundary, data_class, storage_layer, raw_measure_components, measure_shape, raw_value_type, unit_code, dimension, raw_direction, score_direction (only if approved), numerator, denominator/opportunity_rule, event_window, scenario/protocol_ref, context_controls, source/evidence_ref, provenance_requirements, missingness_states, confidence/uncertainty_method, normalization_method/version, validation_rules, acceptance_evidence, consumer/subsystem_ref, runtime_binding_status, ovr_policy, effective_from/to, review_status, decision_ref.

No unit, score direction, measure ID, normalization anchor, OVR weight or consumer permission is to be inferred from a label or display scale. MISSING, UNKNOWN, NOT_ASSESSED, NOT_APPLICABLE, CENSORED and a genuine numeric zero must remain distinguishable where the measurement contract requires them.

### D. Initial invariant/test candidates

- Stable identity ID is immutable and never reused; source IDs are unique only within declared provider/namespace.
- A crosswalk source record maps to at most one active canonical identity per effective-time interval; conflicting candidates require quarantine/manual resolution, not fuzzy auto-merge.
- Merge/split requires actor, timestamp, evidence, reason, old/new IDs and reversible audit trail; historical references are not rewritten silently.
- PlayerSeasonProfile references one Player and one approved season scope; competition profiles reference the same Player and parent season profile.
- ManagerTenure references one Manager and Club with valid start/end interval; a return is a new tenure; overlap policy remains open for multi-team cases.
- AttributeDefinitionVersion is immutable; every value references an exact version.
- Value status and payload are consistent; missing/unknown states cannot carry fabricated numeric zero; raw and normalized values are not conflated.
- Every value/measurement has required provenance, protocol/method version and time semantics; invalid or unavailable source is explicit.
- Competition overrides are sparse, same-player/same-season, version-compatible and fall back only by declared rule.
- MatchState is match/time scoped and cannot write back to PlayerSeasonProfile; InjuryRiskProfile requires probability bounds, risk type, horizon, exposure unit and model version.
- Foot override is limited to LEFT/RIGHT and declared action; no blanket duplication of all attributes.
- CardVariant subject references obey XOR; referenced profile type matches card subject type.
- CardInventory references one CardVariant and one SaveProfile; inventory instance ID is unique; duplicate variant instances remain legal absent an approved restriction.
- ArtworkAsset subject mapping must resolve to the correct identity/profile/variant; asset ID/revision/checksum consistency is enforced; unavailable artwork cannot substitute another subject.
- Gameplay binding must reference approved attribute/definition/consumer contract and pass explicit gate; default is disabled; composite hold per DEC-027 is enforced.

These are proposal candidates, not approved physical constraints or production tests. They require mapping to Session 02 contracts and test ownership before implementation.

### E. Explicit unresolved decisions

- Season-only vs season+competition profile uniqueness and snapshot correction policy.
- ManagerSeasonProfile cardinality when a manager leads multiple clubs/teams in one season; tenure overlap and caretaker/interim semantics.
- Identity resolution thresholds, authoritative-source precedence, and merge/split approval authority.
- Whether a PlayerAttributeValue represents one canonical season estimate or multiple evidence observations plus a derived estimate; recommend separate observation/evidence from published estimate.
- Attribute/measurement registry authority and version migration after DOC-016 discrepancy and workbook V2.2 absence.
- CardVariant release status, uniqueness, duplicate ownership, transfer/consume/discard and acquisition provenance.
- Artwork source metadata minimums and separation from any future commercial/legal rights ledger.
- Session 02 contract for save boundaries, offline slot isolation, persistence and migration; Session 04 provenance envelope; Session 03 consumer semantics.

No DDL, SQL type, physical key strategy, index, runtime binding, OVR formula or real-player data is approved by this draft.


## Section 207 — Option D read-only preflight execution status (AWAITING OWNER-SIDE OUTPUT)

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 01 — Project Control  
**Status:** SCRIPT PROVIDED; LOCAL PREFLIGHT NOT EXECUTED OR VERIFIED IN THIS CHAT.

- Session 01 supplied a proposed PowerShell read-only preflight to collect current Project identity/Git state, descriptor and relevant plugin hashes, Engine Build.version/InstalledBuild marker, F: capacity, Option D destination existence, project size, and root solution-file inventory.
- The owner re-posted the script text but did not provide a PowerShell execution transcript or the generated `OptionD_Preflight_Report.txt`. The re-posted text contains chat-formatting artifacts (literal backslashes/escaped characters and embedded Markdown fences) and must not be assumed executable as pasted.
- This chat has no access to the owner's local `F:\` filesystem and cannot launch PowerShell on the owner's machine. No local Project/Engine/Git/VSS action was performed by Session 01.
- No copy, destination creation, plugin acquisition/placement, descriptor edit, project generation, UBT/UHT, BuildGraph, build, Editor/runtime test, or VSS operation is authorized or reported.

**Current decision:** Gate 0 remains **NOT READY / NOT AUTHORIZED** pending a clean script execution and review of its actual output. Script re-posting is not preflight evidence. Gate 1B remains FAILED/CLOSED; no retry.

**Next action:** provide the actual PowerShell report output (or authorize a fresh, cleanly formatted script to be supplied); Session 01 will compare it against Section 206's evidence requirements and issue a Gate 0 readiness recommendation. No execution approval is implied.


## Section 207 — Session 05 detailed relationship, identity and validation proposal

**Date:** 2026-12-28 (UTC+7)  
**Owner:** Session 05  
**Status:** DRAFT FOR CROSS-REVIEW; NO PHYSICAL IMPLEMENTATION AUTHORIZED.

### A. Relationship/cardinality proposal

| Parent → child | Proposed cardinality | Required relationship rule | Status |
|---|---|---|---|
| Player → PlayerSeasonProfile | 1:N | One profile per approved player/season scope; exact uniqueness scope awaits decision | Existing concept + scope open |
| PlayerSeasonProfile → PlayerCompetitionProfile | 1:N | Child must reference same Player and season; store sparse differences only | Existing concept |
| Manager → ManagerTenure | 1:N | Each tenure binds one Manager and one Club with valid interval; return creates new tenure | Concept + edge cases open |
| Manager → ManagerSeasonProfile | 1:N | Profile references Manager and declared season/tenure scope; multiple-team rule open | Concept + cardinality open |
| Season Profile → CardVariant | 1:N | Variant is derived from exactly one profile of the matching subject type | Existing PSCIS concept |
| CardVariant → CardInventory | 1:N | Each owned instance references one variant | Existing PSCIS concept |
| SaveProfile → CardInventory | 1:N | Each inventory instance belongs to exactly one save slot | Existing data-model concept |
| AttributeDefinition → AttributeDefinitionVersion | 1:N | Definition versions immutable and addressable | Proposal |
| AttributeDefinitionVersion → PlayerAttributeValue | 1:N | Value binds to exact version; no implicit reinterpretation | Proposal |
| PlayerAttributeValue → AttributeEvidence | 1:N | A published value may cite multiple evidence records; observation-vs-estimate separation remains to decide | Proposal |
| ArtworkAsset → ArtworkRevision → ArtworkRendition | 1:N / 1:N | Immutable source/revision lineage; rendition has reproducible checksum/format metadata | Presentation proposal |

### B. Identity crosswalk and duplicate-resolution protocol

**Crosswalk record proposal:** `source_identity_id`, `entity_type`, `provider_id`, `provider_dataset`, `provider_record_id`, `provider_record_version`, `canonical_entity_id`, `valid_from`, `valid_to`, `observed_at`, `source_updated_at`, `mapping_status`, `match_method`, `match_confidence`, `evidence_refs`, `resolution_case_id`, `resolved_by`, `resolved_at`, `supersedes_id`.

**Resolution states:** `UNSEEN` → `CANDIDATE` → `VERIFIED` → `ACTIVE`; exceptional terminal/review states: `REJECTED`, `QUARANTINED`, `SUPERSEDED`. State names are proposal vocabulary, not approved enum values.

**Matching policy:**
1. Exact provider + dataset + stable provider record ID is a strong source key, but only within that namespace and provider version policy.
2. Secondary evidence may include date of birth, nationality, position, historical clubs/competition, and corroborated external IDs; each field must retain source and effective date. Names, shirt numbers and current club are weak/contextual evidence, never standalone keys.
3. Fuzzy/name similarity may generate candidates only. It must not auto-merge identities or overwrite a verified crosswalk.
4. Conflicting stable IDs, implausible temporal overlaps, or contradictory biographical evidence route to quarantine/manual review.
5. A merge preserves losing IDs as tombstoned aliases with an auditable redirect; a split creates new canonical IDs and explicit time/source-scoped reassignment. Never reuse an old ID or silently rewrite historical card/inventory references.
6. Every resolution action records evidence, rationale, actor/system, timestamp, policy version and before/after mapping. Re-run/idempotency must not create duplicate active crosswalk rows.

**Open authority question:** Session 04 should propose provider precedence and evidence quality tiers; Session 01/owner must approve the human/system authority and merge/split policy. No universal confidence threshold is set here.

### C. Invariant and test matrix (proposal)

| ID | Invariant / expected behavior | Positive test | Negative / edge test | Priority / owner dependency |
|---|---|---|---|---|
| ID-01 | Canonical IDs immutable and never reused | Rename/reassign source metadata without changing canonical ID | Attempt ID reuse after retirement is rejected | P0; 02 |
| ID-02 | Provider record key namespaced | Same provider_record_id in two providers creates separate source identities | Duplicate key inside same provider/dataset/version scope is rejected or quarantined | P0; 04 |
| ID-03 | No fuzzy auto-merge | Similar names create candidate only | Two distinct players with same name remain distinct | P0; 04 |
| ID-04 | Crosswalk active mapping unambiguous over effective time | Sequential mapping with non-overlapping validity succeeds | Two active canonical mappings for same source key/time fail | P0; 02/04 |
| ID-05 | Merge/split fully audited | Valid merge retains redirect and evidence | Merge without actor/reason/evidence is rejected | P0; 01/04 |
| PS-01 | Season profile belongs to one Player and season scope | Valid player-season profile accepted | Missing parent or duplicate under approved uniqueness scope rejected | P0; 02 |
| PS-02 | Competition profile parent consistency | Same-player/same-season sparse delta accepted | Cross-player or cross-season parent rejected | P0; 02 |
| MG-01 | Tenure interval valid | Start before end; new tenure after return accepted | End before start rejected; overlapping same-club tenure flagged | P1; 01/02 |
| MG-02 | Multi-team manager edge case explicit | Concurrent tenures processed according to approved policy | Unapproved uniqueness constraint must not discard legitimate concurrent role | P1; 01/02 |
| DNA-01 | Definition version immutable | New definition creates new version | In-place edit of published definition version rejected | P0; 04 |
| DNA-02 | Value/status/payload coherent | Numeric zero with status OBSERVED accepted when evidenced | MISSING/UNKNOWN with fabricated numeric zero rejected | P0; 04 |
| DNA-03 | Raw vs normalized distinct | Raw observation and normalized estimate coexist with method version | Normalized score overwrites raw measurement rejected | P0; 03/04 |
| DNA-04 | Provenance complete | Value with source, timestamp, method and evidence accepted | Required provenance absent or source withdrawn is flagged/quarantined | P0; 04 |
| DNA-05 | Measurement opportunity/window explicit | Rate includes numerator, denominator and window | Rate with zero/unknown denominator cannot be treated as 0% | P0; 03/04 |
| DNA-06 | DEC-027 composite hold | TECH_02 and BALL_01 remain separately represented but unscored/unbound | Attempt to publish independent score/OVR/gameplay binding without new approval fails | P0; owner/03 |
| DNA-07 | Competition delta sparse and compatible | Valid same-season delta resolves against baseline | Definition-version mismatch or cross-season delta rejected | P1; 02/04 |
| RT-01 | MatchState time scoped | State attached to match/player/time sequence | Out-of-order or duplicate event cannot corrupt season baseline | P0; 03 |
| RT-02 | Injury risk is prediction, not injury fact | Risk carries type/horizon/exposure/model version | Probability outside [0,1] or missing horizon rejected | P1; 03 |
| FT-01 | Foot override sparse | LEFT/RIGHT + declared action override resolves; absent override fallback follows approved rule | Invalid foot/action or blanket duplicate 88 values rejected | P1; 03 |
| CARD-01 | CardVariant subject XOR | Player profile reference only or manager profile reference only accepted | Both null or both populated rejected | P0; 02 |
| CARD-02 | Subject/profile type consistent | Player card references player profile | Player card referencing manager profile rejected | P0; 02 |
| CARD-03 | Inventory slot ownership singular | One inventory instance linked to one variant and one SaveProfile | Missing or multiple SaveProfile owners rejected | P0; 01/02 |
| CARD-04 | Inventory lifecycle audited | Acquisition/status transition records source and event | Untracked transfer/consume/discard mutation rejected | P1; 01/02 |
| CARD-05 | Duplicate variant policy explicit | Multiple instances permitted under current conceptual baseline | Deduplication must not destroy distinct owned instances absent approved rule | P1; 01 |
| ART-01 | Artwork lineage and subject correctness | Revision/rendition checksum and subject link resolve | Wrong-player asset or broken lineage is rejected/quarantined | P1; 02/07 |
| ART-02 | Artwork separate from simulation/rights | Presentation can fail independently of player data | Asset status cannot change DNA/OVR; prototype review cannot be treated as legal clearance | P1; 02/07 |
| SAVE-01 | SaveProfile isolation | Two slots own separate inventories | Cross-slot mutation/read leakage fails | P0; 01/02 |
| MIG-01 | Version migration preserves semantics | Migration maps old definition/version with explicit transform | Silent reinterpretation or lossy missingness collapse fails | P0; 02/04 |

P0/P1 are proposed triage priorities only. The matrix is a test-design artifact, not evidence that tests have run or passed. Production DB integration, transaction/concurrency, offline-save recovery and migration tests remain unexecuted.

### D. Attribute dictionary workbook/tab design proposal

- `README_AND_VERSION`: purpose, owner, source artifact, schema version, decision refs, status legend and change log.
- `ATTRIBUTE_MASTER`: one row per stable attribute ID; group, canonical name, lifecycle/status and related IDs.
- `ATTRIBUTE_DEFINITION_VERSION`: immutable versioned operational definition, scope, exclusions, near-neighbor boundary, effective dates and reviewer decision.
- `MEASUREMENT_CONTRACT`: component/measure shape, raw type/unit/dimension, numerator/denominator, opportunity, time window, context controls, protocol and aggregation semantics.
- `VALUE_AND_NORMALIZATION`: raw vs normalized semantics, allowed ranges, direction only when evidenced, transformation/version and missingness behavior.
- `PROVENANCE_AND_EVIDENCE`: source/provider, source record, capture/updated dates, evidence URI/ref, confidence/uncertainty, rights/status if applicable and source withdrawal behavior.
- `VALIDATION_AND_FIXTURES`: rule ID, severity, positive/negative fixtures, expected result, validator implementation status and CI evidence link.
- `CONSUMER_BINDINGS`: consuming subsystem, semantic contract, runtime binding gate, OVR status and approval reference; default OFF.
- `CROSS_ATTRIBUTE_REVIEW`: overlap hypotheses, discriminant evidence, controlled test, ablation/incremental validity and owner disposition.
- `CHANGELOG_AND_DECISIONS`: change request, before/after version, rationale, reviewers, decision ID and effective date.

The workbook design does not fabricate 88 row definitions. Until the authoritative V2.2 workbook and its version authority are supplied, row-level values remain source-controlled and unresolved fields remain explicitly blank/OPEN rather than guessed.

### E. Cross-session review requests

- **Session 02:** validate entity boundaries, ownership, save-slot isolation, identity references, versioning and contract shapes; identify contradictions with DOC-003/004.
- **Session 03:** validate MatchState separation, Player DNA consumer semantics, foot override, risk profile and gameplay binding gates; preserve DEC-027.
- **Session 04:** validate source namespace, provenance envelope, evidence/missingness semantics, source withdrawal, duplicate resolution and validator ownership.
- **Session 01:** decide manager multi-tenure policy, card inventory lifecycle/economy semantics, identity merge authority, source workbook/version custody and owner decisions required.

### F. Gate assessment

- K0: DOCUMENT BASELINE VERIFIED; workbook binary/version discrepancy caveat remains open.
- K1: INITIAL GAP REGISTER IDENTIFIED; detailed gap/evidence/dependency register now drafted, but cross-session evidence review remains.
- K2: LOGICAL SCHEMA, RELATIONSHIP, ATTRIBUTE TEMPLATE AND TEST MATRIX DRAFTED; NOT APPROVED.
- K3: NOT STARTED — awaiting Sessions 02/03/04 review.
- K4: NOT STARTED — Session 01 integration/owner decisions pending.


## 208. Option D preflight transcript received — report content still missing

**Date:** 2026-12-28  
**Owner evidence:** PowerShell console transcript attached in the Project Control conversation.

### Observed execution

- The owner pasted the Option D read-only preflight script into an interactive PowerShell prompt rather than executing it as one complete script file/block.
- Two standalone `else` statements failed:
  - Project descriptor check: console lines 125–132, `else : The term 'else' is not recognized`.
  - F: drive check: console lines 224–230, same error.
- The script continued after both errors, reached its completion output, and reported saving `OptionD_Preflight_Report.txt` to `C:\Users\ADMIN\Desktop\OptionD_Preflight_Report.txt`.
- The transcript does not include the contents of that report. It therefore does not establish the actual Git HEAD/branch/status, descriptor/plugin hashes, Engine version/marker contents, destination existence, disk free space, project size, or solution inventory.
- The two failed `else` branches mean the report may omit the corresponding fallback messages. This does not by itself establish project/engine modification.
- The script's stated scope was read-only evidence collection; the visible transcript shows no copy, project/engine edit, VSS action, plugin installation/configuration, project generation, UBT/UHT, or build command.

### Gate decision

- **Gate 0: NOT READY / NOT AUTHORIZED.** A completion banner and report path are not a substitute for report contents.
- **Gate 1B: remains FAILED/CLOSED; no retry.**
- No copy, destination creation, plugin acquisition/placement, descriptor edit, project generation, build, Editor/runtime test, or VSS operation is authorized by this transcript.
- Preserve the original Project and Engine exactly as before. Do not infer any new local state from the console banner.

### Required next evidence

Obtain and inspect the actual `OptionD_Preflight_Report.txt` contents. If the report cannot be supplied, rerun the preflight as one complete script (not line-by-line interactive input), then provide the generated report. After reviewing it, Project Control may assess Gate 0 readiness and recommend whether to request a separate explicit owner approval. Gate 0 readiness is not itself execution authorization.

### Classification

**Observed:** two PowerShell `else` errors; script continued; report path printed.  
**Not yet evidenced:** report values and all local-state conclusions.  
**Decision:** hold; no gate advancement.


## 209. Option D read-only preflight report reviewed — Git identity incomplete; hold remains

**Date:** 2026-12-28  
**Evidence:** Owner supplied the full text of `OptionD_Preflight_Report.txt` generated at 2026-12-28 16:14:49.5958125 +07:00 on `DESKTOP-10SMUT1` as user `ADMIN`.

### Verified from the supplied report

- Project `F:\Football-Simulation-Game` exists; Engine `F:\UE_5.9` exists.
- Proposed target `F:\PL_OptionD_Test` did not exist at report time.
- Project-level `F:\Football-Simulation-Game\Plugins` does not exist.
- Engine-level `F:\UE_5.9\Engine\Plugins\VisualStudioTools` exists and contains:
  - `VisualStudioTools.uplugin`
  - `Source\VisualStudioTools\VisualStudioTools.Build.cs`
  - `Source\VisualStudioBlueprintDebuggerHelper\VisualStudioBlueprintDebuggerHelper.Build.cs`
- SHA256 values reported:
  - `FootballSim.uproject`: `CE52BA34111CB805E6AB7B0278404093B6973101F4FCF598240886D2B8ABAEA8`
  - `VisualStudioBlueprintDebuggerHelper.Build.cs`: `DC4194E22DA7E61C8AE0D5CFFB6B98610AF47E0F79C4C8577AAF8363F0AC73D2`
  - `VisualStudioTools.Build.cs`: `10314624E7E7A4088F9053D566C81855F8B2157DD067E6793403F6D14FCFE6F7`
  - `VisualStudioTools.uplugin`: `3DB122777DE4662A72D85EA5D3279E6EC6F44380D0C64FE94D3FEBA7B5853C4B`
- Engine `Build.version` exists and reports UE 5.9.0, changelist 61469031, branch `++UE5+Release-5.9`; SHA256 `1965DACF6D9F44B2D72E594DB5DBC3441625F7A8A0EC996FFCA9CA4E90BAE624`.
- `InstalledBuild.txt` exists and its current report content is exactly `UE_5.9`. This differs from earlier historical notes that recorded `UE5_9`; preserve this discrepancy as unresolved rather than normalizing either value.
- F: free space: 110,253,936,640 bytes (102.682 GiB); used: 298,446,381,056 bytes.
- Project recursive inventory: 1,018,852,677 bytes (0.949 GiB), 630 files, zero enumeration errors.
- Four root-level solution files were found:
  - `Automation_FootballSim.sln` (53,555 bytes)
  - `Automation_FootballSim.slnx` (6,491 bytes)
  - `FootballSim.sln` (252,283 bytes)
  - `FootballSim.slnx` (21,967 bytes)
- Report states no copy/directory creation, Project/Engine modification, Git commit/branch modification, VSS operation, Unreal project generation/build, or plugin installation/configuration was performed.

### Incomplete or unresolved evidence

- Every Git query returned `GIT EXECUTABLE NOT FOUND`. Therefore this report does not establish current HEAD, branch, dirty/staged/untracked state, or whether the Project's Git identity matches the previously recorded state.
- The preflight script's fallback path was `...\TeamFoundation\Git\cmd\git.exe`, while the previously identified executable path was `...\TeamFoundation\Team Explorer\Git\cmd\git.exe`. This is a script path-discovery omission, not evidence that the repository is missing.
- The report lists solution files but does not inspect their contents, project configuration mappings, or whether they can support a direct target build without project generation.
- The report hashes relevant plugin descriptors/Build.cs files but does not include their contents, exact plugin source revision, Rules DLL/manifest identity, or full Engine plugin inventory.
- InstalledBuild marker discrepancy (`UE_5.9` current report vs historical `UE5_9`) remains open and should be rechecked read-only if needed.
- The reported free space and project size are useful capacity observations only; they do not establish the final copy scope, overhead, verification method, or preservation of every dirty/untracked item.

### Gate decision

- **Read-only preflight: PARTIALLY COMPLETE.**
- **Gate 0: NOT READY / NOT AUTHORIZED for copy.** Git identity/state and remaining copy-scope/evidence design are not yet established.
- **Gate 1B: remains FAILED/CLOSED; no retry.**
- No copy, target creation, plugin acquisition/placement, descriptor edit, project generation, UBT/UHT, BuildGraph, build, Editor/runtime test, VSS operation, or original Project/Engine modification is authorized.
- The existing solution inventory is promising but does not itself authorize or prove a direct build route.
- Preserve the original Project and Engine byte-for-byte. Do not use this report to infer that a safe copy has already been made.

### Next controlled action

If further evidence is required, perform only a narrowly scoped read-only Git identity/status check using the exact previously identified Git executable path, and separately reconcile the InstalledBuild marker value without changing it. Then finalize the copy scope, collision policy, copy method, verification manifest, and before/after preservation evidence plan for owner review. Any actual copy still requires explicit owner approval after Gate 0 readiness is established.

### Classification

**Verified:** paths/existence, plugin placement, listed SHA256 values, UE version/changelist, marker text in this report, disk capacity, recursive Project size/count, solution filenames.  
**Incomplete:** Git state, solution viability, exact Rules assembly state, copy manifest/method, marker discrepancy reconciliation.  
**Decision:** hold; no gate advancement.


## 210. Owner approval — Project Control Hub and cross-workstream dependency governance

**Date:** 2026-12-28  
**Approval:** Owner replied “Duyệt” to the proposed coordination model.

### Approved operating model

Session 01 — Project Control & Game Director is designated the central **Project Director / Integration Manager** for cross-workstream coordination. It is not expected to perform every specialist task. Existing approved workstreams remain unchanged: Sessions 02, 03, 04, 05 and 07. No new session is created by this approval.

Specialist sessions may continue their scoped work while upstream inputs are incomplete, provided they clearly distinguish verified facts from provisional assumptions and do not present proposals as approved decisions.

### Approved status vocabulary

Use these labels consistently in workstream reports and dependency records:

- `VERIFIED` — supported by identified source/evidence.
- `PROVISIONAL` — temporary working assumption; explicitly non-authoritative and replaceable.
- `BLOCKED` — work cannot safely proceed without a named input or decision.
- `PROPOSED` — recommendation awaiting review/approval.
- `APPROVED` — formally approved by the authorized decision owner, with decision reference.

A specialist session's agreement with another specialist does not, by itself, confer `APPROVED` status.

### Approved dependency-handling rules

Every cross-session dependency should identify:
- requesting workstream and providing workstream;
- exact required input/interface/decision;
- purpose and affected deliverable;
- current status and evidence/source;
- whether a provisional substitute is safe;
- impact/priority and next action;
- responsible owner and expected review point, where known.

When safe, the requesting session should document the missing fields, define a clearly marked provisional contract/assumption, and continue independent work. It must not invent authoritative data, silently freeze an interface, or conceal unresolved dependencies. Use `BLOCKED` only where proceeding would create unsafe or materially misleading work.

### Approved central registers / shared artifacts

Establish and maintain these coordination artifacts in the existing Project Control documentation stream:

1. `WORKSTREAM_STATUS` — current status, deliverables, evidence and next action for each existing session.
2. `DEPENDENCY_REGISTER` — cross-session requests, providers, status, impact and disposition.
3. `DECISION_REGISTER` — proposed, pending and approved decisions with authority and references.
4. `INTERFACE_CONTRACTS` — shared data/interface contracts, version/status and affected consumers.
5. `INTEGRATION_QUEUE` — items requiring Session 01 triage, reconciliation or owner escalation.

The canonical Master Handoff remains the top-level project continuity record. These registers may initially be maintained as sections/appendices within existing canonical Project Control documents; do not create redundant competing sources of truth.

### Authority boundaries

- Specialist sessions: research, design, draft, challenge and recommend within their assigned scope.
- Cross-session collaboration: exchange evidence, identify incompatibilities and propose shared contracts; no unilateral authority to approve project-wide decisions.
- Session 01: triage dependencies, integrate outputs, resolve issues within delegated authority, maintain registers and escalate owner-level decisions.
- Owner: approves decisions reserved to the owner, changes to locked decisions, scope/authority changes and other matters outside Session 01's delegated authority.

Preserve existing approval gates and technical HOLD restrictions. This governance approval does not authorize any Unreal Engine, Project, Git working-copy, VSS, build, plugin, copy, or runtime operation.

### Rollout sequence

- **Level 1 — Shared-document coordination: APPROVED TO START.** Apply common report format, status vocabulary and registers across existing sessions.
- **Level 2 — Automated coordination: APPROVED AS A FUTURE DESIGN DIRECTION, NOT YET AN IMPLEMENTATION AUTHORIZATION.** GitHub may serve as the shared record; automation must be separately scoped and reviewed before enabling writes, scheduled actions or cross-session dispatch.
- **Level 3 — Multi-agent orchestration: NOT APPROVED FOR IMPLEMENTATION.** Revisit only after Level 1/2 governance proves stable and a separate design/approval is obtained.

### Immediate Project Control actions

Session 01 will:
1. Publish a concise common workstream update/dependency report template.
2. Create the initial status and dependency/decision/integration registers from currently evidenced project records.
3. Ask each existing specialist session to report current deliverables, dependencies and provisional assumptions using the approved vocabulary.
4. Reconcile incoming reports and circulate only the relevant interface/dependency updates to affected sessions.
5. Keep all specialist deliverables as drafts until the applicable review/approval gate is satisfied.

No specialist workstream is declared complete merely by this coordination approval.


---

## 211. Level 1 Project Control Hub rollout — workstream coordination update (2026-12-28)

**Status: IMPLEMENTED AS SHARED DOCUMENTATION; specialist acknowledgements and reports PENDING.**

Following owner approval in Section 210, Session 01 published the operational coordination update:
- `docs/PROJECT_CONTROL_WORKSTREAM_COORDINATION_UPDATE_2026-12-28.md`
- Commit: `750bb44a49413d09aa7a81be2951cf4810ce221f`
- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/blob/docs/project-control-master-handoff-20261226/docs/PROJECT_CONTROL_WORKSTREAM_COORDINATION_UPDATE_2026-12-28.md

The update applies to existing Sessions 01, 02, 03, 04, 05 and 07. It operationalizes the approved status vocabulary, common report format, dependency-handling rules and authority boundaries. It establishes initial baseline tables for WORKSTREAM_STATUS, DEPENDENCY_REGISTER, DECISION_REGISTER, INTERFACE_CONTRACTS and INTEGRATION_QUEUE.

**Important status qualification:** initial specialist statuses are assignment/pending-report states based on the existing handoff, not verified claims of progress or completion. Initial cross-session dependencies and interface contracts are provisional coordination entries, not frozen or approved implementation interfaces. Specialist acknowledgements, current deliverables and evidence have not yet been received through this update.

Session 02/03/04/05/07 are requested to report current artifacts, evidence, dependencies and provisional assumptions in their respective sessions using the new format. Session 01 will reconcile the responses and update the registers. No new sessions are created.

**Technical restrictions unchanged:** Session 07 remains design-only; all VSS, local Project/Engine/Git working-copy, plugin, copy/staging, project-generation, build and runtime restrictions remain in force. Option D remains on HOLD. Level 1 documentation rollout does not authorize Level 2 automation or Level 3 orchestration.



---

## 212. Owner-reported confirmation — Project Control Hub rollout destinations (2026-12-28)

**Source:** Owner report in Session 01 conversation.  
**Status:** OWNER-REPORTED; repository evidence independently checked in this turn.

The owner reports that the Project Control Hub update has been brought to Sessions 02, 03, 04, 05 and 07, with Session 01 retained as the coordination lead. The reported requests align with the workstream instructions recorded in Section 211:
- Session 02: early architecture, responsibility and interface/dependency map.
- Session 03: Perception, Telemetry and Match Rules; identify dependencies with Sessions 02 and 05.
- Session 04: UFDIS, provenance, validation and failure/recovery; coordinate with Sessions 02 and 05.
- Session 05: PSCIS, Player DNA, identity crosswalk and invariants; coordinate with Sessions 02, 03 and 04.
- Session 07: Match Presentation Design Review; technical HOLD remains absolute.

The owner also reports that the common status vocabulary and reporting requirements were communicated: VERIFIED, PROVISIONAL, BLOCKED, PROPOSED and APPROVED; actual deliverables/evidence, dependencies, assumptions and next actions must be reported; proposals must not be promoted to approvals; safe independent work should continue without waiting for dependencies; Project Control documentation remains centralized through Session 01.

### Repository verification

- Master Handoff Section 211 is present on branch `docs/project-control-master-handoff-20261226`.
- Commit `f8c5fe9c645a41631842f1a2760ae71380aac656` was fetched and its diff confirms the Section 211 addition.
- `docs/PROJECT_CONTROL_WORKSTREAM_COORDINATION_UPDATE_2026-12-28.md` exists on the same branch; its fetched blob SHA at verification was `8f3ead8fb03a6d93d984684df7708d43091e2128`.
- Section 211 identifies the coordination document's publication commit as `750bb44a49413d09aa7a81be2951cf4810ce221f`; commit `f8c5fe9c645a41631842f1a2760ae71380aac656` records the corresponding Master Handoff update. These are distinct commits and are not interchangeable.

### Status qualification and next action

This owner report is evidence that the coordination requests were issued, but it does not include the specialist sessions' actual acknowledgements or deliverable contents. Therefore:
- Hub rollout: **VERIFIED as shared documentation**.
- Delivery to all five specialist sessions: **OWNER-REPORTED**; no independent per-session acknowledgement is attached here.
- Specialist deliverables/reviews: **PENDING EVIDENCE**; do not mark K3 complete or any specialist workstream complete.
- Session 07 technical HOLD and Option D HOLD: **UNCHANGED**.
- Level 2 automation and Level 3 orchestration: **NOT AUTHORIZED**.

Session 01 next reconciles each incoming specialist report against the five registers, records exact evidence and updates only affected dependencies/interfaces. No new session is created and no implementation authority is implied.


---

## 212. Session 01 — Career Mode & Club Management requirements draft (2026-12-28, UTC+7)

**Status: DRAFT CREATED / PROPOSED; NOT OWNER-APPROVED; NO IMPLEMENTATION AUTHORIZED.**

Session 01 prepared:
- `docs/CAREER_MODE_CLUB_MANAGEMENT_REQUIREMENTS_DRAFT_2026-12-28.md`
- Commit: `3e58bc008408c155b7a50c8f70993e59200fa222`
- URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/blob/docs/project-control-master-handoff-20261226/docs/CAREER_MODE_CLUB_MANAGEMENT_REQUIREMENTS_DRAFT_2026-12-28.md

### Evidence basis reviewed
- DOC-002 `docs/GAMEPLAY_SYSTEMS.md`, version 1.0.2, proposal baseline; especially Manager ID / Manager Season Profile and separation of simulation/presentation.
- DOC-004 `docs/DATA_MODEL.md`, version 1.0.5, approved conceptual baseline; stable opaque IDs, Player/Manager/Club/Competition/Season/Match, ManagerTenure, ManagerSeasonProfile, PSCIS, SaveProfile and historical/versioning principles.
- DOC-005 `docs/ROADMAP.md`, version 1.1.12, proposal; Career/Season appears as a proposed roadmap stage, not a committed schedule.
- DOC-007 `docs/PROTOTYPE_PLAN.md`, version 1.0.1, proposal; Career is explicitly outside the first Unreal prototype.
- Existing Master Handoff decisions DEC-001/002/004/005/015/018/029 and Section 199 workstream plan.
- `docs/PROJECT_CONTROL_CONTINUITY_RULES.md` for the required synchronization workflow.

### Draft contents
The draft separates approved baseline from proposed requirements and open decisions. It covers Player Career, Manager Career, Club Management, SaveProfile, season lifecycle, competition/fixtures, squad/registration, transfers, injury/suspension availability, manager tenure, match/career history, versioned save migration, dependencies, risks and proposed acceptance scenarios.

It deliberately does not invent squad limits, league rules, transfer fees/wages, contract mechanics, injury durations, season calendar rules, career progression/rewards or physical schema. It does not change DEC-029 priority or authorize economy/Box Draw work.

### Cross-session dependencies
- Session 02: CareerContext/SaveProfile and season/competition/fixture/squad/registration/save-migration contracts.
- Session 03: authoritative match result, match events and rules affecting availability/fixtures.
- Session 05: stable Player/Manager identity, seasonal profiles and ManagerTenure/Profile references.
- Session 04: provenance/validation/rights for imported club, competition, season, roster and transfer facts.
- Session 07: no current dependency; technical HOLD unchanged.

### Current disposition / next action
This is a requirements draft for review, not an approved product specification. Session 01 will reconcile it with incoming specialist evidence and prepare an owner-review package. Any new product rules or changes to locked decisions require explicit owner approval. No feature implementation, test, Unreal build, runtime or acceptance is claimed.


---

## 213. Session 01 — Career Mode responsibility boundary clarification (2026-12-28, UTC+7)

**Status: SESSION SCOPE CLARIFICATION / GOVERNANCE RECORD.**

The owner reiterated the division of responsibility for Career Mode & Club Management:

- **Session 01 — Project Control & Game Director:** owns the product/business requirements, gameplay direction, prioritization within delegated authority, cross-workstream coordination, integration, decision tracking and owner-review package for Career Mode & Club Management.
- **Session 02 — Game Architecture & System Design:** receives the approved/owner-reviewed business requirements and is responsible for translating them into architecture, domain model, lifecycle design and interface contracts.
- Sessions 03, 04, 05 and 07 contribute specialist inputs within their existing scopes; they do not take over Session 01's product ownership.

### Corrective scope boundary

The Career Mode requirements draft created by Session 01 remains within Session 01's responsibility. A separate **Career Mode Domain & Lifecycle Map** authored as an architecture/domain design deliverable would cross into Session 02's scope. Session 01 must therefore not proceed with that artifact as its own deliverable.

Session 01's next work remains requirements refinement, business-rule/open-decision identification, dependency reconciliation, prioritization and integration/owner review. Session 02 may independently produce the domain/lifecycle and interface artifacts when it receives the requirements and follows the approved dependency-handling rules.

This clarification does not approve any new gameplay rules, alter existing decisions, authorize implementation, or lift the Session 07 technical HOLD.



---

## 214. Owner-directed workstream allocation and priority clarification (2026-12-28, UTC+7)

**Status: SESSION 01 WORK ALLOCATION / COORDINATION INSTRUCTION.**  
**Authority:** Session 01 delegated coordination responsibility under Master Handoff §§2, 210–213. This allocation does not change owner-approved product decisions or grant technical execution authority.

### A. Workstream ownership — no duplicated ownership

| Session | Primary ownership | Concrete deliverables / next work | Explicit boundary |
|---|---|---|---|
| 01 — Project Control & Game Director | Product direction, Career Mode & Club Management business requirements, cross-session integration and project control | Refine Career requirements draft; prioritize user-facing loops and unresolved business rules; maintain five registers, risk/technical issue tracking, dependency triage and owner-review package | Does not author Session 02 architecture/domain/lifecycle contracts; does not implement Unreal or camera |
| 02 — Game Architecture & System Design | System boundaries, domain model, lifecycle, interfaces, persistence and integration architecture | Architecture & Interface Gap Report; producer/consumer ownership map; resolve conceptual contracts for Match State/Events, Career/Season/Competition/Squad, SaveProfile and migration; identify what is safe to leave provisional | Does not decide product/business rules on behalf of Session 01 or owner |
| 03 — Football Simulation & Match AI | Authoritative football simulation, player/team AI, match rules and match event semantics | Perception scenarios/telemetry; Match Rules & Referee Requirements Matrix; define authoritative match states/events/results needed by architecture and presentation | Presentation, animation, camera and HUD must not own match outcomes |
| 04 — Football Data Intelligence | UFDIS and external football-data provenance, validation, review and publication | Pipeline/data-quality gap report; provenance and validation contract proposal; failure/recovery matrix; source-rights and unknown-data register | Does not invent player facts or own player/card identity schema |
| 05 — Season Card & Player Database | Player/manager identity, seasonal profiles, Player DNA and card data | Logical PSCIS/schema proposal; attribute dictionary; identity crosswalk; invariants and test matrix; resolve data dependencies with 03/04 | No invented real-player ratings, final OVR formula or physical DB implementation without approval |
| 07 — Unreal Engine & Match Presentation | Unreal integration and match presentation, including camera, animation, player/ball/pitch/goal representation, input/controller, HUD, Blueprint assembly and profiling | Match Presentation Design Review; camera requirements/design package (camera modes, follow/target rules, framing, transitions, event response, spectator/replay considerations as applicable); presentation-to-simulation dependency list; technical issue evidence package for the existing UBT blocker | Camera is explicitly Session 07 scope. Session 07 does not decide simulation outcomes. Existing technical HOLD remains: design/read-only work only; no local Engine/Project/Git/plugin/build/Editor/runtime actions |

### B. Priority and sequencing — parallel work, explicit gates

1. **Continue all six workstreams in parallel within their authorized scope.** Do not pause Career requirements merely because Unreal has a technical blocker; do not let Career requirements displace Session 07 camera/presentation design.
2. **Near-term critical path for integration:** obtain architecture and simulation contracts from 02/03, align identity/data contracts from 04/05, and have 07 map presentation/camera needs against those contracts. Session 01 integrates and escalates conflicts.
3. **Career track:** Session 01 refines business requirements in parallel; Session 02 may translate only reviewed/approved requirements into domain/lifecycle/interface design. Career is not a prerequisite for the first match-presentation prototype unless a specific dependency is evidenced.
4. **Unreal technical recovery:** Session 07 owns specialist diagnosis and technical evidence; Session 01 tracks and coordinates. Because the technical HOLD is still active, Session 07 may review existing logs and prepare a proposed remediation/authorization request only. No remediation or local operation is authorized by this allocation.
5. **Camera delivery:** Session 07 must return a design-only camera package now, independent of whether the UBT blocker is resolved. Implementation and runtime validation remain gated by explicit technical authorization and a successful supported build path.

### C. Required reporting from each session

Each session reports: (i) actual artifact and revision, (ii) VERIFIED/PROVISIONAL/BLOCKED/PROPOSED/APPROVED status, (iii) exact evidence, (iv) top dependencies and provider/requester, (v) risks/open decisions, and (vi) one next action. Session 07 additionally separates camera design from technical recovery and clearly labels all implementation/runtime claims as UNVERIFIED until evidence exists.

### D. No authority change

This work allocation does not create Sessions 06/08/09, change DEC-029 priorities, approve new Career rules, freeze provisional interfaces, authorize Level 2/3 automation, lift Session 07 technical HOLD, or authorize any local Project/Engine/Git/VSS/plugin/build/Editor/runtime action.


---

## 215. Owner direction — Unreal technical recovery takes priority; Career deferred (2026-12-28, UTC+7)

**Status: OWNER-DIRECTED PRIORITY UPDATE.**

The owner directed Session 01 to return focus to the existing Unreal technical blocker first and defer Career Mode development until later.

### Priority adjustment
1. **P1 — Unreal technical recovery:** Session 07 remains the specialist owner for Unreal/UBT investigation and technical remediation proposal; Session 01 coordinates, tracks evidence, dependencies and approval gates.
2. **Parallel design-only — Camera & Match Presentation:** remains within Session 07 scope and continues only where it does not require restricted local Engine/Project operations.
3. **Deferred — Career Mode & Club Management:** Session 01 pauses new Career requirements expansion and feature-planning work. Preserve the existing requirements draft and its history; do not delete or invalidate it. Resume when the owner reprioritizes.

### Current blocker and allowed next step
The previously recorded UBT RulesError concerning VisualStudioTools remains the target issue, but its current root cause is not established by this priority decision. Session 07 may review already available logs, repository documentation and existing evidence read-only; prepare a reproducible diagnosis, distinguish verified facts from hypotheses, and submit a narrowly scoped remediation/authorization request.

### Technical HOLD remains in force
This priority update does **not** authorize VSS, local Project/Engine/Git working-copy changes, plugin download/install/configuration, copying/staging, project generation, UBT/UHT, BuildGraph, build/clean/rebuild, Editor launch or runtime tests. No Engine or Project modification is authorized. A separate explicit owner authorization with exact scope and allowed operations is required before any restricted action.

No successful Unreal build, Editor launch, runtime or acceptance is claimed. Session 01 must keep design, diagnosis, authorization, implementation, build, runtime and acceptance statuses separate.


---

## 216. Session 01 — Read-only Unreal blocker audit and Session 07 diagnostic handoff (2026-12-28, UTC+7)

**Status: READ-ONLY REPOSITORY REVIEW COMPLETE / ROOT CAUSE UNVERIFIED / TECHNICAL HOLD ACTIVE.**

### A. Current repository evidence

Read-only review performed against GitHub; no local Project/Engine files, Visual Studio configuration, plugins or working copies were accessed or changed.

- PR #61 metadata currently reports: OPEN, DRAFT, NOT MERGED; base `main`; head branch `integration/gameplay-runtime-reconcile-20261224`; head SHA `615495a15ac356f9ed145169a85cb9e97fb1cbc7`; 155 commits; 88 changed files; updated 2026-12-25T07:50:47Z.
- The PR body contains an older embedded statement naming another HEAD (`739821dac8af872ddf133abd132d351ef18b62ae`); do not treat that embedded text as current metadata. The current PR metadata endpoint reports `615495a15ac356f9ed145169a85cb9e97fb1cbc7`.
- `FootballSim.uproject` declares EngineAssociation 5.9 and the Runtime module `FootballSimCore`; it has no explicit `VisualStudioTools` plugin entry.
- `Source/FootballSimCore/FootballSimCore.Build.cs` declares Core, CoreUObject, Engine, UMG, Slate and SlateCore; it has no `VisualStudioTools` dependency.
- `Source/FootballSimEditor.Target.cs` has `bOverrideBuildEnvironment = true`, matching the documented prior target-compatibility adjustment.
- `Config/DefaultEngine.ini` selects `/Script/FootballSimCore.FootballSimGameMode`; it does not define `EditorStartupMap` or `GameDefaultMap`.
- The recorded local UBT log still ends in RulesError: expected a ModuleRules type named `VisualStudioTools` in `UE5Rules`, before normal C++ compilation. The separate Git status process failure is not established as causal.
- Repository code and project descriptor do not explain why UBT attempts to resolve `VisualStudioTools`. The existing user-reported Engine-scope Visual Studio Integration Tool v2.8 is a plausible investigation lead, not a proven root cause.

### B. Session 07 required diagnostic output

Session 07 owns the specialist investigation. Using only existing logs/evidence until the owner separately authorizes local operations, return:

1. Exact UBT invocation/target and full RulesError context, including which rules assembly/target causes the `VisualStudioTools` lookup if the available log exposes it.
2. Evidence-based dependency trace: whether the lookup originates from Engine plugin registration, Visual Studio Integration Tool installation/configuration, generated project metadata, or another source. Do not select a cause without evidence.
3. Distinguish the observed Git process warning from the fatal RulesError; do not conflate them.
4. Compare supported, reversible remediation choices, with risk and rollback. Do not prescribe manual plugin file movement as the first step.
5. One minimal proposed test after owner authorization, with exact expected pass/fail evidence and a stop condition if the error changes.
6. Explicitly state which facts remain USER-REPORTED, VERIFIED from repository, PROVISIONAL hypotheses, and BLOCKED pending local evidence.

### C. Session 01 assessment and next gate

- Root cause: **UNVERIFIED**.
- Unreal build: **FAILED at UBT RulesError** on the recorded local attempt; no later successful build evidence.
- Repository audit: **VERIFIED read-only** for the paths listed above.
- PR #61: **OPEN / DRAFT / NOT MERGED**; no merge or source-code change authorized.
- Technical HOLD: **UNCHANGED**. No VSS, local Project/Engine/Git working-copy changes, plugin install/removal/configuration, file copy/move, project generation, UBT/UHT, build/clean/rebuild, Editor launch or runtime test is authorized by this audit.
- Session 01 will coordinate and review Session 07's diagnosis. Any proposed Engine/Project operation must be submitted to the owner as a narrow authorization request before execution.
- Career Mode remains deferred under Section 215.

This section records a diagnostic handoff and does not claim that the blocker is fixed, that the plugin is definitively responsible, or that any Unreal build/test/runtime gate has passed.


---

## 217. Session 01 — Public evidence narrows VisualStudioTools investigation (2026-12-28, UTC+7)

**Status: STRONG CORROBORATING EVIDENCE / LOCAL ROOT CAUSE STILL UNVERIFIED / NO REMEDIATION AUTHORIZED.**

Public evidence reviewed after the repository audit:

- Microsoft’s `vc-ue-extensions` repository contains `VisualStudioTools.Build.cs`, declaring `public class VisualStudioTools : ModuleRules`; its plugin descriptor declares a `VisualStudioTools` Editor module and identifies version 2.8. This confirms the module is supplied by Microsoft's Visual Studio Unreal integration plugin, not by this project's `FootballSimCore` module.
- Epic Developer Community reports document the same exact RulesError after enabling/installing Visual Studio Integration Tool. Reported workarounds include installing the plugin under the project's `Plugins` directory, placing the Engine plugin under `Engine/Plugins/Marketplace`, or removing/disabling the integration plugin. These are community reports across different UE versions/configurations, not an official guaranteed UE 5.9 fix.
- This aligns with the existing user-reported Engine-scope Visual Studio Integration Tool v2.8 and the absence of any `VisualStudioTools` dependency in this project's module rules or explicit plugin entry in `FootballSim.uproject`.

Sources:
- Microsoft plugin module rules: https://github.com/microsoft/vc-ue-extensions/blob/main/Source/VisualStudioTools/VisualStudioTools.Build.cs
- Microsoft plugin descriptor (version 2.8): https://github.com/microsoft/vc-ue-extensions/blob/main/VisualStudioTools.uplugin
- Epic Community exact-error report and Marketplace workaround: https://forums.unrealengine.com/t/vs2022-integration-tool-error/2463105
- Epic Community report of Engine-scope installation failure: https://forums.unrealengine.com/t/visualstudiotools-plugin-not-detected-when-installed-to-engine/2674089
- Epic Community report of removal from project descriptor: https://forums.unrealengine.com/t/ue5-1-expecting-to-find-a-type-to-be-declared-in-a-module-rules-named/741811

### Updated diagnosis

The most likely fault domain is the Visual Studio Integration Tool plugin's installation/registration scope or UBT discovery of its `VisualStudioTools` module rules. This is a **PROVISIONAL hypothesis with strong corroboration**, not a verified local root cause: no current plugin filesystem path, descriptor state, generated project metadata or UBT diagnostic trace has been inspected locally.

The recorded Git process warning remains a separate, unproven issue and is not the reported fatal RulesError.

### Narrow proposed remediation — pending explicit owner authorization

Preferred low-risk sequence for Session 07 to assess:
1. Use the supported Visual Studio Unreal Integration Configuration UI to inspect the current Engine-scope v2.8 registration and available Project-scope option.
2. If supported, propose removing the Engine-scope registration and enabling the integration at Project scope for this project, preserving the ability to reverse through the same UI.
3. Only if that supported scope correction is unavailable or fails, propose a separate, exact plugin-location workaround with backup/rollback; do not manually move/copy/delete plugin folders without authorization.
4. After the owner authorizes the exact operation, perform only one `Development_Editor x64` build and capture the complete new log. Stop and reassess if the error changes.

No local inspection, plugin change, project descriptor edit, copy/move, regeneration, build or runtime operation was performed by Session 01. Technical HOLD remains active. The owner must explicitly authorize any local operation; priority to fix the bug is not itself authorization.


---

## 218. Owner authorization and Session 01-led Unreal recovery (2026-12-28, UTC+7)

**Status: NARROW OWNER AUTHORIZATION RECEIVED / EXECUTION PENDING USER AT PC.**

The owner explicitly authorized Session 01 to guide the following bounded recovery attempt. This work is reassigned to Session 01 and is no longer delegated to Session 07, which remains focused on Camera & Match Presentation.

### Authorized scope

1. Guide the owner through the official Visual Studio Unreal Integration Configuration UI.
2. Inspect the current Visual Studio Integration Tool v2.8 installation/registration scope.
3. If the UI supports it, remove the Engine-scope integration registration and enable/configure Project scope for `F:\Football-Simulation-Game`.
4. After that scope change, guide exactly one `Development_Editor x64` build and inspect the resulting log.
5. Stop after that one build attempt and reassess based on its actual output.

### Explicit exclusions / unchanged HOLD

- No manual plugin folder move/copy/delete.
- No uninstall/reinstall of Visual Studio or Unreal Engine.
- No unrelated Engine or Project changes, source-code edits, descriptor edits, Git changes, project regeneration unless the official UI explicitly requires it and the owner separately approves that exact step.
- No repeated builds, clean/rebuild, UBT/UHT command-line experiments, Editor launch, runtime or packaging tests under this authorization.
- If the official UI does not expose a supported Project-scope option, stop and report the available choices; do not improvise a filesystem workaround.
- Original Engine `F:\UE_5.9` and Project `F:\Football-Simulation-Game` remain protected outside the precise authorized integration-scope change.

### Execution and evidence

Session 01 provides one action at a time. Owner performs the UI interaction and reports/shares what appears. Do not claim any change or build result until the owner confirms it and the actual build log is reviewed. If the error changes, stop and diagnose before any further action.

This authorization is specific to the scope above. It does not authorize Session 07 or any other workstream to perform local operations. Camera work remains with Session 07. Career Mode remains deferred.


---

## 219. Owner authorization — one-line UE 5.9 header correction on PR #95 (2026-12-28, UTC+7)

**Status: OWNER AUTHORIZATION RECEIVED / GITHUB PATCH IMPLEMENTED AND FETCH-BACK VERIFIED / LOCAL UNREAL BUILD PENDING.**

The owner authorized exactly one source-line correction and one subsequent Unreal build attempt after the prior `OtherCompilationError`.

### Evidence and diagnosis
- The prior local Unreal Editor build reached UHT and began C++ compilation, then failed at `Source/FootballSimCore/Private/FootballSimMatchSubsystem.h` with fatal C1083 for `Subsystems/TickableWorldSubsystem.h`.
- On PR #95 head branch `integration/ccd-match-runtime-v1-20261225`, the header contained that include while `FootballSimCore.Build.cs` already declared the `Engine` module.
- PR #95 is OPEN / DRAFT / NOT MERGED; its head before this patch was `8bb1a75e3db7f10ef819db80996fc89716db206b`.

### Exact authorized change
Only this include was changed:
- Before: `#include "Subsystems/TickableWorldSubsystem.h"`
- After: `#include "Subsystems/WorldSubsystem.h"`

The base class `UTickableWorldSubsystem`, all declarations, and all other file contents were preserved.

### GitHub implementation evidence
- Branch: `integration/ccd-match-runtime-v1-20261225`
- File: `Source/FootballSimCore/Private/FootballSimMatchSubsystem.h`
- Commit: `548c416b6755267eb97d66f7d607b1576f52f14a`
- New blob SHA: `a156c6825900c88676041e49bb47b8d58cfd35f9`
- GitHub fetch-back confirmed the new include is present and the old include is absent.
- File URL: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/blob/integration/ccd-match-runtime-v1-20261225/Source/FootballSimCore/Private/FootballSimMatchSubsystem.h

### Remaining execution gate
- The GitHub source correction is IMPLEMENTED and VERIFIED by fetch-back.
- The owner must fetch/pull this branch update into the local working copy before the next build.
- Exactly one subsequent Unreal `Development_Editor x64` build attempt is authorized. Inspect the actual log and stop after that attempt.
- If the error changes or another blocker appears, stop and diagnose; do not make additional source edits or run another build without separate owner approval.
- This does not authorize merge, branch promotion, unrelated file edits, clean/rebuild, packaging, Editor runtime or acceptance.
- No successful Unreal build/runtime/acceptance is claimed at this point.


---

## 220. PR #95 — second local Unreal build exposes C++ unity-build collisions (2026-12-28, UTC+7)

**Status: HEADER INCLUDE BLOCKER CLEARED IN THIS ATTEMPT / UNREAL BUILD FAILED DURING C++ COMPILATION / FURTHER SOURCE CHANGES NOT YET AUTHORIZED.**

### Owner-provided local build evidence

After the owner fetched/pulled commit `548c416b6755267eb97d66f7d607b1576f52f14a` and performed the single authorized `Development_Editor x64` build:
- UBT resolved the UE 5.9 project and toolchain; UnrealHeaderTool completed successfully.
- The previous fatal missing-header error for `Subsystems/TickableWorldSubsystem.h` did not recur.
- C++ compilation then failed in `Module.FootballSimCore.cpp` with errors including duplicate anonymous-namespace helper definitions across source files: `finite` (`BallMotion.cpp` / `BallInteraction.cpp`), `distanceSquared` (`BallPossession.cpp` / `BallDribble.cpp`), `dot` and `subtract` (`Collision.cpp` / `CollisionResponse.cpp`), and `addScaled` (`Collision.cpp` / `WorldStep.cpp`).
- The log also reports C3495 in `FootballSimGoalFrameActor.cpp`: a reference capture of function-local static `CubeMesh` is invalid.
- Numerous subsequent C4551/C2264 diagnostics appear downstream of the helper-name collisions; do not treat each as an independent root cause without rechecking after the primary issue is addressed.
- The log notes that UBT attempted to use Git status for adaptive non-unity compilation but could not start the Git process. The actual compile command compiled a generated `Module.FootballSimCore.cpp` unity translation unit. This strongly supports, but does not by itself conclusively prove, unity-build concatenation as the cause of anonymous-namespace collisions.

### Read-only GitHub review by Session 01

On branch `integration/ccd-match-runtime-v1-20261225`, Session 01 fetched the affected source files and confirmed:
- The listed helpers are defined in anonymous namespaces in their respective `.cpp` files, with repeated helper names across different files.
- `FootballSimCore.Build.cs` currently does not explicitly disable unity builds.
- `FootballSimGoalFrameActor.cpp` declares `CubeMesh` as a function-local `static` object and captures it by reference in `[this, &CubeMesh]`; this capture should be removed or otherwise corrected while preserving intended constructor behavior.

### Proposed remediation for owner review — NOT IMPLEMENTED

1. Evaluate setting `bUseUnity = false;` for `FootballSimCore` in its module rules, so each translation unit compiles independently and its anonymous-namespace helpers remain isolated. Confirm the effect and any build-cost trade-off before applying.
2. Correct the `MakeBar` lambda capture in `FootballSimGoalFrameActor.cpp` so it captures only `this`; a function-local static variable does not need to be captured to be referenced from the lambda.
3. Make no other source edits based solely on cascading diagnostics. Reassess the compiler output after the owner explicitly authorizes a bounded patch and a new build.

### Gate and restrictions

- The previous one-line header patch remains implemented and fetch-back verified under Section 219.
- This new build result is FAILED; no Unreal Editor launch, runtime, packaging or acceptance is demonstrated.
- The one-build authorization in Section 219 has been consumed. It does not authorize the proposed additional edits or another build.
- No source changes, PR metadata changes, merge, branch promotion or local operations were performed for this diagnosis. Obtain separate explicit owner authorization before implementing any proposed remediation or attempting another build.


---

## 221. Owner-approved PR #95 C++ unity/lambda remediation (2026-12-28, UTC+7)

**Status: TWO NARROW SOURCE FIXES IMPLEMENTED ON PR #95 / FETCH-BACK VERIFIED / LOCAL BUILD NOT YET RUN.**

The owner explicitly approved the two proposed changes from Section 220, limited to the PR #95 branch `integration/ccd-match-runtime-v1-20261225`:

1. `Source/FootballSimCore/FootballSimCore.Build.cs`: added `bUseUnity = false;` with a short explanatory comment, to compile the module's source files as separate translation units and prevent anonymous-namespace helper collisions introduced by unity amalgamation.
2. `Source/FootballSimCore/Private/FootballSimGoalFrameActor.cpp`: changed the lambda capture from `[this, &CubeMesh]` to `[this]`. `CubeMesh` is a function-local static object and does not need to be captured.

### GitHub implementation and verification

- Build.cs commit: `5b423f7400cffbe00b1c0de349141763e126afb3`; blob: `69a21b7c8d83e2666860bbfa158eefd9710299d1`.
- GoalFrameActor commit: `db375d8ff561863e2d5cf0ea84ed5da57338a7b2`; blob: `c119e2f40e298ffbb2087cd339254e530e84061d`.
- Both files were fetched back from the target branch after writes. The Build.cs contains `bUseUnity = false;`; the lambda uses `[this]` and no longer captures `CubeMesh` by reference.
- These are two sequential commits; no other source files, PR metadata, base branch, merge state or branch settings were changed.

### Next gate and restrictions

The owner must fetch/pull the latest PR #95 branch before any local build. Then exactly one new Unreal `Development_Editor x64` build is authorized under this approval. Capture and inspect its actual log, then stop. Do not run clean/rebuild, a second build, Editor/runtime/packaging tests, or make further source changes without separate explicit owner approval. This section does not claim Unreal Build PASS, runtime PASS or acceptance.


---

## 222. Owner-reported Unreal Development_Editor build success on PR #95 (2026-12-28, UTC+7)

**Status: USER-REPORTED UNREAL BUILD SUCCESS / EDITOR RUNTIME AND ACCEPTANCE NOT YET VERIFIED.**

The owner confirmed that the single subsequent Unreal build completed successfully after pulling the latest PR #95 branch updates.

### Build context
- PR: #95 — Integrate certified CCD with MatchRuntime.
- Branch: `integration/ccd-match-runtime-v1-20261225`.
- Relevant source commits pulled before the build:
  - `548c416b6755267eb97d66f7d607b1576f52f14a` — replace the unavailable TickableWorldSubsystem header include with `Subsystems/WorldSubsystem.h`.
  - `5b423f7400cffbe00b1c0de349141763e126afb3` — disable unity build for FootballSimCore using `bUseUnity = false;`.
  - `db375d8ff561863e2d5cf0ea84ed5da57338a7b2` — remove the invalid reference capture of function-local static `CubeMesh`.
- Owner statement: “thành công r” (build successful).
- The build is recorded as **USER-REPORTED PASS**. No build log or exact final target/exit-code evidence was supplied in this confirmation, so Session 01 has not independently verified the build output.

### Status boundary
- Unreal Development_Editor build: **USER-REPORTED PASS**.
- Unreal Editor launch/startup: **NOT YET VERIFIED**.
- Match runtime/gameplay behavior: **NOT YET VERIFIED**.
- Packaging, performance and product acceptance: **NOT TESTED / NOT ACCEPTED**.
- PR #95 remains subject to its existing review/governance state. This build result does not authorize merge, PR status changes, branch promotion or additional source edits.

### Next gate
Stop after the one authorized build. The next useful validation is a separately scoped Editor/runtime smoke test, but it requires explicit owner approval before proceeding. Preserve the exact build log if available for later evidence review.


---

## 223. Owner approval — bounded PR #95 Unreal Editor/runtime smoke test (2026-12-28, UTC+7)

**Status: OWNER APPROVAL RECEIVED / EDITOR-RUNTIME SMOKE TEST AUTHORIZED / NOT YET EXECUTED.**

The owner explicitly approved proceeding from the owner-reported successful Unreal Development_Editor build to a bounded Editor/runtime smoke test for PR #95.

### Authorized scope
1. Open the existing project `F:\Football-Simulation-Game\FootballSim.uproject` in Unreal Engine 5.9 using the already-built local working copy of branch `integration/ccd-match-runtime-v1-20261225`.
2. Verify whether the Editor opens without a module rebuild prompt, fatal error or immediate crash.
3. If the Editor opens normally, perform only a basic, non-destructive runtime smoke test of the currently available match setup: use the existing project/map and existing Play controls; observe whether the match world starts and whether the visible match/runtime initializes.
4. Capture the exact visible outcome or log/error and stop for review.

### Exclusions and stop conditions
- Do not modify source, project settings, maps, assets, plugins, Engine files or Git state.
- Do not generate/regenerate project files, clean/rebuild, package, benchmark, run automated suites or attempt a second build.
- Do not create a new map or configure a startup map as part of this test.
- If Unreal requests a rebuild, reports missing modules, presents an unexpected setup/configuration prompt, or fails to open, stop and report the exact message; do not approve rebuild or improvise a fix under this authorization.
- If no usable match map/setup is present, stop and report that runtime execution is blocked by missing setup; do not create one.
- Do not interpret Editor launch alone as runtime PASS. Do not claim gameplay, simulation correctness or product acceptance from a basic smoke test.
- No PR merge, draft/status/base change or branch promotion is authorized.

This approval is limited to the above smoke test. Any remediation or broader validation requires a separate owner decision.


---

## 224. Owner-reported Editor launch PASS; runtime smoke test blocked by no existing match map (2026-12-28, UTC+7)

**Status: EDITOR LAUNCH USER-REPORTED PASS / RUNTIME SMOKE TEST BLOCKED / NO PROJECT CHANGES.**

During the bounded smoke test authorized in Section 223, the owner reported:
- The existing `F:\Football-Simulation-Game\FootballSim.uproject` opened normally in Unreal Editor.
- When asked whether the current Editor view showed a football pitch or match map, the owner answered “không” (no).

### Result and boundary
- Unreal Editor launch: **USER-REPORTED PASS**.
- Existing usable match map/setup: **NOT PRESENT IN THE CURRENT EDITOR VIEW / NOT ESTABLISHED**.
- Runtime smoke test: **BLOCKED / NOT RUN**. No Play test was attempted because the authorized procedure required stopping if no usable match map/setup was present.
- Gameplay/simulation correctness, packaging, performance and product acceptance: **NOT TESTED / NOT ACCEPTED**.

### Stop action
Session 01 stopped the smoke test as required. No map was created, no startup map or project setting was changed, and no source/assets/plugins/Engine/Git state was modified. No further local operation is authorized by this result. A separate owner decision is required before any work to identify or prepare a match map/setup.

PR #95 remains governed by its existing state; this section does not authorize or perform any PR metadata change, merge or branch promotion.


---

## 225. Owner approval — create one minimal Match Test Level (2026-12-28, UTC+7)

**Status: APPROVED SCOPE / USER-GUIDED EDITOR ACTION NOT YET COMPLETED.**

The owner explicitly approved creating exactly one Unreal Level named `LV_MatchTest` to enable a bounded first MatchRuntime smoke test after the existing Editor launch succeeded but no match map was visible.

### Approved scope
- Create a new folder `Content/Maps` if it does not already exist.
- Create and save exactly one Level: `Content/Maps/LV_MatchTest.umap`.
- Keep the Level otherwise minimal/empty; rely on the existing `FootballSimGameMode` configured as `GlobalDefaultGameMode` in `Config/DefaultEngine.ini` to spawn the pitch, ball, goals and PlayerStart at runtime, and on the existing MatchSubsystem bootstrap to initialize match state.
- Use Unreal Editor UI, with the owner carrying out the guided steps.

### Explicit exclusions
- No C++ or Build.cs edits; no Engine/plugin changes; no existing map edits/deletions.
- Do not change project startup-map configuration, project settings, input settings or GameMode configuration.
- Do not run another build, regenerate project files, clean, package, benchmark or run automated suites.
- Do not commit/push generated map assets or change Git/PR state as part of this approval.
- If the folder or Level already exists, do not overwrite it; stop and report.
- After creating the Level, separately confirm the World Settings/GameMode actually resolve as expected before Play. If setup requires changing project configuration or source, stop and seek new approval.

### Validation boundary
Creating the Level is not a runtime PASS. A Play smoke test may be attempted only after the Level is saved and the existing GameMode is confirmed without changing project configuration. Report observed results precisely; gameplay acceptance remains separate.


---

## 226. Match Test Level first Play — scene spawned, then crash (2026-12-28, UTC+7)

**Status: USER-REPORTED PARTIAL RUNTIME OBSERVATION / CRASH / NOT PASS.**

The owner created and saved the single approved Level `Content/Maps/LV_MatchTest.umap` through Unreal Editor UI. World Settings showed `GameMode Override = None`; no override was changed. On the first Play attempt, the owner reports that the football pitch, ball and two goal frames appeared, but the game then crashed.

### Evidence boundary
- The scene appearing is consistent with the configured project default `FootballSimGameMode` being invoked and its pitch/ball/goal spawning code running.
- This does not establish successful MatchRuntime initialization, stable runtime, correct player presentation, gameplay correctness or acceptance.
- Crash message, call stack and log have not yet been collected; root cause is UNKNOWN.
- Record as PARTIAL OBSERVATION followed by CRASH; runtime smoke test NOT PASS.

### Immediate handling
- Stop further Play attempts and do not rebuild or modify source/config/assets.
- Collect the exact crash dialog text and/or Unreal crash report/log evidence for diagnosis.
- Any remediation or additional test requires review and, where scope expands, explicit owner approval.


---

## 227. CrashReportClient stack trace identifies MatchRuntime world-contact-budget exception (2026-12-28, UTC+7)

**Status: CRASH STACK TRACE USER-PROVIDED / FAILURE PATH IDENTIFIED / ROOT CAUSE NOT YET FULLY DIAGNOSED / NO REMEDIATION AUTHORIZED.**

The owner supplied the tail of `%LOCALAPPDATA%\\CrashReportClient\\Saved\\Logs\\CrashReportClient.log` from the Play crash. The relevant stack frames are:
- `footballsim::advanceMatch()` — `Source/FootballSimCore/src/MatchRuntime.cpp:248`.
- `footballsim::advanceMatchWithTacticalAI()` — `Source/FootballSimCore/src/MatchController.cpp:62`.
- `footballsim::advanceGameplayFrame()` — `Source/FootballSimCore/src/GameplayLoop.cpp:142`.
- `UFootballSimMatchSubsystem::Tick()` — `Source/FootballSimCore/Private/FootballSimMatchSubsystem.cpp:830`.

Read-only source inspection on branch `integration/ccd-match-runtime-v1-20261225` confirms MatchRuntime.cpp line 248 throws `std::runtime_error("match fixed step exceeded its world contact budget")` when `stepWorld(worldInput)` does not return `WorldStepStatus::Completed` or reports nonzero `remainingSeconds`. The stack therefore identifies the thrown failure path as the match fixed-step world-contact-budget guard. It does not yet identify why WorldStep exhausted/failed its contact budget, nor prove whether the underlying cause is configuration, collision geometry/state, algorithm behavior or another defect.

### Result and boundary
- The first Play attempt remains **CRASH / RUNTIME NOT PASS**.
- The project visibly spawned pitch, ball and two goal frames before the crash (owner-reported; see Section 226).
- The crash stack narrows the failure to the MatchRuntime → WorldStep fixed-step path; it does not establish a complete root-cause diagnosis.
- The CrashReportClient warning that it could not open a source file is not treated as the cause; the stack still identifies the compiled module and source line.
- No code, project configuration, map, assets, Engine, plugin, Git or PR state was changed during this diagnosis.

### Next gate
Continue with read-only inspection of the exact WorldStep implementation, its contact-iteration budget and the MatchRuntime input/configuration that reaches it. Do not rerun Play, rebuild, edit source/configuration or change PR state until the evidence is reviewed and the owner explicitly approves a bounded remediation/test plan.


---

## 228. Read-only WorldStep diagnosis — generic crash guard masks two distinct failure statuses (2026-12-28, UTC+7)

**Status: READ-ONLY SOURCE REVIEW COMPLETE / FAILURE CLASS NARROWED / LIKELY INITIAL BALL–KICKER OVERLAP IDENTIFIED AS HYPOTHESIS / NO CODE OR PROJECT CHANGES.**

Reviewed branch `integration/ccd-match-runtime-v1-20261225` at the source files below:
- `Source/FootballSimCore/src/WorldStep.cpp` (blob `b0d7f1bea7b108f05f217ad823b3010bc46f9bb2`).
- `Source/FootballSimCore/include/FootballSimCore/WorldStep.h`.
- `Source/FootballSimCore/src/MatchRuntime.cpp` (blob `94accee8c2069f111f716832ad5c209044528974`).
- `Source/FootballSimCore/include/FootballSimCore/MatchRuntime.h`.
- `Source/FootballSimCore/Private/FootballSimMatchSubsystem.cpp`.

### Confirmed code facts
1. `MatchRuntime.cpp:245-248` calls `stepWorld(worldInput)` and throws the same text, `match fixed step exceeded its world contact budget`, for either `WorldStepStatus != Completed` **or** `remainingSeconds != 0.0`.
2. `WorldStepStatus` has three values: `Completed`, `ContactIterationLimitReached`, and `UncertainCCD`. Therefore the observed exception text does **not** prove that the numeric contact-iteration budget was exhausted; it also masks an UncertainCCD return.
3. `WorldStep.cpp:379-381` is the explicit 32-contact-budget path (default `MatchRuntimeConfig.maxContactIterations = 32`). Other branches return `UncertainCCD` directly when a certified CCD query is uncertain/invalid, when a zero-time overlap cannot be safely classified, or when same-time contact ordering/response cannot be proven.
4. `FootballSimMatchSubsystem.cpp:62-79` bootstraps the ball at `(0,0,0.11)`, radius `0.11`, places player ID 1 at the center mark `(0,0)`, and uses a player capsule radius `0.3`, height `1.8`. `initializeMatch` then moves the ball to kickoff position `(0,0, groundHeight + radius + 0.01)`; `ExecutePendingRestart` keeps the taker at the center mark.
5. `MatchRuntime.cpp:220-228` converts each player into a vertical capsule whose segment starts at `groundHeight + capsuleRadius`; for the center taker this is directly above the same XY point as the kickoff ball. The ball sphere and taker capsule therefore geometrically overlap at kickoff (vertical separation is about 0.08 m, versus combined radii 0.41 m).

### Diagnostic interpretation (not yet proven by crash-specific status telemetry)
The center-mark ball/taker capsule overlap is a strong candidate for the first-step failure. In the accelerated-ball branch, WorldStep deliberately fails closed on unresolved zero-time overlap/CCD states rather than advancing through them. This could produce `UncertainCCD`, which MatchRuntime currently reports with the misleading generic “contact budget” exception. However, the supplied CrashReportClient stack contains no WorldStep status value, so it cannot distinguish `UncertainCCD` from `ContactIterationLimitReached`. Do not mark this hypothesis as confirmed root cause.

### Current status and next gate
- Runtime remains **CRASH / NOT PASS**.
- Failure path is MatchRuntime → WorldStep; precise returned status at crash remains unknown.
- Likely kickoff ball–taker capsule initial overlap needs targeted confirmation.
- No source, project, map, asset, Engine, plugin, Git or PR state was modified in this read-only review.
- Next remediation proposal should first make the failure observable (preserve/report the actual WorldStepStatus and relevant initial contact details), then address kickoff spawn/contact geometry based on evidence. Any code change, build or rerun requires separate explicit owner approval.


---

## 229. Owner-approved kickoff overlap remediation and WorldStep status diagnostics (2026-12-28, UTC+7)

**Status: TWO SOURCE CHANGES COMMITTED TO PR #95 BRANCH / FETCH-BACK VERIFIED / NO BUILD OR RUNTIME RETEST YET.**

Owner approved the proposed sequence: expose the precise WorldStep failure status, correct kickoff taker/ball starting overlap, then request one Unreal build and a controlled retest.

Branch: `integration/ccd-match-runtime-v1-20261225` (PR #95; no PR metadata or merge-state changes).

### Exact changes
1. `Source/FootballSimCore/src/MatchRuntime.cpp`
   - Replaced the generic `match fixed step exceeded its world contact budget` exception with a diagnostic including the numeric `WorldStepStatus` enum value and `remainingSeconds`.
   - Commit: `0cb07e98864c8adc304b70ccf2d8348e833f1e78`.
   - Blob after fetch-back: `078ae39e09223c4549119f974e971e95000c09a8`.
2. `Source/FootballSimCore/Private/FootballSimMatchSubsystem.cpp`
   - At restart preparation, kickoff taker is placed behind the centre ball instead of directly on top of it. Clearance is calculated as taker capsule radius + ball radius + 0.10 m. Team 0 is offset toward -X and team 1 toward +X, consistent with the project's default attack directions. Non-kickoff restart positioning is unchanged.
   - Commit: `866ee06232ae2b115b36bca5ea0468b4f0fa6054`.
   - Blob after fetch-back: `390c7a64969e0937360dac9ef33dcd0feccd182d`.

Both changes were applied only to the approved PR #95 branch and each file was fetched back to verify the exact new content. The initial-overlap explanation remains a source-based hypothesis until the new build and runtime result confirm or reject it. The diagnostic currently reports the enum as a numeric value (0=Completed, 1=ContactIterationLimitReached, 2=UncertainCCD), plus remaining time.

### Validation gate / restrictions
- No Unreal build has been run for these two commits.
- No Play/runtime retest has been run; previous runtime status remains CRASH / NOT PASS.
- User must fetch/pull the latest branch and perform exactly one Unreal Development_Editor x64 build only after the next instruction.
- If build succeeds, a separate controlled Play retest may be authorized; if it fails, stop and capture the exact compiler/build message.
- No source/project/map/asset/Engine/plugin changes beyond the two listed edits; no PR status/base/merge changes; no push or merge beyond the direct commits already made to the approved branch.


---

## 230. Session 05 role correction and PSCIS continuation checkpoint (2026-12-29, UTC+7)

**Status: SESSION 05 ROLE RECONFIRMED / SESSION 07 PRESENTATION MATERIAL OUT OF SCOPE / PSCIS BASELINE RE-VERIFIED.**

The owner corrected the assistant's mistaken assumption that this conversation was Session 07. This conversation is **Session 05 — Player Data & Season Card (PSCIS)**. The Match Presentation Design Review draft produced immediately before the correction is not a Session 05 deliverable, is not accepted as Session 05 work, and must not be used to update Session 07 status or imply Session 07 acknowledgement.

### Current canonical sources re-fetched
- DOC-011 `docs/PSCIS_PLAYER_DNA.md`, v1.0.1, blob `90b0d142f8dec5a93a8244061218857e90166a06`.
- DOC-004 `docs/DATA_MODEL.md`, v1.0.5, blob `5d9b13cfa73e5176ef0e62405908513271858346`.
- QLDA-002 `docs/SO_DANG_KY_QUYET_DINH.md`, v1.0.3, blob `7418565d331bb6226cddbfb761a2ab543e295b10`.
- Continuity rules blob `caa9dbcbecd40e6c4157661de5a565aeffdc57f5`.
- Latest Master Handoff was fetched immediately before this update; prior tail is through Section 229.

### Session 05 baseline retained
- DEC-018: four-layer PSCIS (Player → Player Season Profile → Card Variant → Card Inventory).
- DEC-019: nine Player DNA groups.
- DEC-020: Bronze/Silver/Gold specialties are mastery/specialization tiers, not automatic OVR bonuses.
- DEC-027: keep `ATTR_TECH_02` and `ATTR_BALL_01` separate in source taxonomy but do not score/bind them independently until discriminant validity and ablation/incremental validity are evidenced.
- Logical schema and invariant proposal from prior Session 05 work remains proposal, not production schema or acceptance.
- The authoritative AUD-002 V2.2 workbook is still not verified as available in the designated documentation branch; do not fabricate its 88 attribute rows or claim empirical validation.

### Next Session 05 action
Continue the PSCIS / Player DNA work at the logical-specification level using the verified baseline. Prioritize a controlled attribute-dictionary governance template and an open-definition/measurement-gap register that can later be reconciled against the authoritative 88-row workbook. Preserve all approved decisions and explicitly mark unresolved definitions, units/scales, directionality, evidence/provenance, missingness, confidence and consumer-binding status. No canonical domain document or workbook is changed by this checkpoint.

### Boundaries
No Session 07 work is assigned or acknowledged here. No code, Unreal, runtime, workbook, production data or schema implementation work is authorized by this entry. Specialist acknowledgements and deliverables remain subject to actual evidence; no cross-session status is inferred.



---

## 231. Session 05 — AUD-002 document-state reconciliation and next work queue (2026-12-29, UTC+7)

**Status: READ-ONLY REPOSITORY AUDIT COMPLETE / EXISTING DELIVERABLES CONFIRMED / DOCUMENT-STATE INCONSISTENCIES IDENTIFIED / NO SOURCE WORKBOOK OR DOMAIN DOCUMENT MODIFIED.**

Audited branch `docs/project-control-master-handoff-20261226` and fetched back the following artifacts:
- DOC-017 coverage audit (blob `0c4162794ffe3bb15cab3888cc45211e350e1e0f`).
- DOC-018 registry staging (blob `c4f25eeb8db769168441b88a3dc91ca35bc1d5a5`).
- DOC-034 88-attribute brief coverage matrix (blob `5277e826fbbe53955d132c1211d361c450d28751`).
- DOC-049 cross-cluster audit (blob `24b37ba612d08588d2da6a5416a9909480d4af15`).
- DOC-050 domain acceptance decision pack (blob `13b6b87022da28f919b092a9373a1de0f6983ad1`).
- DOC-051 validator coverage/prioritization plan (blob `61305a35f56ed46c65142822251287f01bb5c646`).
- DOC-054 W1 consistency audit (blob `2e2f6a37127bb95e27a7a4cd86004e85d6860a0d`).
- DOC-056 source correction record (blob `410e183c0d3b591032ce905773f25b699eaf46ee`).
- DOC-057 candidate W1 gap resolution (blob `0598f7dfdb853a1188c7e7b6f5e42c09456eae35`).
- DOC-058 cross-contract consistency review (blob `4b690a4502a72878d44bcfd14551538142bde57b`).
- DOC-059 TECH_02/BALL_01 owner decision pack (blob `0f231eca429fa9b9064495f7b5cfb489979ef033`).
- `data/measurement_contract/attribute_registry.csv` (blob `6c5bf6aefcabf7cde3de1c18f47b6cdc8c40b31f`).

### Verified existing coverage
1. DOC-020..033 contain candidate decomposition briefs covering 53 generic-template rows and 35 specialized rows; DOC-034 reports 88/88 documentary brief coverage. These are proposals, not approved or empirically validated measures.
2. DOC-035..049 contain the 14-cluster/cross-cluster boundary review set. DOC-049 reports structural ID/mapping/trace alignment, while empirical validation remains 0/88 and pilot validators remain 6/88.
3. DOC-051 already defines W0=6, W1=21, W2=55, W3=6 and records the six existing pilot validator IDs. It says D-01..D-06 were accepted by the owner on 2026-12-22.
4. DOC-054 identified 16/21 W1 rows as generic/underspecified, including two source-matrix mismatches. DOC-056 records the owner-approved V2.2 corrections for PHY_02 and ATTACK_04. DOC-057 proposes candidate operational protocols for the remaining 14 rows.
5. DOC-058 subsequently found that DOC-057 is not ready to be treated as a complete W1 contract set: one critical construct-ownership blocker (TECH_02 vs BALL_01), six material operational gaps (TECH_08, TECH_09, TECH_11, ATTACK_02, ATTACK_05, GK_03), and three protocol clarifications (TECH_03, PHY_03, DEF_01). Three candidates had no blocking documentary contradiction at that review stage (TECH_04, ATTACK_01, BALL_03); this is not empirical acceptance.
6. DOC-059 records the owner-approved Option C: preserve TECH_02 and BALL_01 source rows/IDs unchanged; defer their distinction and disable independent scoring pending evidence.

### Reconciliation issues to resolve (do not silently rewrite)
- DOC-050 header still says “AWAITING PROJECT OWNER REVIEW”, while DOC-051 states D-01..D-06 were accepted on 2026-12-22. Treat DOC-050's status label as stale pending a controlled status reconciliation against the actual decision log; do not infer that the full pack is approved solely from DOC-051's statement.
- DOC-018 and the current 88-row `attribute_registry.csv` still mark every row `PENDING_DECOMPOSITION`, `data_shape=TBD`, `unit_code=TBD`. This is a staging identity index, not an integrated W1 measurement registry. DOC-057 candidate protocols have not been promoted into approved measure contracts.
- DOC-056 names a V2.2 workbook output, but no .xlsx/.xls/.ods workbook binary was present in the audited documentation branch tree. DOC-058 also states the V2.2 binary was not available for independent re-open/recalculation. Therefore V2.2 corrections are verified only as documented in DOC-056, not independently verified against the workbook binary.
- DOC-017/DOC-049 are earlier baseline audits; later W1 work in DOC-054..058 changes the documentary specificity picture. Preserve historical counts with their dates/scopes; do not mix the old 53/88 generic count with the later W1-specific 16→14 progression as if they were the same audit snapshot.

### Next Session 05 work queue
1. Reconcile DOC-050 D-01..D-06 approval status against QLDA-002/decision log and the actual owner approval evidence; propose a narrow metadata correction only after confirming the exact decision references.
2. Prepare a DOC-058 remediation matrix for the 1 critical blocker, 6 material gaps and 3 clarifications, linking each to the source attribute, DOC-057 candidate, required evidence, owner, and exit condition. Keep all as PROPOSED/BLOCKED as appropriate.
3. Keep the 88-row staging registry unchanged until reviewed contracts are ready; do not mark candidate DOC-057 prose as approved measure IDs or validator coverage.
4. Obtain/locate the authoritative V2.2 workbook binary before claiming source workbook verification or reconciling individual rows.
5. Preserve DOC-059 Option C and all OVR/G10/runtime-binding locks. No DDL, production DB, scoring, gameplay binding, code or Unreal work is authorized by this audit.

No canonical domain document, workbook, validator implementation, branch history, PR state, or runtime state was changed by this audit.



---

## 232. Session 05 — DOC-058 W1 remediation checklist (2026-12-29, UTC+7)

**Status: REMEDIATION CHECKLIST PREPARED / ALL ITEMS PROPOSED OR BLOCKED / NO SOURCE DEFINITIONS, WORKBOOK, REGISTRY OR VALIDATORS MODIFIED.**

This checklist operationalizes DOC-058 findings for a controlled future revision of DOC-057. It does not approve any measurement or create formal measure IDs.

| Attribute | Status | Required remediation before contract acceptance |
|---|---|---|
| ATTR_TECH_02 | BLOCKED — critical ownership overlap with BALL_01 | Preserve source wording/IDs. Obtain explicit construct ownership decision jointly considering BALL_01 and BALL_02. Do not use DOC-057's cleanliness-vs-useful-outcome split as approved. Controlled tests may predeclare target regions; match telemetry must not infer hidden intent. |
| ATTR_TECH_08 | PROPOSED — material gap | Separate passer-controlled release speed/vector/trajectory from arrival-window compatibility. Condition the latter on receiver run and defender state; do not classify every interception as pass-execution failure. |
| ATTR_TECH_09 | PROPOSED — material gap | Add ball spin/curve and delivery strata (open play, set piece, cut-back). Separate delivery geometry from receiver/defender/keeper contest outcomes. |
| ATTR_TECH_11 | PROPOSED — material gap | Separate controlled tests with predeclared target from ordinary match observations. Record contact/release state; do not infer intended target from goal/save outcome. Keep shot choice, block and goalkeeper response separate. |
| ATTR_ATTACK_02 | PROPOSED — material gap | Define individual contribution via a versioned annotation rubric or matched counterfactual. Include support, decoy/pinning and structure-preservation behaviors; raw distance alone is not utility. |
| ATTR_ATTACK_05 | PROPOSED — material gap | Separate detection/selection from post-commitment movement quality, path, corridor entry and occupation before closure. Preserve boundaries with ATTACK_01, ATTACK_02 and ATTACK_04. |
| ATTR_GK_03 | PROPOSED — material gap | Define catchable-ball/task envelope independently of outcome and keeper ability. Record uncertainty and initial keeper state; separate catch, punch-appropriate, non-catchable and ambiguous trials. Evaluate handling only among eligible catch attempts. |
| ATTR_TECH_03 | PROPOSED — protocol clarification | Define controllability envelope, touch cadence/sequence, deliberate release/pass, opponent challenge, route width/speed and sequence-level sampling unit. |
| ATTR_PHY_03 | PROPOSED — protocol clarification | Define stabilization as an observable threshold/tolerance sustained for a fixed duration; keep reactive cue latency separate from preplanned change-of-direction execution. |
| ATTR_DEF_01 | PROPOSED — protocol clarification | Define actor-visible cue taxonomy, visibility/occlusion, cue onset, reproducible threat labels and false-alarm denominator. Never label using unavailable cues or future outcomes. |
| ATTR_ATTACK_01 | NO BLOCKING CONTRADICTION FOUND IN DOC-058; NOT ACCEPTED | Retain role/instruction-aware annotation rubric, feasible-position set and sampling snapshots; do not judge solely by eventual pass/goal. |
| ATTR_TECH_04 | NO BLOCKING CONTRADICTION FOUND IN DOC-058; NOT ACCEPTED | Version defender-active/reachability, bypass and retained-control horizon, and outcome taxonomy. Separate attempt selection from execution. |
| ATTR_BALL_03 | NO BLOCKING CONTRADICTION FOUND IN DOC-058; NOT ACCEPTED | Define pressure onset/sector/intensity and opponent reach/strength controls; separate shielding from close control, strength, balance and take-on. |

### Cross-cutting acceptance requirements
- Define eligible opportunities independently of player success; report numerator, denominator, exclusions and censoring. No opportunity is NOT_ASSESSED, not zero.
- Separate controlled-test ground truth from ordinary match telemetry. Do not infer hidden intended targets, optimal options or team-space contribution without explicit intent telemetry, matched counterfactual or reviewed annotation.
- Preserve raw observations, actor intent/inference, execution and team outcome as distinct data.
- Specify task-specific controls, actor-visible information, role/instruction, tracking validity, protocol version, uncertainty and missingness.
- Keep DOC-057 candidate status until a domain review and source crosswalk are complete. No formal measure IDs, validators, 0–99 anchors, OVR/G10 or runtime binding are authorized by this checklist.
- TECH_02/BALL_01 remain governed by DOC-059 Option C: unchanged source rows/IDs, no independent scoring pending discriminant and incremental-validity/ablation evidence.

### Immediate next dependency
The TECH_02/BALL_01 owner decision is already recorded as Option C in DOC-059. The remaining work is to revise DOC-057's candidate operational protocols against this checklist, then re-review against the exact authoritative V2.2 workbook binary. The binary was not present in the audited documentation branch; obtain it before claiming source-level workbook verification.

No canonical domain document, source workbook, registry, validator implementation, code, PR state or runtime state was changed by this checklist.



---

## 233. Session 05 — authoritative AUD-002 V2.2 workbook received and independently inspected (2026-12-29, UTC+7)

**Status: SOURCE WORKBOOK RECEIVED / FILE OPENED AND STRUCTURALLY INSPECTED / 88-ROW ID CROSSWALK VERIFIED / PHY_02 AND ATTACK_04 V2.2 MEASUREMENT CONTENT CONFIRMED / EMPIRICAL VALIDATION STILL NOT RUN.**

The project owner supplied the authoritative workbook in the current project source:
- File: `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`
- SHA-256: `1019c106911a4da24a16c8d3c5c2b6855e6d99d40995168d198d1d278e88b224`
- Size: 200,216 bytes.
- Opened successfully; 39 worksheets were detected.

### Direct workbook inspection
1. Sheet `00_HUONG_DAN` explicitly identifies AUD-002 V2.2 and says the PHY_02 / ATTACK_04 measurement matrix edits are limited to measured quantities, calculation methods and control variables; IDs, definitions, data class, value direction, OVR/G10 and runtime gates remain unchanged.
2. Sheet `27_AUD002_DO_LUONG` contains the two corrected rows:
   - `ATTR_PHY_02 — Tốc độ tối đa`: primary measure is peak running velocity (m/s) in a pre-registered stable tracking window. Time/distance to peak are secondary descriptors. The protocol separates the 0–10 m split assigned to acceleration (`ATTR_PHY_01`), controls runway/start velocity/equipment/surface/environment/load/ball/tracking quality, and treats insufficient runway or tracking dropout as INVALID/NOT_ASSESSED rather than low speed.
   - `ATTR_ATTACK_04 — Canh thời điểm chạy chỗ`: primary measure is absolute timing offset from a pre-registered advantageous start window (direction is LOWER_IS_BETTER for the absolute offset); signed early/late timing and outcome classes are retained. The protocol records passer readiness, receiver run onset, ball release, defensive line/offside state and distinguishes early/offside, late, synchronized, blocked lane, unavailable pass and delivery error despite valid timing. It does not score solely by goal outcome.
3. The source dictionary (sheet 04) contains 88 attribute IDs; mapping sheet 36 contains 88 unique IDs. Direct set comparison returned zero missing IDs and zero extra IDs.
4. Sheet 38's own integrity summary reports 88 source attributes, 88 mapping IDs, unique IDs and zero source/mapping symmetric difference. This is a workbook structural check, not an independent empirical validation.

### Important limits and metadata issue
- Workbook sheet 38 explicitly reports empirical mapping validation 0/88, physical schema/DDL implementation 0, and runtime bindings enabled 0. Runtime binding remains proposed/locked.
- Sheet 29 keeps measurement/telemetry at “created proposal — not tested”, source/provenance and reliability/calibration/ablation gates uncompleted.
- A metadata inconsistency remains: sheet 00 row 13 and sheet 17 still display AUD-002 V1.8 review labels, while sheet 00 row 18 explicitly records V2.2 and sheets 27–38 contain later schema/mapping additions. Preserve this as a controlled metadata reconciliation item; do not silently rewrite workbook metadata.
- The workbook's V2.2 PHY_02 and ATTACK_04 contents are now independently verified from the supplied binary. This does not retroactively make DOC-057 candidate protocols approved or empirically validated.

### Next Session 05 action
Reconcile DOC-057 candidate W1 protocols against the actual V2.2 workbook, explicitly exclude the two corrected rows from the unresolved source-mismatch queue, retain DOC-058 blockers/clarifications and DOC-059 Option C, then prepare a proposed controlled revision for domain review. Do not promote candidates to approved measurement contracts, validators, score anchors, OVR/G10 weights, DDL or runtime bindings without separate evidence and approval.

No workbook content, canonical domain document, registry, validator, code, PR or runtime state was changed by this inspection.


---

## 234. Session 05 — full AUD-002 V2.2 workbook ingestion and sheet-level inventory (2026-12-29, UTC+7)

**Status: ALL 39 WORKSHEETS LOADED / SHEET-LEVEL INVENTORY RECORDED / CORE DATA DOMAINS AND CROSS-SHEET CONTRACTS MAPPED / NO APPROVAL OR IMPLEMENTATION STATUS PROMOTED.**

### Source identity
- File: `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`
- SHA-256: `1019c106911a4da24a16c8d3c5c2b6855e6d99d40995168d198d1d278e88b224`
- Size: 200,216 bytes.
- Workbook opens successfully with 39 worksheets. Every worksheet was loaded and its dimensions/non-empty-cell count and header/data-row structure inventoried. This section records the workbook's information architecture and key cross-sheet contracts; it is not a verbatim export of every cell.

### Complete worksheet inventory
| Sheet | Data rows (excluding first row) | Domain / role |
|---|---:|---|
| 00_HUONG_DAN | 17 | Workbook purpose, usage boundaries, version notes and interpretation warnings |
| 01_HE_THONG | 15 | System catalogue: scope, inputs, outputs and dependencies |
| 02_DINH_DANH | 22 | Entity identity fields and identifier rules |
| 03_MUA_THE | 18 | Card groups, target entities and card data rules |
| 04_TU_DIEN_THUOC_TINH | 88 | Canonical 88-attribute dictionary: ID, group, Vietnamese name, measurement definition, semantic boundary, scale and notes |
| 05_BAN_SAC_CAU_THU | 22 | Player identity/persona profile categories and anti-inference rules |
| 06_THU_VIEN_KY_NANG | 48 | Skill library, activation conditions, simulation effects, animation requirements and balance limits |
| 07_THU_VIEN_DAC_TINH | 15 | Trait/specialty library, activation, tier, evidence and limits |
| 08_BO_MAY_AI | 8 | AI capability layers and their inputs/outputs/error sources |
| 09_HANH_VI_AI | 14 | AI behaviors by match phase, activation conditions, influences and failure modes |
| 10_HLV_CHIEN_THUAT | 14 | Manager capability groups and typed fields |
| 11_VAT_LY_BONG | 10 | Ball physics system components and governing principles |
| 12_HOAT_ANH_HINH_ANH | 13 | Animation/image groups, data links and constraints |
| 13_THI_DAU_KIEM_THU | 8 | Match/test categories and acceptance criteria |
| 14_KINH_TE_SU_KIEN | 12 | Economy/event rules and anti-abuse controls |
| 15_XAC_MINH_NGUON | 11 | Source/provenance field definitions |
| 16_TRANG_THAI_DUYET | 25 | Approval states, boundaries and outstanding decisions |
| 17_AUD002_RA_SOAT | 47 | AUD-002 dictionary review and issue register |
| 18_AUD002_KY_THUAT | 19 | Technical attribute decomposition |
| 19_AUD002_THE_CHAT | 11 | Physical attribute decomposition |
| 20_AUD002_TU_DUY_TAM_LY | 11 | Cognitive/mental attribute decomposition |
| 21_AUD002_TAN_CONG | 8 | Attacking attribute decomposition |
| 22_AUD002_PHONG_NGU | 9 | Defending attribute decomposition |
| 23_AUD002_THU_MON | 10 | Goalkeeping attribute decomposition |
| 24_AUD002_TUONG_TAC_BONG | 7 | Ball-interaction attribute decomposition |
| 25_AUD002_CHUYEN_DONG | 8 | Movement attribute decomposition |
| 26_AUD002_PHONG_DO | 5 | Form/condition attribute decomposition |
| 27_AUD002_DO_LUONG | 90 | 88-attribute measurement matrix plus title/instruction rows |
| 28_AUD002_HIEU_CHUAN | 11 | Score calibration framework; cohort, reliability, uncertainty and validation cautions |
| 29_AUD002_NGHIEM_THU | 12 | Acceptance gates, evidence requirements, owners and current status |
| 30_AUD002_SCHEMA | 13 | Logical entities, ownership, granularity, temporal scope and storage policy |
| 31_AUD002_VONG_DOI | 9 | Lifecycle, revision, timestamp, snapshot, fallback and retention rules |
| 32_AUD002_TU_DIEN_TRUONG | 21 | Canonical field/type/status dictionary |
| 33_AUD002_RANG_BUOC | 28 | 28 proposed logical constraints and failure conditions |
| 34_AUD002_TEST_SCHEMA | 22 | 22 synthetic reference test cases and expected results |
| 35_AUD002_KET_QUA | 7 | Test/implementation result summary and explicit limitations |
| 36_AUD002_ANH_XA_88 | 90 | 88-attribute logical storage mapping plus title/instruction rows |
| 37_AUD002_TRACE_SUBSYSTEM | 90 | 88-attribute proposed subsystem traceability plus title/instruction rows |
| 38_AUD002_DOI_CHIEU | 26 | Workbook integrity and crosswalk checks |

### Integrated domain model captured from the workbook
1. **Game/system catalogue:** system boundaries and dependencies; entity identifiers; card groups; source provenance and approval-state vocabulary.
2. **Player model:** 88 attributes across the dictionary and nine decomposition domains; player identity/persona; skills and specialties. The workbook separates descriptive identity, baseline ability, state, risk, response and other contextual data rather than treating all fields as a single rating.
3. **AI and match simulation:** AI capability layers, phase-specific behaviors, manager/strategy inputs, ball physics, match/test requirements, animation and visual presentation dependencies.
4. **Card and economy model:** card categories and rules, event/economy controls and anti-abuse requirements.
5. **AUD-002 measurement system:** operational definitions and semantic boundaries, measurement quantity/method/control variables, calibration framework, provenance, approval status and acceptance gates.
6. **Logical persistence model:** identity and season/competition profiles; attribute definition/version; attribute values and provenance; sparse foot/competition overrides; runtime MatchState; injury-risk and body-profile records; card/save/artwork-related entities and lifecycle rules. Treat these as logical proposals where marked, not as deployed database structures.
7. **Crosswalk and consumers:** each of 88 source attributes is mapped to a logical storage destination and proposed subsystem consumer with access mode, transform/gating and double-count/conflict guard. The trace sheet explicitly says no runtime binding is enabled by the workbook.

### Core structural checks re-recorded
- Sheet 04: 88 source attribute IDs.
- Sheet 36: 88 mapped attribute IDs; 88 unique.
- Source-to-mapping symmetric difference: 0 missing and 0 extra IDs.
- Sheet 37: 88 attribute-to-subsystem trace rows.
- Sheet 33: 28 proposed constraints.
- Sheet 34: 22 synthetic reference tests; sheet 35 reports 22/22 PASS for the reference validator.
- These checks establish workbook structure and fixture/reference logic only. They do not establish empirical validity, production database enforcement, concurrency behavior, migration/restore readiness or runtime correctness.

### Measurement and acceptance interpretation
- The 88 attribute rows have draft operational definitions and are represented in the measurement matrix, but the presence of a row is not proof that its protocol has been run or empirically validated.
- The workbook's acceptance checklist leaves substantive review, schema verification, telemetry trials, source/provenance, reliability, calibration and ablation gates incomplete or awaiting review.
- The workbook result summary records 0 DB-specific tests and 0 OVR/gameplay gate approvals. Proposed logical constraints are not deployed DB constraints.
- Preserve raw observations, normalized values, value status, uncertainty, evidence lineage, protocol/definition versions and missingness distinctions. Missing or not-assessed is not zero.
- Preserve the separation between season baseline and match state; state/risk/response/descriptive variables must not silently become baseline ability or OVR inputs.
- No 0–99 anchors, OVR/G10 weights, formal validator implementation, physical DDL, production migration or runtime binding is authorized merely by the workbook's presence.

### Existing Session 05 decisions remain in force
- DEC-018 four-layer PSCIS: Player → PlayerSeasonProfile → CardVariant → CardInventory, with the approved identity and ownership boundaries.
- DEC-019 nine Player DNA groups.
- DEC-020 specialty/hidden-trait tiers do not automatically grant OVR.
- DEC-021 AI perception is limited, not omniscient.
- DEC-027 / DEC-059: preserve TECH_02 and BALL_01 source rows and IDs; defer independent scoring/distinction pending evidence.
- The V2.2 corrections for PHY_02 and ATTACK_04 are confirmed from the actual binary; do not re-open them as the old source-matrix mismatch. This does not certify their empirical reliability or authorize gameplay binding.
- The V1.8 labels still visible in parts of the workbook remain a metadata reconciliation issue; do not silently rewrite them.

### Next work queue
1. Use the full workbook as the source crosswalk when revising DOC-057; distinguish already-corrected source rows from genuinely unresolved protocol/construct gaps.
2. Reconcile the workbook's approval/status sheet and AUD-002 review labels with QLDA-002 and the recorded owner decisions before changing any approval metadata.
3. Re-review each W1 candidate against sheets 04, 17–27, 28–29 and 36–38, preserving source wording and IDs unless separately approved.
4. Keep all candidate measurement contracts PROPOSED/BLOCKED until domain review, evidence, protocol reproducibility and owner approval are recorded.
5. Do not implement validators, DDL, runtime consumers or score/OVR changes as part of this ingestion step.

No workbook cell, canonical domain document, registry, validator implementation, source code, PR state or runtime state was modified by this ingestion. Only this Master Handoff inventory was updated.


---

## 234. Session 05 — full AUD-002 V2.2 workbook ingestion and 39-sheet index (2026-12-29, UTC+7)

**Status: FULL WORKBOOK INGESTED INTO SESSION 05 WORKING CONTEXT / ALL 39 SHEETS ENUMERATED AND READ / STRUCTURAL INVENTORY RECORDED / NO DOMAIN APPROVAL OR IMPLEMENTATION IMPLIED.**

### Source identity and integrity
- Authoritative project-source file: `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`.
- SHA-256: `1019c106911a4da24a16c8d3c5c2b6855e6d99d40995168d198d1d278e88b224`.
- Size: 200,216 bytes.
- Opened successfully with spreadsheet parser; 39/39 worksheets read.
- This is the source workbook supplied by the project owner. It is not yet stored as a binary in this documentation branch; the hash is the identity anchor for future re-checks.

### Complete worksheet inventory
| Sheet | Rows × columns | Scope / role |
|---|---:|---|
| 00_HUONG_DAN | 18 × 3 | Purpose, scope, language, opaque-ID/data provenance rules, version history V1.1/V1.8/V1.9/V2.0/V2.2 and limitations. |
| 01_HE_THONG | 16 × 6 | System catalogue and subsystem dependencies: identity, season, card, attributes, DNA, skills, traits, AI, tactics, physics, animation, match, economy, events, verification. |
| 02_DINH_DANH | 23 × 5 | Entity identity model: Player, Manager, Club, NationalTeam, Competition, Season, tenures, registrations, call-ups, competition season/entries, Stadium, SaveProfile, CardType, CardVariant, CardInventory, Match, MatchParticipant. |
| 03_MUA_THE | 19 × 5 | Player/manager card series and season/event taxonomy. |
| 04_TU_DIEN_THUOC_TINH | 89 × 8 | Canonical 88-attribute dictionary and group IDs. |
| 05_BAN_SAC_CAU_THU | 23 × 6 | Player DNA groups and identity/trait structure. |
| 06_THU_VIEN_KY_NANG | 49 × 8 | Skill/action catalogue with execution prerequisites and animation linkage. |
| 07_THU_VIEN_DAC_TINH | 16 × 8 | 15 traits/specialties; Bronze/Silver/Gold contextual activation, not unconditional buffs. |
| 08_BO_MAY_AI | 9 × 7 | AI layers: perception, anticipation, evaluation, decision, execution, memory, team coordination, explainable error. |
| 09_HANH_VI_AI | 15 × 7 | Context-triggered on-ball, off-ball and defensive behaviors, with influences and failure modes. |
| 10_HLV_CHIEN_THUAT | 15 × 6 | Manager DNA, formations, build-up, pressing, defense, transitions, attack, set pieces, substitutions and development. |
| 11_VAT_LY_BONG | 11 × 6 | Body, locomotion, collision, ball and environment physics principles. |
| 12_HOAT_ANH_HINH_ANH | 14 × 6 | Animation and visual asset categories linked to DNA, action, identity and rights constraints. |
| 13_THI_DAU_KIEM_THU | 9 × 5 | Match rules, AI, physics, DNA, balance, goalkeeper, replay and network test categories. |
| 14_KINH_TE_SU_KIEN | 13 × 5 | Free-to-play currencies, event rewards, box draw, pity, duplicates and balance constraints. |
| 15_XAC_MINH_NGUON | 12 × 3 | Evidence/provenance fields, verification statuses, source confidence and audit history. |
| 16_TRANG_THAI_DUYET | 26 × 4 | Approved decisions Q-001..Q-007 and DEC-013..DEC-026, plus unresolved technical/design decisions. |
| 17_AUD002_RA_SOAT | 48 × 9 | AUD-002 version/review history and nine-group audit framing. |
| 18_AUD002_KY_THUAT | 20 × 9 | 19 TECH attribute operational definitions, boundaries, classes, directions and scenarios. |
| 19_AUD002_THE_CHAT | 12 × 9 | 11 PHY attribute definitions and test distinctions. |
| 20_AUD002_TU_DUY_TAM_LY | 12 × 9 | 11 MENTAL attribute definitions and test distinctions. |
| 21_AUD002_TAN_CONG | 9 × 9 | 8 ATTACK attribute definitions and test distinctions. |
| 22_AUD002_PHONG_NGU | 10 × 9 | 9 DEF attribute definitions and test distinctions. |
| 23_AUD002_THU_MON | 11 × 9 | 10 GK attribute definitions and test distinctions. |
| 24_AUD002_TUONG_TAC_BONG | 8 × 9 | 7 BALL attribute definitions and test distinctions. |
| 25_AUD002_CHUYEN_DONG | 9 × 9 | 8 MOVE attribute definitions and test distinctions. |
| 26_AUD002_PHONG_DO | 6 × 9 | 5 COND/form-state attributes and test distinctions. |
| 27_AUD002_DO_LUONG | 91 × 15 | 88-row measurement/telemetry proposal matrix, controls, scenarios, sources, confidence, sample proposals and acceptance gates. |
| 28_AUD002_HIEU_CHUAN | 12 × 7 | Calibration stages; prohibits subjective 0–99 anchors before cohort/reliability/bias evidence. |
| 29_AUD002_NGHIEM_THU | 13 × 7 | Acceptance gates, evidence requirements, current statuses and owners. |
| 30_AUD002_SCHEMA | 14 × 10 | Logical entities, ownership/FKs, granularity, persistence, versioning and default OVR/gameplay policy. |
| 31_AUD002_VONG_DOI | 10 × 8 | Entity creation/update/retention, timestamps, revision, snapshot/fallback and error controls. |
| 32_AUD002_TU_DIEN_TRUONG | 22 × 6 | Shared field dictionary: entity IDs, schema/revision/definition versions, value/provenance/state fields. |
| 33_AUD002_RANG_BUOC | 29 × 8 | 28 proposed schema constraints (SC-001 onward). |
| 34_AUD002_TEST_SCHEMA | 23 × 8 | 22 synthetic reference test scenarios for constraints and expected outcomes. |
| 35_AUD002_KET_QUA | 8 × 4 | Test summary and explicit limits: 22/22 reference fixture logic PASS, no DB integration/concurrency test. |
| 36_AUD002_ANH_XA_88 | 91 × 23 | 88-attribute logical storage mapping, provenance, fallback, overrides, OVR/gameplay policy, subsystem and acceptance gate. |
| 37_AUD002_TRACE_SUBSYSTEM | 91 × 12 | 88-attribute subsystem traceability, bounded access and proposed binding status. |
| 38_AUD002_DOI_CHIEU | 27 × 5 | Workbook integrity checks and implementation/empirical status summary. |

### Canonical attribute distribution
The 88 IDs in sheet 04 are grouped as follows:
- TECH: 19
- PHY: 11
- MENTAL: 11
- GK: 10
- DEF: 9
- ATTACK: 8
- MOVE: 8
- BALL: 7
- COND: 5

Sheet 36 has 88 mapped IDs. Direct source-to-mapping set comparison: 88 source IDs, 88 unique mapping IDs, zero missing, zero extra. Sheet 37 also contains 88 attribute trace rows. These checks establish workbook structure and coverage, not empirical validity.

### Full-workbook domain rules now loaded into Session 05 context
1. **Identity and provenance:** internal PKs are opaque and immutable; display aliases and external/source IDs remain separate. No player facts may be inferred. Real-world values require source, checked date, verification state and audit history.
2. **Season/card data:** season profile is the baseline; competition profile is sparse and created only for meaningful deltas. SaveProfile slots are offline-independent; each CardInventory instance belongs to exactly one SaveProfile. CardVariant is shared by Player/Manager with an XOR source-profile relationship.
3. **Player DNA:** nine attribute groups and separate skill/trait libraries. Traits are contextual specialties, not unconditional stat buffs or replacements for base attributes.
4. **AI:** perception is limited and time/visibility/occlusion constrained. The pipeline separates perception, prediction, evaluation, decision and execution; errors should be explainable rather than arbitrary.
5. **Physics/presentation:** acceleration, braking, turning, collisions, ball contact and environmental effects must remain continuous/physically bounded; animation and visual assets are downstream representations with identity/rights constraints.
6. **Economy:** free-to-play progression, transparent box-draw/pity/duplicate handling; no paid power, no Team Color, Mini Color maximum +3. OVR 40–99 remains a product rule, not an approved formula.
7. **Measurement:** sheet 27 is a test/telemetry proposal. Every measure needs opportunity definition, controls, units, denominator, uncertainty, missingness and source quality. Sheet 28 prohibits intuitive 0–99 anchoring. Sheet 29 acceptance is evidence-gated.
8. **Storage:** sheets 30–32 are logical design, not physical DDL. Missing values are not zero; raw measurement, normalized value and game score are separate; revisions and definition versions preserve history.
9. **Constraints/tests:** 28 constraints are proposed; 22/22 PASS applies only to synthetic reference fixtures, not DB implementation, concurrency, migration or runtime.
10. **Mapping/consumers:** sheets 36–37 are logical mapping and proposed subsystem traceability only. OVR is excluded by default; gameplay bindings remain locked until measurement, calibration, ablation and subsystem acceptance.

### V2.2 source corrections
- `ATTR_PHY_02`: peak running velocity in m/s is the primary measure; 0–10 m acceleration remains separate under PHY_01. Invalid runway/tracking conditions must not be scored as low ability.
- `ATTR_ATTACK_04`: primary measure is absolute timing offset from a pre-registered advantageous run-start window; signed early/late timing and outcome categories remain available. The protocol separates timing from pass delivery/lane availability and does not score only by goal outcome.
- As stated in sheet 00, V2.2 changes only measured quantity, calculation and control variables for these two rows; IDs, definitions, data class, value direction, OVR/G10 and runtime gates remain unchanged.
- A workbook metadata conflict remains: the sheet 00 version history and sheet 17 review label still show V1.8 in places while sheet 00 also records V2.2 and sheets 27–38 include later material. Do not silently normalize these labels.

### Current status boundaries
- Structural source/mapping coverage: 88/88.
- Empirical validation: 0/88 (no empirical cohort/independent validation established by this workbook).
- Physical schema/DDL: not implemented.
- Runtime bindings enabled: 0.
- Measurement protocols: proposals, not tested/accepted.
- Calibration anchors 0–99: not established.
- 28 schema constraints: proposed only.
- 22/22 tests: synthetic reference fixture logic only.
- DOC-059 Option C remains controlling for TECH_02/BALL_01: preserve both source rows and IDs, defer distinction and disable independent scoring pending evidence.
- DOC-058 remediation findings remain active for the other W1 candidates. The two V2.2 source-mismatch corrections PHY_02 and ATTACK_04 are no longer unresolved source-mismatch items, but this does not mean their empirical measures are accepted.

### Session 05 operating note
The full workbook's contents are now part of this session's working context and this section is the durable repository index. For future detailed attribute work, retrieve the exact source row(s) from the workbook before drafting a candidate protocol. Do not treat this ingestion as approval, implementation, or proof that the binary is committed to GitHub.

No workbook cells, canonical domain docs, registry rows, validator code, DDL, gameplay/OVR bindings, PR state or runtime state were modified by this ingestion.


---

## 235. Session 05 — source-of-truth hierarchy and V2.2 workbook governance (2026-12-29, UTC+7)

**Status: GOVERNANCE CLARIFICATION / GITHUB CANONICAL / WORKBOOK BINARY NOT YET PRESENT IN THIS BRANCH.**

### Controlling source rule
- GitHub repository content on the designated project branch is the official, controlling project record.
- The current branch for this handoff is `docs/project-control-master-handoff-20261226`.
- Project-uploaded files, local copies, chat summaries and uncommitted drafts are reference inputs only. They do not supersede GitHub.
- If an uploaded workbook conflicts with a GitHub-tracked document, registry, decision record or approved status, do not silently prefer the workbook. Record the discrepancy and resolve it through the project approval/change process.
- A workbook version label (including V2.2) does not by itself make it canonical. The exact binary must be committed to GitHub, with a recorded path, commit, SHA-256 and approval/provenance status, before it can be treated as an official repository artifact.
- Until that happens, the uploaded V2.2 workbook may be used as a comparison/reference input only. No canonical definitions, registry rows, decision states, measurement contracts or implementation artifacts may be changed solely because of its contents.

### Repository inspection
- Inspected the recursive Git tree at the current branch head.
- Confirmed the current tree contains DOC-056, DOC-057, DOC-058, DOC-059 and the Master Handoff.
- No `.xlsx`, `.xls` or `.ods` workbook binary is tracked in the inspected branch tree.
- DOC-057 remains status CANDIDATE GAP-RESOLUTION — DOMAIN/MEASUREMENT REVIEW REQUIRED.
- DOC-058 remains the active cross-contract review record.
- DOC-059 Option C remains controlling for TECH_02/BALL_01.
- The existing handoff's Section 234 records an uploaded workbook identity/hash, but that record does not mean the workbook binary is committed or canonical in GitHub.

### Session 05 execution rule
1. Read GitHub canonical files first for every task.
2. Use uploaded workbook content only to identify candidate discrepancies or prepare a proposed crosswalk.
3. Preserve existing GitHub decisions and source IDs unless an authorized decision changes them.
4. Make proposed changes in a clearly marked proposal/draft; do not promote candidate measurement protocols to APPROVED.
5. After an authorized repository update, fetch back the exact path and verify the resulting commit/blob SHA.
6. If the canonical GitHub record cannot be read or synchronized, report OUT OF SYNC and stop before claiming completion.

### Immediate next task
Prepare a GitHub-first DOC-057 remediation review. Compare each remaining W1 candidate against the GitHub-tracked source definitions, DOC-057, DOC-058 and approved decision records. The uploaded V2.2 workbook may be used as a secondary discrepancy check only. Do not modify the canonical workbook, registry, source definitions, validator implementation, schema or runtime bindings in this review.

No canonical domain document, registry, workbook binary, validator, schema, source code, PR state or runtime state was modified by this governance clarification.


---

## 236. Session 05 — GitHub-first DOC-057 remediation review (2026-12-29, UTC+7)

**Status: DOCUMENTARY REVIEW COMPLETE / CANDIDATE ONLY / NO DOMAIN APPROVAL OR IMPLEMENTATION.**

### Canonical inputs reviewed
All inputs below were read from the official GitHub branch `docs/project-control-master-handoff-20261226` before considering any external workbook:
- `docs/DOC-057_AUD002_W1_MEASUREMENT_GAP_RESOLUTION.md` — blob `0598f7dfdb853a1188c7e7b6f5e42c09456eae35`.
- `docs/DOC-058_AUD002_W1_CROSS_CONTRACT_CONSISTENCY_REVIEW.md` — blob `4b690a4502a72878d44bcfd14551538142bde57b`.
- `docs/DOC-059_AUD002_TECH02_BALL01_OWNER_DECISION_PACK.md` — blob `0f231eca429fa9b9064495f7b5cfb489979ef033`.
- GitHub tree inspection confirms the V2.2 workbook binary is not tracked in this branch. Accordingly, this review does not treat the uploaded binary as an official source or use it to overwrite repository content.

### Reconciled W1 work queue
DOC-057 already scopes the remaining 14 IDs after the two V2.2 source-matrix corrections recorded in DOC-056. The 14 IDs form 13 remediation units because TECH_02 and BALL_01 are one joint ownership blocker.

| Work unit | Attribute IDs | Canonical status | Required next action |
|---|---|---|---|
| U1 | TECH_02 + BALL_01 | BLOCKED — DEC-059 Option C | Preserve both source rows/IDs. No distinct measure, independent score or validator. Reopen only with controlled evidence and explicit owner approval. |
| U2 | TECH_08 | PROPOSED — material gap | Separate passer-controlled release speed/vector/trajectory from receiver arrival-window compatibility; condition the latter on receiver run and defender state. |
| U3 | TECH_09 | PROPOSED — material gap | Add spin/curve and delivery strata; separate delivery geometry from receiver/defender/keeper contest outcome. |
| U4 | TECH_11 | PROPOSED — material gap | Separate controlled predeclared-target tests from match telemetry; do not infer hidden target intent from goal/save. |
| U5 | ATTACK_02 | PROPOSED — material gap | Establish individual attribution via versioned annotation or matched counterfactual; include support, decoy/pinning and structure preservation. |
| U6 | ATTACK_05 | PROPOSED — material gap | Separate detection/selection from post-commitment path, corridor entry and occupation before closure. |
| U7 | GK_03 | PROPOSED — material gap | Define catchability independently of keeper ability/outcome; record uncertainty and separate catch, punch-appropriate, non-catchable and ambiguous cases. |
| U8 | TECH_03 | PROPOSED — protocol clarification | Specify controllability envelope, touch sequence/cadence, deliberate release, opponent challenge, route/speed and sampling unit. |
| U9 | PHY_03 | PROPOSED — protocol clarification | Define stabilization as an observable threshold/tolerance sustained for a fixed duration; keep reactive cue latency separate. |
| U10 | DEF_01 | PROPOSED — protocol clarification | Define actor-visible cue taxonomy, visibility/occlusion, cue onset, reproducible threat labels and false-alarm denominator. |
| U11 | TECH_04 | CANDIDATE — no blocking documentary contradiction in DOC-058 | Clarify defender-active/reachability, bypass and retained-control horizon, plus outcome taxonomy. Not accepted or empirically validated. |
| U12 | ATTACK_01 | CANDIDATE — no blocking documentary contradiction in DOC-058 | Define role-aware annotation rubric, feasible-position set and sampling snapshots. Not accepted or empirically validated. |
| U13 | BALL_03 | CANDIDATE — no blocking documentary contradiction in DOC-058 | Define pressure onset/sector/intensity and opponent controls; separate shielding from close control, strength, balance and take-on. Not accepted or empirically validated. |

### Cross-cutting acceptance conditions
Every proposed W1 contract must:
1. Define eligible opportunities independently of success and expose numerator, denominator, exclusions and censoring.
2. Return NOT_ASSESSED when no valid opportunity exists; never convert missing opportunity or invalid tracking to zero/failure.
3. Separate controlled-test ground truth from ordinary match telemetry and actor-visible information from hindsight.
4. Separate raw observations, intent/inference, execution and team outcome.
5. Declare task-specific controls, role/instruction, protocol/version, tracking validity, uncertainty and missingness.
6. Pass positive, negative, boundary and confound fixtures before validator design; empirical reliability/validity remains a separate evidence gate.

### Explicit correction and scope boundaries
- PHY_02 and ATTACK_04 are not part of DOC-057's remaining 14-ID queue. Their source-matrix mismatches were addressed by DOC-056 as V2.2 corrections. Do not re-add them as unresolved W1 source-mismatch rows based on the older DOC-054 audit.
- DOC-056's recorded corrections do not establish empirical validation or authorize scoring/runtime binding.
- DOC-059 Option C is the controlling owner decision for TECH_02/BALL_01. DOC-057's proposed cleanliness-vs-useful-outcome split must not be used as an approved construct boundary.
- The three candidates with no blocking documentary contradiction (TECH_04, ATTACK_01, BALL_03) are not approved measures.
- No formal measure IDs, validators, 0–99 anchors, OVR/G10 formulas, schema DDL, player-data import or runtime bindings are authorized by this review.

### Disposition
DOC-057 remains CANDIDATE GAP-RESOLUTION — DOMAIN/MEASUREMENT REVIEW REQUIRED. This section is a GitHub-derived review index and remediation queue, not a replacement DOC-057, not a source-definition change and not a domain approval. The next safe deliverable is a separately marked DOC-057 revision proposal that resolves the 12 non-blocked candidate IDs while preserving the TECH_02/BALL_01 hold. The canonical DOC-057, DOC-058, DOC-059, workbook registry and source definitions remain unchanged.

No workbook binary, canonical domain document, attribute registry, validator, schema, source code, PR state or runtime state was modified in this review.


---

## 237. Session 05 — DOC-060 W1 revision proposal created (2026-12-29, UTC+7)

**Status: PROPOSED — DOMAIN REVIEW REQUIRED — NOT APPROVED.**

### New GitHub document
- Path: `docs/DOC-060_AUD002_W1_REVISION_PROPOSAL.md`
- Document: DOC-060, version 0.1.0.
- Commit creating DOC-060: `4a97a4a2f5730a52b6d71dabc2bb8f80daa1b814`.
- Blob SHA verified by fetch-back: `f6f1b9784409fbc4f86c548165ce5d78834c5e87`.
- Scope: 12 non-blocked IDs — TECH_08, TECH_09, TECH_11, ATTACK_02, ATTACK_05, GK_03, TECH_03, PHY_03, DEF_01, TECH_04, ATTACK_01, BALL_03.
- DOC-060 contains candidate sampling units, event boundaries, observables, eligibility/exclusion rules, context controls, construct boundaries, fixture expectations and open domain-review items for all 12 IDs.

### Governance preserved
- DOC-057 remains the canonical candidate document; DOC-060 is a separate proposal and does not replace it.
- DOC-058 findings remain active.
- DOC-059 / DEC-027 Option C remains controlling for TECH_02/BALL_01; both source rows/IDs remain unchanged and independent scoring stays disabled.
- PHY_02 and ATTACK_04 remain outside this queue under DOC-056's recorded corrections.
- GitHub remains the official source of truth. Uploaded AUD-002 V2.2 workbook is not canonical while its exact binary/provenance is not committed and verified in the repository.

### Non-authorizations
No source definition, registry, workbook, schema, validator, formal measure ID, normalized score, OVR/G10, runtime binding, import pipeline or production database was changed. No empirical validation or implementation is claimed.

### Verification
DOC-060 was fetched back from the official branch. Verified 12 target IDs are present and status remains PROPOSED / NOT APPROVED. This handoff section records the proposal; it does not approve it.


---

## 238. Session 05 — DOC-061 domain review: TECH_08 / TECH_09 / TECH_11 (2026-12-29, UTC+7)

**Status: PROPOSED REVIEW FINDINGS — DOMAIN OWNER REVIEW REQUIRED — NOT APPROVED.**

### GitHub review baseline
- Read from official branch: DOC-057, DOC-058, DOC-059, DOC-060, AUD-002 source document, measurement registry and decision register.
- DOC-058 classifies TECH_08, TECH_09 and TECH_11 as material operational gaps.
- DOC-060 remains PROPOSED and subordinate to source definitions and DEC-027.
- No source-definition or registry change was made.

### New review artifact
- Path: `docs/DOC-061_AUD002_TECH08_TECH09_TECH11_DOMAIN_REVIEW.md`
- Version: 0.1.0
- Final blob SHA after correction: `caa51a64e33f2467b0779ff494295966ee223b9b`
- Creation commit: `507c3cb613746d84f729705c62185d2daa3db672`
- Follow-up correction commit: `2ef73ec9c8dc5bdd867775eca075744c5c127a70`

### Review disposition
- **TECH_08:** preserve separate passer release execution and receiver-window compatibility; resolve corridor annotation provenance, receiver reachability and outcome taxonomy.
- **TECH_09:** preserve delivery-versus-contest boundary; resolve delivery taxonomy, target provenance, spin/curve source and uncertainty.
- **TECH_11:** preserve strike-versus-selection/keeper/outcome boundary; resolve shot segmentation, multi-contact attribution, measurement-plane convention and contact observables.
- All three remain PROPOSED / DOMAIN REVIEW REQUIRED. No formal measure IDs, validators, scoring, OVR/G10 or runtime binding authorized.
- DOC-057, DOC-058, DOC-059, DOC-060 and canonical source definitions remain unchanged.

### Verification required
This section is a handoff record only. Fetch-back verification of DOC-061 and the updated Master Handoff is required before reporting synchronization complete.


---

## 239. Session 05 — DOC-075 domain review: TECH_03 / PHY_03 / DEF_01 (2026-12-29, UTC+7)

**Status: PROPOSED REVIEW FINDINGS — DOMAIN OWNER REVIEW REQUIRED — NOT APPROVED.**

### GitHub-first baseline reviewed
- DOC-020, DOC-021, DOC-023 source decomposition briefs.
- DOC-058 cross-contract findings.
- DOC-061 v0.2.0 consolidated candidate protocols and DOC-062 scenario fixture specification.
- DOC-065 bounded PHY_03 manual review, DOC-067 validator/CI follow-up, DOC-069 cognition visibility audit, DOC-073 v0.5 typed extension draft and DOC-074 coverage audit.
- TECH_03 CC-01..CC-05 and PHY_03 AG-01..AG-05 synthetic fixtures.
- DEF_01 DA-01..DA-05 draft fixtures.

### New review artifact
- Path: `docs/DOC-075_AUD002_TECH03_PHY03_DEF01_DOMAIN_REVIEW.md`
- Version: 0.1.0
- Status: PROPOSED REVIEW FINDINGS — DOMAIN OWNER REVIEW REQUIRED — NOT APPROVED.
- Creation commit: `57f50e97153a0febac51c91e5c9af16582326e07`
- Fetch-back verification pending.

### Review disposition
- **TECH_03:** CC-01..CC-05 provide synthetic executable coverage for sequence sampling, envelope excursion/loss, intentional release, challenge pre-emption and tracking dropout. Domain approval remains open for playable-envelope geometry, tight-space eligibility, challenge-window onset, corrective-touch/loss attribution and endpoint-specific estimands.
- **PHY_03:** AG-01..AG-05 provide synthetic fixture/CLI evidence as inventoried by DOC-074. Domain approval remains open for approach-speed protocol, turn geometry, stabilization operational criterion, endpoint estimands and reactive cue visibility/latency. DOC-067 CI is structural/semantic evidence only.
- **DEF_01:** DA-01..DA-05 are draft-only v0.5 artifacts, not production CLI coverage. All five contain PHY_03/AGILITY_PREPLANNED task metadata and PHY_03 references. DA-01 has unresolved visibility adjudication while marked eligible; DA-02/04/05 carry unrelated PHY_03 stabilization denominator entries; DA-03's non-cue record points to the cue event. These files cannot currently count as valid DEF_01 fixtures. Actor-view, cue taxonomy, false-alarm denominator and anti-hindsight contract gaps remain.
- No source definition, fixture, schema, validator, registry, scoring formula, OVR/G10, import pipeline or runtime binding was modified.

### Next safe action
Correct DEF_01 draft fixture traceability and typed cognition evidence before counting DA fixtures as coverage. Keep TECH_03 and PHY_03 candidate-only pending explicit domain decisions. Do not interpret the instruction to continue as domain approval.


---

## 240. Session 05 — DEF_01 draft fixture traceability repair (2026-12-29, UTC+7)

**Status: ADDITIVE DRAFT ENGINEERING REPAIR — VALIDATION PENDING — NOT DOMAIN OR PRODUCTION APPROVED.**

### GitHub baseline and repair
- Re-read DOC-069, DOC-073, the v0.5.0 draft JSON Schema, draft semantic validator, existing DA-01..DA-05 fixtures and isolated v0.5 scenario tests.
- Preserved all five original DA-01..DA-05 draft files unchanged as audit evidence.
- Added five traceability-repaired fixtures under `fixtures/aud002_w1/v050_draft/def_01/repaired/`.
- Added `test_defensive_awareness_traceability_repaired_rows` to `tools/measurement_contract/w1/tests/test_v050_scenario_fixtures.py`.
- Added review record `docs/DOC-076_AUD002_DEF01_DRAFT_FIXTURE_TRACEABILITY_REPAIR.md`.

### Repair disposition
- Removed PHY_03/AGILITY task, episode, rule, stabilization denominator, endpoints, assertions and measurement dictionary references from the five new fixtures.
- All five use DEF_01-only identity, DEF01 synthetic task/episode IDs, UNKNOWN eligibility, UNRESOLVED assessment and empty denominator memberships.
- DA-03 now uses a distinct non-cue exposure event and no cue event; false-alarm exposure remains unresolved.
- DA-05 keeps the later goal event separate and out of detection/visibility evidence; no NOT_DETECTED label is asserted.
- Visibility, cue taxonomy, detection and non-cue adjudication remain unresolved. No domain truth is inferred.

### Verification boundary
- Fetch-back confirmed all five JSON files parse, contain only ATTR_DEF_01, contain no PHY03 text, and preserve UNKNOWN/UNRESOLVED with empty denominators.
- The new isolated draft test method was fetched back and confirmed present.
- **Schema/semantic execution and CI were NOT RUN.** Measurement-contract workflow only auto-runs on main pushes or PRs; no PR was opened and no production CLI test was executed.
- No schema, production validator/CLI, source definition, registry, scoring, OVR/G10 or runtime binding changed.

### References and commits
- DOC-076 creation commit: `c41718f4d0d312ed8127d23f19b341c038f875ef`
- Test update commit: `b6af7fa69aee1ef276dea84acb002e0736572cd6`
- Five fixture commits: `766583ef607c11b2be75919ffd42ad1fca8e80a9`, `7ceb66f7038ef4ca98370f07033a2808f919bf76`, `e41b6cf238d69bfb279e564ae6313f6bda8d3b4b`, `d727e9e21bed325cc951ae55c9c0b896203a1dda`, `dd3c5615fdca3447c4c86b9f379ba1d5ea1054ad`.

### Next safe action
Run the isolated v0.5 draft schema + semantic test suite through an authorized PR or workflow route. Keep DEF_01 BLOCKED until DOC-069 typed visibility evidence, cue taxonomy, onset, false-alarm exposure and anti-hindsight requirements are resolved and validated.


---

## 241. Session 05 — Isolated DEF_01 draft fixture CI validation (2026-12-29, UTC+7)

**Status: DRAFT PR OPEN — CI QUEUED — NO TEST CONCLUSION — NOT MERGED.**

- Compared official working branch `docs/project-control-master-handoff-20261226` against `main`: branch was 269 commits ahead and 1 behind. Avoided opening a PR from the full project-control branch.
- Created clean validation branch from `main`: `session05/def01-fixture-validation-20261229`.
- Staged only five additive repaired DEF_01 v0.5 draft fixtures and the focused test update (6 changed files total; no schema/validator changes).
- Opened draft PR [#116](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/116), base `main`, head commit `f1e470be1ad26e188b586cd8b9bb8298ae90f515`.
- GitHub Actions run [#52427054761](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/52427054761) was observed **QUEUED**; no PASS/FAIL conclusion available at last check.
- PR remains DRAFT and OPEN. It was not merged. This is an isolated CI validation path only; no production promotion or domain approval.
- DOC-076 updated to record PR and CI state. DOC-076 update commit: `6a60dc9630e099bf57aae4c05558b66948d862bb`.

### Next step
Poll workflow run #52427054761. If it fails, inspect job logs and repair only the isolated validation branch/PR; do not merge. If it passes, record the limited v0.5 draft schema/semantic test evidence, while keeping DEF_01 domain status BLOCKED pending DOC-069 contract resolution.


---

## 242. Session 05 — DEF_01 isolated draft CI result (2026-12-29, UTC+7)

**Status: CI PASS FOR ISOLATED V0.5 DRAFT FIXTURE/SEMANTIC SCOPE — PR STILL DRAFT/OPEN/NOT MERGED — DOMAIN BLOCKED.**

- Isolated validation PR [#116](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/116), head `f1e470be1ad26e188b586cd8b9bb8298ae90f515`, ran GitHub Actions [#52427054761](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/52427054761).
- Workflow conclusion: **SUCCESS**.
- Successful steps include Python compile, measurement-contract unit tests, 88-attribute registry structural validator, W1 schema and semantic tests, isolated v0.5 typed-draft scenario fixture test (including new DA-01..DA-05 repaired test), and all existing synthetic W1 fixture CLI validations included in the workflow.
- This verifies the repaired fixtures against the isolated v0.5.0 draft schema and semantic harness on the PR head. It does not establish domain/empirical validity, production v0.4 CLI integration, score readiness, or permission to merge/promote.
- PR #116 remains DRAFT / OPEN / NOT MERGED. No production schema, registry, scoring, OVR/G10 or runtime binding was changed.
- DOC-076 updated with CI result; update commit `6a2927420d58c3c55e82d5ba208a4dd3a2469989`.

### Next step
Keep DEF_01 domain status BLOCKED. Continue DOC-069 contract gap review (actor-view evidence, cue taxonomy/onset, non-cue exposure, false-alarm/missed-cue adjudication, anti-hindsight). Do not merge PR #116 or promote draft fixtures without explicit owner approval.


---

## 243. Session 05 — DEF_01 cognition contract engineering gap review (2026-12-29, UTC+7)

**Status: PROPOSED ENGINEERING REVIEW — NOT APPROVED — DEF_01 REMAINS BLOCKED.**

- After PR #116 CI PASS, re-read DOC-063, DOC-069, DOC-073, DOC-074, DOC-075, DOC-076, current v0.5.0 draft schema and draft semantic validator.
- Created `docs/DOC-106_AUD002_DEF01_COGNITION_CONTRACT_ENGINEERING_GAP_REVIEW.md`.
- Identified five remaining engineering gaps:
  1. Actor-view evidence has only coarse structural typing; observation-window/provenance detail is insufficient to prove actor-visible ground truth.
  2. Cue taxonomy and first actor-available onset are not operationally defined.
  3. NOT_DETECTED has no explicit response-window closure/timeout anchor.
  4. Non-cue opportunity is a single event, not a bounded exposure interval.
  5. Anti-hindsight evidence checking lacks a time anchor for response states without a detection event and does not separate ground-truth evidence from later adjudication metadata.
- Proposed future additive draft requirements and positive/negative test cases only. No schema, validator, fixture, registry, source definition, scoring, OVR/G10, production CLI or runtime file changed.
- DOC-106 creation commit: `8ab4b433960f5d7b0c8be53a14353df50613036d`.
- CI evidence remains scoped to PR #116 / run #52427054761 SUCCESS. PR remains DRAFT / OPEN / NOT MERGED.
- **Disposition:** DEF_01 remains BLOCKED pending contract revision and football-domain adjudication; the CI PASS is structural evidence only.

### Next step
Prepare a separate v0.5.1 additive schema/semantic-validator proposal only after DOC-063/DOC-069 contract ownership review. Keep v0.4.0 production path unchanged and do not infer domain thresholds or eligibility rules from synthetic fixtures.


---

## 244. Session 05 — DEF_01 v0.5.1 additive cognition contract proposal (2026-12-29, UTC+7)

**Status: PROPOSED SCHEMA DESIGN — CONTRACT OWNER REVIEW REQUIRED — NOT APPROVED.**

- Re-read current canonical DOC-063, DOC-069, DOC-073, DOC-106, v0.5.0 draft schema and semantic validator on the official project-control branch.
- Created `docs/DOC-107_AUD002_DEF01_V051_ADDITIVE_COGNITION_CONTRACT_PROPOSAL.md`.
- Proposal separates five concepts: actor-view observation interval; world cue onset vs actor-available onset; response observation window/cutoff; typed GROUND_TRUTH vs ADJUDICATION_ONLY evidence; bounded non-cue exposure interval.
- Candidate semantic guards cover event references, actor consistency, window chronology, actor-available cue onset, response cutoff anti-hindsight, detection inside response window, closed-window requirement for future NOT_DETECTED, evidence-channel separation and non-cue/cue identity separation.
- No numeric timeout, visibility threshold, cue taxonomy value, false-alarm denominator or football-domain truth was invented.
- **No schema or validator code was changed.** v0.5.0 remains the CI-passing baseline; production v0.4.0 remains untouched.
- DOC-107 creation commit: `f1a75e6719c401dcc6c9fbd5f4ffb6f91b57119f`.

### Next step
Review DOC-107 field names, requiredness, evidence-channel semantics and applicability with the contract owner. Only after review, create separate v0.5.1 draft schema/validator/test files and run isolated CI. Keep DEF_01 BLOCKED until domain visibility, cue availability, timeout/censoring and non-cue exposure protocols are approved and validated.


---

## 245. GitHub write-target correction — DOC-107 placement (2026-12-29, UTC+7)

**Status: CORRECTED — PROJECT-CONTROL BRANCH FETCH-BACK VERIFIED.**

- The initial DOC-107 create-file operation unexpectedly landed on the repository default branch despite the supplied branch argument.
- Corrective deletion commit on `main`: `4ff35494ca047d6b023bcd8b50dfc407c20e8064`. Fetch-back confirmed the DOC-107 path is absent from `main`; the accidental content change is not present in the current main tree. This correction adds commits to main history but does not change any approved project content.
- Reused the exact DOC-107 blob `bbe7d652fe8373d752f51d00c91654d1aea544ad` and added it to the intended project-control branch using a tree/commit/ref update with an expected-head check.
- Project-control branch commit: `d34d8bfd2856c0b1c3a25a661a69d687950aa318`.
- Fetch-back verified DOC-107 at the project-control branch and verified Master Handoff Section 244. PR #116 remains DRAFT / OPEN / NOT MERGED; CI run #52427054761 remains SUCCESS.
- No production file, schema, validator, registry, scoring or runtime binding changed.

### Operational note
For future GitHub writes on this repository, verify the target branch head immediately after every create/update operation. If the contents API wrapper does not honor its branch parameter, use an explicit tree → commit → update-ref sequence with expected-head protection. Never infer successful branch placement from a returned commit SHA alone.


---

## 246. Session 05 — DOC-107 consistency and migration readiness audit (2026-12-29, UTC+7)

**Status: PROPOSED ENGINEERING AUDIT — CONTRACT OWNER REVIEW REQUIRED — NOT APPROVED.**

- Re-fetched the current project-control branch and re-read DOC-107, DOC-106, DOC-073 v0.1.9, v0.5.0 draft schema, v0.5.0 semantic validator and current DEF_01/ATTACK_05 draft test structure.
- Created `docs/DOC-108_AUD002_DEF01_V051_CONTRACT_CONSISTENCY_MIGRATION_AUDIT.md`.
- Recorded ten consistency/migration findings:
  1. actor-view interval ↔ cue relationship/cardinality unspecified;
  2. actor-available onset must be distinguished from world existence, source recording and actual player detection;
  3. evidence channel needs typed reference namespace and authoritative timestamp/provenance;
  4. cue response-window start relation to actor-available onset unspecified;
  5. detection/cutoff/state truth table incomplete;
  6. CLOSED window alone does not establish domain-valid NOT_DETECTED;
  7. cue/non-cue identity collision must respect typed identifier namespaces;
  8. non-cue exposure ↔ actor-view interval relation unspecified;
  9. shared actor-cognition extension applicability to ATTACK_05 unresolved;
  10. v0.5.0 migration cannot infer actor availability, closure, interval boundaries or evidence roles.
- Added a field-by-field compatibility matrix and a safe non-lossy migration policy. Default is no automatic migration; original v0.5.0 artifacts remain immutable.
- Separated structural checks that can be implemented after field-contract freeze from domain judgments that must remain disabled/deferred.
- No schema, validator, fixture, production CLI, registry, denominator, scoring, OVR/G10 or runtime file changed.
- DOC-108 blob SHA: `4d35d5077bbe6cc4a27e7ed7537642568ed54201`.
- DOC-108 commit: `d6a773bb15fffff1f6ead25529eab13d03bdadde`.

### Next step
Wait for contract-owner resolution of DOC-107/DOC-108 C1–C9 and explicit acceptance of the no-automatic-migration default. After the field dictionary is frozen, implement only structural v0.5.1 draft schema/validator/tests in isolated paths. DEF_01 remains BLOCKED; v0.5.0 and production v0.4.0 remain unchanged.


---

## 247. Session 05 — DEF_01 v0.5.1 owner decision packet (2026-12-29, UTC+7)

**Status: PROPOSED REVIEW AID — OWNER DECISIONS PENDING — NOT APPROVED.**

- Created `docs/DOC-109_AUD002_DEF01_V051_OWNER_DECISION_PACKET.md` from the current canonical DOC-106/107/108 and v0.5.0 draft context.
- Converted DOC-108 C1–C10 into ten owner decision entries, with safe engineering recommendations, owner category and explicit behavior if deferred.
- Separated structural engineering work from football-domain protocol decisions; specified implementation exit criteria.
- Recommended no automatic semantic migration as the safe default, with v0.5.0 originals preserved.
- Explicitly keeps DOC-107/DOC-108 proposed, DEF_01 blocked, v0.5.0 and production v0.4.0 unchanged, and PR #116 unmerged absent explicit approval.
- No schema, validator, fixture, registry, scoring, OVR/G10, production CLI or runtime binding changed.
- DOC-109 is a review aid only; it does not approve any of its recommendations.

### Next step
Obtain owner decisions D1–D10. Only after the field dictionary/state truth table and applicable domain protocols are frozen may a separate v0.5.1 draft schema/validator/test implementation begin.


## 248. SESSION 05 — ARTWORK CATALOG SIDECAR DISCOVERY REPAIR (2026-12-29)

- Review of DOC-099 and the existing Card Seasons artwork tools found an integration defect: `write_artwork_sidecar.py` emits files named `<image>.metadata.json`, while `build_artwork_catalog.py` originally scanned only files named exactly `metadata.json`. Sidecars created by the documented writer were therefore invisible to the catalog.
- A narrowly scoped repair was committed on isolated branch `session05/artwork-catalog-sidecar-fix-main-20261229`:
  - `tools/card_seasons/build_artwork_catalog.py` now discovers both legacy `metadata.json` and writer-generated `*.metadata.json` files.
  - `tools/card_seasons/tests/test_build_artwork_catalog.py` adds regression coverage for the writer sidecar naming convention and retains legacy filename coverage.
- Commit: `5b0023e01d99434bb79954634948a52ae980d2e2`.
- Draft PR #118: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/118 (base `main`, exactly 2 files changed, 1 commit). Status at handoff update: OPEN / DRAFT / NOT MERGED; artwork-validator CI run #52428748892 was QUEUED, so test result remains PENDING.
- An initial PR #117 was closed without merge after its diff exposed unrelated project-control-branch history against `main`; no files were merged from PR #117. PR #118 was recreated from the current `main` head to isolate the two-file fix.
- Fetch-back verified the two changed files on PR #118 head. The fix does not approve any artwork, alter PSCIS identity/profile/variant/inventory contracts, modify rights policy, or add Unreal/runtime integration. Candidate assets remain candidates; resolver approval and exact-mapping rules remain unchanged.
- Status: IMPLEMENTED ON ISOLATED DRAFT BRANCH; CI PENDING; REVIEW/MERGE NOT APPROVED.

- **Validation correction:** The first CI attempt (#52428748892) failed at `compileall` because the initial patch accidentally contained literal escaped newline sequences in the Python source; no unit tests ran. This was identified from the job steps, corrected in follow-up commit `8c6511016c7628aa9980af67c1d699a1e21f41ed`, and fetch-back verified. A subsequent workflow run was observed in progress for the immediately preceding branch commit; the corrected-head CI result remains pending and must be checked before treating the repair as validated.

- **Final validation:** Corrected PR #118 head `8c6511016c7628aa9980af67c1d699a1e21f41ed` passed Card Seasons Artwork Validation CI. Runs #52428872422 and #52428877301 both completed SUCCESS; compileall, JSON Schema validation and the artwork unit-test suite all passed. This confirms the repository's automated checks for the isolated catalog repair only; it does not prove real asset catalog content, visual approval, rights, or Unreal/runtime integration. PR #118 remains OPEN / DRAFT / NOT MERGED pending owner review.


## 249. SESSION 05 — ARTWORK SIDECAR MAPPING & REVISION SAFETY (2026-12-29)

- Independent review of DOC-099/DOC-101 against `write_artwork_sidecar.py` found two implementation gaps:
  1. The sidecar CLI could not explicitly record optional `seasonProfileId` and `cardVariantId`, so its generated metadata could not express variant-specific artwork mapping even though the schema and catalog support those fields.
  2. The CLI always wrote revision 1 and silently replaced an existing sidecar at the default output path, risking loss of metadata review/provenance history.
- Draft repair submitted on isolated branch `session05/sidecar-mapping-revision-safety-20261229`, based directly on the current `main` head:
  - Added optional `--season-profile-id` and `--card-variant-id`; values are recorded only when explicitly provided. No mapping is inferred.
  - Added positive integer `--revision` (default 1).
  - Added fail-closed protection against overwriting an existing sidecar; a new revision must use a distinct `--output` path.
  - Added regression tests for optional mapping/revision, overwrite protection, and invalid revision.
- Commit: `d0653e6601c1f07a971b331d6290fdbcd112a235`.
- Draft PR #119: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/119; base `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`; exactly 2 files changed. Status OPEN / DRAFT / NOT MERGED.
- Fetch-back verified source blob `7b2f108aa34aaf758aafa7d7723f5a233428507a` and test blob `9ff84c973377a886b6da89170f06081aba85625d`.
- CI run #52432630905 was QUEUED at the time of this handoff update; validation remains PENDING. No approval state, PSCIS schema, artwork rights policy, runtime integration or Unreal asset binding changed.

- **Final validation:** CI run #52432630905 completed SUCCESS on PR #119 head `d0653e6601c1f07a971b331d6290fdbcd112a235`. Python compile, artwork JSON Schema validation, and the artwork unit-test suite all passed. This verifies automated software behavior against repository fixtures only; it does not certify real-photo identity/moment review or artwork approval. PR #119 remains OPEN / DRAFT / NOT MERGED pending review.


## 250. SESSION 05 — ARTWORK CATALOG REVISION INDEX CONSISTENCY (2026-12-29)

- Independent code review found that the catalog treated `assetId` as globally unique and rejected any repeated ID, while artwork metadata and the sidecar writer support explicit positive `revision` values and the resolver already prefers the highest revision. As a result, multiple revisions of the same logical artwork could not coexist in the catalog; the revision-selection behavior could not be exercised.
- Isolated repair on branch `session05/artwork-catalog-revision-index-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Catalog identity is now the pair `(assetId, revision)`.
  - Duplicate pairs are reported as catalog errors; distinct revisions of one asset are retained.
  - Revisions must be positive integers (booleans and other types rejected).
  - Catalog ordering includes revision for deterministic output.
  - Added regression tests for multiple revisions, latest-approved-revision selection, duplicate pairs, and invalid revisions.
- PR #120: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/120; exactly 2 files changed; base `main`; head `31c5bfb5ed5dfe8eb38deea5491abb2387d8acec`. Status OPEN / DRAFT / NOT MERGED.
- Fetch-back and PR diff inspection confirm only `tools/card_seasons/build_artwork_catalog.py` and `tools/card_seasons/tests/test_build_artwork_catalog.py` changed. Compare against main: 3 commits ahead, 0 behind.
- **Final validation:** Card Seasons Artwork Validation run #52436395022 completed SUCCESS on PR #120 head `31c5bfb5ed5dfe8eb38deea5491abb2387d8acec`. The automated workflow passed. This establishes repository CI success only, not domain approval, real-asset visual/rights review, or Unreal/runtime integration.
- No PSCIS schema, identity/variant decision, artwork approval, rights, scoring, production runtime or Unreal integration changed. Candidate and human-review gates remain unchanged.


## 251. SESSION 05 — ARTWORK RENDITION REVISION ISOLATION (2026-12-29)

- Review of `generate_artwork_renditions.py` after the catalog revision-index repair found that generated files and the rendition manifest were still written under `assetId` only. Two revisions of the same logical artwork therefore targeted identical output paths and could overwrite each other's derivatives/manifest.
- Isolated repair on branch `session05/artwork-rendition-revision-isolation-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Output files and manifest are namespaced by `assetId/revision-N`.
  - Revision is included in the manifest.
  - Generation rejects non-positive, non-integer and boolean revision values.
  - Added tests proving separate revision output paths/manifests and preservation of revision-1 files after generating revision 2.
- PR #121: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/121; two files changed; head `cb4e99bdceb2c2312de659b02630156497d9027f`; OPEN / DRAFT / NOT MERGED.
- **Final validation:** Card Seasons Artwork Validation run #52436664090 completed SUCCESS on PR #121 head `cb4e99bdceb2c2312de659b02630156497d9027f`. Automated CI passed; this does not establish visual/rights approval or runtime integration.
- Compatibility note: generated rendition paths now include an explicit revision namespace, including revision 1. Existing local references to the old unversioned path must be regenerated or updated. No source masters, schema, identity, rights, artwork approval, runtime or Unreal binding changed.

## 252. SESSION 05 — MALFORMED ARTWORK BATCH ROW HANDLING (2026-12-29)

- Review of `discover_artwork_batch.py` found that a non-object item (for example null, string or number) inside an otherwise valid JSON array raised an uncaught attribute error at `target.get(...)`, aborting the entire batch and preventing later valid targets from being processed.
- Isolated repair on branch `session05/artwork-batch-malformed-target-guard-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Each target is checked to be a JSON object before fields are read.
  - Malformed rows are recorded as per-item errors and the batch continues.
  - Added regression coverage for null, string and numeric rows followed by a valid target.
- PR #122: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/122; two files changed; head `17195d35ccbb7133df70c04ce3f012b19e03a545`; OPEN / DRAFT / NOT MERGED.
- **Final validation:** Card Seasons Artwork Validation run #52436705629 completed SUCCESS on PR #122 head `17195d35ccbb7133df70c04ce3f012b19e03a545`. Automated CI passed; this is input-handling regression evidence, not image-source or rights approval.
- No discovery query/ranking, source/license, identity, candidate/approval, schema, runtime or Unreal behavior changed.


## 253. SESSION 05 — ARTWORK DISCOVERY RERUN PRESERVATION (2026-12-29)

- Review of `discover_artwork.py` found that deterministic candidate IDs caused reruns of the same search result to target the same image and `metadata.json` paths. The previous implementation wrote both files again, potentially replacing human review notes, review flags/status, or provenance edits.
- Isolated repair on branch `session05/artwork-discovery-no-overwrite-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Before download, detect an existing candidate metadata sidecar or source image.
  - Skip that candidate rather than overwrite existing bytes or review metadata.
  - Report skipped records under `skippedExisting`.
  - Added regression test: rerunning the same candidate preserves reviewed metadata and source-image bytes.
- PR #123: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/123; two files changed; head `85345538620de1ce491758841b97ba43ad28b4bd`; OPEN / DRAFT / NOT MERGED.
- **Final latest-head validation:** Card Seasons Artwork Validation run #52441083112 completed SUCCESS on PR #123 head `5627fe95c52658e03f23506449aa4cd8ded9eb91`. This covers both no-overwrite candidate staging and unique per-run discovery report persistence; it does not constitute visual/rights approval.
- No discovery ranking, source/license evaluation, identity decision, metadata schema, candidate approval policy, runtime or Unreal behavior changed.


## 254. SESSION 05 — ARTWORK PROCESSING INPUT/OUTPUT OVERWRITE PROTECTION (2026-12-29)

- Review of `process_artwork.py` found both contextual crop and isolated cutout wrote directly to the requested output path without checking whether it already existed. If the output resolved to the source image, the tool could overwrite the original. Isolated cutout could similarly overwrite the reviewed mask.
- Isolated repair on branch `session05/artwork-processing-no-overwrite-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Refuse existing output paths for both processing modes.
  - Refuse output path equal to source image; isolated cutout also refuses output equal to reviewed mask.
  - Require contextual crop output suffix `.png` or `.webp` and encode to the matching binary format; require isolated cutout `.png` to match its PNG encoding. This closes a second defect where any non-PNG contextual suffix was written as WebP bytes and cutout always wrote PNG regardless of suffix.
  - Add regression tests verifying existing output/source/mask bytes remain unchanged and mislabeled output extensions are rejected.
- PR #124: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/124; two files changed; head `2b9b46c00040bdbba1e1db1d56f2b07fa54966ac`; OPEN / DRAFT / NOT MERGED.
- Initial run #52441271465 failed one new test because the existing-output guard preceded the more specific reviewed-mask collision guard. The guard order was corrected; latest head `aaef63a96c813c50610609ec0b812baa58d4ca88` passed Card Seasons Artwork Validation run #52441353198 (SUCCESS). PR #124 remains OPEN / DRAFT / NOT MERGED.
- No image crop/mask algorithm, review policy, metadata schema, identity, rights, runtime or Unreal behavior changed.


## 255. SESSION 05 — MALFORMED ARTWORK METADATA TYPE SAFETY (2026-12-29)

- Independent review of `validate_artwork_asset.py` found malformed JSON field types could raise uncaught Python exceptions instead of returning structured validation errors: list-valued enum fields could fail set membership, and a non-string `checksumSha256` could fail at `.lower()`.
- Isolated repair on branch `session05/artwork-validator-malformed-metadata-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Type-check `assetKind`, `status`, and `composition.mode` before enum membership checks.
  - Require `checksumSha256` to be a 64-character hexadecimal string before normalization/comparison.
  - Add regression tests for array-valued enum fields and numeric checksum.
- PR #125: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/125; two files changed; head `b61ddbf0ed34c9584aaf4c52a3a25dee2acca61a`; OPEN / DRAFT / NOT MERGED.
- Initial push CI run #52446110073 exposed one additional unguarded approval-status membership check. The failure log was inspected and the missing guard was added. Latest head `b61ddbf0ed34c9584aaf4c52a3a25dee2acca61a` passed Card Seasons Artwork Validation run #52446208671 (SUCCESS).
- No schema, approval policy, PSCIS data, identity/rights decision, runtime or Unreal integration changed.


## 256. SESSION 05 — SIDECAR NO-OVERWRITE SAFETY (2026-12-29)

- Independent source review found `write_artwork_sidecar.py` unconditionally wrote its output path. Re-running it could replace an existing sidecar containing human review/approval metadata. A caller-supplied output path equal to the source image could also overwrite the image with JSON.
- Isolated repair on branch `session05/sidecar-no-overwrite-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Reject output path resolving to the source image.
  - Use exclusive file creation (`open("x")`) so existing sidecars are never overwritten, including concurrent creation races.
  - Add tests proving pre-existing reviewed sidecar bytes and source image bytes remain unchanged.
- PR #126: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/126; two files changed; head `d1a9e9f9313c87d9764c355fce5c7a49723afa6d`; OPEN / DRAFT / NOT MERGED.
- Card Seasons Artwork Validation push run #52452074262 completed **SUCCESS** on exact head `d1a9e9f9313c87d9764c355fce5c7a49723afa6d`.
- No schema, approval policy, identity/rights decision, PSCIS data, runtime or Unreal integration changed.


## 257. SESSION 01 — OWNER PAUSE OF UNREAL ENGINE TESTING (2026-12-29, UTC+7)

**Status: OWNER-DIRECTED PAUSE — EFFECTIVE IMMEDIATELY.**

- Project owner requested that Unreal Engine testing be temporarily stopped.
- No further local Unreal actions are authorized under the current scope: do not request or perform Pull, Build, Play, runtime smoke tests, crash reproduction, or additional Unreal validation.
- Do not make further source, project, asset, Engine, plugin, or Unreal configuration changes as part of the paused test effort.
- Preserve PR #95 and its existing branch/PR metadata; do not merge, close, retarget, or change draft status.
- The two latest approved source changes on PR #95 (WorldStep failure diagnostic and kickoff taker clearance) remain implemented on the branch but **UNVERIFIED BY BUILD AND RUNTIME**. The earlier user-reported Development_Editor build success predates these two changes and does not validate them.
- The last observed Editor launch was user-reported successful; the subsequent Play attempt showed pitch, ball and goal frames before a crash. Crash stack implicated the WorldStep path, but exact WorldStep status/root cause was not captured.
- Resume Unreal testing only after a new explicit owner instruction. This pause does not cancel prior approved changes or establish a fix/acceptance.



## 257. SESSION 05 — BATCH DISCOVERY TYPE GUARDS AND REPORT PRESERVATION (2026-12-29)

- Continued review of `discover_artwork_batch.py` found two independent gaps beyond PR #122's non-object target guard:
  - A JSON object with non-string `subjectType` (for example an array) could raise `TypeError` during set membership instead of producing a per-target validation error.
  - CLI batch runs wrote to the fixed `batch_discovery_report.json`, overwriting the prior run report.
- Extended existing PR #122 rather than creating an overlapping PR:
  - Validate `subjectType` type before checking allowed values.
  - Write reports under unique UTC timestamped filenames using exclusive creation, preserving previous reports and preventing collision overwrite.
  - Add regression tests for malformed subject type and two independently retained batch reports.
- PR #122 updated head: `b60a2204f3b277618829b04e214d0c8d4634f847`; OPEN / DRAFT / NOT MERGED.
- Latest-head Card Seasons Artwork Validation runs #52452399604 and #52452395685 completed **SUCCESS** on exact head `b60a2204f3b277618829b04e214d0c8d4634f847`.
- Scope remains batch input/report handling only; no ranking, identity, rights, approval, schema, PSCIS, runtime or Unreal changes.


## 258. SESSION 05 — CATALOG MALFORMED METADATA FAIL-CLOSED (2026-12-29)

- Extended existing PR #120 after reviewing the catalog resolver's trust boundary. Metadata fields are consumed directly by the catalog; malformed JSON types could otherwise survive indexing and later raise an exception during resolver membership checks or sorting.
- Added per-record validation before indexing: non-empty string `assetId`, string `status`, object `subject`, string-or-null subject mapping fields (`subjectType`, `subjectId`, `seasonProfileId`, `cardVariantId`), and string `file.path`. Malformed records become catalog errors and are excluded; resolver returns unavailable rather than crashing.
- Added regression tests for list-valued status and subjectType, including safe resolver behavior.
- PR #120 updated head: `124463d1f5cf6a0fec92f97faee9cbe7f434a71c`; OPEN / DRAFT / NOT MERGED.
- Latest-head Card Seasons Artwork Validation run #52452604564 completed **SUCCESS** on exact head `124463d1f5cf6a0fec92f97faee9cbe7f434a71c`.
- Existing revision identity, duplicate-pair, and highest-approved-revision behavior remains in the same PR. No schema, approval policy, identity/rights decision, PSCIS, runtime or Unreal changes.


## 259. SESSION 05 — RENDITION OUTPUT OVERWRITE AND PATH SAFETY (2026-12-29)

- Continued audit of the revision-isolated rendition generator in PR #121. Found that rerunning the same asset/revision wrote over existing rendition JPEGs and the manifest; an unsafe `assetId` containing path separators could also escape the intended per-asset output directory.
- Extended PR #121:
  - Require `assetId` to be one safe path component.
  - Preflight every requested rendition path and manifest before writing any rendition; reject path escape, source-image collision, and existing output/manifest.
  - Use exclusive file creation for rendition images and manifest to prevent overwrite races.
  - Validate preset mapping and positive integer dimensions before writing.
  - Add tests that reruns preserve existing rendition/manifest bytes, path-traversal IDs are rejected, and deterministic output is reproduced across separate output roots. Also validate composition/crop/focal-point object shapes and finite numeric coordinates before rendering; malformed or non-finite crop metadata now returns a controlled validation error.
- PR #121 updated head: `74f73515fff52a83adefb875d23229be5cfec631`; OPEN / DRAFT / NOT MERGED.
- Initial latest-head runs #52453270917 and #52453263103 failed because the pre-existing determinism test reran into the same output directory, now intentionally protected against overwrite. Updated the test to compare identical output across separate output roots. On updated exact head `cdcf8d724b99df13bb113e1a93300881c79bf2a0`, runs #52453389636 and #52453396217 both completed **SUCCESS** on exact head `cdcf8d724b99df13bb113e1a93300881c79bf2a0`. Further crop metadata type/finite-value guards and regression tests were added afterward; current head is `08a4f45d226b5688d2bf7b32aa467cb78aad1620`; latest-head Card Seasons Artwork Validation runs #52453576080 and #52453570906 both completed **SUCCESS** on that exact SHA.
- No crop algorithm, artwork approval, identity, rights, schema, PSCIS, runtime or Unreal behavior changed.


## 260. SESSION 05 — DUPLICATE SCANNER SYMLINK ROOT BOUNDARY (2026-12-29)

- Independent review of `scan_artwork_duplicates.py` found that `Path.is_file()` follows image-file symlinks. A symlink located under the selected artwork root could therefore cause the scanner to hash and decode an image whose resolved target is outside that root.
- Isolated repair on branch `session05/duplicate-scanner-symlink-boundary-20261229`, based on `main` at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`:
  - Resolve each discovered image path before reading it.
  - Reject resolved targets outside the resolved artwork root and record a per-file error rather than reading external content.
  - Add a regression test with an image symlink pointing outside the root; skip only when the platform does not permit symlink creation.
- PR #130: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/130; two files changed; head `40ed1b5470e1b10142a97308bedd2d08f24356eb`; OPEN / DRAFT / NOT MERGED.
- Card Seasons Artwork Validation run #52453893114 was observed **QUEUED** on the exact PR head at handoff update time. Do not report CI success until a completed run on this exact head is verified.
- No artwork files are modified by the scanner; no identity, rights, approval, schema, PSCIS, runtime or Unreal behavior changed.


## 261. SESSION 05 — CATALOG METADATA SYMLINK ROOT BOUNDARY (2026-12-29)

- Independent review of catalog generation found that `root.rglob("metadata.json")` can yield a metadata symlink located under the asset root but resolving to a file outside it. The catalog previously read that external metadata before applying the separate asset-file path containment check.
- Extended existing PR #120 (catalog revision index) rather than creating an overlapping PR:
  - Resolve each discovered metadata path before reading it.
  - Reject metadata paths whose resolved target is outside the resolved asset root and record a per-item catalog error.
  - Add a regression test with a metadata symlink targeting an external metadata file; skip only when symlink creation is unavailable.
- Updated PR #120 head to `0346ed836648ef97123c542a03aeae7bb67e3253`; branch `session05/artwork-catalog-revision-index-20261229`; OPEN / DRAFT / NOT MERGED.
- Latest-head Card Seasons Artwork Validation runs #52454104677 (pull_request) and #52454099025 (push) were both **IN PROGRESS** at handoff update time. Do not report success until completed on this exact SHA.
- PR #130 symlink boundary repair CI run #52453893114 completed **SUCCESS** on exact head `40ed1b5470e1b10142a97308bedd2d08f24356eb`; PR remains OPEN / DRAFT / NOT MERGED.
- `main` remains `4ff35494ca047d6b023bcd8b50dfc407c20e8064`. No artwork approval, identity, rights, schema, PSCIS, runtime or Unreal behavior changed.


## 262. SESSION 05 — CATALOG ATOMIC OUTPUT & DUPLICATE SCANNER PERFORMANCE (2026-12-29)

### PR #120 — catalog output integrity
- Extended the existing catalog revision-index PR to prevent a caller-supplied `--output` from resolving to any indexed artwork metadata file or master source file.
- Refuses symbolic-link output destinations.
- Writes JSON to a temporary file in the destination directory, flushes and fsyncs it, then atomically replaces the catalog output. Existing catalog output may be refreshed; source and metadata inputs are protected.
- Added regression coverage for metadata/source overwrite refusal, symlink destination refusal, and successful atomic catalog refresh with no leftover temp file.
- Latest PR #120 head: `9853a4fe16de073cdfc7f7230840c4cb89d0bdb8`; CI #52459731251 (pull_request) and #52459726082 (push) **SUCCESS** on exact SHA.
- PR #120 remains OPEN / DRAFT / NOT MERGED.

### PR #130 — duplicate scanner pair-filter optimization
- Removed the repeated `any(left in group and right in group for group in exact)` scan from every perceptual pair comparison.
- Retains each successfully scanned file's SHA-256 digest and skips perceptual comparison when the two digests match. This preserves exact-duplicate behavior while avoiding repeated scans through all exact-duplicate groups for each image pair.
- Existing tests cover exact duplicate grouping and perceptual candidate reporting.
- Latest PR #130 head: `daf19d32986aefcc93f32bc26b300d8a1459d5cd`; CI #52459795026 (pull_request) and #52459789364 (push) **SUCCESS** on exact SHA.
- PR #130 remains OPEN / DRAFT / NOT MERGED.

### PR #121 — rendition revision transaction safety (CI pending)
- Reworked rendition generation to render all files and the manifest in a unique temporary directory under the asset output directory.
- Publishes the completed revision directory by same-filesystem directory rename only after every rendition and manifest has been written. On generation failure, temporary output is removed and no partial revision directory is published.
- Added a regression test that injects a failure during the second rendition and verifies no partial revision directory or temporary staging directory remains.
- Latest PR #121 head: `2b5b3e7963104ab9c45780fe75354f1ced5795d4`; CI #52459907761 (pull_request) and #52459901226 (push) were **IN PROGRESS** when this section was prepared. Verify exact-head CI before claiming success.
- PR #121 remains OPEN / DRAFT / NOT MERGED.

- `main` remains `4ff35494ca047d6b023bcd8b50dfc407c20e8064`. No merges, production activation, artwork identity/rights approvals, PSCIS schema changes, runtime bindings, or Unreal tests were performed.


## 263. SESSION 05 — RENDITION REVISION ATOMIC PUBLICATION (2026-12-29)

- Finalized PR #121 revision transaction safety after CI feedback:
  - All rendition files and the manifest are generated in a unique staging directory under the asset output directory.
  - The complete revision directory is published by same-filesystem directory rename only after all outputs and manifest are complete.
  - On a generation exception, the staging directory is removed and no partial revision directory is exposed.
  - Existing revision directories remain protected from overwrite.
  - Added a fault-injection regression test that fails on the second rendition and asserts no partial revision or staging directory remains.
- CI initially exposed a missing `tempfile` import; this was corrected. Latest PR #121 head: `3c5488cc62d8dd3ea92c16820f31bbfe94b60c1e`; CI #52460014977 (pull_request) and #52460010606 (push) both **SUCCESS** on exact SHA.
- PR #121 remains OPEN / DRAFT / NOT MERGED.
- PR #120 latest head `9853a4fe16de073cdfc7f7230840c4cb89d0bdb8`: CI #52459731251 and #52459726082 **SUCCESS**.
- PR #130 latest head `daf19d32986aefcc93f32bc26b300d8a1459d5cd`: CI #52459795026 and #52459789364 **SUCCESS**.
- `main` remains `4ff35494ca047d6b023bcd8b50dfc407c20e8064`. All three PRs remain open drafts; no merge or production activation.


## 264. SESSION 05 — ARTWORK CATALOG CLI SAFETY AND INVALID-ENTRY ISOLATION (2026-12-29)

- Re-audited PR #120 source after the revision-index and atomic-output changes.
- Found a concrete integration gap: `write_catalog()` implemented protected-path checks, symlink refusal, temporary-file cleanup and atomic replacement, but the CLI `main()` still wrote directly with `Path.write_text()`. Therefore normal CLI use bypassed the safety implementation and could overwrite a source/metadata file if `--output` targeted it.
- Fixed the CLI to call `write_catalog(catalog, args.asset_root, args.output)`; the CLI no longer maintains a separate unsafe publication path.
- Added CLI-level regression tests: refuse metadata overwrite while preserving original bytes; successfully publish a catalog through the atomic writer and leave no temporary file.
- Found a second deterministic indexing issue: `seen[(assetId, revision)]` was reserved before the sidecar had passed subject/file validation. An invalid earlier sidecar could therefore suppress a later valid sidecar with the same identity/revision. Moved reservation until after a complete catalog record is appended.
- Added regression test: malformed first sidecar does not reserve the revision key; later valid sidecar is indexed while the malformed entry remains reported as an error.
- PR #120 branch: `session05/artwork-catalog-revision-index-20261229`.
- Latest branch/PR head: `29ae48fc48cb934cdd7df6473c61c002f36f454c`.
- CI: workflow run `52460518721` — Card Seasons Artwork Validation — completed SUCCESS on that exact head (pull_request event).
- PR #120 remains OPEN / DRAFT / NOT MERGED. No changes to `main`; no production schema/runtime binding or approval status changed.
- Validation boundary: automated repository tests only. This does not establish artwork identity, authenticity, rights, human approval, production readiness, Unreal integration or product acceptance.


## 265. SESSION 05 — PROTECT UNINDEXED ARTWORK SIDECARS FROM CATALOG OUTPUT (2026-12-29)

- Continued the PR #120 safety audit after §264.
- Found that the new atomic catalog writer protected metadata/source paths only for records successfully included in the catalog. A malformed/unindexed sidecar was absent from that protection set, so passing its path as `--output` could still replace it.
- Updated `write_catalog()` to protect every discovered legacy `metadata.json` and generated `*.metadata.json` sidecar before parsing, including malformed/unindexed files. For readable sidecars, it also protects their declared source path; catalog-indexed source/metadata paths remain protected as before.
- Added regression coverage proving malformed metadata is reported as an indexing error, remains byte-for-byte unchanged, and cannot be selected as catalog output.
- Latest PR #120 branch/head: `session05/artwork-catalog-revision-index-20261229` / `762cc3f3e6c67445599d27b08f3dadca0908e6ce`.
- CI: workflow run `52460611807` — Card Seasons Artwork Validation — completed SUCCESS on the exact head (push event). Compile, schema validation and artwork validator unit tests completed successfully.
- PR #120 remains OPEN / DRAFT / NOT MERGED. No changes to `main`, no production schema/runtime binding, and no approval-state changes.
- Validation boundary remains repository automation only; it does not establish artwork identity, authenticity, rights, human approval, production readiness, Unreal integration or product acceptance.


## 266. SESSION 05 — BATCH DISCOVERY TARGET ISOLATION AND ATOMIC METADATA UPDATE (2026-12-29)

- Re-audited PR #122 batch discovery implementation.
- Found that an exception from discovery, filesystem/report writing, or the post-discovery subject-type metadata rewrite escaped the target loop and aborted all remaining targets.
- Added per-target exception isolation: failed target is represented with its index, subject ID/type and error; subsequent targets continue. Batch totals reflect failed and completed targets.
- Added input validation for optional `seasonLabel`, `seasonProfileId`, and `cardVariantId` fields to reject malformed non-string values before discovery.
- The batch subject-type adjustment previously rewrote generated JSON sidecars directly with `Path.write_text()`, risking truncated JSON if interrupted. Changed the update to write a temporary file in the same directory, flush/fsync it, and atomically replace the generated sidecar; temporary files are cleaned on failure.
- Added regression tests for provider/discovery exception isolation, optional-field type rejection, manager subject metadata publication, and temporary-file cleanup.
- PR #122 branch/head: `session05/artwork-batch-malformed-target-guard-20261229` / `a0d555c085c15e39d36fda4f8cf512744e3e4c18`.
- CI: workflow run `52460933051` — Card Seasons Artwork Validation — completed SUCCESS on exact head (push event); compile, schema validation and artwork validator unit tests passed.
- PR #122 remains OPEN / DRAFT / NOT MERGED. No changes to `main`, production schema, registry, runtime binding, or human approval state.
- Residual limitation: a target can have already staged candidate files before a later per-target step fails. The report marks that target as failed, but does not claim rollback of all previously staged files. Candidate identity, exact moment, rights and approval remain human-gated.


## 267. SESSION 05 — RACE-SAFE ARTWORK CANDIDATE PUBLICATION (2026-12-29)

- Continued independent review of PR #123 discovery rerun preservation.
- Found a check-then-write race: two concurrent discovery runs could both observe missing candidate paths, then `Path.write_bytes()` / `Path.write_text()` could overwrite the first run's source image or sidecar. A losing run's exception handler also unconditionally unlinked the deterministic image path, potentially deleting the winning run's file.
- Changed image publication to exclusive file creation (`open("xb")`), flush/fsync, and ownership-aware cleanup. A pre-existing/concurrently created file is never removed by a run that did not create it.
- For extensionless provider URLs, final-extension publication now uses exclusive hard-link creation instead of overwrite-capable rename.
- Added `write_json_exclusive()`: serialize to a same-directory temporary file, flush/fsync, then atomically publish with an exclusive hard link. Existing metadata cannot be replaced by a concurrent run or human reviewer.
- Candidate error cleanup now removes only an image created by the current run. It no longer blindly unlinks the deterministic candidate path.
- Added regression tests for existing image preservation, existing sidecar preservation, temp-file cleanup, and simulated concurrent metadata collision proving the losing run does not delete the other run's image/metadata.
- PR #123 branch/head: `session05/artwork-discovery-no-overwrite-20261229` / `3ebb755f305008622249d5b863b147c62098858c`.
- CI: workflow run `52461134802` — Card Seasons Artwork Validation — completed SUCCESS on exact head (push event); compile, schema validation and artwork validator unit tests passed.
- PR #123 remains OPEN / DRAFT / NOT MERGED. No changes to `main`, no human approval/identity/rights automation.
- Validation boundary: race regression tests and repository automation only; no live provider concurrency or production-scale load test was performed.


## 268. SESSION 05 — ATOMIC BATCH REPORT PUBLICATION (2026-12-29)

- Continued PR #122 batch recovery review.
- Found that unique timestamped batch reports were opened exclusively but written directly to the final path. A process interruption during serialization/write could leave a truncated report that looked like a completed run artifact.
- Changed report publication to serialize into a same-directory temporary file, flush/fsync, then publish with an exclusive hard link. Existing report names are never replaced; the final report appears only after the complete payload is written.
- Added regression coverage that each run remains separately readable, no temporary files remain after success, and simulated publication failure leaves neither a partial final report nor a temporary file.
- Latest PR #122 branch/head: `session05/artwork-batch-malformed-target-guard-20261229` / `4e81c63d03132f7588d05ac96ca54a7519207f99`.
- CI: workflow run `52461272096` — Card Seasons Artwork Validation — completed SUCCESS on exact head (push event).
- PR #122 remains OPEN / DRAFT / NOT MERGED. No changes to `main` or production contracts.


## 269. SESSION 05 — RENDITION CONTRACT / REVISION OUTPUT ALIGNMENT (2026-12-29)

- Re-audited the live main contract and PR #121 rendition implementation. DOC-100 still described the legacy output path <output-root>/<assetId>/{thumbnail,card,hero}.jpg, while PR #121 isolates outputs under <output-root>/<assetId>/revision-<revision>/ and refuses to overwrite an existing revision directory.
- Updated DOC-100 to proposed version 1.1.0 on the existing PR #121 branch (no new PR): commit 01a56329037d4b393db0c53e316fdba5ecac7530. The document now records revision defaults/validation, immutable output, staging/atomic publication, and the exact revision-scoped output layout.
- Explicitly documented an integration boundary: rendition generation writes a standalone manifest and does not rewrite source metadata; the catalog reads presentation.renditions and does not currently discover/validate rendition manifests from an output root. A canonical catalog/rendition-root linkage remains an owner-reviewed contract decision; no implicit path convention or runtime behavior was introduced.
- DOC-100 was fetched back from the PR #121 branch and its content SHA verified as 1b936f63138f51f4b728007932d22f61ba7465df.
- CI run 52465065070 (Card Seasons Artwork Validation, pull_request event) subsequently completed SUCCESS on the DOC-100 documentation commit.
- PR #121 remains OPEN / DRAFT / NOT MERGED. main remains 4ff35494ca047d6b023bcd8b50dfc407c20e8064. No merge, production activation, schema/runtime binding, artwork approval, identity/rights decision, or Unreal test was performed.


## 270. SESSION 05 — PROCESSING OUTPUT RACE-SAFETY (2026-12-29)

- Continued independent review of PR #124 after confirming its earlier no-overwrite checks used check-then-save. Two concurrent processing runs could both pass the existence check and then the later image save could replace the earlier output.
- Added exclusive image publication to tools/card_seasons/process_artwork.py: render to a unique same-directory temporary file, flush/fsync it, then publish with an exclusive hard link. If another process creates the destination first, publication fails with FileExistsError and does not replace the winner. Temporary files are removed on success/failure.
- Applied the same helper to contextual-group PNG/WebP derivatives and isolated-cutout PNG derivatives. Source, reviewed-mask, extension, path-boundary and existing-output protections remain in place.
- Added two race regression tests that simulate a competing writer winning immediately before publication; both assert winner bytes remain unchanged and temporary files are cleaned.
- PR #124 branch: session05/artwork-processing-no-overwrite-20261229. Source commit 3ce54c35d17a1a60c9e434437a0a2f0e16b8f3ed; test commit  c494d7c70817e93082893253db4b28e6caece540. Both files fetched back; content blobs: process_artwork.py 9dfd0eded98748c3f908048b6a3f4370b192ca63; tests/test_process_artwork.py 7cf41ca482fdc9b3d530fe832c218e1e39387896.
- CI run 52465570334 (Card Seasons Artwork Validation, push event) completed SUCCESS on exact test commit c494d7c70817e93082893253db4b28e6caece540.
- PR #124 remains OPEN / DRAFT / NOT MERGED. No merge, main modification, approval-state change, identity/rights automation, production activation or Unreal test.


## 271. SESSION 05 — RENDITION SOURCE SNAPSHOT / API VALIDATION (2026-12-29)

- Independent review of PR #121 found a source-integrity race: the generator decoded the master image first but calculated sourceChecksumSha256 from the path later. If the master changed during generation, outputs could be based on one byte sequence while the manifest recorded another.
- Updated generate_artwork_renditions.py to read the master once into an immutable in-memory byte snapshot, decode that snapshot, and compute sourceChecksumSha256 from those exact bytes. The rendition pixels and source checksum now share the same input snapshot.
- Added a regression test that mutates the on-disk master after decoding starts and verifies the manifest checksum remains the checksum of the decoded original snapshot.
- Also moved rendition quality validation into generate() itself (strict integer, 70–100), not only the CLI entry point. This protects direct Python/API callers and rejects bool/float/out-of-range values. Added regression coverage for 69, 101, True and 92.5.
- PR #121 latest head: cb07ca9dfa7212d50080e08b5645d823dac5373a. Generator commit a2252cf529fd251789681dcac415a0b380c41992; test commit cb07ca9dfa7212d50080e08b5645d823dac5373a. Fetch-back verified generator blob c3f793451685a0efb06fca078a3e71016e4660b2 and test blob c23779ae484a6b66c06d07397e118c4959abe6f8.
- Latest-head CI verified on exact head cb07ca9dfa7212d50080e08b5645d823dac5373a: run #52465985107 (pull_request) SUCCESS and run #52465981787 (push) SUCCESS.
- PR #121 remains OPEN / DRAFT / NOT MERGED. No main modification, merge, catalog integration convention, approval/identity/rights change, production activation or Unreal test.


## 272. SESSION 05 — ARTWORK VALIDATOR STRICT GEOMETRY NUMBERS (2026-12-29)

- Independent review of PR #125 found that Python `isinstance(value, (int, float))` accepts booleans because `bool` subclasses `int`. This allowed JSON `true` / `false` to pass as focal-point or crop geometry values.
- Updated `tools/card_seasons/validate_artwork_asset.py` to accept only exact `int` / `float` types (excluding booleans) and require finite values via `math.isfinite` for all focal-point and crop-rectangle coordinates/dimensions. Existing normalized range and crop-bound checks remain.
- Added regression tests covering boolean values for all six geometry fields and NaN / positive infinity / negative infinity across focal-point and crop-rectangle fields.
- PR #125 latest head: `ea254ae29bc536aae3295344891300787a05a88d`. Validator blob `15f13d0f953a1d435c558a2103aec576cb443a04`; test blob `c60de2c96d15c3443beec45caab3b36cc8bc0fc6`. Both files fetched back from the exact commit and verified.
- Exact-head CI: run #52466653293 (push) SUCCESS. Pull-request event lookup returned no run for this head at verification time; do not infer a PR-event result.
- PR #125 remains OPEN / DRAFT / NOT MERGED. No merge, main modification, approval-state change, artwork identity/rights decision, production activation or Unreal test.


## 273. SESSION 01 — CONSOLIDATION REVIEW OF SESSION 02/03/07 HANDOFFS (2026-12-29, UTC+7)

**Status: REVIEWED FOR PROJECT CONTROL INTAKE; SPECIALIST CONTENT REMAINS PROPOSED / NOT APPROVED.**

### 1. Scope and evidence reviewed

Session 01 reviewed the following specialist handoffs and their repository evidence:

- **Session 02:** `docs/SESSION_02_ARCHITECTURE_PROGRESS_AND_HANDOFF_2026-12-29.md`, blob `aa7278217f64433b63046bc2c2e047edd53d9e27`; PR #127, OPEN / DRAFT / NOT MERGED.
- **Session 03:** `docs/SESSION_03_FINAL_PROGRESS_AND_SESSION_01_HANDOFF_2026-12-29.md`, blob `7de4a04510884b1cc1acdcc52ef252eee4a8e9f6`; branch-only submission, no PR identified for this report.
- **Session 07:** `docs/SESSION_07_MATCH_PRESENTATION_DESIGN_REVIEW_2026-12-29.md`, blob `f9f7fcef98d41f67fef7cbc8d58f14c2bd90d5b6`; PR #129, OPEN / DRAFT / NOT MERGED.

This review accepts the reports as valid Project Control inputs and authorizes their coordination-level registration. It does not approve specialist specifications, architecture contracts, competition rules, presentation behavior, legal interpretation, implementation, runtime verification or product acceptance.

### 2. Session 02 disposition

- WP-02-01 through WP-02-56 are conversation-authored logical design/specification work packages, not 56 repository documents and not evidence of implementation.
- The proposed architecture boundaries and distinctions are suitable for continued cross-domain review; none is frozen solely by this intake.
- DEC-02-01 through DEC-02-14 remain proposed/pending owner review. In particular, Save service ownership, WorldStep/MatchState atomicity, MatchResult correction after downstream application, event ordering, identity conflict resolution, publication correction lineage, replay target and migration policy must not be silently decided by Session 01.
- Session 02 PR #127 is OPEN / DRAFT / NOT MERGED. Current compare against this Project Control branch: 4 commits ahead, 327 behind, DIVERGED; merge base `365f9b526024a46b726947a7cccbc7b416d5cca9`. Do not merge or mechanically reconcile the branch.

### 3. Session 03 disposition

- The report registers 19 specialist deliverables (S03-DOC-001..019) plus S03-DOC-020 as the Project Control handoff, for 20 registered artifacts.
- The reported 75 detailed Match Rules scenarios, 19 supplemental IFAB 2026/27 assertions, scenario traceability and static structural checks are accepted as the report's documented inventory/results, not as legal certification, semantic proof, executed tests or runtime PASS.
- The 19 Session 02 integration questions remain UNRESOLVED. Session 04 must confirm ruleset provenance/effective date/competition options; Session 05 must confirm Player DNA semantics; Session 07 must confirm presentation consumption/correction requirements.
- VAR scope, abandonment/result disposition and game-specific competition policy remain owner-level product decisions. No default universal VAR capability or competition rule is inferred.
- Current branch compare: 203 commits ahead, 79 behind, DIVERGED; merge base `21ea3a6e499a9c1a0fbf07ad090315b1e6a2e4ef`. This supersedes the report's older 196-ahead snapshot. No PR/merge/rebase/cherry-pick is authorized by this review.

### 4. Session 07 disposition

- S07-DR-001 is accepted as a design-only handoff input. Candidate PL-PRES/PL-DEC/PL-TEST/PL-DEP/REL identifiers are not promoted to canonical IDs without collision and traceability review.
- The camera package is NOT complete against Master Handoff §214. Session 07 retains ownership of camera modes/use cases, follow/target loss, framing, transitions/interruption, event response, spectator/broadcast, replay arbitration, degraded behavior, diagnostics and acceptance scenarios.
- Presentation remains read-only with respect to authoritative match outcomes. Proposed Camera Director arbitration, replay reconstruction, shutdown priority, telemetry policy and fallback behavior remain PROPOSED.
- PR #129 remains OPEN / DRAFT / NOT MERGED. Current compare: 1 commit ahead, 22 behind, DIVERGED; merge base `b1bc98c3613aa12f5e91b80203ad251c3c9d5b58`. PR #128 is superseded/closed; #129 is the active report reference. Do not merge either branch.
- Session 07 technical HOLD remains absolute: no Unreal Pull/Build/Play, runtime/crash reproduction, local Project/Engine/Git/VSS/plugin/config/asset/source changes or acceptance testing until a new explicit owner instruction.

### 5. Cross-workstream coordination decisions

- Register Sessions 02, 03 and 07 as **REPORT RECEIVED / SESSION 01 INTAKE REVIEWED**; specialist deliverables remain PROPOSED / REVIEW_PENDING as applicable.
- Keep the approved domain boundaries provisional where the domain owner has not confirmed the contract. Simulation/Match Domain/Telemetry/Presentation event classes must remain distinct; presentation cannot write authoritative MatchState or decide match outcomes.
- Route Session 03's 19 integration questions to Session 02 with evidence-backed responses; route competition/ruleset applicability to Session 04; Player DNA/missingness/provenance to Session 05; presentation event finality/correction/resynchronization to Session 07.
- Record the Session 02 architecture decisions as pending with their appropriate domain/owner authority. Session 01 may coordinate and track but must not decide specialist-owned technical semantics unilaterally.
- Keep VAR, abandonment/disposition and competition configuration as owner-reserved product decisions; prepare evidence/options for explicit owner decision rather than marking approved.
- Preserve the existing duplicate §257 heading issue as a documentation-integrity item. Do not delete either historical entry or renumber downstream history without a controlled correction plan.

### 6. Verification boundary and next milestone

This is a documentation and coordination review only. No implementation, CI, Unreal build, runtime, prototype, legal certification or product acceptance is claimed. No canonical specialist document was edited, and no specialist branch or PR was merged.

**Next milestone:** close the targeted owner-review loop for Session 02/04/05/07, resolve or explicitly retain the Session 03 integration questions, complete Session 07's §214 camera design gap, then return to Session 01 for a second consolidation pass. Unreal remains on HOLD; Career remains deferred.



## 273. SESSION 05 — SIDECAR IMAGE SNAPSHOT INTEGRITY (2026-12-29)

- Independent review of PR #126 found a checksum/metadata race in `write_artwork_sidecar.py`: dimensions were decoded from the image first, while SHA-256 was calculated from the path later. If the image changed between those operations, the sidecar could describe dimensions from one binary and checksum from another.
- Updated the writer to read image bytes once, decode dimensions from an in-memory `BytesIO` snapshot, and calculate `checksumSha256` from the same byte sequence. The sidecar now binds decoded dimensions and checksum to one immutable input snapshot.
- Added a regression test that replaces the on-disk image immediately after the decoder opens the snapshot and verifies that dimensions/checksum still describe the original bytes.
- PR #126 latest head: `575da0fc461b459acfbe3367e0a64244c309d7ec`. Writer blob `a1c7fb6be1969adbebc92d50f161dee25b9ccc17`; test blob `43d5489e716e06945d8a45ee794b5b068763a1db`. Both files fetched back from the exact commit and verified.
- Exact-head CI: run #52466808775 (push) SUCCESS. No separate pull-request event result was available at verification time.
- PR #126 remains OPEN / DRAFT / NOT MERGED. No merge, main modification, approval-state change, identity/rights decision, production activation or Unreal test.


## 274. SESSION 05 — VALIDATOR GEOMETRY TYPE-SAFETY / SESSION 01 HANDOFF (2026-12-29)

### Verified current state
- Re-fetched the live repository before updating this handoff. `main` remains at `4ff35494ca047d6b023bcd8b50dfc407c20e8064`; no changes were made to `main`.
- Re-fetched PR #125 and its exact head: `ea254ae29bc536aae3295344891300787a05a88d`. PR #125 remains OPEN / DRAFT / NOT MERGED, base `main`.
- Inspection of `tools/card_seasons/validate_artwork_asset.py` confirmed the current head already includes a strict finite-number predicate: exact Python types `int` or `float`, explicitly excluding `bool`, and `math.isfinite` excludes NaN/Infinity.
- Inspection of `tools/card_seasons/tests/test_validate_artwork_asset.py` confirmed regression coverage for boolean values across all six geometry fields (focalPoint x/y; cropRect x/y/width/height) and non-finite values across all six fields.
- This was an audit/verification of existing changes on the live PR head, not a new source-code modification in this handoff operation.
- PR #125 description was refreshed to remove the stale “awaiting rerun” wording and record the exact-head CI results.
- Exact-head GitHub Actions: pull_request run #52466658920 SUCCESS; push run #52466653293 SUCCESS.
- The workflow success establishes automated CI only. It does not establish empirical artwork validity, human identity/moment/rights approval, production acceptance, or Unreal runtime validation.

### Session 05 status snapshot
- PRs #118, #119, #120, #121, #122, #123, #124, #125, #126 and #130 were re-queried and found OPEN / DRAFT / NOT MERGED at this checkpoint. Their heads must be re-fetched before any subsequent edits; do not assume these snapshots remain current.
- PR #125 is now documented with its latest geometry type-safety scope and exact-head CI.
- The previously recorded independent artwork tooling work in §§260–273 remains proposal/draft work pending owner review; do not treat green CI or open PRs as approval or merge authorization.
- No merge, no `main` write, no production schema/registry/scoring/runtime binding, no artwork identity/rights/approval transition and no Unreal test was performed.

### Remaining work for Session 01 consolidation
1. Re-fetch all Session 05 PR states, head SHAs, exact-head CI and the latest Project Control Handoff before making decisions.
2. Consolidate the Session 05 deliverables by capability and risk, separating code/test completion from owner approval and product acceptance. Avoid repeating every low-level fix when a concise index to §§260–274 is sufficient.
3. Identify the remaining independent audit candidates (especially rendition staging/recovery and filesystem/path/symlink boundaries) and verify each against current branch source before assigning further work.
4. Keep catalog ↔ rendition-manifest discovery/linkage as an explicit contract decision; do not silently invent a cross-tool manifest convention.
5. Retain owner-reserved questions: approval semantics, artwork identity/moment/rights, data/schema promotion, production activation and any Unreal/runtime validation.
6. Keep all PRs unmerged and `main` unchanged absent explicit owner authorization.

**Handoff status:** Session 05 reports the current verified code/CI state and remaining decision boundaries for Session 01. Session 01 must perform its own live-state refresh and consolidation; no cross-session acknowledgement or acceptance is implied.


## 275. SESSION 01 — FIVE-WORKSTREAM HANDOFF INTAKE AND LIVE-STATE RECONCILIATION (2026-12-29, UTC+7)

### 275.1 Intake disposition

Session 01 received and reviewed handoff inputs from Sessions 02, 03, 04, 05 and 07. This is coordination intake only, not approval of specialist specifications, architecture decisions, release policy, production readiness, merge or acceptance.

- Session 02: architecture progress report / PR #127. The 56 work packages are design work, not 56 implemented repository artifacts. DEC-02-01..14 remain proposed/pending; Save ownership, WorldStep/MatchState atomicity and MatchResult correction are not approved.
- Session 03: S03-DOC-020 and 19 specialist documents. The 75 Match Rules scenarios and 19 supplemental IFAB assertions are documented inventory/static review, not legal certification or runtime execution. Nineteen integration questions remain open unless answered with authoritative evidence. VAR and abandonment/result disposition remain owner-reserved.
- Session 04: S04-DOC-075, report blob e176f08abcebb11f3e31f99e4de0c6bf0af46805, PR #131. This is an audit snapshot anchored to UFDIS PR #93 HEAD c7aa72fbe5d3893296afd628ef154a4207f89d89, not a live production-readiness statement. 40 test modules / 216 method names are a static inventory, not 216 passing tests. The 88-attribute registry / 74 uncovered by the current W1 matrix and 0/88 empirical validation in the inspected baseline are material gaps. RB-01..RB-10 remain proposed blockers, not approved release policy.
- Session 05: §274 validator geometry handoff and §§260–273 artwork tooling updates. PR #125 head ea254ae29bc536aae3295344891300787a05a88; existing finite-number/type guards and six-field regression coverage were audited in the handoff, with exact-head CI runs #52466658920 and #52466653293 recorded there. This is code/CI evidence only, not artwork identity, rights, approval, production activation or Unreal acceptance. PRs #118–#126 and #130 were re-queried and are OPEN / DRAFT / NOT MERGED.
- Session 07: S07-DR-001 / PR #129. Design-only; camera package remains incomplete against §214. Candidate PL-PRES/DEC/TEST/DEP IDs remain working proposals, not canonical approved IDs; proposed tests are NOT_RUN absent execution evidence.

### 275.2 Live GitHub state reconciled

- main remains 4ff35494ca047d6b023bcd8b50dfc407c20e8064.
- Project Control branch HEAD at this reconciliation: 8abf9c2b3263dd3a2dcfc62a8664ef510985cce4.
- PR #131 is OPEN / DRAFT / NOT MERGED; head 23e74cc7c4ad54960d03d7774d946708d7f5c202; GitHub currently reports mergeable=true. This supersedes the handoff message's earlier mergeable=false snapshot. Mergeability is not approval.
- PR #127 is OPEN / DRAFT / NOT MERGED; comparison against current Project Control HEAD: 4 ahead / 331 behind, DIVERGED; merge base 365f9b526024a46b726947a7cccbc7b416d5cca9.
- PR #129 is OPEN / DRAFT / NOT MERGED; comparison: 1 ahead / 26 behind, DIVERGED; merge base b1bc98c3613aa12f5e91b80203ad251c3c9d5b58. PR #128 is CLOSED / superseded.
- Session 03 branch comparison: 203 ahead / 83 behind, DIVERGED; merge base 21ea3a6e499a9c1a0fbf07ad090315b1e6a2e4ef.
- UFDIS PRs #67–#93 were individually re-queried: all 27 remain OPEN / DRAFT / NOT MERGED. Their base/head relationships form the sequential stack: each PR base SHA matches the preceding PR head SHA; PR #67 begins at the season-catalog branch and PR #93 terminates at c7aa72fbe5d3893296afd628ef154a4207f89d89. The terminal PR #93 is not the full stack diff and does not independently authorize merging the chain.
- Session 05 PRs #118–#126 and #130 remain OPEN / DRAFT / NOT MERGED at this checkpoint. Exact-head CI evidence is limited to the individual PRs and SHAs recorded in §§273–274.

### 275.3 Consolidated risks and owners

- UFDIS P0 candidates: RB-01 coordinated SQLite + snapshot-store backup/restore with hash verification and reconciliation; RB-02 migration/rollback on representative persisted data including interruption/retry; RB-03 end-to-end RBAC. BLOCKED pending execution evidence.
- Authority/publication P0 candidates: RB-04 PSCIS candidate-vs-canonical boundary; RB-05 human-reviewed identity crosswalk/conflict/merge; RB-06 claim-level source authority and in-flight restriction. No canonical publication or automatic identity merge is authorized.
- Quality P1 candidates: RB-07 correction dependency invalidation/reassessment; RB-08 completeness denominator/unknown behavior; RB-09 temporal precision; RB-10 pagination query completion vs population completeness. All remain proposed.
- Session 05 independent audit candidates: rendition staging/recovery and filesystem/path/symlink boundaries may proceed as bounded read-only/code-test audits. Catalog-to-rendition-manifest discovery/linkage remains an unresolved contract.
- Dependencies: Session 02 answers Session 03's 19 integration questions; Session 04 confirms ruleset source/edition/effective date/competition options and UFDIS provenance/publication facts; Session 05 confirms canonical identity/crosswalk/Player DNA/missingness/seasonal profile semantics; Sessions 03/07 settle event finality/correction and presentation resynchronization; Session 07 completes camera design. Session 01 coordinates and escalates owner-reserved product decisions only.

### 275.4 Project Control disposition

1. Accept all five reports as coordination inputs; keep specialist proposals and candidate identifiers PROPOSED / REVIEW_PENDING until the relevant owner approves them.
2. Do not merge, rebase, cherry-pick, retarget or change state of PRs #67–#93, #118–#131, or Session 02/03/07 branches without explicit owner authorization.
3. Keep main unchanged. Do not claim all 216 UFDIS test methods passed, all 88 attributes validated, production readiness, legal clearance, PSCIS publication, full-repository regression or cross-session acceptance.
4. Keep Unreal testing and technical operations on HOLD: no Pull/Build/Play, Editor/runtime, source/project/Engine/plugin/config changes until explicit owner resume. Career remains deferred.
5. Preserve both duplicate §257 headings; do not delete or silently renumber either historical entry.
6. Continue independent work only where it does not require unresolved owner decisions or restricted Unreal operations. Record exact branch/HEAD, source evidence, tests actually executed and limitations.

Intake status: Sessions 02/03/04/05/07 received for Session 01 coordination. Next milestone is evidence-backed closure of cross-session dependencies and a second consolidation pass; no merge or product acceptance is implied.


## 276. SESSION 01 — INTEGRATED CROSS-SESSION DEPENDENCY ROUTING (2026-12-29, UTC+7)

**Operational source:** Coordination Update §12, commit `bffb801e863458d11e7515a69189476d09a472d6`, fetch-back blob `b73cbd3a7cadf118b304b9d066433639c9326269`.

Session 01 has consolidated the cross-session requests into 28 individually routed dependency items (X-01–X-28). This section establishes the Master Handoff pointer and operating authority; the full question-by-question matrix, provider packets, closure criteria and triage order are in Coordination Update §12.

### 276.1 Cross-session ownership map

- **02 ↔ 03:** architecture ownership/interface responses to 19 integration questions; match-domain state/event/result semantics; clock/order, replay, correction and testability.
- **02 ↔ 04:** UFDIS ingestion/publication boundary, persistence/atomicity, retry/idempotency, correction and recovery guarantees.
- **02 ↔ 05:** stable entity identity, ownership, references, versions/revisions, save/load and migration constraints.
- **02/03/05 ↔ 07:** presentation read-model, authoritative event lifecycle, historical snapshots, stable player-to-actor binding, correction/resynchronization and camera package.
- **03 ↔ 04:** IFAB/Laws source, edition/effective date, competition options/modifications and VAR applicability.
- **03 ↔ 05:** Player DNA semantics, missingness/provenance and AI-stage consumption.
- **04 ↔ 05:** source provenance, external identity crosswalk, PSCIS layers, human adjudication and seasonal profile ownership.
- **04/02/05 → 01/Owner:** candidate-vs-canonical publication, identity adjudication, RB-01..RB-03 execution evidence, coverage denominator and artwork lifecycle decision briefs.
- **03/04 → 01/Owner:** evidence-backed VAR and abandonment/result-disposition options; Session 01 packages but does not decide.
- **07 → 01:** camera/presentation design completion and owner-approved platform/performance inputs; Unreal technical HOLD remains unchanged.

### 276.2 Routing protocol

Session 01 is the sole cross-session router. Every item must have a requester, provider, exact question, downstream consumers, priority, evidence required, status and closure acknowledgement. Providers must cite exact repository paths and revisions; absent evidence must be reported as NOT DEFINED / NOT VERIFIED, never inferred from silence or plausible design. Session 01 broadcasts one canonical response to all affected consumers and records unresolved conflicts or owner decisions.

### 276.3 Priority and guardrails

1. P0 foundation: architecture/domain ownership, match-event lifecycle, UFDIS publication boundary, identity/persistence constraints and DEC-02-01..14 review.
2. P0/P1 domain semantics: ruleset applicability, Player DNA, identity/provenance and correction lineage.
3. P0/P1 presentation: read-only event/state consumption, finality/correction, stable actor binding and completion of camera design.
4. P0/P1 assurance: backup/restore, migration/rollback, RBAC, UFDIS coverage evidence, rendition/filesystem audit and artwork linkage decision.
5. Owner decisions: VAR, abandonment/result disposition, publication policy, artwork approval and performance budgets.

No interface, policy, schema, release blocker, identity merge or artwork approval is approved by this routing action. Specialist branches remain separate; no merge/rebase/cherry-pick/retarget or PR-state change is authorized. main remains protected. Unreal technical testing/operations remain on HOLD. Career remains DEFERRED.

**Acceptance of this coordination update:** routing matrix established and fetch-back verified; provider responses, downstream acknowledgements and owner decisions remain OPEN until evidence is received.


## 277. SESSION 01 — CROSS-DOMAIN INTEGRATION CONTRACTS v0.1 (2026-12-29, UTC+7)

**Deliverable:** `docs/SESSION_01_CROSS_DOMAIN_INTEGRATION_CONTRACTS_v0.1_2026-12-29.md`  
**Commit:** `c1242613a51424c3b87071bd9ad5d1724663afbe`  
**Fetch-back blob:** `296f348599435069c6f913e72ea65335cd791ed0`  
**Status:** PROPOSED INTEGRATION BASELINE — evidence-reconciled; not owner-approved, not implementation.

Session 01 has directly synthesized the current repository-backed handoffs from Sessions 02/03/04/05/07 into one logical cross-domain contract. This is execution of the integration work, not merely a routing list.

### 277.1 Integrated work completed

1. Established the specialist ownership and non-ownership map across architecture, match simulation/rules, UFDIS, PSCIS/player data and presentation.
2. Separated external source IDs, canonical player/manager identity, seasonal profile, Player DNA, UFDIS claim/evidence, MatchState, Match Domain Event, MatchResult, presentation projection and Save/Progression commit.
3. Defined the conceptual data lineage from governed source acquisition through evidence/identity/profile, approved publication and match-pinned data to authoritative simulation and read-only presentation.
4. Reconciled SimulationEvent, MatchDomainEvent, TelemetryEvent and PresentationEvent as distinct classes.
5. Set minimum consumer safety requirements for duplicate, stale, reordered and corrected events without freezing payloads, IDs, sequence scope or transport.
6. Integrated player identity/profile-to-actor constraints and no-fabrication/missingness handling.
7. Integrated UFDIS-to-PSCIS candidate/publication/correction boundary and the need for downstream invalidation/reassessment.
8. Integrated presentation read-only, replay-no-simulation-rerun, camera arbitration, target-loss and failure-isolation requirements.
9. Consolidated cross-domain failure/recovery behaviors and a 15-row design-level integration verification matrix.

### 277.2 Evidence and limits

The synthesis is grounded in S02 handoff blob `aa7278217f64433b63046bc2c2e047edd53d9e27`; S03 handoff blob `7de4a04510884b1cc1acdcc52ef252eee4a8e9f6` and index blob `5069fd81aed4de12c989f4fcbbd48cd6266109c2`; S04 handoff blob `e176f08abcebb11f3e31f99e4de0c6bf0af46805`; Session 05 Master Handoff §§260–274 / PR #125 exact head `ea254ae29bc536aae3295344891300787a05a88a`; and S07 handoff blob `f9f7fcef98d41f67fef7cbc8d58f14c2bd90d5b6`.

The integrated baseline is logical/design-level. It does not freeze physical schemas, event payloads/IDs/order guarantees, publication transaction implementation, Save ownership, WorldStep/MatchState atomicity, MatchResult correction after Career application, or performance budgets. It does not approve VAR, abandonment/result disposition, artwork rights/approval/activation or canonical PSCIS publication.

### 277.3 Current disposition

- Integrated ownership and semantic boundaries: documented as PROPOSED coordination baseline; source-aligned design principles are identified separately.
- PSCIS layers and nine Player DNA groups: referenced as existing approved baseline per DEC-018/019/020; no child fields/weights invented.
- UFDIS empirical validation: 0/88 in the inspected baseline; 74/88 not covered by the inspected W1 matrix. These are dated baseline findings, not universal current-state claims.
- UFDIS RB-01..RB-03 remain proposed P0 blockers requiring representative backup/restore, migration/rollback and RBAC execution evidence.
- S07 camera package remains incomplete against §214.
- No tests are newly claimed executed; no runtime/Unreal acceptance is claimed.
- Unreal technical HOLD remains active; Career remains DEFERRED.
- No specialist branch merge, rebase, cherry-pick, retarget or PR-state change is authorized.

**Result:** Session 01 has completed the first evidence-backed cross-domain logical integration baseline. Remaining owner-reserved decisions and execution evidence are explicitly isolated in the linked document rather than left as unstructured inter-session questions.


## 278. SESSION 01 — CROSS-DOMAIN INTEGRATION CONTRACTS v0.2 (2026-12-29, UTC+7)

**Deliverable:** `docs/SESSION_01_CROSS_DOMAIN_INTEGRATION_CONTRACTS_v0.2_2026-12-29.md`  
**Commit:** `7a6829c452120e8f55183f02f5794f031ba6e5da`  
**Fetch-back blob:** `658d2f49283f198493b1540c14bf54a981231097`  
**Status:** PROPOSED integration working contract; evidence-reconciled, not owner-approved.

### 278.1 Work completed
1. Deepened the UFDIS-to-PSCIS claim/evidence-to-seasonal-profile-to-match-pinned-input lifecycle, including conflict, authority, identity, missingness, temporal precision and correction treatment.
2. Defined the safe semantic correction rule: preserve prior evidence/revisions, mark dependent outputs stale, reassess and republish only through the approved gate. The dependency graph and transaction implementation remain unresolved.
3. Connected the approved nine-group Player DNA taxonomy boundary to AI/perception consumption without inventing child attributes, numeric scales, weights, OVR or defaults.
4. Expanded the Match Domain Event-to-Presentation read-model contract for duplicate, stale, reordered, corrected, withdrawn and gap conditions; included stable identity/actor binding and replay without simulation rerun.
5. Added 24 cross-domain verification scenarios INT-001–INT-024. All are test designs and remain NOT_RUN.
6. Preserved UFDIS operational evidence gates RB-01..RB-03 and the bounded Session 05 artwork staging/filesystem audit scope.
7. Consolidated owner-reserved decisions and exact stop conditions.

### 278.2 Evidence boundary
Reconciled S02 handoff blob `aa7278217f64433b63046bc2c2e047edd53d9e27`; S03 handoff blob `7de4a04510884b1cc1acdcc52ef252eee4a8e9f6`; S04 handoff blob `e176f08abcebb11f3e31f99e4de0c6bf0af46805`; S07 handoff blob `f9f7fcef98d41f67fef7cbc8d58f14c2bd90d5b6`; and S05 Master Handoff §§260–274 / PR #125 head `ea254ae29bc536aae3295344891300787a05a88a`.

This was a report-level reconciliation, not a synchronized full-source checkout. Targeted GitHub code-search queries returned no indexed results and therefore were not treated as proof of absence. No tests were executed by this pass. No source implementation, canonical schema, PR state, main branch, or Unreal project was changed.

### 278.3 Status and restrictions
- UFDIS RB-01 coordinated backup/restore, RB-02 migration/rollback and RB-03 RBAC remain BLOCKED pending execution evidence; all RB items remain proposals, not approved release policy.
- UFDIS baseline counts (40 test modules/216 method names; 88 attributes; 14 covered/74 uncovered; 0/88 empirical validation) remain historical to PR #93 HEAD, not fresh current-state claims.
- PSCIS publication, identity adjudication, Player DNA child-field/AI mapping, DEC-02-01..03, IFAB competition applicability, VAR, abandonment/result disposition, camera API, performance budgets and artwork rights/approval remain unresolved at their respective authorities.
- Session 07 camera package remains incomplete against §214.
- Unreal technical HOLD remains active; Career remains deferred.
- No specialist branch merge/rebase/cherry-pick/retarget, PR state change, main write or Unreal operation was performed.

**Result:** v0.2 is the current integrated logical working contract and test-design reference for the next Session 01 evidence audits. It does not constitute implementation, approval, runtime verification or product acceptance.


## 279. SESSION 01 — SESSION 05 ARTWORK STAGING / FILESYSTEM BOUNDARY AUDIT (2026-12-29, UTC+7)

**Deliverable:** `docs/SESSION_01_SESSION05_ARTWORK_BOUNDARY_AUDIT_2026-12-29.md`  
**Commit:** `94f74ab22d7d575479da9b5619a8f6649ca9c721`  
**Fetch-back blob:** `2d2fa17935b3588757beb58f424d4785c5fa41df`  
**Status:** READ-ONLY SOURCE AUDIT; no source changes.

### 279.1 Live PR refresh and inspected scope
- PR #120 OPEN / DRAFT / NOT MERGED, head `762cc3f3e6c67445599d27b08f3dadca0908e6ce`.
- PR #121 OPEN / DRAFT / NOT MERGED, head `cb07ca9dfa7212d50080e8b5645d823dac5373a`.
- PR #122 OPEN / DRAFT / NOT MERGED, head `4e81c63d03132f7588d05ac96ca54a7519207f99`.
- PR #124 OPEN / DRAFT / NOT MERGED, head `c494d7c70817e93082893253db4b28e6caece540`.
- PR #130 OPEN / DRAFT / NOT MERGED, head `daf19d32986aefcc93f32bc26b300d8a1459d5cd`.
- GitHub reported mergeable=true for these snapshots; this is not approval or merge authorization.
- Exact-head source/test files were fetched for catalog generation, rendition generation, batch discovery, artwork processing and duplicate scanning.

### 279.2 Findings
- Confirmed source-level controls include static symlink containment, source/output separation, staged/atomic publication, exclusive no-overwrite writes, batch failure isolation and immutable source-byte checksum/decode binding.
- DOC-100 v1.1 explicitly leaves rendition manifests disconnected from catalog discovery; no path convention or runtime linkage is implied.
- Residual audit items: path-check/open TOCTOU under an adversarial concurrent-writer threat model; whether rendition metadata input may live outside asset root; hard-link provenance assumptions; platform/filesystem support for hard-link and rename semantics; process-crash staging cleanup/recovery; and exact-head CI freshness.
- Added ART-FS-01..08 test designs. All remain NOT_RUN. No tests or CI were executed by Session 01 in this audit.
- No artwork identity, depicted-moment, rights, human approval or production activation was assessed or granted.

### 279.3 Disposition
The audit confirms meaningful static/source-level safeguards but does not establish adversarial race resistance, power-loss recovery, cross-filesystem behavior, current-head CI success or production readiness. Owner review is required for metadata-root policy, filesystem threat model, catalog/rendition linkage and staging recovery requirements. All five PRs remain open draft; no branch/PR state, source code or main was changed. Unreal technical HOLD remains active.

**Result:** bounded Session 05 source audit completed and fetch-back verified. Remaining items are explicitly separated into test design, contract decision and owner review rather than being mislabeled as defects or PASS.


## 280. SESSION 01 — UFDIS T001–T029 EVIDENCE RECONCILIATION & RB-01..03 AUDIT (2026-12-29, UTC+7)

**Deliverable:** `docs/SESSION_01_UFDIS_T001_T029_EVIDENCE_RECONCILIATION_2026-12-29.md`  
**Commit:** `bca3f2a44dcc55132d49e519a83eafd54f576911`  
**Fetch-back blob:** `6c27922d73718a3ef98ca811bf4bf0e82cdae05a`  
**Status:** READ-ONLY evidence reconciliation; no UFDIS source changes.

### 280.1 Exact-head CI evidence refreshed
- PR #93 remains OPEN / DRAFT / NOT MERGED at refresh; head `c7aa72fbe5d3893296afd628ef154a4207f89d89`.
- Workflow run `51747495987`, job `159972494867`, UFDIS Contract Validation, completed SUCCESS on that exact HEAD.
- Job log confirms JSON Schema contract/fixture validation and UFDIS unit tests; terminal output: **Ran 216 tests in 7.480s — OK**.
- This is actual scoped CI execution evidence, dated 2026-12-25, and supersedes a mere static test-method inventory for this exact head. It is not a fresh 2026-12-29 run, full-repository regression or operational acceptance.

### 280.2 P0 blockers independently confirmed
- **RB-01 backup/restore — BLOCKED:** SQLite persistence and immutable snapshot publication/reconciliation exist, and process-crash/restart tests exist. No coordinated SQLite + snapshot-store backup set, restore procedure, point-in-time consistency protocol or representative restore rehearsal is established. End-to-end recovery documentation explicitly limits scope to synthetic local fixtures, selected process crashes and single-host SQLite; not power-loss or device-failure validation.
- **RB-02 migration/rollback — BLOCKED:** inspected SQLite initialization uses WAL plus CREATE TABLE/INDEX IF NOT EXISTS; no schema migration registry/runner/history, rollback path or representative persisted-data migration test is established.
- **RB-03 RBAC — BLOCKED:** source-policy gates, non-empty actor/reviewer identity, disposition validation and lease fencing exist. They do not authenticate principal roles or enforce operator/reviewer/steward/admin permissions. No role/action positive-negative matrix is established.
- Exact source/test blob SHAs and the T001–T029 reconciliation are recorded in the deliverable.

### 280.3 T001–T029 disposition
Reconciled all 29 items against exact source/test evidence. Key distinctions:
- candidate intake is not canonical identity adjudication/publication;
- conflicting claims are preserved but not automatically adjudicated;
- provider cursor pagination is tested but source-population completeness is not proven;
- append-only provenance/snapshot recovery is not downstream correction dependency invalidation;
- governed source policy is not in-flight revocation or RBAC;
- T010/T011/T015 remain BLOCKED; T007 remains MISSING; T014 and T022–T029 remain proposed/not run except the narrow unsupported-claim-type guard at T026.
- RB-01..RB-10 remain proposed blockers, not approved release policy.

### 280.4 Guardrails
No tests or CI were executed by Session 01 in this audit. No source, test, schema, specialist branch, PR state or main was changed. No merge/rebase/cherry-pick/retarget or Unreal operation was performed. Unreal technical HOLD remains active; Career remains deferred.

**Result:** Session 01 has completed the bounded T001–T029 evidence reconciliation and exact-head CI-log verification. RB-01..03 are not closable from the current evidence; they require explicit operational implementation and acceptance evidence.


## 281. SESSION 01 — UFDIS P0 OPERATIONAL ACCEPTANCE TEST DESIGN v0.1 (2026-12-29, UTC+7)

**Deliverable:** `docs/SESSION_01_UFDIS_P0_OPERATIONAL_ACCEPTANCE_TEST_DESIGN_v0.1_2026-12-29.md`  
**Commit:** `577810f561bda18f78f8373ce4cb3ab00d2e9c8b`  
**Fetch-back blob:** `17348c8e19083d31cc9cf70a63b3bd7140af4a3f`  
**Status:** PROPOSED TEST DESIGN ONLY; all scenarios NOT RUN.

### 281.1 Test design produced
- RB-01 coordinated SQLite + snapshot-store backup/restore: UOPS-BR-001..012.
- RB-02 schema migration/rollback/recovery: UOPS-MG-001..012.
- RB-03 authenticated role-based authorization: UOPS-AZ-001..015.
- Each suite defines required capability boundaries, acceptance oracles, closeout evidence and stop conditions.
- Includes common evidence contract and dependency order: RB-02 restore-based rollback depends on RB-01; RB-03 execution depends on approved principal/role/action/scope policy.

### 281.2 Governance
No role permissions, RPO/RTO, schema migration policy, backup retention, platform support or emergency override policy is approved by this document. Candidate role names remain proposals. RB-01..03 remain BLOCKED until implementation and representative operational evidence are reviewed. No tests or CI were executed by Session 01; no source code, tests, schema, PR state or main was changed. Unreal technical HOLD remains active; Career remains deferred.

**Result:** the three P0 blockers now have concrete acceptance test designs and explicit evidence requirements, ready for implementation planning once the relevant contracts/policies are approved.


## 282. SESSION 01 — UFDIS → PSCIS / PLAYER PROFILE → MATCH DATA CORRECTION DEPENDENCY AUDIT (2026-12-29, UTC+7)

**Deliverable:** `docs/SESSION_01_CORRECTION_DEPENDENCY_UFDIS_PSCIS_MATCHDATA_AUDIT_2026-12-29.md`  
**Commit creating deliverable:** `c615a8e9232f5d15519f6a22d08c743a46fd109b`  
**Fetch-back blob:** `31c6bcd1e88586a4b845effb3b1044ea4026c995`  
**Status:** PROPOSED INTEGRATION CONTRACT + EVIDENCE GAP AUDIT; NOT IMPLEMENTED / NOT RUN.

### 282.1 Workbook AUD-002 loaded and reconciled
- 88/88 attribute IDs structurally mapped with zero source/mapping symmetric difference.
- 22/22 reference scenarios PASS only on synthetic fixtures via Python validator.
- 28 conceptual constraints are specified but not implemented as DB constraints; DB-specific tests = 0.
- Two migration/restore scenarios are described but not executed on a real save format or engine.
- 0/88 attributes empirically validated; physical DDL and runtime bindings are absent; OVR/gameplay gate remains locked.
- The 88-attribute subsystem mapping is proposed/read-only and does not activate runtime binding.
- AUD-002 is a logical proposal and does not close UFDIS operational blockers.

### 282.2 Correction dependency finding
Append-only provenance and snapshot recovery do not by themselves implement downstream dependency invalidation/reassessment. Session 04 T014 remains unresolved. The new audit defines a proposed lineage:
source claim/evidence revision → UFDIS assessment → identity-crosswalk revision → PSCIS candidate profile revision → approved canonical publication revision → match-pinned input snapshot.

Correction protocol preserves old evidence and published revisions, discovers affected dependencies, marks derived candidates stale, reassesses with versioned transformations, gates canonical republication, and keeps historical/active match inputs immutable unless an explicit domain/product correction policy says otherwise.

### 282.3 Cross-domain guardrails and test design
- 16 proposed CORR-01..16 acceptance scenarios; all NOT_RUN.
- No silent identity merge, source winner, numeric-zero substitution, or in-place overwrite.
- MatchResult is not changed merely because player source/profile data was corrected; DEC-02-03 and product policy remain unresolved.
- Replay must use original match-pinned inputs and recorded state/events, not today's corrected profile.
- Session 07 remains read-only; it cannot mutate authoritative match state.
- DEC-02-01/02/03 and publication/adjudication authority remain unresolved.
- RB-01..03 remain BLOCKED; no source, schema, tests, PR state, main or Unreal files were changed. No tests were run.

**Result:** correction dependency is now explicitly modeled at the logical-contract and acceptance-design level. It is not an implemented invalidation pipeline, approved publication policy, or runtime acceptance. Unreal technical HOLD and Career DEFERRED remain active.


## 283. SESSION 01 — GITHUB ISSUES #114 / #115 CROSS-DOMAIN INTEGRATION REVIEW (2026-12-29, UTC+7)

**Source of truth:** GitHub repository `nguyennhk04work-prog/Football-Simulation-Game`.  
**Issues:** [#114 Architecture contracts for Perception, Match AI and Referee](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/issues/114); [#115 Player DNA consumption boundaries across AI stages](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/issues/115).  
**Status:** Session 01 evidence-backed integration comments posted; both Issues intentionally remain OPEN pending domain-owner confirmation.

### 283.1 GitHub baseline verified
- Fetched both Issue bodies and comment collections directly from GitHub. Both were OPEN, with zero prior comments at inspection.
- Re-read authoritative DOC-011 v1.0.1 (`PSCIS_PLAYER_DNA.md`), DOC-012 v1.0.1 (`AI_NHAN_THUC_CAU_THU.md`), decision register QLDA-002, Session 02 handoff (blob `aa7278217f64433b63046bc2c2e047edd53d9e27`), Session 03 handoff (blob `7de4a04510884b1cc1acdcc52ef252eee4a8e9f6`), DOC-047, DOC-059 and AUD-002 audit source.
- DOC-011 / DEC-019: nine top-level Player DNA groups are approved; child fields, definitions, units/scales, sources and formulas remain subject to standardization/testing.
- DOC-012 / DEC-021: limited-information perception and the Manager Tactics + Player DNA + match-situation decision principle are approved; algorithms and numeric tuning remain pending prototype.
- DOC-059 §6 records the owner's Option C decision for TECH_02 / BALL_01: preserve both definitions/IDs unchanged, defer construct separation and disable independent scoring pending evidence. This is an existing recorded owner decision, not a new Session 01 decision.

### 283.2 Issue #114 response
Posted Session 01 cross-domain integration comment **8178012062**.
- Established that AgentKnowledge vs authoritative WorldState exists as a design principle in DOC-012 / Session 03 handoff, while shared architecture contract details remain proposed.
- Recorded Session 02 proposed ownership of architecture contracts and Session 03 ownership of authoritative football-domain match semantics, but exact field/subsystem write ownership is not frozen.
- Marked exact event IDs/payloads, event ordering, simulation clock, replay manifest, multi-agent correlation and telemetry schema UNRESOLVED or PROPOSED as appropriate.
- Preserved the distinction between SimulationEvent, MatchDomainEvent, TelemetryEvent and PresentationEvent.
- Requested Session 02/03 owner confirmation with exact document/section/commit evidence.
- Issue #114 remains OPEN; Session 01's comment is not a substitute for Session 02/03 domain-owner response or architecture approval.

### 283.3 Issue #115 response
Posted Session 01 semantic integration comment **8178013175**.
- Mapped only candidate input classes to Perception, Situation Assessment, Decision and Action Execution; no child attribute mapping was promoted to APPROVED.
- Kept Manager Tactics, Player DNA and agent-available match situation as separate sources.
- Preserved perception limits; DNA cannot substitute for observations or reveal hidden/global state.
- Kept contextual specialties under DEC-020 as contextual traits, not flat OVR additions or perception bypasses.
- Preserved Missing / Null / Unknown / Zero distinctions and stage-specific attribution to prevent double counting.
- Applied the recorded DOC-059 Option C decision to TECH_02 / BALL_01: no independent scoring, split, merge, reclassification or runtime modifier pending evidence and explicit future approval.
- Requested Session 05 confirmation of canonical child-field semantics and Session 03 confirmation of stage-specific AI consumption.
- Issue #115 remains OPEN pending specialist-owner confirmation; no taxonomy/schema/scoring/runtime change is authorized.

### 283.4 Change and verification boundary
- Only two top-level comments were added to the two Issues. No labels, assignees, milestones, issue states, PR states, branches, source files, tests, schemas or `main` were changed.
- No issue was closed because owner confirmation and any required approvals remain outstanding.
- No tests/CI, runtime, Unreal operation or product acceptance is claimed.
- Unreal technical HOLD remains active; Career remains deferred.

**Result:** Both Issues now have substantive, source-linked Session 01 integration responses in GitHub. Outstanding work is clearly assigned to Session 02/03 for #114 and Session 05/03 for #115; neither issue is falsely represented as closed.


## 284. SESSION 01 — COMPLETE GITHUB PR BACKLOG INVENTORY AND TRIAGE (2026-12-29, UTC+7)

**Report:** [SESSION_01_GITHUB_PR_BACKLOG_INVENTORY_AND_TRIAGE_2026-12-29.md](SESSION_01_GITHUB_PR_BACKLOG_INVENTORY_AND_TRIAGE_2026-12-29.md)  
**Report commit:** `d74078785e660244dc5fca43c862423cfe6a70ae`  
**Scope:** Direct GitHub REST inventory of all paginated PRs, selected PR metadata/file lists, and dependency branch comparisons.

### 284.1 Verified inventory
- 128 unique PRs across two API pages; 126 OPEN, 2 CLOSED, 0 MERGED.
- 125 OPEN Draft and 1 OPEN non-Draft (#32).
- 31 OPEN PRs target `main`; 95 target non-`main` branches.
- Closed unmerged predecessors: #117 and #128.
- Counts are a 2026-12-29 point-in-time snapshot; refresh before future mutations.

### 284.2 Main triage findings
- #112 is the active Project Control documentation branch (348 ahead / 3 behind current `main`, DIVERGED); preserve it as the current Master Handoff surface.
- #32 is the only non-Draft OPEN PR but is stale (16 ahead / 131 behind `main`, DIVERGED, GitHub mergeable=false); it is not merge-ready and requires content-level supersession review.
- #127 (Session 02) and #131 (Session 04) are one-file report handoffs, each 1 ahead / 0 behind `main`.
- #125 is a narrow Session 05 source+test PR (5 commits / 2 files), 5 ahead / 0 behind `main`; this does not imply full artwork acceptance.
- #129 (Session 07) is 1 ahead / 43 behind its Project Control base and needs ancestry reconciliation; #128 is its closed predecessor.
- UFDIS #67–#93 is a sequential 27-PR stack; #93 exact-head scoped CI evidence does not close RB-01 backup/restore, RB-02 migration/rollback or RB-03 RBAC blockers.
- #94 remains candidate-only identity crosswalk validation.
- #116–#126/#130 are an artwork/data safety family; ART-FS-01..08 remain NOT_RUN and catalog↔rendition/rights/approval boundaries remain unresolved.
- #2–#31, #35–#52, #61 and #95–#113 form nested physics, perception/decision/action, runtime and CCD/WorldStep stacks. #61 is 155 ahead / 15 behind `main`; #95 is 69 ahead / 0 behind #61. Unreal HOLD prohibits runtime work or merge progression.
- #96–#98 remain product/economy/game-mode proposals, not automatically approved policy.

### 284.3 Processing order
Preserve #112; continue Session 01 cross-domain integration; reconcile Session 05 artwork PR family; keep UFDIS as a sequential stack pending operational blockers; keep #94 candidate-only; freeze runtime/physics/AI stacks under Unreal HOLD; review #96–#98 for decision status; then perform exact successor/overlap review of legacy PRs before recommending any closure.

### 284.4 Change boundary
A new inventory report was committed to the Project Control branch. No PR was merged, closed, retargeted, approved, assigned or converted from Draft. No source, schema, workflow, tests, `main`, Unreal files or runtime state were changed; no tests/CI were run. This is metadata/dependency triage, not implementation or acceptance.


## 285. SESSION 01 — ARTWORK PR EXECUTION AND BACKLOG RESOLUTION (2026-12-29, UTC+7)

**Scope:** Direct execution against the Session 05 artwork PR family after explicit Project Owner authorization. This entry records only verified GitHub mutations and exact-head CI evidence; it does not certify artwork identity, rights, human approval, production activation or Unreal acceptance.

### 285.1 PRs merged to main
- **PR #125** — malformed artwork metadata type-safety. Exact head `ea254ae29bc536aae3295344891300787a05a88d`; Card Seasons Artwork Validation run `52466658920` SUCCESS. Squash merge `acfa6e780d45b4253e754e3b6fcf313157803abd`.
- **PR #119** — explicit season-profile/card-variant mapping, positive asset revision and sidecar no-overwrite behavior. Exact head `d0653e6601c1f07a971b331d6290fdbcd112a235`; run `52432638265` SUCCESS. Squash merge `4506e6b696fdc7e3bd0d313e67176c8dfee589d7`.
- **PR #130** — reject duplicate-artwork scans whose image paths resolve outside the asset root. Exact head `daf19d32986aefcc93f32bc26b300d8a1459d5cd`; run `52459795026` SUCCESS. Squash merge `3a76c659df4a476b169abbd31db3d8ac8212b298`.
- **PR #121** — revision-isolated rendition generation, finite crop validation, staging before publication, and explicit catalog-linkage limitation. Exact head `cb07ca9dfa7212d50080e08b5645d823dac5373a`; run `52465985107` SUCCESS. Squash merge `f01e45ce1db9e64f48df6d254433f97bdcab35bb`.
- **PR #120** — revision-aware catalog indexing, duplicate (assetId, revision) detection, metadata/source path containment, protected atomic catalog output, and both legacy `metadata.json` plus writer `*.metadata.json` discovery. Session 01 integrated the sidecar-discovery change and regression test from #118 into this branch. Exact final head `52a448a7d9b5850e0c6216c6a1d02ed540e6b9a4`; run `52474663465` SUCCESS. Squash merge `b7e3eb19a459fb6b825467d8660904a6546f49fe`.
- **PR #118** — closed as superseded after its sidecar-discovery implementation and regression test were incorporated into merged PR #120. Closing comment `8178368478`.

### 285.2 Follow-up branch work
- **PR #132** created by Session 01 from current `main` to integrate the #126 sidecar hardening with already-merged #119 behavior: decode/checksum one immutable source-byte snapshot, reject output equal to source, preserve explicit mapping/revision arguments, and refuse sidecar overwrite. Head after two commits: `9630da79ca9a1ae0957f3283f51db5d526f5f7a6`. Card Seasons Artwork Validation push run `52474947658` was QUEUED at last check; do not merge until exact-head CI completes successfully and mergeability is refreshed.
- Original **PR #126** remains a stale/conflicting predecessor branch; do not merge it independently. If #132 succeeds, close #126 as superseded with a traceable comment.
- **PR #120** supersedes #118; no duplicate catalog patch remains intended.

### 285.3 Explicitly not merged / remaining blockers
- **PR #122, #123 and #124** use hard-link publication (`os.link`) in batch-report, sidecar and image-output paths. Their exact-head CI runs were successful, but cross-platform/filesystem support for hard links is not established in the approved project contract. Hold merge pending explicit filesystem capability policy or a portable no-overwrite publication design with corresponding tests.
- **PR #116** contains synthetic DEF_01 v0.5 draft fixtures only and its exact-head CI run `52427054761` SUCCESS, but branch `session05/def01-fixture-validation-20261229` is DIVERGED from current `main` (6 ahead / 6 behind). Its own body requires separate owner approval; owner authorization now exists, but ancestry must be reconciled before merge. No domain approval or empirical validation is implied.
- **PR #94** remains candidate-only identity-crosswalk validation; no automatic canonical identity adjudication or merge authorization.
- Artwork catalog ↔ rendition-manifest linkage remains explicitly unimplemented by DOC-100 v1.1 proposal; it requires owner-reviewed contract/resolver work. Rights, source authority, player identity, historical-moment adjudication and human visual approval remain separate gates.

### 285.4 Issues and governance
- **Issue #114** received Session 01 follow-up comment `8178232111`; still OPEN pending Session 02 architecture-owner and Session 03 domain-owner answers.
- **Issue #115** received Session 01 follow-up comment `8178232912`; still OPEN pending Session 05 player-data and Session 03 AI-stage-owner answers.
- The comments and merges above do not replace owner decisions. No issue was falsely closed.
- No Unreal build, Play, runtime, source project or configuration work was performed. Unreal technical HOLD remains active; Career remains deferred.

### 285.5 Verification boundary
- All five merge commits above were returned by GitHub as `merged=true`; exact-head workflow runs are recorded individually in §285.1.
- PR #132 CI was still queued at last check; PR #116 ancestry is diverged; PR #122–#124 are held for filesystem portability. These are not PASS states.
- No blanket artwork acceptance, catalog-to-rendition integration, rights clearance, identity adjudication, production readiness or Unreal acceptance is claimed.


### 285.6 Follow-up completion — sidecar hardening
- PR #132 exact head `9630da79ca9a1ae0957f3283f51db5d526f5f7a6`; Card Seasons Artwork Validation run `52474947658` SUCCESS; GitHub merge returned `merged=true`, squash commit `3b9a334a5a3663daf79eb54b53c87a953bf3b477`.
- PR #132 carries forward the already-merged #119 explicit season-profile/card-variant mapping and revision arguments while adding immutable source-byte decode/checksum, source-output collision rejection and exclusive sidecar creation.
- PR #126 was closed as superseded; closing comment `8178400593`. No duplicate sidecar writer change remains open.
- PR #132 is no longer pending; §285.2's queued state is superseded by this verified result.


## 286. SESSION 01 — OWNER-DELEGATED ISSUE RESOLUTION AND ADDITIONAL PR INTEGRATION (2026-12-29, UTC+7)

**Authority:** Project Owner explicitly delegated cross-session integration and execution to Session 01 and clarified that Session 01 must not wait for specialist sessions to respond. This section records Session 01's binding integration decisions and actual GitHub state changes. It does not claim specialist authorship or silently alter pre-existing approved DEC/DOC.

### 286.1 Issue #114 — closed by integrated architecture contract
- Posted resolution comment `8178440457` and closed Issue #114 as COMPLETED.
- Established integration baseline: authoritative MatchState/timeline belongs to match runtime; referee/rules owns adjudication and official disposition; agents own private AgentKnowledge/intent/decision; Presentation is read-only; UFDIS owns external evidence assessment/provenance/publication; PSCIS owns canonical player/card-domain records.
- Fixed event taxonomy boundaries (SimulationEvent, MatchDomainEvent, TelemetryEvent, PresentationEvent), authoritative per-match sequence/tick vs wall-clock metadata, duplicate/conflicting event identity behavior, replay pinned-input boundary, lifecycle distinctions (MatchCompleted vs MatchResultFinalized vs career application vs save commit), limited-information AI, and read-only presentation failure isolation.
- Exact serialization, transport, tick rate, retention and performance budgets remain implementation specification; they are not blockers to this logical integration issue. Existing approved DEC/DOC remain controlling if any conflict appears.

### 286.2 Issue #115 — closed by integrated Player DNA consumption contract
- Posted resolution comment `8178444500` and closed Issue #115 as COMPLETED.
- Defined stage boundaries: Perception uses only agent-available observations; Situation Assessment interprets agent-known context; Decision combines Manager Tactics, Player DNA/capability and agent-known situation as separate inputs; Action Execution constrains execution quality; authoritative simulation/referee resolves outcomes.
- Preserved nine approved Player DNA top-level groups without inventing child fields/scales/weights/formulas; preserved Missing/Null/Unknown/Zero distinctions, contextual DEC-020 specialties and DOC-059 §6 Option C for TECH_02/BALL_01; disallowed hidden-state leakage and double-counting.
- Child attribute registry and numeric runtime values remain governed by their existing standardization/approval process; not required to close the integration boundary.

### 286.3 Additional PR integrations
- **PR #123** merged to `main`: `ae37d3a54c75b3c2e713af7446f4f6a7b030a182`; exact-head Card Seasons Artwork Validation run `52461141518` SUCCESS. Adds exclusive image/sidecar creation, candidate rerun preservation, per-run reports and batch collision safety.
- **PR #122** merged to `main`: `6f87fb80d3a837d1e4f28075912ab65dc7661fd3`; exact-head run `52461277577` SUCCESS. Adds malformed batch-target handling, per-target failure isolation, atomic manager metadata update and unique report publication.
- **PR #124** merged to `main`: `62f49a8fa23362c00af0f904acb10a83bc70fa10`; exact-head run `52465573354` SUCCESS. Adds no-overwrite/source-output separation, staged publication and explicit format validation for contextual crops/cutouts.
- **PR #94** merged into its intended parent branch `data/season-catalog-completion-v1-20261224` (not main): `4ce45788681548d69f23db825b9d6ea6898cdf94`; exact-head Card Seasons workflow `51750433965` SUCCESS. Adds structural validation of provider-native candidate crosswalk while preserving candidate-only status and blank internal canonical IDs. Parent PR #66 remains a stacked Draft integration to its own parent; no canonical identity adjudication is implied.
- **PR #116** was found to be mergeable only before subsequent main changes; after artwork merges, its base became stale. Session 01 recreated its exact six-file synthetic DEF_01 v0.5 draft-fixture change on current main as **PR #133**, branch `session01/def01-fixtures-current-main-20261229`, head `89104d5cf24aeb494ca9bfc7b26b15b1f16e56a0`. Workflow `52475688631` (AUD-002 Measurement Contract Tests) was IN_PROGRESS at last check. Do not merge or close #116 until #133 exact-head CI is SUCCESS and #133 is merged; then close #116 as superseded.
- #122, #123 and #124 were verified closed/merged after execution. #133 remains open pending exact-head CI.

### 286.4 Current boundary
- Issues #114 and #115 are CLOSED/COMPLETED with explicit Session 01 integration decisions.
- No specialist-session response is a prerequisite for the decisions above.
- No Unreal build, Play, runtime, source project or configuration work was performed; Unreal technical HOLD remains active. Career remains deferred.
- CI success proves only the scoped automated checks on each exact PR head; it does not prove source truth, human artwork approval, rights clearance, canonical identity, operational recovery, legal eligibility or Unreal acceptance.


### 286.5 DEF_01 fixture integration completed
- **PR #133** exact head `89104d5cf24aeb494ca9bfc7b26b15b1f16e56a0`; AUD-002 Measurement Contract Tests run `52475688631` SUCCESS; squash merge `c3313212731ee8ab53989db64833b73d4600fa1b`.
- **PR #116** closed as superseded; comment `8178525738`. The six-file synthetic fixture/test change was rebased onto current main and merged via #133.
- This is additive synthetic DEF_01 v0.5 draft-fixture validation only. It is not empirical/domain approval, production v0.4 fixture replacement, schema/registry/scoring/OVR/runtime/gameplay approval.


### 286.6 Specialist handoff PR consolidation
- **PR #134** merged to `main`: `d610faad059d8f1317aae42ccaec48f59fb86b1a`. It preserves the exact Session 02 architecture progress/handoff and Session 04 UFDIS progress/handoff documents on current main after the original PR bases became stale. Documentation-only; specialist proposals and RB-01..03 remain in their recorded statuses.
- **PR #127** closed as superseded; comment `8178552653`. Its exact handoff document is preserved through #134.
- **PR #131** closed as superseded; comment `8178554120`. Its exact handoff document is preserved through #134.
- **PR #135** merged into the current Project Control branch (not main): `d2d8b76e14b6f7bc0c50df33f0fbc44b824cf399`. It preserves the exact Session 07 design-review handoff on the up-to-date Project Control branch.
- **PR #129** closed as superseded; comment `8178564949`. Its exact handoff document is preserved through #135. Design proposals remain proposals; Unreal HOLD remains active.
- **PR #32** remains under separate content-level review. Its 2026-12-23 source-of-truth/continuity snapshot is stale and not merged; do not merge it wholesale or silently treat its proposed DOC-095..098 as approved. The current Master Handoff and current GitHub evidence remain controlling.


### 286.7 Legacy PR #32 disposition
- PR #32 closed unmerged as superseded after reviewing all eight changed files; closing comment `8178583759`.
- The PR was a 2026-12-23 snapshot with stale repository counts/SHAs and a proposed DOC-095..098 continuity process that predates the Project Owner's current delegation. Wholesale merge would reintroduce stale state and conflicting approval workflow.
- Original PR branch/history is retained; DOC-095..098 are not promoted to approved status. Current QLDA, approved decision register, Project Control Master Handoff and current GitHub state remain authoritative.


### 286.8 Season identity/catalog branch progression and final legacy disposition
- **PR #66** merged into its intended parent branch `design/season-registry-purpose-matrix-v1-20261224` (not main): `18dfc62ff92aab364415ace08b929e3cbb666118`; exact-head Card Seasons Artwork Validation run `52475764871` SUCCESS. This integrates the source-backed season data completion gates and the already-merged candidate-only crosswalk validator into the season-registry stack. PR #65 is the next parent and has been refreshed to this new head; its exact-head Card Seasons CI run `52476340180` was IN_PROGRESS at last check.
- **PR #134** merged to `main` with Session 02 and Session 04 handoff documents; **PR #127/#131** closed as superseded after preserving their exact documents.
- **PR #135** merged into the Project Control branch with Session 07 handoff; **PR #129** closed as superseded after preserving its exact document.
- **PR #32** closed unmerged as superseded; comment `8178583759`. Its eight-file 2026-12-23 snapshot was reviewed; stale counts/SHAs and obsolete approval workflow make wholesale merge unsafe. Original branch/history is retained.
- Project Control branch HEAD at the PR #112 integration snapshot: `40a6fde0f895da4eaa6901a08211d53cfc9e5994`; Master Handoff blob fetch-back verified as `7a4352454e6ae2a044a02ee3835d9462aad16290`. PR #112 then squash-merged this snapshot into `main` as `7c8ba7d9fd5b856bf49e8dac222ad2bb411c24ae`.


## 287. SESSION 01 — SEASON DATA STACK INTEGRATION AND PROJECT CONTROL MAINLINE CLOSEOUT (2026-12-29, UTC+7)

### 287.1 Season data stack
- **PR #66** merged into its parent season-registry branch as `18dfc62ff92aab364415ace08b929e3cbb666118`; exact-head Card Seasons run `52475764871` SUCCESS.
- **PR #65** merged into its parent universal-season-identity branch as `93fcec1308a3c536a6975a32976bcdce68ce5037`; exact-head Card Seasons run `52476340180` SUCCESS.
- **PR #64** merged into its intended `integration/gameplay-runtime-reconcile-20261224` branch as `7a86e99d54db97b53edf969f0b79e8a08f733b5d`; exact-head Card Seasons run `52476492009` SUCCESS. Its 59 changed files are season identity schemas, examples, candidate intake datasets, validators, tests and docs. No Unreal `Source`, `Content`, `Config` or `.uproject` paths were changed. This advances the non-Unreal data layer only; Unreal HOLD remains.
- Provider identity and registration/tenure rows remain candidates; CI structural validity is not factual identity adjudication, legal registration approval or production data publication.
- PR #64/#65/#66 are now closed/merged within their intended stacked branch chain. The chain is not automatically mainline; do not claim it is on `main`.

### 287.2 Project Control mainline
- **PR #112** merged to `main` as `7c8ba7d9fd5b856bf49e8dac222ad2bb411c24ae` after exact-head AUD-002 Measurement Contract Tests run `52476418832` SUCCESS. It integrated the current Master Handoff, cross-domain contracts, specialist handoffs, evidence reconciliations, and synthetic DEF_01 v0.5 draft fixtures. Draft proposals and blockers remain explicitly labeled.
- **PR #136** corrected the §286.8 branch snapshot SHA/blob reference and merged to `main` as `22c8ebc627c08a5fe640ce6b8c3ed13485eecd8a`.
- The Master Handoff now exists on `main`; this is the current project-control continuity source, with subsequent updates still requiring traceable commits/PRs.



## 288. SESSION 01 — DELEGATED BACKLOG EXECUTION: UFDIS, ARTWORK AND C++ FIX STACKS (2026-12-29, UTC+7)

**Authority:** Project Owner explicitly approved the backlog cleanup and execution plan. This entry records GitHub mutations performed by Session 01. It distinguishes mainline merges from merges into stacked feature branches and preserves the Unreal technical HOLD.

### 288.1 UFDIS sequential stack integrated into its intended data branch
The following 27 PRs were squash-merged in dependency order, each after confirming the recorded exact-head UFDIS Contract Validation workflow had conclusion SUCCESS and GitHub reported a clean mergeable state:
- **#67–#76:** merge commits, respectively: `7edbbbf302c96c55ccda9b1d31218d864152e70d`, `da5d06d3e7161322a6f575cb18f53a9000716b93`, `59172017e94442a25421a2cb7cc87da521d14bee`, `38ca9193d64c608cab243ca044272d9116d30bbf`, `f05d7c73b9a32f981d0b70d1f26831c28a0844de`, `f90bad2486638ae92b22cb2667f2cd963354af48`, `8c3b81adee92f1bd29854de9fb3bc6abedd7c14a`, `47bafe52272324873491bf332eb378fb23c6fb58`, `8346e23416a01b1209a48bfcc4c9c658d80011e3`, `7eb634faf0851fb7ff460de65e4d51929433310d`.
- **#77–#86:** merge commits, respectively: `62cc603d2eadf0da95e036833722cb1e142f6797`, `638712509d62f491df2c57fb8e3cb419531a0464`, `629e7dc37218a1ef3deb33be03f5db7bcd24e735`, `63f4ae037c15252a7b99a4be130b1b8b047461d0`, `d46d87bac0cbcdeea212133d1b78f76c66f304da`, `305718a70404463ca5306f7361a946f1a1a2ecb6`, `6fec7d8d84f81f8a1b0f3c75d852cfc84da382aa`, `693084f301e3a889ab33f0d43160b0e7562d9780`, `4a32cdb798ecaf3511e92331dd42ccc75e012876`, `c636537f451430d709433f6475343a467155058d`.
- **#87–#93:** merge commits, respectively: `6cebcde9aa78c63c32284e8882ae7739de629735`, `3b3a6cc0b0d531127eb1659b9ba0d510ecbae51d`, `e011f8f88c5b12bc5ac7d142168fa79c56352f55`, `411282be4723f90e7c29b0dce5deb453d1786317`, `3a852bfe08d012261340c360b37d15b5f25778e4`, `14b14137760633a1bd8103d71445de94c3723b66`, `188e841081a25f4438d9fb56212352f1d5a6919d`.
- These are merges into the sequential UFDIS feature/data branch chain, not a merge of the whole stack into `main`. The stack now includes the foundation, quarantine and season-data bridge, parsing/review orchestration, durable snapshots, lease fencing, crash-safe finalization and run-outcome validation.
- The CI runs are scoped contract-validation evidence on the exact PR heads; several are historical runs, not newly executed tests by Session 01. This integration does not close the documented operational acceptance gaps. **RB-01 backup/restore, RB-02 migration/rollback and RB-03 RBAC remain BLOCKED**; T007 completeness denominator and T014 correction invalidation/reassessment remain unresolved. No production/operational acceptance is claimed.

### 288.2 Artwork branch integration
- **PR #63** was marked ready after owner authorization and merged into its intended parent branch as `97a143c5b483b3b78246bd2557d723bb555686a6`; exact-head Card Seasons Artwork Validation run `51561597241` SUCCESS. It adds the ten-layout player-card batch renderer, registry/worker flow, schemas, tests and handoff. This is a feature-branch merge, not production artwork approval or mainline activation.
- **PR #62** was refreshed by the #63 integration; exact updated head `97a143c5b483b3b78246bd2557d723bb555686a6` passed Card Seasons Artwork Validation run `52478137677` SUCCESS and was merged into its intended parent artwork branch as `71acc4ef97f948b62e62b19d405c12c14b3c37a6`.
- The required user milestone of ten distinct, verified player-card images and visual feedback remains a gate before large-scale optimization. No 100k throughput claim, human approval, rights clearance or production activation is made.

### 288.3 C++ core fixes integrated
- **PR #21** merged to `main` as `60715a92c25283b61b3498e3c1f3c4c26c38c86c`; exact-head C++ Simulation Core workflow run `51241301014` SUCCESS.
- **PR #22** merged to `main` as `07bc38a52b68a49e8c74e7109066c6aeec00bd92`; exact-head C++ Simulation Core workflow run `51243622652` SUCCESS.
- **PR #25** merged to `main` as `dc6bea374bbb6bf40405806700fcc57d95eff28d`; exact-head C++ Simulation Core workflow run `51251672740` SUCCESS.
- **PRs #23, #24 and #26–#31** were squash-merged in their intended sequential collision-response feature branch chain, with exact-head C++ Simulation Core workflow runs reporting SUCCESS and clean mergeability. Merge commits: #23 `efb67e587d38a2a272058a1a85b3c68173fa99bc`; #24 `20dc9381b556aff54b8f6c24ade04fd993895d4d`; #26 `85f9ec481f6bf8ac2702585ed307f5056cfbd6bd`; #27 `94f78cc22bd89c1f80a34e2b264f42eeaa5ede43`; #28 `c9b3764dadcfb7b0e75be242b12bf76c60468219`; #29 `7f0cd7944829e54c6df1745cd7c69c821474e64b`; #30 `5f3d320d2fa7cb1c6941aa5eb08e472786527b4f`; #31 `52dc99140aaeeaaacd62b858fb8036174ac68e78`.
- These merges are C++ core/feature-branch changes only. Historical CI results are not a new Unreal build, runtime test, Play session or acceptance result.

### 288.4 Explicitly held
- **PR #33** remains OPEN because GitHub rejected the merge with a merge-conflict response after the preceding mainline fixes. Do not bypass the conflict or force-update its branch; reconcile against current `main` and rerun exact-head CI before any merge.
- **PR #34–#61**, **#95–#113**, the remaining physics/AI/runtime stacks and product-policy proposals remain under separate review. Unreal HOLD is unchanged; no Unreal source/project/config, build, Play or runtime operation was performed.
- Existing operational, domain-owner, source-truth, player identity, rights and approval gates remain in force.

### 288.5 Verified backlog snapshot
- After the above mutations, GitHub returned **66 OPEN PRs** (page 1 of the live `state=open` listing contained all 66). This is a live repository count at the time of this entry, not a claim that all 66 are independent work items.
- Issues #114 and #115 remain closed under §286.1–286.2; no new issue closure was made in this execution.
- No force push, history rewrite or branch retargeting was performed. **Process deviation:** Session 01 appended §288 through the GitHub contents API directly on `main` (commit `c762d1e4fbac9c053facc547900755362a3a3ae1`) instead of the preferred branch-plus-PR handoff path. The change is append-only; future Master Handoff edits will return to branch-plus-PR.



## 289. SESSION 01 — MAINLINE CLOSEOUT: DEC-029 AND ROUNDED CCD FIX (2026-12-29, UTC+7)

### 289.1 DEC-029 formalized in the official decision register
- **PR #96** merged to `main` as `eaf4887d913a1fefe57715d4bf1005c60bae26de` after confirming it was a clean, two-file documentation change.
- It adds DOC-117 v1.1.0 and DEC-029 to `docs/SO_DANG_KY_QUYET_DINH.md` (QLDA-002 v1.0.4).
- DEC-029 records the Project Owner's explicit approval dated 2026-12-25 of the six-mode list and priority: MyClub Offline (AI-only, offline) → Exhibition → Tournament → Player/Manager Career → Online with friends → Training/Practice.
- Ranked PvP, public matchmaking, co-op, esports and additional modes remain outside the approved list. Detailed mode loops, economy values, UI, save schemas and acceptance criteria are not automatically approved by DEC-029.
- This corrects earlier triage wording that had grouped #96 with unapproved proposals. **#97 (MyClub currency) and #98 (shared Reward Framework) remain proposals**; their own PR bodies explicitly keep new mechanics pending Project Owner approval.

### 289.2 Rounded separating-contact fix restored on current main
- Original **PR #33** encountered merge conflicts after other mainline physics fixes. Session 01 did not force-push or bypass the conflict.
- Recreated its non-conflicting functional correction and regression coverage against current `main` in **PR #138**, branch `session01/rounded-separating-contact-rebased-20261229`.
- PR #138 exact head `8d7be5d05c2a198b6ddd651160c3be9e4f076ac7`; C++ Simulation Core run `52479610568` SUCCESS; squash merge `87441e92e8da7f88e9c5da91d64930133bbbc72c`.
- The change treats an initial rounded overlap as an immediate contact only while approaching/stationary, rejects separating/exit roots as new impacts, and retains later re-contact detection. Regression tests include tiny rounded overlap and the unsupported inelastic resting-contact guard.
- **PR #33** closed as superseded after #138 merged; closing comment `8179175540`. Original history retained.

### 289.3 Current live backlog and remaining hold boundaries
- GitHub live `state=open` listing now returns **64 OPEN PRs** (all on page 1; page 2 empty) after the preceding integrations.
- **Issues #114 and #115 remain CLOSED**, with the Session 01 integrated contracts recorded in §286.1–286.2.
- Unreal technical HOLD remains unchanged. No Unreal build, Play, runtime test, source/project/config change or acceptance activity was performed.
- PR #34–#61 and #95–#113, the remaining CCD/WorldStep and match-runtime chains, and #97–#98 remain under separate scope/dependency/approval review. C++ CI does not establish Unreal build/runtime acceptance.
- UFDIS PRs #67–#93 are integrated only in their intended feature/data branch chain, not promoted to `main`; RB-01 backup/restore, RB-02 migration/rollback and RB-03 RBAC remain BLOCKED as recorded in §288.1.



## 290. SESSION 01 — ARTWORK CANDIDATE PIPELINE STACK CONSOLIDATION (2026-12-29, UTC+7)

### 290.1 Additional artwork feature-branch integrations
The following PRs were integrated in dependency order into their intended artwork feature branches, not into `main`:
- **PR #59** merged into its parent branch as `0dadcda51e26ff77c378152aa51d657f39c3358c`. The updated head included the previously integrated #62 binary-ingestion bridge and #63 batch-renderer chain. Artwork Validator on exact head `71acc4ef97f948b62e62b19d405c12c14b3c37a6` SUCCESS; preview/layout/binary-probe jobs were explicitly skipped.
- **PR #60** merged as documentation-only candidate context into the artwork library branch: `039cf7df112e5bdca97ef3ba952aa1cef8849036`. The MSN 2015 group photograph remains a candidate, not an identity/right/approval adjudication.
- **PR #58** merged into its intended parent branch as `db467765b94a33124c6059ab76f8c105e5cd0ee8`. Exact-head Artwork Validator run `52480186224` SUCCESS; other preview/layout/probe jobs were skipped.
- **PR #57** merged into its intended parent branch as `314f2fa30029f2089b82cbdbda1fa1ad63f6516b`. Exact-head Artwork Validator run `52480310764` SUCCESS; other preview/layout/probe jobs were skipped.
- These integrations consolidate candidate discovery, mask benchmark, automated candidate library, quality diagnostics, alpha-safe renditions and resumable ingestion in the artwork branch chain. They do not publish production artwork or approve source identity, rights, human matte, visual QA or final player-card content.

### 290.2 Remaining artwork parent conflict
- **PR #56** remains OPEN/DRAFT and cannot merge to `main`: after #57 was integrated into its head branch, GitHub compare reports 26 commits ahead / 37 behind and mergeability `dirty`. It contains the PR #55 discovery-quality predecessor plus DOC-107 mask benchmark and related tooling; no force update or wholesale merge was attempted.
- **PR #55** remains part of that conflicted predecessor chain. Preserve its original branch and review context until a clean current-main replacement can be scoped without overwriting the newer artwork pipeline.
- The ten-distinct-player-card user visual-review milestone remains unfulfilled; large-scale throughput optimization and production activation stay gated.

### 290.3 Current backlog snapshot
- Live GitHub `state=open` listing at this checkpoint: **60 OPEN PRs** (all on page 1).
- PR #139 merged the §289 handoff update into `main` as `9c09db8c6f76e40079b12960b455f22caba4aa6f`.
- Unreal technical HOLD and UFDIS operational blockers RB-01/02/03 remain unchanged.



## 291. SESSION 01 — CROSS-PLATFORM C++ CI RESTORED ON MAIN (2026-12-29, UTC+7)

- The reusable C++ CI matrix and native CMake ignore rules from superseded audit PR #19 were ported without importing its stale project-status/decision snapshots or duplicating its CCD fix.
- **PR #141** merged to `main` as `08f03fe5a6c01416eddc78f8c7fb380d1c963a87`.
- Exact-head commit `f87102c561b8c66aee60173af482372636cd7c89` passed all three C++ Simulation Core matrix jobs: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC (workflow run `52480808752`); PR mergeability was clean.
- The matrix validates the standalone C++ Simulation Core build/test suite only. It does not build Unreal Engine, run Play/runtime tests in Unreal, or establish game acceptance. Unreal technical HOLD remains active.
- **PR #19** closed as superseded after its rounded separating-contact correction was recreated and merged through #138 and its independently reusable CI/ignore changes were ported through #141. Its older audit snapshot and unrelated historical decision text were not merged.
- Live GitHub `state=open` listing at this checkpoint: **59 OPEN PRs** (all on page 1).



## 292. SESSION 01 — MATCH CORE / PLAYER DECISION FEATURE-CHAIN INTEGRATION (2026-12-29, UTC+7)

**Authority and scope:** Project Owner delegated backlog execution to Session 01. The following PRs were integrated only after rechecking their exact head SHA, clean GitHub mergeability, and a successful C++ Simulation Core workflow associated with that exact head. Drafts were marked ready solely to permit the authorized merges. No Unreal Engine build, Play, runtime test, Unreal source/project/config modification, or acceptance activity was performed.

### 292.1 Match lifecycle and player-action chain
- **PR #34** merged to `main` as `aebfc018af325198531367796fad00b773d9bbb2` (exact head `e58df3b13ee096c446c39e626d9fd8fadd93b88c`; C++ Simulation Core run `51278975412` SUCCESS). Scope: deterministic match lifecycle core.
- **PR #35** merged into `feature/match-core-lifecycle` as `a15b08e8e6ba75060494fdd34cc0b03a9e48d9f0` (exact head `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`; run `51280031450` SUCCESS).
- **PR #37–#51** merged sequentially into their intended player-motion, perception, decision, possession, pass, shooting, trapping and first-touch feature branches. Merge commits: #37 `2bd27aead125ec809cb49e1eb7dfa54c71166952`; #38 `22055c699220775b95c4758cbbd98be4088892e5`; #39 `6ced8c4a89f2edabc80c430ddf23151903409b97`; #40 `de1fde2a7fd680023ebec5279c4501af0753e793`; #41 `411662911c45ba7e2355b81b5d75f82855e53c0f`; #42 `41abf176c181a2e51f73f8e3c12418a36d46f0f6`; #43 `2fa619d5166a041b5bb8537a6dd007565e85ce8f`; #44 `56c4963ea7de63e16b5b19e02bdf4d2ade31b361`; #45 `9501f345ffcd8edf2347e71bef1b19e8a29b4030`; #46 `e73aa8b13a02ad0c7b33104ab61204f8b8a65eff`; #47 `c04c762e6b77182c0948b9892ffb2fea2834eb95`; #48 `12f75280274427b06a4fd8082604954560bc2d49`; #49 `3f1a92209bd003ea6381eddf0f086db29c570890`; #50 `d905619be63c39ba701d3efa305c920ccd52bb83`; #51 `e5dcc99d1fe9b5252a02efcda6489eaaa43cc3cf`.
- These are C++ Simulation Core feature-branch integrations. They do not constitute a full product/gameplay acceptance, nor authorize promotion of the entire feature chain to `main`. PR #36 comprehensive historical handoff remains OPEN and was not merged.
- The exact-head workflow runs were historical successful CI evidence; they were not rerun by Session 01 during this closeout. C++ CI is not Unreal build/runtime evidence.

### 292.2 Remaining gates and current backlog snapshot
- PRs #34, #35 and #37–#51 are now merged; #36 remains open for separate review.
- Live GitHub `state=open` listing after these integrations: **42 OPEN PRs**, all Draft; **9** target `main` and **33** target intermediate branches.
- No force-push, history rewrite, or PR retargeting was performed.
- Unreal technical HOLD, Career DEFERRED, UFDIS RB-01/02/03 BLOCKED, and all existing identity, rights, publication and owner-approval boundaries remain unchanged.


## 293. Artwork discovery V3 selective integration and numerical backlog review (2026-12-29)

### 293.1 DOC-110 artwork discovery quality V3
- Source PR #55 was not merged wholesale because it was dirty against current main and its historical document identifier DOC-106 collides with the AUD-002 cognition document already registered on main.
- A clean selective rebuild was created from current main. Artwork discovery V3 was assigned **DOC-110** to preserve unique document identity.
- **PR #144** was closed unmerged as superseded because its branch was based on an outdated main commit. No content from #144 was merged.
- **PR #145** was rebuilt from current main and merged after exact-head CI and clean mergeability. Exact head: `8f09315d56bd4d25d756a9080b610ff75a62de73`; Card Seasons Artwork Validation run **52484587704** SUCCESS; merge commit **3eb898d44596c7c08f88a3e9fe112a49b3738f34**.
- Integrated scope: query expansion, DOC-095-aware candidate ranking, hard-reject signals for explicit portraits/non-photographic/undersized results, additive artwork metadata schema fields, contact-sheet generator, tests, README and catalog registration.
- Candidate-only invariant remains: ranking/contact sheets do not establish player identity, exact moment, rights clearance, visual approval or production activation. Real-photo benchmark remains PENDING.

### 293.2 Numerical / match-clock follow-up
- PR #52 remains OPEN and DIRTY against `feature/match-simulation-tick`: its recorded base SHA is `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`, while that branch has advanced to `2bd27aead125ec809cb49e1eb7dfa54c71166952`.
- PR #52 exact head `d085e5e53040e72b45c16d3da47f8bc878618f6f` has historical C++ Simulation Core CI run **51365784553** SUCCESS, but that does not clear the merge conflict or validate the current branch combination. Selective port/rebuild is required; no merge performed.
- PR #53 numerical API audit and PR #54 exact dyadic/Binary64 foundation remain separate dependency-sensitive proposals. No broad merge or production promotion performed.
- Unreal technical HOLD remains absolute; no Unreal build, Play, runtime test, source/project/config edit or acceptance activity was performed.

### 293.3 Live backlog snapshot
- After PR #145 merge, live GitHub open-PR listing remains **42 OPEN**, all Draft; **9** target `main`, **33** target intermediate branches. Snapshot fetched 2026-12-29.
- PR #144 is closed unmerged; PR #145 is merged. No history rewrite or force-push performed.


## 294. MatchCore two-period clock overflow hardening (2026-12-29)

- PR #52 remains OPEN/DIRTY against `feature/match-simulation-tick`; its original head `d085e5e53040e72b45c16d3da47f8bc878618f6f` has historical C++ CI run **51365784553** SUCCESS. The full PR was not merged because it contains overlapping accelerated CCD, collision geometry and WorldStep changes against a branch that has since advanced.
- The independent MatchCore slice was selectively rebuilt on the current `feature/match-simulation-tick` head as **PR #147**. It adds validation that half-duration cannot overflow a two-period clock, checked cumulative clock advancement, and a maximum-safe boundary regression test.
- **PR #147** exact head `0f51e6a2209d7239c2b73cbc9437cd525c21dc76`; C++ Simulation Core run **52484898917** SUCCESS; mergeability CLEAN; merged into `feature/match-simulation-tick` as **f0363141a095186026f11c912e3e82e5d6b5ed8b**.
- This is an intermediate feature-branch integration only. It does not promote the branch to `main`, does not close PR #52, and does not validate the remaining CCD/Collision/WorldStep changes from #52.
- PR #36 remains OPEN for a separate documentation review; its exact-head workflow evidence is still absent. No merge performed.
- Unreal technical HOLD remains unchanged; no Unreal build, Play, runtime test, or Unreal source/project/config modification was performed.


## 295. CCD / World-Step validation chain and overflow hardening (2026-12-29)

### 295.1 Dependency-ordered intermediate integrations
The following PRs were merged only into their declared intermediate feature branches after checking exact head SHA, clean mergeability and a successful workflow run for that head:
- #3 DOC-094 resting-contact manifold foundation — `fd555026c2fc6805da709f74e11124406fd45c08` → `0281361686cb21236bfc652af03e74f35779fd63`; CI 51102252923 SUCCESS.
- #4 DOC-098 coupled dynamic persistent support — `89c42c173bbf25cad8b5b7522f2566792d939cc1` → `9befb2c6a161cbbf5b885affe7c035d031dbde5d`; CI 51104513099 SUCCESS.
- #5 DOC-099 accelerated CCD/shared manifold/contact transitions — `44f9857d2cd8f33fb85867abd7bb84d83759466a` → `24368dd05b477618d01c653d3a12d9f71a3db9db`; CI 51115498500 SUCCESS.
- #6 DOC-100 scenario fixture contract/independent validation — `61625b100b72c74c83cedafc772667d068d3fd8f` → `070d43e83815faeeb68fbcaad98e266892641296`; CI 51121911375 SUCCESS.
- #8 DOC-100 metamorphic fixture robustness — `360121287bbf8f80d5b2066ecd18ccd17ecc2517` → `4b533e65699204eb3f7fa449864176a773179a66`; CI 51209326516 SUCCESS.
- #10–#18 DOC-100 phases D3–D11: interval query-window partitioning, impulse invariants, multi-body manifold invariants, oblique/stress/shared-target network phases and restitution. Exact-head CI SUCCESS before each merge:
  - #10 `a05b7ef492e2992b796249c2380d43d9c57437d7` → `87d0e209cade5e91363922aab04d9c39b7db868d`; CI 51210264383.
  - #11 `f32619a4512632c8bd928be359aa8d4e44c15f9c` → `a452dc8fa41cafcb8f13d93f710322322c4ed5a0`; CI 51210986853.
  - #12 `9198324398eb4d34871fd450859c6a604d1c2412` → `99a88daa69f50aff8e231aa827ad52f28662b36a`; CI 51211319594.
  - #13 `eab191417f60264474df060b0ad88dbc3fc5e95f` → `353a9491f3fb5b61ac3ba2efdfd853508fe6e566`; CI 51211873354.
  - #14 `95f47e90b29957f64517488e93132d1b589af926` → `7487307182826ed3f786086ef8062ad153920a02`; CI 51217178603.
  - #15 `a0b23068d6ea6c0613f59451127ea90a44a12279` → `bde01c59b563c389eb35dbc7876e4b8179f7ac21`; CI 51218006622.
  - #16 `d4f90b17dac45b571902a796228358ea8a3a97c4` → `fd0e01018bf39dd4e22a8afe3b0a1c884f11042c`; CI 51218451182.
  - #17 `6916e3f9088a00c94e21da979fb9b7ffddaf54a1` → `6de09f4e2df4497815c28a7f4a4a590721f8a844`; CI 51218793725.
  - #18 `aaf93b5a5391dd939e7e96ebfb774212fe09ef60` → `809bbbe0ff49e6e68934006330a9301cadc7b573`; CI 51226198449.
- #20 fail-closed unresolved initial capsule overlap — `4d9dac797668c67f0fff272d11bc6dae4528ff20` → `707e1c9dcc00d0dea72c3f4c5f8d1fc2a16d509a`; CI 51273653876 SUCCESS.
- #149 selective current-base rebuild of PR #9, World-Step synthetic scenario execution — `2ddaaa766f81af7362b7c61127875f3ca8e64fac` → `9550440c3c9c418a8cc3c8cfae4b71bfaec3b2f5`; CI 52485675890 SUCCESS on GCC, Clang and MSVC. The earlier PR #9 remained dirty after sibling #8; #149 rebuilt the incremental Phase D2 content on the updated scenario-validation branch.
- #150 selective WorldStep translation-overflow hardening from PR #52 — `50b78bbcec4d275ab2333938e1ef2524e02c2e60` → `5fa71a73e838236735650fab9900c64f108e90c6`; CI 52485849258 SUCCESS. Adds checked displacement/translation and regression tests; does not include the wider CCD/Collision patch from #52.

### 295.2 Scope and validation limits
- These are intermediate-branch integrations. They do not promote the DOC-093/DOC-100 chain to `main` and do not establish gameplay calibration, full physics acceptance, Unreal build/runtime or product acceptance.
- Synthetic football fixtures remain synthetic and uncalibrated. World-Step scenario tests cover only the asserted cases; the documented later-reimpact gap remains open.
- PR #52 remains OPEN; its remaining AcceleratedCapsuleCCD, Collision and other WorldStep numerical changes were not merged wholesale. PR #150 only ports the independent fail-closed translation-overflow slice.
- Numerical PRs #53/#54 and the divergent main-target CCD PRs #2/#7 remain under separate review; no broad promotion.
- Unreal technical HOLD remains absolute; no Unreal build, Play, runtime test, source/project/config edit or acceptance activity was performed.


## 296. Live backlog after CCD / World-Step integration batch (2026-12-29)

- PR #9 is CLOSED unmerged as superseded by PR #149, which rebuilt the World-Step Phase D2 increment on the updated proposal branch and passed exact-head GCC/Clang/MSVC CI. No history was rewritten.
- PR #150 is merged to `feature/match-simulation-tick` as `5fa71a73e838236735650fab9900c64f108e90c6`; its checked displacement/translation change is separate from the unmerged remainder of PR #52.
- Latest GitHub open-PR snapshot: **25 OPEN**, all **25 Draft**; **8** target `main`, **17** target intermediate branches. This is a live repository count, not a claim that all open PRs are actionable.
- Main HEAD at this snapshot: `fa9953ff204d25f55a5224237d8411807b4c91fe` (contains §295 and §296 when this update merges).
- PRs #2/#7 remain divergent main-target CCD proposals; their heads now include branch-local dependent merges (#3/#20 respectively) but are still not promoted to main.
- PR #52 remains open; its remaining AcceleratedCapsuleCCD/Collision/WorldStep changes are not cleared by the isolated PR #150 port.
- PR #53/#54 numerical kernel work remains unpromoted; PR #56 artwork benchmark still contains candidate binary assets and needs selective review; PR #61 contains Unreal project/config/source paths and remains completely held under the Unreal HOLD.
- No new project policy, gameplay calibration, artwork identity/rights approval, or Unreal acceptance is inferred by this integration batch.


## 297. Binary64 representation decoder isolated and merged (2026-12-29)

- PR #153 selectively rebuilt the representation-only IEEE-754 Binary64 decoder from the older numerical audit proposals onto current `main`; exact head `150223ff6b0a91118337e125e4ba7485cb24877b`.
- The test executable was corrected to return a nonzero exit status when assertions fail. The source proposal's test executable returned zero unconditionally, which could mask assertion failures.
- Exact-head C++ Simulation Core workflow run **52487091182 SUCCESS** across GCC, Clang and MSVC; PR #153 was merged to main as `f03954f9cb8bbf8712a78fe9389285c677a0f84c`.
- This is a narrow representation/decoder integration only. It does not integrate the ExactDyadic arithmetic API, Binary64 encoder, MatchRuntime or BallPossession changes from PRs #53/#54.
- PR #53 remains open with the broader DOC-095 audit and ExactDyadic content not yet integrated; its historical exact-head CI run 51512622217 failed.
- PR #54 remains open and unpromoted; it combines ExactDyadic, encoder, MatchRuntime, BallPossession and workflow changes. No exact-head successful CI was found for its head `a278b5e55e624587629ea9a80aea3428c2e7ef36`.
- No numerical gameplay calibration, simulation acceptance or Unreal build/runtime acceptance is implied.


## 298. ExactDyadic bounded arithmetic isolated integration and CI repair (2026-12-29)

- PR #155 selectively integrated bounded ExactDyadic arithmetic and its independent tests onto current `main`, excluding the Binary64 encoder, MatchRuntime and BallPossession changes from the broader numerical proposal PR #54.
- PR #156 repaired the Windows vcpkg/Boost manifest integration, including use of the active vcpkg root, manifest baseline and explicit header propagation to the ExactDyadic test target. PR #156 merged into the PR #155 integration branch; its tested tree was retained unchanged for the final PR #155 head.
- **PR #155** final exact head: `9daba6cf3df0bf98bba356abaec28aacf860014e`. Exact-head C++ CI run **52493450345 SUCCESS**; all three check runs passed on that exact SHA: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC. GitHub reported mergeable=true and mergeable_state=clean before merge.
- **PR #155** merged to `main` as `d69baf35fa52fa43e8ea92af8fe2bdeb2e20ec2e`.
- The integrated scope consists of `ExactDyadic.h`, `ExactDyadicTests.cpp`, CMake test registration and the required C++ CI/vcpkg manifest configuration. The bounded arithmetic tests include independent integer-oracle comparisons; CI validates the standalone C++ test suite only.
- The Binary64 encoder, MatchRuntime and BallPossession remain excluded and require separate contract/code review and exact-head CI. No numerical gameplay calibration, full simulation acceptance, Unreal build/runtime acceptance or product acceptance is implied.
- Unreal technical HOLD remains absolute; no Unreal build, Play, runtime test, or Unreal source/project/config modification was performed. Career remains DEFERRED.


## 299. Binary64 integer-only encoder isolated integration (2026-12-29)

- PRs #158 and #159 were closed unmerged as superseded during CI repair. #158 had duplicate CMake registration; #159 exposed an incorrect dependency on encoder API declarations absent from the decoder-only `Binary64.h` contract on `main`. Neither PR's unmerged changes were promoted.
- PR #160 rebuilt the encoder as an isolated component. `Binary64Encoder.h` now owns its encoder-specific `RoundingMode`, `IEEEStatus`, `Binary64Encoding` and `hasStatus` declarations; the already-merged decoder contract was not expanded. The duplicate CMake registration was removed, leaving one encoder test executable and one CTest registration.
- PR #160 exact head: `8d2a3bade85303f1f5928142d9c2175e1ab39672`. Exact-head C++ Simulation Core workflow runs **52498997899** and **52499030096** both completed successfully across Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC. The latter completed after the duplicate MSVC job was also observed successful. GitHub then reported `mergeable=true` and `mergeable_state=clean` for this exact head.
- PR #160 merged to `main` by squash as `1f76df6ab006dec1d5095e16044ef145c46237c5`. The current `main` head was verified to equal that merge commit immediately after merge.
- Integrated scope is limited to the integer-only Binary64 encoder, its encoder-specific API declarations, dedicated tests and CMake registration. The test suite covers rounding modes, signed zero, subnormal/normal boundaries, overflow behavior, status flags, resource limits and deterministic finite raw-bit decode/encode round trips. This validates the standalone C++ contract only; it does not establish numerical gameplay calibration, match-simulation acceptance, Unreal build/runtime or product acceptance.
- MatchRuntime and BallPossession from PR #54 remain excluded and require separate review/integration. No changes to Unreal source/project/config, no Unreal build/Play/runtime tests and no Career work were performed. Unreal technical HOLD remains absolute; Career remains DEFERRED.


## 300. Deterministic BallPossession foundation integrated (2026-12-29)

- PR #163 added the isolated deterministic BallPossession API, implementation, dedicated tests and CTest registration. It was rebuilt on current `main`; it did not import MatchRuntime or numerical-kernel files from the broader PR #54.
- Final exact PR head: `2149bcc82279d6adf6abaaa68e339bb778a8dd23`. Exact-head C++ Simulation Core workflow run **52500907003 SUCCESS**: Ubuntu/GCC Configure, Build and Test PASS; Ubuntu/Clang Configure, Build and Test PASS; Windows/MSVC Configure, Build and Test PASS.
- PR #163 was verified open, exact-head unchanged and mergeable before squash merge. Merge commit: `d9f7e5ba2adc90696a7e79452d40b7a5671c555f`. GitHub subsequently confirmed PR #163 CLOSED/MERGED and `main` at that merge commit.
- Integrated tests cover nearest eligible player acquisition, stable-ID tie break, owner retention, release/reacquisition, relative-speed rejection, first-touch velocity behavior and invalid owner/configuration rejection.
- Acquisition/retention radii, relative-speed threshold, first-touch velocity retention and ball mass remain prototype configuration values, not approved gameplay calibration. This is not full dribbling, action selection, animation, tactical AI, full match simulation or product acceptance.
- MatchRuntime remains excluded and requires a separate selective integration and exact-head CI. PR #54 remains unmerged/unpromoted as a whole. Unreal technical HOLD remains absolute; Career remains DEFERRED.



## 301. Deterministic MatchRuntime foundation integrated (2026-12-29)

- PR #165 selectively rebuilt the MatchRuntime foundation from the broader numerical proposal onto current `main`, after the isolated BallPossession integration. It adds `MatchRuntime.h/.cpp`, dedicated tests and CMake source/test registration; it does not merge PR #54 wholesale.
- Exact PR head: `409e3a2172dd9eb978f4bb11b5cfb1e0800521cd`. Exact-head C++ Simulation Core workflow run **52501749953 SUCCESS**: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC all completed successfully on that exact SHA. GitHub reported `mergeable=true`, `mergeable_state=clean` before merge.
- PR #165 was squash-merged to `main` as **14abda74bcfe3e45447ea56d14bbb3f76a0fcc95**; GitHub verified PR CLOSED/MERGED and `main` at that merge commit.
- Integrated scope: validated 11-v-11 roster, deterministic fixed-step advancement, retained backlog when the per-call substep budget is reached, player movement commands, WorldStep ball/player/ground scheduling, possession update/events and regression tests. A numerical guard avoids deriving possession mass by reciprocating a tiny positive ball inverse mass; the explicit possession configuration mass is retained.
- Test coverage includes roster/team validation, deterministic backlog draining, player command motion, gravity/clock advancement, possession acquisition/first-touch event, subnormal positive inverse mass, invalid possession owner, duplicate/unknown player commands and invalid elapsed/input values.
- This remains a foundational runtime slice, not a complete football simulation: player-player collision, tactical AI, football rules, goals and finite pitch boundaries are explicitly outside scope. Clock/backlog extreme-boundary behavior, multi-substep event sequencing and later-reimpact/collision coverage remain candidates for further hardening. Prototype possession thresholds/mass are not approved gameplay calibration.
- Standalone C++ CI does not establish gameplay calibration, full simulation acceptance, Unreal build/runtime or product acceptance. Unreal technical HOLD remains absolute; no Unreal build, Play, runtime test, or Unreal source/project/config modification was performed. Career remains DEFERRED.


## 302. MatchRuntime resting-ball support fix integrated (2026-12-29)

- PR #167 selectively ported the resting-ground-support correction onto current `main`, without importing unrelated CCD/numerical changes from the older combined proposal.
- Exact PR head: `3a5f5ed3fe7e83a3921cf40ba5d4c1c89c7379d4`. Exact-head C++ Simulation Core workflow run **52502396930 SUCCESS**: Ubuntu/GCC Configure, Build and Test PASS; Ubuntu/Clang Configure, Build and Test PASS; Windows/MSVC Configure, Build and Test PASS.
- PR #167 was squash-merged to `main` as `58c49ebc1f6a74951c83c5f49ec8224d536c987b`; GitHub confirmed merged=true. The live `main` ref was fetched and confirmed at this merge commit.
- The implementation detects a ball at ground support with near-zero vertical velocity and suppresses inward gravity only while that support condition holds. Gravity resumes when the ball leaves support. A regression test advances consecutive fixed steps and verifies the match clock continues.
- The change does not add a persistent-contact solver; it is a narrow MatchRuntime guard for the currently supported static ground plane. Further physical-contact modeling and calibration remain separate work.
- PR #54 remains open/unmerged as a whole. Its remaining CCD/Collision/WorldStep changes must be reviewed and selectively rebuilt; no wholesale merge is authorized by this closeout.
- Unreal technical HOLD remains absolute; no Unreal build, Play, runtime test, or Unreal source/project/config modification was performed. Career remains DEFERRED.


## 302. Resting-ball ground support across fixed steps (2026-12-29)

- PR #167 selectively ported a resting-contact correction to MatchRuntime: when the ball is already supported at the configured pitch ground with near-zero vertical velocity, inward gravity is suppressed for that step; gravity resumes after the ball leaves the support condition.
- Added a regression spanning consecutive fixed steps and verifies the match clock continues while the ball remains supported. This is a narrow guard for the current MatchRuntime/WorldStep integration, not a general persistent-contact solver.
- PR #167 exact head: `3a5f5ed3fe7e83a3921cf40ba5d4c1c89c7379d4`. Exact-head C++ Simulation Core workflow run **52502396930 SUCCESS**: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC Configure, Build and Test all PASS.
- PR #167 was verified open, exact head unchanged and mergeable before squash merge to `main` as **58c49ebc1f6a74951c83c5f49ec8224d536c987b**; GitHub subsequently confirmed CLOSED/MERGED and `main` at that merge commit.
- The older proposal's inverse-mass reciprocal assignment was deliberately excluded; explicit possession mass remains in use, preserving the subnormal inverse-mass protection integrated with PR #165.
- This does not establish general CCD/resting-contact acceptance, gameplay calibration, complete match simulation, Unreal build/runtime or product acceptance. Unreal technical HOLD remains absolute; no Unreal build, Play, runtime test or Unreal source/project/config modification was performed. Career remains DEFERRED.


## 303. PR #54 residual audit after isolated numerical/runtime integrations (2026-12-29)

- Re-fetched PR #54: OPEN, DRAFT, not merged, base `main` at stale SHA `486cd653bda1b26882476c0ffcd8d3262ff071da`, head `a278b5e55e624587629ea9a80aea3428c2e7ef36`, `mergeable=false`, 18 changed files.
- Its implementation files overlap with independently rebuilt and already merged slices: Binary64 decoder (#153), ExactDyadic bounded arithmetic (#155), Binary64 encoder (#160), BallPossession (#163), MatchRuntime (#165) and resting-ball support (#167). The old PR #54 versions must not be merged over these newer isolated implementations.
- Residual PR #54 content is documentation/catalog metadata and old workflow/CMake integration: `Docs/NumericalKernel.md`, `docs/DOC-102_UNIFIED_MATCH_RUNTIME_M0.md`, `docs/DOC-103_BALL_POSSESSION_FIRST_TOUCH.md`, and a stale catalog version edit, plus branch-specific CI/CMake changes. The three documentation files are not present on current `main` at the audited paths. They require content review and current-catalog reconciliation before any selective documentation PR.
- Decision: keep PR #54 open and unmerged for now; do not merge wholesale and do not close until residual documentation is either selectively rebuilt or explicitly superseded. No code changes from PR #54 are currently needed to obtain the already-integrated numerical/runtime foundations listed above.
- This audit does not approve new API contracts, gameplay calibration, full simulation acceptance or Unreal work. Unreal HOLD remains absolute; Career remains DEFERRED.


## 303. MatchRuntime non-advancing fixed-step clock guard (2026-12-29)

- PR #170 adds a fail-closed guard: calculate the next match timestamp before committing it, and reject the step if the result is non-finite or not strictly greater than the current timestamp. This prevents a substep being counted when Binary64 precision rounds the fixed-step increment away.
- Added regression coverage using a large finite match timestamp (`1e16`) and a `1/60` fixed step.
- Exact PR head: `0321da799330f97ebc94b4bc3d9e01a29c159b2a`. Exact-head C++ Simulation Core run **52503062163 SUCCESS**; GCC, Clang and MSVC jobs all completed successfully.
- PR #170 merged by squash into `main` as **e9081873f58eca0fb02035811e24dddfbaaf277e**; GitHub confirmed merged/closed and main ref at the merge commit.
- This is numerical clock safety only; it does not establish broader MatchRuntime gameplay acceptance, event sequencing, full simulation acceptance or Unreal build/runtime. Unreal HOLD remains absolute; Career remains DEFERRED.


## 304. Collision geometry and accelerated capsule CCD hardening integrated (2026-12-29)

- PR #172 selectively rebuilt the numerical Collision and accelerated capsule CCD changes from the stale PR #52 branch on current `main`, retaining the current WorldStep test suite and adding three targeted CCD regressions.
- Scope includes scale-safe sphere/sphere and sphere/capsule contact geometry, explicit rejection of unrepresentable finite relative geometry, stable projection for very long capsule segments, improved root deduplication/refinement for very small normalized times, and regressions for tangency, endpoint roots, tiny normalized-time roots, later re-contact and representable post-contact motion.
- Exact PR head: `c4990658f19b3cbf34cdcd50dde5c0bc80b89f87`. Exact-head C++ Simulation Core workflow run **52531602691 SUCCESS**: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC jobs all completed successfully.
- PR #172 was verified open, non-draft, mergeable, with unchanged exact head and successful exact-head CI before squash merge. GitHub confirmed merged=true; merge commit: **dc298060318127376241180a459517fb6c41a395**. The live `main` ref was fetched and confirmed at this commit.
- This selective integration does not merge PR #52 wholesale and does not include unrelated MatchCore/WorldStep or other older implementations. PR #52 remains open for residual audit; its closure must wait until all remaining unique useful changes are accounted for.
- C++ CI success is not gameplay calibration, full simulation acceptance, Unreal build/runtime or product acceptance. No Unreal files, project/config, build, Play or runtime tests were touched. Unreal technical HOLD remains absolute; Career remains DEFERRED.


## 305. PR #52 superseded and closed after selective integrations (2026-12-29)

- PR #52 was re-fetched before closeout: OPEN/DRAFT, base `feature/match-simulation-tick` at stale base `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`, head `d085e5e53040e72b45c16d3da47f8bc878618f6f`, 9 changed files, 66 commits, and dirty merge state.
- All useful implementation slices in its changed files have been selectively rebuilt on current `main`: MatchCore clock overflow guard (#147); WorldStep displacement/translation overflow guard (#150); and Collision/accelerated capsule CCD plus current Collision/WorldStep regressions (#172). The remaining MatchCore/WorldStep/test versions in #52 are stale relative to current main, and its old workflow file is superseded by the current C++ CI workflow.
- PR #52 was closed **unmerged** on 2026-12-29, with the supersession rationale recorded in the PR body. No force-push or history rewrite was performed. This is a cleanup of a fully superseded integration path, not a claim that the entire original 66-commit branch was merged verbatim.
- PR #173 appended §304 to this Master Handoff and was squash-merged to `main` as **7347ac5166fc43bd105d199ca3e2c2e7bac8f4b5**; GitHub confirmed merged=true and the main ref was fetched at that commit.
- PR #54 remains open pending separate residual documentation/catalog review; it is not being closed by this #52 cleanup. Unreal HOLD remains absolute; Career remains DEFERRED.


## 306. PR #54 superseded and closed after technical documentation rebuild (2026-12-29)

- PR #54 was re-fetched before closeout: OPEN/DRAFT, stale base `486cd653bda1b26882476c0ffcd8d3262ff071da`, head `a278b5e55e624587629ea9a80aea3428c2e7ef36`, 18 changed files and 98 commits. Its original source/CMake/CI content overlaps with the already-integrated isolated numerical and runtime slices.
- Binary64 decoder, bounded ExactDyadic arithmetic, Binary64 encoder, BallPossession and MatchRuntime foundations were selectively rebuilt and merged through PRs #153, #155/#156, #160, #163 and #165. Resting-ball support and clock precision were integrated through #167 and #170.
- The remaining useful documentation was rebuilt by PR #175 under non-conflicting DOC-111 (MatchRuntime), DOC-112 (BallPossession) and DOC-113 (Exact Numerical Kernel). DOC-009 catalog was updated to v1.5.50 and the three entries were registered. The stale PR #54 DOC-102/DOC-103 names were not reused because those IDs already belong to approved artwork policy/intelligence documents on current main.
- PR #175 exact head `6544ec9ba55c89f8c9a5326dc8cec7badf643c4f` was verified mergeable/clean and squash-merged to `main` as **c62decc0c3826080a280ae3193f37c2857b316c1**.
- PR #54 was closed **unmerged** on 2026-12-29 after all useful implementation slices and documentation had been accounted for. Its original history was preserved; no force-push or history rewrite occurred.
- This closeout does not imply full numerical-kernel migration, complete match simulation, gameplay calibration, Unreal build/runtime or product acceptance. Unreal technical HOLD remains absolute; Career remains DEFERRED.


## 307. PR #53 superseded; DOC-129 compatibility audit integrated (2026-12-29)

- PR #53 was re-fetched before closeout: OPEN/DRAFT, stale base `486cd653bda1b26882476c0ffcd8d3262ff071da`, head `4a0683fa44c6c292e6c432440f9b334271536864`, 9 changed files and 16 commits.
- Its decoder and exact-arithmetic implementation/test slices were superseded by current isolated integrations #153, #155/#156 and #160. The original test harness included a failure counter that did not reliably return a failing process exit code; stale tests were not merged over corrected current tests.
- The useful API/IEEE-754 compatibility audit was selectively rebuilt as **DOC-129**, explicitly distinguishing implemented finite decode/arithmetic/encode from unimplemented full IEEE arithmetic, NaN propagation, division, host-fenv integration and broad simulation migration.
- PR #177 registered DOC-129, updated DOC-009 catalog to v1.5.51 and linked the audit from README. Exact PR head `cf2179eb666d2dcaafe730aa9261a68dba65d076` was verified clean and squash-merged to `main` as **a918a9c1997633831a87ad3ab4fa986cb19b671f**.
- PR #53 was closed **unmerged** on 2026-12-29. Its original DOC-095 identifier was not reused because DOC-095 already belongs to the artwork policy document on current main. No history rewrite was performed.
- Numerical foundation remains a limited exact representation/arithmetic/encoding subset, not full IEEE-754 certification or broad runtime adoption. Unreal HOLD remains absolute; Career remains DEFERRED.


## 308. Residual PR portfolio: approval and acceptance gates (2026-12-29)

- PR #2 (interval/CCD foundation), PR #7 (DOC-093 certified CCD implementation) and stacked descendants #99–#113 remain DRAFT/unmerged. Current main DOC-093 remains PROPOSAL — awaiting Project Owner approval; QLDA-002 contains no approved DEC-093 entry. Wording on a non-main branch claiming “approved for implementation” is not an authoritative decision. Project-control comments were added to #2 and #7 to preserve this gate. No interval-authoritative WorldStep code is promoted to main by this audit.
- PR #56 (artwork real-photo mask benchmark V4) remains DRAFT/unmerged. Its exact head has no associated PR-triggered workflow run in the current evidence. It includes candidate photo binaries and automation that can write commits back to its feature branch; identity, rights, candidate status, workflow permissions and real-photo QA must be reviewed before selective integration. Candidate assets do not become approved/production artwork by CI or merge alone.
- PR #61 and PR #95 contain Unreal project/source/config or Unreal integration files. They remain under the absolute Unreal technical HOLD. No Unreal source/project/config changes, builds, Play sessions or runtime tests are authorized.
- PR #97 (DOC-118 MyClub Offline currency) and #98 (DOC-119 Reward Framework) remain DRAFT proposals. DEC-029's approved game-mode scope does not approve economy rules, reward amounts, currencies, pacing or sinks/sources.
- PR #36 is a stale docs-only handoff stack on `feature/match-simulation-tick`, without exact-head CI. It is not merged into main; unique historical material should only be migrated if a concrete gap in the current Master Handoff is demonstrated.
- These are deliberate holds, not completed work. Re-evaluate only against the current main decision register, current branch heads, dependency graph and exact-head validation. Career remains DEFERRED; Unreal HOLD remains absolute.


## 309. PR #36 historical handoff snapshot superseded and closed (2026-12-29)

- PR #36 was a docs-only stack: 7 files, 108 commits, based on the old `feature/match-simulation-tick` branch at `a7cc29c9c31b8f6480c9bdaa3272a116906f8e1f`; head `4d61857890f002e901caa001462e4a73ee17a6b5`. It had no exact-head PR workflow run.
- The PR contains dated 2026-12-23 addenda and a large project handoff snapshot. Its historic PR #34/#35/#37–#51 status statements are stale and must not be used as current GitHub state.
- Current GitHub re-fetch confirms PR #34 merged to main; PR #35 and PR #37–#51 are merged into their declared feature branches, not thereby proven to be fully integrated into current main. PR #50 and #51 are closed/merged on their feature stack; the branch-specific feature chain remains distinct from the current-main MatchRuntime foundation.
- The canonical active project-control record remains this Master Handoff on `main`. PR #36 was closed unmerged on 2026-12-29 to prevent a stale snapshot from being merged into the old feature branch. The historical branch/commit/PR record is preserved; no source implementation was discarded and no history rewrite occurred.
- The separate PR #61 attempt to restore the broader runtime on current main remains under Unreal HOLD; this closeout does not authorize any Unreal source/project/config or runtime work.


## 310. AUD-002 V2.2 uploaded workbook integrity check (2026-12-29)

- Reviewed the user-supplied attachment `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`: 200,216 bytes; SHA-256 **1019c106911a4da24a16c8d3c5c2b6855e6d99d40995168d198d1d278e88b224**; 39 worksheets.
- Structural checks confirmed 88 unique attribute IDs in each of sheets 04 (dictionary), 27 (measurement), 36 (logical mapping) and 37 (subsystem traceability), with identical ID sets and no missing/extra IDs. ATTR_PHY_02 and ATTR_ATTACK_04 each occur exactly once in the measurement matrix. Sheet 33 contains 28 schema constraint rows; sheet 34 contains 22 reference test-case rows.
- The two corrected measurement entries align with DOC-055/DOC-056: PHY_02 uses peak running velocity as the primary measure and keeps 0–10 m acceleration separate; ATTACK_04 uses run-initiation timing relative to a valid opportunity window and distinguishes early/offside, late, blocked/unavailable and delivery-error cases.
- PR #181 added DOC-130, registered it in DOC-009 v1.5.52 and linked it from README. Exact PR head `8769d85f5df57fba876ab18c34eee8f87300ca98` was verified clean and squash-merged to `main` as **d18bf277d5f3fe60db5f210c74dfd58ff12edd67**.
- Important boundary: the workbook binary remains a conversation attachment and is not present in the GitHub main tree. DOC-130 records the attachment checksum and structural review only. The recorded 22/22 reference-check result was read from the workbook; this review did not rerun the original validator. No empirical validation, cohort calibration, DB integration, OVR/G10 approval or runtime binding is claimed.


## 311. MatchRuntime hot-path allocation reduction and shared ball-surface config (2026-12-29)

- PR #183 reduced repeated MatchRuntime command-lookup and scratch-vector churn: sorted command lookup with binary search and reusable `proposedMotion`, `worldPlayers` and `controlPlayers` buffers across fixed substeps. It does not claim zero allocations. Exact head `4158d671c96fc24fa416813d23eb620e3a4d3eed`; exact-head CI run **52535401668 SUCCESS** (GCC/Clang/MSVC); merge commit **ded94a89c3198c5dd756311296276cca046e9fe8**.
- PR #184 added opt-in heading-relative player acceleration and passive deceleration, preserving prior defaults (`accelerationUsesHeading=false`, `naturalDeceleration=0`). Exact head `a9bfd1134857c3034cf2cc08808d24e2ced98c03`; exact-head CI **52536590788 SUCCESS**; merge commit **8ba967f42a30308775f46e3d96489ffd17f7f013**.
- PR #185 added opt-in possession reacquisition cooldown with explicit release metadata and monotonic simulation-time validation; default cooldown remains zero. Exact head `1d6aed35a258dfdb5b340d38e7ca1e06477ce5ed`; exact-head CI **52537194379 SUCCESS**; merge commit **2c70f4d0815ad5efae70ca277e5ec6d2669252c5**.
- PR #187 integrated Kick/Pass/Trap command consumption into MatchRuntime. Each action is consumed once per advance; Kick/Pass release possession only after successful foot-ball contact, and a missed Pass retains possession. Exact head `60c8b853285977a1d33fcf6eeac8ea07d0d7454a`; exact-head CI PASS; merge commit **c871741e9f452b055e95a34b98a1c22226c81199**.
- PR #188 enabled execution of the diagnostic MatchRuntime benchmark on GCC CI. Baseline recorded for 22 players, 60 Hz, 120 substeps/advance and 30 measured advances: **60,580 scalar/array allocations per advance**, **23,793.1 ns/substep**. Aligned allocations are excluded; this is diagnostic, not an acceptance gate.
- PR #189 introduced a shared `BallSurfaceConfig` and adapters for legacy `BallMotionConfig` and `WorldStepInput`, preserving aggregate layout and behavior without adding physical defaults or calibration. Exact head `9c3f6d23f50a9da57947d775491f4397a5884ee9`; exact-head CI **52541038299 SUCCESS**; merge commit **ab7f6ca8117ba5db8dd45a5217e5a0378905e59e**.
- PR #190 replaced small-roster `std::set` duplicate-ID validation with bounded pairwise checks in MatchRuntime, BallPossession and WorldStep; the rare CCD recovery ignore set remains a `std::set`. Exact head `a7c8c48ecaa3f85ad2e4dd509ba3b80fe7e386b8`; exact-head CI **52542590760 SUCCESS** across GCC/Clang/MSVC; squash merge **f588d380aa6f76034acc7ca0cef824406a8c84a0**; live `main` fetched at that commit.
- The #190 GCC diagnostic run reported **55,278 allocations/advance** and **33,386.5 ns/substep** under the same nominal benchmark configuration. This is about 8.75% fewer counted allocations than the #188 baseline, but slower measured time in this single runner sample. Runner noise, workload variance and excluded aligned allocations prevent a performance conclusion; repeat controlled measurements before further optimization or acceptance.
- The recent implementation slices do not establish full gameplay calibration, complete football simulation, allocation-free runtime, performance acceptance, Unreal build/runtime or product acceptance. No Unreal source/project/config, build, Play or runtime test was touched. Unreal technical HOLD remains absolute; Career remains DEFERRED.



## 312. WorldStep reusable player/event buffers integrated (2026-12-29)

- PR #192 added an output-parameter overload `stepWorld(const WorldStepInput&, WorldStepResult&)`, retaining the existing value-returning API as a compatibility wrapper. The output overload resets scalar result state, clears events and reuses caller-owned player/event vector capacity where possible.
- MatchRuntime now constructs reusable WorldStep input/output buffers outside the fixed-substep loop, reserves player capacity and reuses them across substeps. Regression coverage checks event clearing between steps, capacity retention and parity with the legacy value-returning API.
- The first exact-head CI attempt exposed two `return result;` statements left in early `UncertainCCD` branches after conversion to `void`. Both were corrected on the same PR branch. Final PR head **f38baac9c59cd0eb204c9635fb7068a762f97433** passed GCC, Clang and MSVC; PR #192 was squash-merged to `main` as **2be2f5a9dd7072a32d8ff4323c8d4e4cef9b2122**.
- Post-merge workflow **52545696654**, running against the merge commit, completed successfully on GCC, Clang and MSVC. The GCC diagnostic benchmark used the same nominal setup as §311: 22 players, 60 Hz, 120 substeps/advance and 30 measured advances. It reported **55,040 scalar/array allocations per advance** and **25,755.8 ns/substep**; aligned allocations are excluded.
- Compared with the immediately prior #190 sample (55,278 allocations/advance; 33,386.5 ns/substep), this single runner sample is 238 fewer counted allocations per advance (about 0.43%) and 7,630.7 ns lower per substep (about 22.9%). These are diagnostic observations only, not a performance gate or acceptance result; runner noise and workload variance require controlled repeated measurements before drawing a performance conclusion.
- The implementation reduces avoidable WorldStep buffer reconstruction/copy churn but does not claim allocation-free execution. No Unreal source/project/config, build, Play session or runtime test was touched. Unreal technical HOLD remains absolute; Career remains DEFERRED.


## 313. Accelerated capsule CCD root-solver workspace reuse (2026-12-29)

- PR #195 replaced per-recursion local root-result and partition vectors in `AcceleratedCapsuleCCD.cpp` with depth-isolated reusable buffers in `RootSolverWorkspace`. Recursive derivative levels own separate storage, preventing deeper calls from invalidating parent references. Top-level projection, endpoint-boundary and distance-polynomial solves reuse the same workspace.
- The derivative recursion, root sorting, bisection, comparison tolerances and collision equations were not changed. No gameplay calibration, physics thresholds or Unreal files were changed.
- Existing CCD regression coverage includes accelerated capsule cylinder impact, quartic tangency, endpoint-cap impact, linear parity, translating capsule, degenerate segment, initial-touch/later-recontact, tiny acceleration, long-segment projection and invalid/overflow inputs. PR #195 exact head `ed9f98869403eec5fb51a884b361f9c14522a67f` passed exact-head CI run **52550704797** on GCC, Clang and MSVC and was squash-merged as **7bec48645e0cd3c385389fdcdcd59be338e1206f**.
- CI success establishes compile/test compatibility on the three configured toolchains. The MatchRuntime diagnostic benchmark is not an isolated CCD benchmark, so no CCD-specific allocation or throughput improvement is claimed. A dedicated CCD benchmark remains optional evidence if this path is revisited.
- This is a bounded numerical-kernel optimization, not proof of complete collision/gameplay acceptance. Keep the specialist recommendation to stop expanding micro-optimizations without measured value and prioritize a headless playable vertical slice. Unreal technical HOLD remains absolute; Career remains DEFERRED.


## 314. Explicit whole-ball goal-mouth crossing query (2026-12-29)

- PR #197 adds a standalone `GoalDefinition` and `detectGoalCrossing` geometry query. Both pitch ends are supported through an explicit outward direction and caller-supplied plane position, goal width, ground height and crossbar height; no pitch dimensions or gameplay defaults are introduced.
- A crossing is reported only for an inside-to-outside plane crossing where the entire ball sphere fits between the posts and between the ground and crossbar at the interpolated crossing point. Reverse movement, a ball already outside, remaining inside, and post/crossbar overlap do not score.
- Regression tests cover positive-X and negative-X goals, crossing interpolation, post/crossbar overlap, tangent inner-mouth boundary, directionality and invalid geometry. This is a geometry primitive only: it is not yet connected to MatchRuntime, match score, referee decisions, restart logic or persistence. A straight segment between step endpoints also does not represent a curved or collision-resolved trajectory; integration must use authoritative trajectory/contact segments rather than assume this endpoint chord is sufficient.
- No physical calibration, match rules, team attribution policy beyond the configured defending team, Unreal source/project/config or Career behavior is changed. Unreal HOLD remains absolute; Career remains DEFERRED.

## 315. Authoritative ball trajectory and MatchRuntime goal-crossing integration (2026-12-30)

- WorldStep now records one BallTrajectorySegment for each uninterrupted constant-acceleration free-flight interval. A collision response splits the trajectory: the pre-impact segment ends at the exact CCD time-of-impact state, and the next segment begins at the post-impact state. Zero-duration impulses do not fabricate a movement segment. Reusable WorldStep results clear prior trajectory entries while retaining vector capacity.
- MatchRuntime collects these segments across fixed substeps and converts their start times to match-relative time. MatchRuntimeConfig::goals accepts optional caller-supplied GoalDefinition values; the default empty list preserves existing behavior. MatchAdvanceResult::goalCrossings reports geometry-only crossings with absolute match time, goal ID and defending-team ID.
- The trajectory overload of detectGoalCrossing solves the constant-acceleration full-clearance plane equation and evaluates the full ball sphere at the exact outward root. It can detect a curved path that crosses the plane and returns before the segment endpoint; it does not substitute the endpoint chord. Boundary duplicates are suppressed and returned crossings are ordered by match time, then goal ID.
- Regression coverage checks trajectory splitting at collision, shared impact positions, buffer reuse/clearing, curved-path outward-root selection, exact accelerated mouth height and MatchRuntime reporting with caller-defined goal geometry.
- This integration reports geometric goal-mouth crossings only. It does not update score, adjudicate disputed/obstructed goals, emit a finalized MatchDomainEvent, stop the match, or apply restart rules. Goal geometry and team attribution remain caller-supplied; no pitch dimensions or rule defaults were invented.
- No Unreal source/project/config, build, Play or runtime test was touched. Unreal technical HOLD remains absolute; Career remains DEFERRED.

## 316. Runtime allocation follow-up, shared ball surface integration and benchmark reliability (2026-12-30)

- PR #199 added a non-owning `updateBallPossession` overload so MatchRuntime passes its reusable control-player vector directly rather than copying the 22 entries into a temporary `BallPossessionInput` each fixed substep. The original input-struct API remains as a compatibility wrapper. Exact-head CI passed GCC, Clang and MSVC; squash merge **6023180d5c638b8c5172cc98b885a1fdae36eb7d**. Post-merge workflow **52663119792** passed all three compilers. The regression test compares transition type, selected owner and first-touch velocity between both APIs.
- PR #200 added optional caller-supplied `BallSurfaceConfig` to `MatchRuntimeConfig`. When present, restitution and dynamic-friction coefficient feed authoritative WorldStep; otherwise legacy fields remain the fallback. Shared tangential impact retention and rolling deceleration remain BallMotion-specific. No physical defaults or calibration values changed. Exact-head CI passed GCC, Clang and MSVC; squash merge **2b9f3a7788aa3e2f8a5deaaaa499132f79df7a02**. Post-merge workflow **52663754617** passed all three compilers.
- PR #201 reuses the 22 roster players' validated `PlayerMotionSimulator` objects across fixed substeps using fixed-size storage, avoiding repeated per-substep construction/config validation without adding a heap allocation. Goal crossing output uses in-place `std::sort` under the existing (match time, goal ID) ordering; duplicate (goal ID, time) events are already suppressed. Regression coverage checks equal-time goal ordering. Exact-head CI passed GCC, Clang and MSVC; squash merge **9c7ac07df3ac4b7e89acc828b4c5a84eae9324e5**. Benchmark samples remain diagnostic and noisy; no throughput improvement is claimed from the single-run timing.
- PR #202 added direct tests for `makeBallMotionConfig` and `applyBallSurfaceConfig`, verifying restitution mapping, separation of tangential retention/rolling deceleration from WorldStep dynamic friction, and preservation of unrelated WorldStep input. Exact-head CI and post-merge workflow **52669578793** passed GCC, Clang and MSVC; squash merge **20085da7d8414428460a2fa12dcd4800b0d9ea7a**.
- Benchmark inspection showed that one-shot CI timing samples varied substantially (roughly 20.4–29.7 microseconds/substep across recent single-run samples), while allocation counts were stable around 24,899 per advance after #199/#200. These samples are not directly comparable enough to establish a speedup. PR #203 therefore changes the diagnostic benchmark to five measured batches of 30 advances and reports median allocations/bytes/time plus min/max timing. It also adds `Benchmarks/FootballSimCore/**` to pull-request path filters, so benchmark-only changes actually run C++ CI. Exact-head validation is pending.
- No Unreal source/project/config, build, Play or runtime test was touched. Unreal technical HOLD remains absolute; Career remains DEFERRED. This work does not establish allocation-free runtime, performance acceptance, full gameplay calibration or product acceptance.

## 317. AI perception memory steady-state reuse and parallel character production (2026-12-30)

- PR #211 adds persistent scratch storage to `PerceptionMemory`: one reusable ordered-observation vector and one reusable next-belief vector. It preserves the existing validation-before-publication behavior, deterministic entity-ID ordering, bounded constant-velocity prediction, confidence decay and expiry semantics. First use and capacity growth can still allocate; no claim of allocation-free behavior is made.
- The first exact-head CI attempt exposed a const-iterator mistake in the new scratch reference (GCC and Clang compile failures). The implementation was corrected to sort the mutable owned scratch vector. A new exact-head workflow is required for the corrected head; do not merge on the failed attempt. PR #211 remains open pending GCC, Clang and MSVC PASS.
- PR #208 Geometric Perception Sensor is merged at `57dbd845f93bf66836628f6c01d8648a57c5224c`. Post-merge workflow `52680110297` passed GCC, Clang and MSVC. Together with merged PR #207, this establishes bounded observation memory plus explicit range/FOV/occlusion geometry, not complete football intelligence.
- PR #206 DOC-013 remains open with no specialist review submissions recorded at this check. Eight difficulty levels remain the approved working framework; runtime contracts, numeric tuning, default level and in-match DDA remain unapproved.
- PR #209 records the approved Hybrid Character Visual Direction; PR #210 provides Character Visual Bible v0.1; PR #212 adds a scan-independent face production pipeline specification using artist-authored base sculpts, correlated procedural parameters, compact morph sets, diversity QA and provenance. These are design/production specifications, not approved production assets. PRs #209, #210 and #212 remain open; documentation-only changes are not merged without the required exact-head CI/merge conditions.
- PR #211 and PR #212 do not change gameplay defaults, Player DNA, simulation authority or Unreal files. Unreal technical HOLD remains absolute; no Unreal source/project/config, build, Play or runtime test is permitted. Career remains DEFERRED.
- The next AI implementation gates are scan scheduling/orientation and richer prediction, followed by situation assessment and action/coordination; they must preserve the legal observation boundary and be scenario-tested. Difficulty profiles must wait for Session 02/03 contract review. Character production may continue independently outside Unreal.


## 318. Five-workstream quality gate and verified state reconciliation (2026-12-30)

The Project Owner explicitly directed that all five workstreams continue in parallel, but none may be developed superficially merely to show activity across all five. Workstream count is not a progress metric. Each stream must produce substantive domain work, evidence, validation and a GitHub record before it is reported complete. Parallelism is a coordination method, not a reason to lower the depth or acceptance bar.

### Five active workstreams and quality expectations

1. **Football AI & Difficulty** — continue from bounded perception memory (#207) and geometric range/FOV/occlusion sensor (#208), with scratch reuse (#211). These are foundations, not football intelligence. Next work must specify legal scan scheduling/orientation, prediction beyond constant velocity, situation assessment, decision/action selection, team coordination and teammate behavior when the user controls one player. Scenario evidence must separately measure individual decision quality (support options, shape error, press/cover timing, passing opportunity quality, reaction latency and rule compliance) rather than relying on match win rate. Shared intelligence pipeline and fairness constraints remain mandatory. Eight difficulty levels remain a working framework only; no final labels, numeric tuning, default, runtime profile contract, persistence or in-match DDA is approved.
2. **Simulation Core & Performance** — preserve simulation authority and deterministic behavior. Do not make another optimization based only on code inspection or noisy wall-clock timings. Profile allocations and CPU cost by subsystem/call stack under repeatable representative scenarios, including collision/CCD branches, possession, player motion and full MatchRuntime. Report warm-up, sample count, median and spread, compiler/build configuration, scenario definition and correctness equivalence. Optimize only a measured bottleneck and retain before/after evidence.
3. **Character Visual Production** — continue the approved Hybrid direction: realistic anatomy, artist-authored faces without facial-scan dependency, bounded procedural diversity/morph targets and optimized materials/LODs. Work should deepen anatomy/proportion specifications, face parameter correlation, modular asset boundaries, topology/UV/texture/LOD budgets and rigging readiness. Every asset needs provenance and approval; no production model or real-player likeness is approved by the direction alone. Unreal HOLD prohibits engine integration/build/runtime testing.
4. **Season Card Design** — preserve mandatory non-rectangular visible contours and two-axis differentiation: card-family identity plus unique annual identity inside every family. Annual differentiation cannot be label-only or color-only. Continue vector silhouette/mask tests, same-family year-over-year comparisons, portrait/content safe-area measurements, thumbnail legibility, grid alignment, localization and missing-data fallbacks. Season catalogue approval is product scope only; individual data/assets/rights/artwork still require gates.
5. **Project Integration** — maintain this Master Handoff as cross-session source of truth; reconcile PR base/head/CI/review state against exact SHAs; keep workbook AUD-002 decisions and unresolved gates explicit; integrate material work through controlled PRs and fetch-back verification. Do not treat docs-only PR mergeability as CI acceptance or merge without required exact-head checks.

### Verified GitHub state at this update

- PR #211 is **merged** at 1839362c5c2c9bd68f8fbd143ba8b36affe0d0ce; post-merge workflow 52681958985 completed successfully. This corrects the stale statement in §317 that #211 was still open/pending.
- PR #206 remains open. The requested Session 02/03/05 review submissions are still absent in the retrieved discussion/review state. Its current head is b70e266b3d6de58b024fafa36ff6dcb597c13064; base SHA is stale (580acc6a83b320df50c2c2f1cb4e396940d719a7). Do not merge or implement DifficultyProfile runtime until base reconciliation and required domain review/contract gates are satisfied.
- PR #209, #210 and #212 remain open and currently report mergeable=false against old base SHAs. They need careful base reconciliation and exact-head validation; do not force-push, bulk-close or merge on stale status.
- PR #213 remains open and currently reports mergeable=true at head a16c2751f06b73bd9c7225765c6ac3783e19c4d9. No pull_request workflow run was returned for that exact head at this check; therefore it is not CI-accepted and must not be merged under the current gate.
- The latest verified main SHA at the time this section was prepared is the base from which this section is being committed; re-fetch main after merge before treating this record as canonical.

### Non-negotiable constraints

- Unreal Engine technical HOLD remains absolute. Do not pull/build/run Unreal, inspect runtime crashes, modify Unreal source/project/config, or perform engine integration/tests until the Project Owner explicitly resumes it.
- Career remains DEFERRED.
- C++ CI does not establish Unreal build/runtime, gameplay calibration, visual production readiness or product acceptance.
- No gameplay defaults, Player DNA values, season production data, rights/identity claims or difficulty tuning may be changed without their respective evidence and approval.

### Reporting standard

For every workstream update, report: (a) concrete artifact/code changed, (b) exact branch/commit/PR, (c) tests and exact-head CI evidence, (d) what the evidence does not prove, (e) remaining dependencies/decisions. If a stream has no safe, evidence-backed implementation to make, deepen its test plan or contract and explicitly report the blocker rather than manufacturing superficial code or documentation.


## 319. Five-stream deep-work increment and evidence boundaries (2026-12-30)

This section records the next substantive increment after §318. The Project Owner's depth requirement is binding: do not manufacture one shallow commit per stream. Work is accepted only at the evidence level appropriate to that stream.

### 1. Football AI & Difficulty — scenario gate refined

- Added a detailed review comment to PR #206 (comment 8210548514) defining eight minimum scenario families across both AI-vs-AI and user-controls-one-player modes: support angle under pressure; timed off-ball run; defensive-line recovery/compactness; pressing trigger with cover-shadow; press/cover/mark handover; teammate support for a user-controlled carrier; teammate reaction to user loss of possession; and occlusion test proving unseen runners cannot influence decisions.
- Required per-scenario logs include seed, legal observations, belief age/confidence, candidate options, selected intent/action, execution result, rule violations, reaction latency, shape/support error and missed viable-option count. Paired difficulty comparisons must hold player attributes, tactical instructions, seed and physics constant.
- This is a test/review gate, not implemented AI behavior or a numeric difficulty calibration. Session 02/03/05 reviews remain outstanding; no DifficultyProfile runtime work is authorized by this increment.

### 2. Simulation Core & Performance — optimization deliberately held

- Inspected the current layered benchmark implementation. It measures warmed WorldStep free-flight against 22 translating capsules and BallPossession with 22 control players, with five samples and global allocation/byte counters.
- The benchmark does not yet attribute allocations or CPU cost to call stacks/subsystems, and the WorldStep scenario explicitly excludes contacts in its stated baseline. It therefore cannot identify the next safe allocation optimization or establish behavior under collision/CCD-heavy paths.
- Decision: do not make another speculative micro-optimization. The next valid performance increment must add or use subsystem/call-stack profiling and representative collision/CCD, possession-transition and full MatchRuntime scenarios, then compare correctness and distributional measurements before changing code. No performance gain is claimed in this section.

### 3. Character Visual Production — face pipeline deepened

- Updated PR #212 file docs/CHARACTER_FACE_PRODUCTION_PIPELINE_V0_1_2026-12-30.md on branch docs/character-face-production-pipeline-20261230; commit a40e9e9c569281dd5f882b0d051cb4da2ccf4ee6.
- Added a dependency-ordered correlated generation model; compatibility checks across cranial/orbit, forehead/brow, nose/midface, cheek/orbit, jaw/chin, mouth/lips, eyelid/gaze and asymmetry; reproducibility and invalid-boundary rejection; pairwise/multi-morph stress tests; view, lighting and LOD coverage; and required batch evidence records.
- No numeric thresholds, archetype count, production face, real-player likeness, rig, shader or engine implementation is approved. PR #212 currently reports mergeable=true but is still based on old SHA 57dbd845f93bf66836628f6c01d8648a57c5224c; exact-head CI and base reconciliation remain required.

### 4. Season Card Design — annual differentiation made testable

- PR #213 now includes §4E's two-axis system: family identity plus an independently recognizable annual edition identity inside each family. Annual identity cannot be label-only or color-only; it must preserve family invariants and change at least one structural/graphic motif.
- Added a same-family year-over-year comparison gate, edition signature fields, thumbnail/monochrome checks and example annual motif directions. A concept exploration board compares Season Core and TOTS across SS 26/27, SS 27/28 and SS 28/29 using one fictional sample player. It is not canonical artwork and has not been committed as a production asset.
- PR #213 head remains a16c2751f06b73bd9c7225765c6ac3783e19c4d9 and reports mergeable=true, but no exact-head pull_request CI run was returned at the last check. No merge or production-art approval is implied.

### 5. Project Integration — verified synchronization

- Updated this Master Handoff with §318 and §319. The update is committed directly to main; re-fetch after commit is required to verify canonical contents.
- PR #211 is merged at 1839362c5c2c9bd68f8fbd143ba8b36affe0d0ce and its post-merge workflow 52681958985 completed successfully.
- PR #206 remains open with requested Session 02/03/05 review submissions absent; stale base reconciliation remains a gate.
- PR #209 and #210 remain open and report mergeable=false; do not force-push or merge. PR #212 and #213 report mergeable=true but have stale base SHA and no verified exact-head CI in this check. All remain unmerged.

### Explicit no-claims

- No new AI behavior, difficulty tuning or runtime profile is implemented by the scenario-gate comment.
- No new Simulation Core optimization or performance improvement is claimed; profiling evidence is the blocker.
- Character work is a production specification only; no model/face asset has passed production acceptance.
- Season card visuals are exploratory; no final silhouette/year edition artwork is approved.
- Unreal HOLD and Career DEFERRED remain unchanged.


## 320. Post-sync PR status refresh (2026-12-30)

After §319 was committed to main at f4d0cd425ed9335fdc3af7157819402b12b8bbfa and fetched back successfully (canonical file blob 96186989c343f276a2b83e5ed5dd40aec6fcc933; §§318–320 present), GitHub PR metadata was refreshed. PR #206, #212 and #213 now report mergeable=false against their older base SHAs. This supersedes the earlier mergeable=true snapshots recorded in §319 for #212/#213. No pull_request workflow runs were returned for the exact #212 or #213 heads, and no push workflow run was returned for the Master Handoff commit. Treat all three PRs as requiring base reconciliation and fresh exact-head CI; do not merge. PR #209/#210 also remain mergeable=false. This refresh is status reconciliation only, not a change to the approved scope or technical gates.

## 321. DifficultyProfile runtime foundation merged and CI reconciliation (2026-12-30)

- Project Owner reiterated that Session 01 must self-perform architecture, simulation/AI and Player Data review responsibilities previously assigned to Sessions 02/03/05; work must not pause waiting for those role-based sessions. This instruction supersedes any earlier statement that specialist-session review is a prerequisite to starting the DifficultyProfile runtime contract.
- PR #214 (feat(ai): add immutable difficulty profile and scan scheduler) was merged to main. Exact PR head: 97f645cf5f8480174b39ec1c4e1699314b814542. Merge commit: 63a7aee53daa4d23e997c94aa283bbe955a8b464. PR metadata confirms state=closed, merged=true; main fetch confirms Source/FootballSimCore/include/FootballSimCore/DifficultyProfile.h is present.
- Exact-head pull_request workflow 52684915070 completed successfully. GCC, Clang and MSVC build/test jobs all report success. The corrected overflow test was part of head 97f645c; the earlier failed test run is superseded and must not be reported as current status.
- Post-merge push workflow 52689150678 was queued when checked. It is not yet a passing post-merge result; refresh its status/jobs before claiming post-merge CI success.
- Runtime scope: immutable/versioned DifficultyProfile with eight normalized policy dimensions and explicit budgets, plus deterministic PerceptionScanScheduler consuming scan cadence. The scheduler controls when a perception scan may be requested; the existing sensor remains responsible for range, FOV and occlusion legality.
- No eight-level numeric presets or default difficulty were introduced because calibration evidence and owner approval are not available. No Player DNA/stat boosts, stamina/physics/rules changes, omniscient perception, rubber-banding or Unreal integration were added. MatchRuntime remains authoritative and consumes MatchPlayerCommand; tactical AI remains upstream.
- Prediction, decision, tactical, coordination and adaptation dimensions are presently validated configuration fields, not fully integrated football behavior. The next AI increments must consume legal EntityBelief data to implement bounded prediction, candidate generation (support/run/pass/press/cover), decision/action selection and team coordination. Test both AI-vs-AI and user-controls-one-player modes with deterministic scenario logs; do not claim complete intelligence from the profile/scheduler foundation.
- Unreal technical HOLD remains absolute; Career remains DEFERRED. Merge does not establish Unreal integration, gameplay calibration, full AI quality or product acceptance.


## 322. Five-workstream execution update — bounded prediction, benchmark coverage and design gates (2026-12-30)

### 322.1 Football AI & Difficulty — bounded prediction implemented on PR #215

- PR #214 is merged; its post-merge push workflow 52689150678 subsequently completed successfully on all three jobs: Windows/MSVC, Ubuntu/Clang and Ubuntu/GCC.
- Created PR #215, `feat(ai): add profile-bounded entity prediction`, branch `feat/difficulty-bounded-prediction-20261230`, exact head `8e9fdf768d0f9b2c220a21846d37935afcb6a0d6`.
- Added `EntityPredictor` consuming only `EntityBelief`; it clamps caller-requested horizon to the immutable DifficultyProfile budget, supports zero-horizon disablement, preserves entity/team identity, source confidence and current-observation status, and rejects invalid/non-finite inputs and numeric overflow.
- Added dedicated tests and CMake target. Tests cover horizon capping, shorter/zero horizons, confidence/identity preservation, invalid values and overflow. The overflow test was strengthened to make the position-plus-velocity sum genuinely exceed finite double range.
- Exact-head PR workflow 52689627592 was still in progress at this update. PR #215 was mergeable at metadata check; no merge until exact-head GCC/Clang/MSVC all pass.
- Limitation: deterministic constant-velocity extrapolation only. It does not infer acceleration, intent, tactical options or commands; it does not query hidden world/referee truth. AI behavior is not yet complete.

### 322.2 Simulation Core & Performance — perception workload added to diagnostic benchmark

- Created PR #216, `perf: benchmark perception memory refresh workload`, branch `perf/perception-memory-benchmark-20261230`, exact head `d3c731f0746a1340c037b0d96a1ea1f2ea6eb16a`.
- Extended `Benchmarks/FootballSimCore/LayeredSimulationBenchmark.cpp` with a warmed 22-observation PerceptionMemory refresh scenario. It reports median allocations/call, bytes/call and nanoseconds/call using the existing five-sample diagnostic harness.
- Exact-head workflow 52689844582 was still in progress at this update. No benchmark result or performance improvement is claimed until it runs and is inspected.
- Coverage remains incomplete: WorldStep is still free-flight/no-contact, global new counters exclude aligned allocations and there is no call-stack attribution. Collision/CCD-heavy and full MatchRuntime profiling remain follow-up work; no speculative optimization was made.

### 322.3 Character Visual Production — face batch review protocol

- Updated PR #212 branch `docs/character-face-production-pipeline-20261230`, commit `cccf198ae4c7d1f011153836eca81bda64027a5b`.
- Added a canonical capture protocol (four views, neutral/expression states, controlled lighting and modular hair review), a failure taxonomy, explicit candidate dispositions (`ACCEPT_FOR_NEXT_REVIEW`, `REVISE`, `REJECT`, `HOLD_FOR_EVIDENCE`) and a provenance-linked review record.
- This strengthens review execution but remains a production specification. No face model, real-player likeness, archetype library or production asset is approved. No numeric thresholds are invented. Unreal HOLD remains absolute.

### 322.4 Season Card Design — paired annual edition design register

- Updated PR #213 branch `docs/season-card-design-workstream-20261230`, commit `dc4129727c171e6649428923a87dffdb9a715f6d`.
- Added §4F paired SS 26/27 and SS 27/28 design signatures for Season Core, TOTS/Performance, POTM, Continental Cup, Heritage/Icon, Event/Special, National Team, Manager Season and Manager Event.
- Each pair changes geometry and motif while preserving a named family invariant; a monochrome, same-scale, data-safe-area, thumbnail and cross-family comparison sheet is required.
- These are design briefs for exploration, not approved final artwork, palette locks, competition assignments or licensed marks. No production artwork is accepted.

### 322.5 Project Integration — live CI and branch governance

- PR #215 and #216 each have a live exact-head pull_request workflow; both were in progress at the time of this section.
- PR #206/#209/#210/#212/#213 remain separate open documentation/decision branches. Metadata mergeability alone does not prove the branches are up to date or CI-compliant. Refresh base SHAs and exact-head CI before any merge.
- This Master Handoff update must be fetched back from main after commit; the commit and resulting file blob are recorded in the next reconciliation section.
- No force push, history rewrite, bulk close or merge without the required gates.

### Explicit boundaries

- DifficultyProfile and EntityPredictor do not equal a complete football AI. Candidate generation, decision/action selection, coordination and scenario evaluation remain to be implemented.
- Benchmark extension adds measurement coverage only; it does not prove faster simulation or contact-path performance.
- Character and card increments are stronger production/design gates, not production-approved assets.
- Unreal technical HOLD and Career DEFERRED remain unchanged.


## 323. PR #215 merge and exact-head validation (2026-12-30)

- PR #215 was merged by squash after refreshing PR metadata to mergeable=true and verifying exact-head workflow 52689627592. All three required jobs passed: Windows/MSVC, Ubuntu/Clang and Ubuntu/GCC.
- Merge commit on main: `603dfaf8b4617f98c5e45d3a4b7af99174cd8852`.
- This supersedes §322.1's statement that #215 was awaiting CI/merge. The implementation remains deliberately narrow: deterministic constant-velocity extrapolation from EntityBelief, clamped by DifficultyProfile; no tactical intent, candidate generation, decision/action selection or coordination is included.
- Post-merge push workflow lookup for the merge SHA returned no run at the time of this check. Do not claim post-merge CI success for #215 until a run is visible and all jobs pass.
- PR #216 exact-head workflow 52689844582: Ubuntu/Clang and Ubuntu/GCC completed successfully; Windows/MSVC remained in progress at this check. PR #216 remains open and must not merge until MSVC completes successfully and mergeability is clean.
- Master Handoff §322 has been fetched back from main and verified in blob `dce2247cc959c5a3957fdbc70435c25324effb4c`. This §323 update requires the same fetch-back verification after commit.


## 324. PR #216 merge, design-branch refresh and current gate status (2026-12-30)

### 324.1 Simulation Core & Performance

- PR #216 `perf: benchmark perception memory refresh workload` merged by squash.
- Merge commit: `cf127a62d162cad87ff03e1aabd8098a90b3c232`.
- Exact-head pull_request workflow 52689844582 passed all required jobs: Windows/MSVC, Ubuntu/Clang and Ubuntu/GCC.
- Post-merge push workflow 52690329900: Ubuntu/GCC and Ubuntu/Clang passed; Windows/MSVC was still in progress at this check. Do not claim post-merge CI fully passed until MSVC completes.
- Benchmark now includes a warmed 22-observation PerceptionMemory update workload. It remains diagnostic, not a performance gate; WorldStep scenario is still free-flight/no-contact and allocation counters exclude aligned allocations.

### 324.2 Character Visual Production

- Created refreshed PR #217 against current main: `docs(character): refresh face production pipeline against current main`.
- Branch `docs/character-face-pipeline-refresh-20261230`, head `cc8be7a8c7e9b6ce05f53b624ece96beb169e68e`, base SHA `cf127a62d162cad87ff03e1aabd8098a90b3c232`.
- Preserves the face capture protocol, failure taxonomy, candidate dispositions and provenance record from the prior #212 branch.
- PR metadata became mergeable=true after refresh. No pull_request workflow run was returned for this documentation-only head at the time of check; do not merge until repository-required validation is available.
- Original PR #212 remains open/stale; #217 is the current refreshed candidate. Neither constitutes a production model approval.

### 324.3 Season Card Design

- Created refreshed PR #218 against current main: `docs(cards): refresh annual season card register against current main`.
- Branch `docs/season-card-annual-register-refresh-20261230`, head `263c28a55f318d9fa48c56e6336f9be24e0d7359`, base SHA `cf127a62d162cad87ff03e1aabd8098a90b3c232`.
- Preserves paired SS 26/27 and SS 27/28 annual geometry/motif briefs and same-scale monochrome, safe-area, thumbnail and cross-family comparison gates.
- PR metadata became mergeable=true after refresh. No pull_request workflow run was returned for this documentation-only head at the time of check; do not merge until repository-required validation is available.
- Original PR #213 remains open/stale; #218 is the current refreshed candidate. Design briefs are not approved final card artwork or licensed marks.

### 324.4 AI & Difficulty

- PR #214 and #215 are merged. The current runtime foundation includes immutable DifficultyProfile, perception scan cadence and profile-bounded constant-velocity EntityPredictor over EntityBelief.
- Candidate generation, pass/run/support/press/cover evaluation, action selection, team coordination and scenario-based football-behavior acceptance remain unimplemented. Do not describe the AI as complete or intelligent based only on these foundations.
- No numeric difficulty presets/default level, Player DNA boosts, hidden information, rubber-banding or gameplay tuning were introduced.

### 324.5 Project Integration

- Main now contains Master Handoff through §324; fetch-back verification is required after this commit.
- PR #217/#218 are refreshed, mergeable metadata is true, but no exact-head workflow runs were visible. PR #206/#209/#210/#212/#213 remain historical open branches and must not be bulk-closed or merged without review and validation.
- Unreal remains HOLD; Career remains DEFERRED.


## 325. Five-workstream continuation — decision candidate slice and production artifacts (2026-12-30)

### 325.1 Football AI & Difficulty — PR #219

- Created PR #219, `feat(ai): generate bounded football action candidates`, branch `feat/football-action-candidate-generation-20261230`.
- Current exact head after CI-driven corrections: `e710804576a87706ec5f9265ecee121844ae4b43`.
- Added `FootballDecision.h/.cpp` and `FootballDecisionTests.cpp`; registered implementation and test target in CMake.
- Candidate intents: Support, Pass, Press, Cover and Recover. Candidates derive from actor context plus supplied EntityBelief records, use normalized scores, deterministic tie-breaking and the profile's `maxDecisionCandidates` budget. Low-confidence beliefs are filtered for pass/press options; malformed belief records are rejected.
- No MatchRuntime changes, no MatchPlayerCommand emission, no hidden world/referee state, no Player DNA changes and no numerical difficulty presets.
- Initial workflow 52691258090 exposed a malformed line break in the support-side vector initializer. This was corrected. Further defensive validation and pass-progress normalization were added afterward; exact-head workflow for `e710804576a87706ec5f9265ecee121844ae4b43` was not yet visible at the time of this update. Do not merge until exact-head GCC/Clang/MSVC pass and mergeability is clean.
- Remaining AI work: evaluate pass lanes/interception and pressure, add carry/shoot options where legal, produce executable command intents, coordinate teammates and build reproducible AI-vs-AI / user-controlled-player scenario tests. This candidate slice is not a complete intelligent football AI.

### 325.2 Simulation Core & Performance

- PR #216 post-merge workflow 52690329900 completed successfully on all three jobs: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC.
- The PerceptionMemory diagnostic benchmark is now on main. It measures warmed 22-observation refreshes; it does not prove collision/CCD or whole-match performance gains. Contact-heavy and CCD-heavy profiling remain open.

### 325.3 Character Visual Production

- Refreshed PR #217 now contains:
  - `docs/PROCEDURAL_FACE_ARCHETYPE_PARAMETER_CONTRACT_V0_1_2026-12-30.md`;
  - `Design/Characters/procedural_face_candidate.schema.json`;
  - updated face production pipeline references.
- The contract defines normalized morph-target parameter groups, six non-demographic archetype seeds, deterministic candidate provenance and deformation/capture gates. The schema rejects unknown fields and constrains normalized morph offsets to [-1, +1].
- PR #217 head: `e87f6da7ca3ab142da774ca6417aaa56d99303e3` at last check; subsequent branch commits added the schema and pipeline reference. Refresh exact head before any merge.
- No DCC validator, morph-target rig, generated mesh or production face is claimed. Unreal remains HOLD.

### 325.4 Season Card Design

- Refreshed PR #218 now contains editable SVG `Design/SeasonCards/annual_silhouette_comparison_ss2627_ss2728.svg`.
- The board contains 18 monochrome, non-rectangular outer silhouettes: nine families, each with paired SS 26/27 and SS 27/28 geometry signatures.
- The SVG is a silhouette exploration artifact, not final artwork. Family-specific internal motifs, data-safe areas, small-size legibility and final art review remain outstanding.
- PR #218 head: `89f1691a91f133e82d65c23b5ae660a870a3c668` at last check; refresh exact head before any merge.

### 325.5 Project Integration

- PR #217/#218 are refreshed against main and metadata mergeability was true at the previous check; documentation-only exact-head workflows were not returned. Do not treat absence of a workflow as a passing CI result.
- PR #206/#209/#210/#212/#213 remain historical/stale branches; #217/#218 are the current refreshed design candidates.
- Main Master Handoff must be fetched back and verified after this §325 commit.
- Unreal HOLD and Career DEFERRED remain unchanged.


## 326. Exact-head reconciliation after §325 (2026-12-30)

- PR #217 current head is `335ecaff67e8bd99f943994bd84a50c9fadbcbd2` (not the earlier head quoted in §325.3); it contains the procedural archetype contract, candidate JSON Schema and pipeline reference. Latest metadata: mergeable=false.
- PR #218 current head remains `89f1691a91f133e82d65c23b5ae660a870a3c668`. Latest metadata: mergeable=false.
- PR #219 current exact head is `e710804576a87706ec5f9265ecee121844ae4b43`; workflow 52691750566 is running GCC, Clang and MSVC. Latest metadata: mergeable=false.
- These PRs remain open and unmerged. Do not rely on prior mergeability snapshots; refresh base/head and inspect conflicts before any future merge.
- §325 and §326 are fetched back from main in blob `1f6cddb2e2d599350c326db5e4fca466da3b025e` before this correction; verify this §326 update after commit.


## 327. Five-workstream execution update — validators, decision-test hardening and CI reconciliation (2026-12-30)

### 327.1 Football AI & Difficulty

- PR #219 exact head c3d2786c59a6628e4ef1c6c83a423bc7488ac815 adds three regression cases to FootballDecisionTests.cpp: malformed confidence rejection, degenerate pass-distance configuration rejection, and deterministic candidate ordering/value equality.
- Previous exact head e710804576a87706ec5f9265ecee121844ae4b43 completed workflow 52691750566 with all three required jobs PASS: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC.
- The new test-only head has been pushed, but no workflow run was returned by the immediate lookup. It is NOT CI-validated yet. Keep PR #219 open until the new exact-head workflow passes and mergeability/base state is refreshed.
- This is still candidate generation, not a complete football decision/action pipeline. Pass-lane/interception risk, pressure-aware scoring, legal command translation, coordination and both requested scenario modes remain open.

### 327.2 Simulation Core & Performance

- The mainline diagnostic benchmark currently measures WorldStep free-flight against 22 translating capsules, BallPossession refresh and 22-observation PerceptionMemory refresh. The WorldStep setup explicitly expects no contacts; therefore it does not profile contact response or accelerated capsule CCD.
- No new performance optimization or contact-path benchmark is claimed in this increment. The next measurement must isolate collision/contact and CCD workloads before any hot-path change is accepted; keep benchmark results diagnostic and avoid extrapolating to whole-match performance.

### 327.3 Character Visual Production

- PR #217 branch docs/character-face-pipeline-refresh-20261230 now includes:
  - Design/Characters/validate_procedural_face_candidate.py, a CLI validator using JSON Schema Draft 2020-12 and format checking;
  - Design/Characters/test_validate_procedural_face_candidate.py, covering a valid candidate, out-of-range morph value, prohibited demographic field and unknown parameter.
- Validator requires the optional jsonschema package (python -m pip install jsonschema). It validates the manifest contract only; it does not create or validate mesh topology, morph deformation, rigging or visual quality.
- The schema/validator/test are production tooling foundations. No DCC integration, generated mesh, production face or Unreal validation is claimed. PR #217 remains open pending branch/CI review.

### 327.4 Season Card Design

- PR #218 branch docs/season-card-annual-register-refresh-20261230 now includes Design/SeasonCards/validate_annual_silhouette_svg.py.
- Structural QA parses the SVG, selects the 18 dark outer-contour paths separately from internal motif paths, checks non-empty and distinct annual path geometry, and requires all nine family labels. This distinction matters because the full SVG also contains internal decorative paths.
- The checker is a structural guardrail only. It does not prove visual legibility, safe areas, grid fit, year-to-year distinction at thumbnail scale, licensing or final-art acceptance. The board remains an exploration artifact.

### 327.5 Project Integration

- Workflow 52691750566 is confirmed completed successfully on the prior PR #219 exact head e710804576a87706ec5f9265ecee121844ae4b43; this result must not be transferred to the newer test commit.
- PR #219 latest head is c3d2786c59a6628e4ef1c6c83a423bc7488ac815; exact-head CI is pending/unknown at this section's creation.
- PR #217/#218 received new executable design-validation tooling on their existing branches. Their documentation/design-only changes do not constitute CI pass unless an applicable workflow is observed.
- This handoff section must be fetched back from main after commit. Do not merge any open PR based only on an old CI or stale mergeability snapshot.
- Unreal HOLD and Career DEFERRED remain unchanged.


## 328. Contact-path diagnostics and current five-workstream heads (2026-12-30)

### 328.1 Football AI & Difficulty

- PR #219 current head `c3d2786c59a6628e4ef1c6c83a423bc7488ac815` adds malformed-belief/config rejection and deterministic candidate-order tests. The immediately-following exact-head workflow lookup returned no run; do not reuse workflow 52691750566, which passed only the prior head `e710804576a87706ec5f9265ecee121844ae4b43`.
- AI candidate generation still lacks lane/interception/pressure models, command translation, teammate coordination and scenario acceptance. No gameplay-intelligence acceptance is claimed.

### 328.2 Simulation Core & Performance — PR #220

- Opened PR #220, `perf: add capsule sweep and contact query diagnostics`, branch `perf/contact-ccd-diagnostic-benchmark-20261230`.
- Exact head `a7a22c63f586a66c7da7e4cb6546ea5618620d4f` adds two warmed 22-player workloads to LayeredSimulationBenchmark: linear sphere-vs-capsule sweeps and sphere-capsule overlap/contact queries.
- Both workloads use the existing median allocation/byte/time harness and checksums. They provide explicit contact-path coverage absent from the prior free-flight WorldStep scenario.
- This is diagnostic only: it does not benchmark accelerated constant-acceleration capsule CCD, does not establish whole-match performance and is not a performance gate. Exact-head CI was not visible immediately after PR creation; PR metadata reported mergeable=false. Do not merge until CI and mergeability are refreshed.

### 328.3 Character Visual Production

- PR #217 branch `docs/character-face-pipeline-refresh-20261230` now has executable JSON Schema validation and unit cases. Current known commits: validator `bfc5e175f9f25d0bcfe3ee6d33f14c155fcd4d7f`, unit tests `e36dedb3fcb4a3158af3e27b269f063813dd7b99`.
- The validator checks manifest structure and morph offsets only; it is not a DCC, mesh, rig or visual validator. It requires the optional `jsonschema` Python package.

### 328.4 Season Card Design

- PR #218 branch `docs/season-card-annual-register-refresh-20261230` now has SVG structural QA. Validator commit `d266b8bc6eff7c786c9aa8d1055af0026628efe8` selects dark outer contours rather than counting every internal motif path.
- The source board was inspected: 90 total SVG paths, of which exactly 18 are dark outer contours; all 18 outer-contour path geometries are distinct. This is structural evidence only, not thumbnail/visual acceptance.

### 328.5 Project Integration

- Main Master Handoff §327 was fetched back and verified at blob `f12071dec1ec4991e65653194854fb81aa4206bf`.
- PR #217/#218/#219/#220 remain open. No stale CI or stale mergeability snapshot is sufficient for merge. Keep all exact-head and branch-base evidence separate.
- Unreal remains HOLD; Career remains DEFERRED.
- Fetch this §328 update back from main after commit and record the resulting blob.


## 329. Latest branch heads and live CI state (2026-12-30)

- PR #219 latest exact head `c3d2786c59a6628e4ef1c6c83a423bc7488ac815`; workflow `52693030828`: Ubuntu/Clang PASS, Ubuntu/GCC PASS, Windows/MSVC still in progress at this check. Prior head `e710804576a87706ec5f9265ecee121844ae4b43` had 3/3 PASS, but does not validate the new tests.
- PR #220 latest exact head `a7a22c63f586a66c7da7e4cb6546ea5618620d4f`; workflow `52693239385`: Ubuntu/Clang PASS, Ubuntu/GCC PASS, Windows/MSVC still in progress at this check. Do not merge until MSVC completes and mergeability is refreshed.
- PR #217 latest known branch commit `f1944ee09ca87a2830ed5f66f7b343668b602634` documents the new manifest validator/test invocation. No applicable workflow run was returned for this docs/design head. The validator and unit tests are not yet CI-integrated.
- PR #218 latest known branch commit `d266b8bc6eff7c786c9aa8d1055af0026628efe8` fixes outer-contour selection in SVG QA; no applicable workflow run was returned for this design-only head.
- PR #217/#218/#219/#220 remain open and unmerged. No mergeability recheck has been performed in this section; previous mergeability=false snapshots remain a reason not to merge.
- Mainline Master Handoff is through §329 after fetch-back verification; record the resulting blob below.
- Unreal HOLD and Career DEFERRED remain unchanged.


## 330. Five-workstream reconciliation — merged decision foundation and validator integration attempt (2026-12-30)

### 330.1 Football AI & Difficulty

- PR #219, `feat(ai): generate bounded football action candidates`, is merged. Merge commit: `1e06c3763dd5e83d39e0397aaec296a3ccf1aaa9`.
- Exact synced head before merge: `507d6a3c67b376d890306e0802e3ce54f6ddf8c7`; workflow `52695265511` completed with GCC, Clang and MSVC all PASS.
- Candidate generation currently emits bounded Support, Pass, Press, Cover and Recover intents from actor context and observer-limited EntityBelief records. Pass-lane risk is a geometric corridor heuristic, not calibrated interception probability.
- Remaining work: age/confidence/uncertainty-aware belief prediction; pressure and ball-travel-aware pass evaluation; Carry/Shoot options; legal MatchPlayerCommand translation upstream of MatchRuntime; bounded team coordination; reproducible AI-vs-AI and user-controlled-player scenarios. Do not call this full football intelligence or gameplay acceptance.

### 330.2 Simulation Core & Performance

- PR #220 exact head `b181a1f5fcde3b66c81bef7b42440348987ac35f` adds warmed sphere-capsule linear-sweep and overlap/contact diagnostic workloads.
- Exact-head workflow `52695350783` completed successfully: Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC all PASS.
- After PR #219 merged, PR #220 metadata reported mergeable=false against a stale base snapshot. It remains open and unmerged; do not bypass the base/mergeability gate.
- These microbenchmarks do not measure the full accelerated constant-acceleration CCD path or establish whole-match performance. Continue profiling the accelerated CCD/contact path separately before proposing hot-path changes.

### 330.3 Character Visual Production

- PR #217 remains open. Branch `docs/character-face-pipeline-refresh-20261230` includes a strict procedural face candidate schema, validator and unit tests. The contract is manifest-level only; no mesh, morph deformation, rig or visual asset is accepted by it.
- The standalone character-face workflow run `52694990477` failed without creating any jobs. The other run `52694992369` was the unrelated Card Seasons artwork validator and cannot be treated as face-contract CI.
- To address this, the existing `.github/workflows/card-seasons-artwork.yml` was expanded on the PR #217 branch to include Design/Characters schema validation, validator compilation and unit tests, alongside Season Card silhouette checks. Commit: `50ac4b86e164110c8ec5ad65e9e883317e4ed90e`.
- Push workflow `52697689188` also failed without creating jobs. No face validator CI pass is established. Diagnose workflow registration/dispatch and branch-base behavior before merging; keep the contract tooling unaccepted until a real job executes and passes.
- No facial scan is assumed. Artist-authored base sculpts, bounded procedural diversity, material/LOD profiling and non-engine capture review remain the intended production path. Unreal stays HOLD.

### 330.4 Season Card Design

- PR #218 is merged at `38f20973d7bccf84eae63f77bac42a0b1a344f93`; its exact pre-merge CI `52694952257` passed.
- Main contains the editable annual silhouette comparison board with 18 non-rectangular outer contours across nine families and distinct paired SS 26/27 vs SS 27/28 geometry signatures.
- The board remains an exploration asset. Next gates are family-specific internal motif construction, safe-area overlays, full-card/collection-tile/thumbnail review, grid and localization checks, rights review and explicit final-art acceptance. Do not mistake SVG structural tests for visual approval.
- Player artwork discovery remains integrated with the existing Wikimedia Commons/Openverse staging, semantic-first DOC-095 triage, immutable master/rendition lineage and mandatory human identity/moment review. No automatic artwork approval.

### 330.5 Project Integration

- Mainline Master Handoff is updated through §330. Fetch this section back from main and record the resulting blob after commit.
- Keep all five streams active in parallel. Distinguish design, implementation, test/CI, runtime and acceptance evidence; never transfer CI success from an earlier head to a later commit.
- Unreal Engine remains absolute HOLD; Career remains DEFERRED.


## 331. Follow-on implementation and exact CI reconciliation (2026-12-30)

### 331.1 Football AI & Difficulty — PR #224

- Created PR #224, `feat(ai): expose belief age in entity prediction`, branch `feat/ai-belief-age-aware-prediction-20261230`, exact head `49848ceed98cd828f613af6a2cc05b81946debc8`.
- Adds a time-aware EntityPredictor overload that reports `beliefAgeSeconds`, rejects evaluation time earlier than the last observation and prevents a stale belief from being labelled currently observed. The existing two-argument overload remains source-compatible.
- Confidence is carried through unchanged because PerceptionMemory already applies configured confidence decay. The predictor does not double-decay confidence, consult hidden state or change the profile-bounded constant-velocity model.
- Workflow `52698086567`: GCC and Clang PASS; Windows/MSVC was still in progress at this check. No merge until exact-head MSVC passes and mergeability/checks are refreshed.
- This creates an age signal for future decision scoring; it does not yet make pass/press/cover scoring age-aware and does not constitute AI-vs-AI or user-controlled-player acceptance.

### 331.2 Simulation Core & Performance — PR #222

- PR #222, `perf: add capsule sweep and contact query diagnostics`, merged at `4531991d5e87bf22db753053067dbdf4c8c68c20`.
- Exact-head workflow `52697811998` completed successfully on Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC.
- The benchmark adds warmed deterministic 22-player sphere-vs-capsule linear-sweep and sphere-capsule overlap/contact workloads with checksums and the existing allocation/bytes/time reporting.
- These are diagnostic microbenchmarks only. They do not measure the full accelerated constant-acceleration CCD path, collision-heavy whole-match behavior or establish a performance improvement. Next work must isolate the accelerated CCD path and record repeatable baseline distributions before optimization.

### 331.3 Character Visual Production — PR #223

- Replaced stale PR #217 with PR #223 on the current mainline. PR #223 adds the procedural face candidate JSON Schema, CLI validator, four manifest tests, face parameter contract and production-pipeline documentation; the existing artwork workflow is extended to run face validation alongside Season Card silhouette and artwork checks.
- Exact head after correcting a failing test fixture path: `24feb48f53d3988182c7dacecbeb3f5bd2ebe00c`.
- Earlier workflow `52698211537` did execute jobs and confirmed Season Card SVG QA passed plus three face tests passed, but `test_valid_manifest` failed because the test pointed to `Design/procedural_face_candidate.schema.json` instead of `Design/Characters/procedural_face_candidate.schema.json`.
- Corrected the schema fixture path. New workflow `52698351529` was in progress at this check. Do not call the validator CI passed until this exact-head run finishes successfully.
- Schema validation covers candidate manifest fields and normalized morph offsets only. It does not create or approve base sculpts, mesh topology, morph deformation, rigging, materials, LOD or production faces. Unreal remains HOLD.

### 331.4 Season Card Design

- PR #218 remains merged at `38f20973d7bccf84eae63f77bac42a0b1a344f93`; its structural CI `52694952257` passed.
- The 18 outer silhouettes across nine families are non-rectangular and the paired annual contour geometries are distinct. Internal motif strokes on the exploration board are still generic scaffolding, not final family-specific design.
- Next design increment: replace generic guide strokes with family-specific motif systems; overlay portrait/data safe zones; review full-card, collection-tile and thumbnail sizes; document localization, grid and rights checks. No final card art is accepted yet.

### 331.5 Project Integration

- PR #219 post-merge workflow `52697562708` completed successfully on GCC, Clang and MSVC.
- PR #220 and PR #217 were closed as superseded by current-mainline replacements #222 and #223 respectively; neither was merged.
- PR #222 is merged. PR #223 and #224 remain open pending exact-head CI completion and mergeability/check reconciliation.
- Main Master Handoff is updated through §331; fetch-back verification is required after this commit.
- Keep all five workstreams active in parallel. Unreal HOLD and Career DEFERRED remain unchanged.


## 332. Character validation and age-aware prediction merged (2026-12-30)

### 332.1 Football AI & Difficulty — PR #224

- PR #224, `feat(ai): expose belief age in entity prediction`, merged at `5d29eaa5e206112dd7a9bfc6b5d5a60c434e62bd`.
- Exact-head workflow `52698086567` completed successfully on Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC.
- Adds `beliefAgeSeconds` to EntityPrediction and a time-aware overload accepting `nowSeconds`. It rejects evaluation time before the last observation and rejects a belief marked currently observed when its timestamp is not the supplied current time.
- The existing overload remains source-compatible and reports age zero by evaluating at the belief's own observation timestamp. Confidence is not inflated or decayed a second time; PerceptionMemory remains the owner of configured confidence decay.
- Prediction remains profile-bounded constant velocity from estimated belief position. No acceleration/intent inference, hidden truth or gameplay defaults were introduced.
- This exposes a freshness signal only. Future decision scoring must define and validate age-aware policy before applying penalties to pass/press/cover; full AI intelligence and both scenario-mode acceptance tests remain open.

### 332.2 Simulation Core & Performance — PR #222

- PR #222 remains merged at `4531991d5e87bf22db753053067dbdf4c8c68c20`; exact-head workflow `52697811998` passed GCC, Clang and MSVC.
- The new workloads provide repeatable diagnostic coverage for sphere-capsule linear sweeps and overlap/contact queries. They are not a full accelerated CCD or whole-match benchmark.

### 332.3 Character Visual Production — PR #223

- PR #223, `feat(character): add procedural face candidate contract and validation`, merged at `f94ac3a04ef314def6b3978693d26a33dcf5f03b`.
- Exact-head workflow `52698351529` passed. Inspected job steps confirm success for dependency installation, compilation, annual silhouette validation/tests, procedural face candidate tests, artwork schema validation and the artwork validator test suite.
- The CI failure before the final pass was traced to a wrong test fixture path. It was corrected from `Design/procedural_face_candidate.schema.json` to `Design/Characters/procedural_face_candidate.schema.json`.
- This is manifest/schema validation only. It does not validate actual face mesh topology, morph deformation, rigging, materials, LOD, visual identity or production approval. Continue scan-independent artist-authored base sculpt and procedural variation design outside Unreal.

### 332.4 Season Card Design

- PR #218 remains merged at `38f20973d7bccf84eae63f77bac42a0b1a344f93`; its exact-head CI passed.
- The annual contour board contains 18 distinct non-rectangular outer silhouettes across nine families and paired SS 26/27 vs SS 27/28 geometry signatures.
- Next work remains internal motif differentiation, safe-area overlay, full-card/collection/thumbnail review, localization and rights checks. Generic internal guide strokes are not final family artwork. No Season Card final-art approval is implied.

### 332.5 Project Integration

- PR #217 and #220 were closed as superseded, not merged. Their current-mainline replacements #223 and #222 have been merged.
- PR #219 post-merge workflow `52697562708` passed GCC, Clang and MSVC. PR #222 exact-head workflow `52697811998`, PR #223 exact-head workflow `52698351529` and PR #224 exact-head workflow `52698086567` all passed their applicable required jobs.
- Post-merge workflow `52698472773` for PR #223 was still in progress at this check; no post-merge run was yet returned for PR #224. Do not claim either post-merge workflow has passed until confirmed.
- Main Master Handoff is updated through §332; fetch-back verification is required after this commit.
- Unreal Engine remains absolute HOLD; Career remains DEFERRED.


## 333. Character visual bible carried forward; Season Card motif phase opened (2026-12-30)

### 333.1 Character Visual Production — PR #225

- PR #225, `docs(character): add approved hybrid visual direction and bible`, merged at `a7929ddacce5c76472ba9c0374c664cbc919639c`.
- Exact-head workflow `52698673160` completed successfully on the artwork/design validator job.
- Main now includes the approved Hybrid Character Visual Direction and Character Visual Bible v0.1. The direction is scan-independent: artist-authored base sculpts, bounded procedural face variation, scalable quality tiers, modular hair/kit/body and explicit rights/provenance.
- No specific production model, numerical triangle/texture/frame-time budget, final rig, facial asset or Unreal integration is approved by these documents.

### 333.2 Season Card Design — PR #226

- Opened PR #226, `docs(season-card): define family motifs and safe-area review`, branch `docs/season-card-family-motifs-safe-area-20261230`, exact head `2926d224c4dac3ebcb2eb178e251ad5b4a7d8079`.
- The new v0.1 contract defines nine family-specific internal motif grammars, paired SS 26/27 and SS 27/28 signature deltas, shared semantic information zones, non-rectangular contour rules, safe-area review and full-card/tile/thumbnail/localization gates.
- This is a working design spec only. It does not replace the generic motif strokes in the SVG yet and does not constitute final visual acceptance. Workflow `52698782655` was in progress at this check.

### 333.3 AI & Difficulty / Simulation Core

- PR #224 remains merged at `5d29eaa5e206112dd7a9bfc6b5d5a60c434e62bd`; its exact-head workflow `52698086567` passed GCC, Clang and MSVC.
- PR #224 post-merge C++ workflow `52698510815`: GCC and Clang PASS; Windows/MSVC was still in progress at this check.
- PR #222 remains merged at `4531991d5e87bf22db753053067dbdf4c8c68c20`; exact-head GCC/Clang/MSVC CI passed.
- The next AI implementation must consume belief age in a defined, testable policy, then extend candidate generation toward Carry/Shoot, legal command translation, coordination and scenario harnesses. Do not insert AI directly into MatchRuntime, which currently consumes MatchPlayerCommand.

### 333.4 Character/Artwork CI reconciliation

- PR #223 remains merged at `f94ac3a04ef314def6b3978693d26a33dcf5f03b`. Exact-head face/silhouette/artwork workflow `52698351529` passed all steps; post-merge artwork workflow `52698472773` also passed.
- PR #225's exact-head design validator workflow `52698673160` passed.
- The previous face test path failure and no-job workflow attempts are superseded by the passing exact-head workflow; retain the failure history as diagnostic evidence, not as current status.

### 333.5 Project Integration

- Stale PR #206, #209, #210, #212 and #213 were closed as superseded. Their current decisions/specifications are carried by merged runtime, character and Season Card documents; none of these old PRs was merged.
- Mainline Master Handoff is updated through §333; fetch-back verification is required after this commit.
- Keep five workstreams active. Unreal Engine remains absolute HOLD; Career remains DEFERRED.


## 334. Season Card motif contract merged; post-merge AI CI confirmed (2026-12-30)

- PR #226, `docs(season-card): define family motifs and safe-area review`, merged at `f497afaf83f76c48f8d83b5185a1c764662a735b`.
- Exact-head workflow `52698782655` passed the artwork/design validator job. The new spec defines nine family-specific motif grammars, paired annual motif differences, shared semantic information zones, safe-area checks and human review gates. It remains a working design spec; the existing SVG's generic internal motif lines have not yet been replaced by final family-specific artwork.
- PR #224 post-merge C++ workflow `52698510815` completed successfully on Ubuntu/GCC, Ubuntu/Clang and Windows/MSVC.
- PR #223 post-merge artwork workflow `52698472773` completed successfully.
- Mainline Master Handoff is updated through §334; this section must be fetched back and verified after commit.
- No change to Unreal HOLD or Career DEFERRED.


## 335. SS06–SS26 season scope, family motif vectors and next implementation wave (2026-12-30)

### 335.1 Season Card historical evidence reconciliation

- Reviewed the original Season Card PR #213 discussion and the merged register. The earlier GitHub record explicitly approved all past/current/future catalogue editions as product scope, with SS 26/27 as the initial reference season. It also recorded paired annual design exploration for SS 26/27 vs SS 27/28, plus a limited SS 28/29 concept exploration for Season Core/TOTS.
- The earlier PR #213 comments/register did **not** explicitly enumerate an SS06–SS26 season range. The 21-slot range below is therefore recorded as the Project Owner's new clarification on 2026-12-30, not retroactively attributed to the earlier PR.
- PR #230, `feat(season-card): register season-scoped families SS06 to SS26`, merged at `5ade57ed106ad63ff99f6e3fd3ce8e8e8fb2404a`. Exact-head Card Seasons workflow `52699813800` passed, including the SS06–SS26 register validator and tests. Post-merge artwork workflow `52700071440` passed.
- Machine-readable register: `Design/SeasonCards/season_edition_register_ss06_ss26.json`. It records 21 canonical slots, SS06 = 2006/07 through SS26 = 2026/27. Exact date boundaries are deliberately NOT_REGISTERED; do not invent universal season dates.
- Season-scoped families: `CARD_SS`, `CARD_TOTS`, `CARD_POTM`, `CARD_UCL`, `CARD_UEL`, `CARD_UECL`, `CARD_CLUB` when a specific club season is represented, and `MGR_SS`.
- Safeguards: UECL campaign applicability starts SS21 (2021/22), not SS06; UEFA Europa League naming must not be retroactively applied to earlier UEFA Cup campaigns; TOTS/POTM and club/manager season slots require campaign/award/tenure evidence before real cards are issued.
- Year-based `CARD_TOTY`, campaign/window-based `CARD_NT` and event-based `CARD_EVT` have optional season links only when source records explicitly define them. `CARD_EURO`, `CARD_WC`, `CARD_COPA` remain tournament-edition families. `CARD_IC`, `CARD_LEG`, `CARD_ICON` remain career/historical-period families.

### 335.2 Season Card design — family-specific annual motif vectors

- PR #232 merged at `8f1fd590fc899ce9b435c867e25b715be13c3f9d`.
- Replaced the repeated generic internal guide lines in `Design/SeasonCards/annual_silhouette_comparison_ss2627_ss2728.svg` with nine family-specific motif systems, paired across SS 26/27 and SS 27/28. The outer card contours remain non-rectangular.
- Exact-head workflow `52700172408` passed. Inspected steps confirm silhouette validation, SS06–SS26 register validation/tests, procedural face validation and artwork validator tests all passed.
- Structural validator now checks 18 family/edition groups, nine distinct family tags, two annual editions per family and differing internal motif geometry. This is still an editable design candidate board; safe-area overlays, full/tile/thumbnail visual review, localization and final art approval remain open.

### 335.3 Character Visual Production — base anatomy contract

- Added `docs/BASE_FACE_ANATOMY_AND_MORPH_TARGET_COMPATIBILITY_V0_1_2026-12-30.md` in commit `9b946a03635caec9bfb81f89b0c650fe8baa7426`.
- Defines artist-authored neutral base-head requirements, orbital/mouth/nose/jaw/ear/neck edge-flow zones, landmark semantics, identity-shape vs expression-control separation, compatibility combinations and rejection criteria.
- PR #233 integrated this contract into the existing face production pipeline and merged at `4fc32c3019dd27a0ea60a87866c042c8125d7d49`; exact-head artwork validator workflow `52700334520` passed.
- No actual base sculpt, mesh, morph target set or production face is approved. Next evidence artifact is an artist-authored neutral base-head blockout with frontal/three-quarter/profile views, topology-flow overlay and landmark annotation. Unreal remains HOLD.

### 335.4 Football AI & Difficulty — belief freshness in decision candidates

- PR #231 stale-base branch was superseded after its exact-head C++ workflow `52700247910` passed GCC, Clang and MSVC.
- Current-mainline replacement PR #237 head `ebbb365a172e5adcba50a530e709fae371efae5e` propagates `targetBeliefAgeSeconds` into pass/press/cover candidates and validates decision time against observation timestamps. Confidence remains unchanged; no uncalibrated age penalty is applied.
- Exact-head C++ workflow `52701028818` was queued/in progress at this check. Do not merge until GCC/Clang/MSVC all pass and mergeability is clean.
- AI candidate generation remains incomplete. Next steps: calibrated freshness-aware risk/decision policy, Carry/Shoot candidates, legal MatchPlayerCommand translation upstream of MatchRuntime, bounded coordination and AI-vs-AI/user-controlled-player scenario harnesses.

### 335.5 Simulation Core & Performance — accelerated capsule CCD

- PR #229 diagnostic benchmark merged at `cdcd5083741a1c1d6c742a40cfd1345f0d4018fd`; exact-head C++ workflow `52699612649` passed GCC, Clang and MSVC.
- GCC Release job `163095556375` measured the 22-query accelerated capsule CCD workload at 244 scalar/array allocations, 7,440 bytes and 27,660.1 ns median per operation. This is a single GitHub Actions runner diagnostic, not a universal hardware benchmark or a whole-match performance claim.
- Post-merge C++ workflow `52700783016`: GCC and Clang passed; MSVC was still in progress at this check.
- PR #234's first workspace attempt exposed incomplete identifier replacements in GCC/Clang compilation and was closed as superseded. Current-mainline PR #236 head `effa3250c5c67b2100a94ffd7cfdcc6d4aff59e6` adds caller-owned reusable root/partition buffers, a source-compatible convenience overload, repeated-use correctness tests and a benchmark comparison.
- Exact-head C++ workflow `52700963300` was in progress at this check. No allocation reduction or speedup is claimed until the measured reused-workspace output is available and all three compilers pass.

### 335.6 Integration state

- PR #227 and #228 were closed as stale-base replacements; PR #230 and #231 were likewise superseded by current-mainline branches. PR #229, #230, #232 and #233 are merged.
- Current active implementation PRs at this check: #236 (reusable accelerated CCD workspace) and #237 (AI belief freshness). Other exact-head CI results are tracked above.
- Main Master Handoff is updated through §335; fetch-back verification is required after this commit.
- Unreal Engine remains absolute HOLD; Career remains DEFERRED.


## 336. Reusable CCD workspace, future pass prediction and complete season-family register (2026-12-30)

### 336.1 Simulation Core & Performance — reusable accelerated capsule CCD workspace

- PR #236 merged at `fb6a6abdf0e4514c53f298b18217e4e8a37d9104`.
- The API now exposes caller-owned `AcceleratedCapsuleCcdWorkspace` buffers for quartic root results, recursive partitions and top-level interval cuts. The original convenience overload remains source-compatible and creates a local workspace.
- Workspace ownership is one per simulation worker/thread; concurrent sharing is unsupported. No global mutable scratch state was introduced.
- Exact-head C++ workflow `52700963300` passed GCC, Clang and MSVC. Post-merge C++ workflow `52701416519` also passed all three jobs.
- Paired Ubuntu/GCC Release measurement in run `52700963300`, job `163099995582`, with the same 22-query workload and checksum:
  - Convenience: 266 allocations, 7,792 bytes, 29,291.5 ns median.
  - Reused workspace: 0 allocations, 0 bytes, 25,742.9 ns median.
  - Same checksum `-339.9`; approximately 12.1% lower median time for this one warmed microbenchmark.
- This is not a whole-match performance claim, does not count aligned allocations, and does not guarantee zero allocations for different geometry distributions or insufficient warm-up.

### 336.2 Football AI & Difficulty — future pass corridor prediction

- PR #241 merged at `3c179ec7f6684eed1e2ad0d3d240748b3355b643`.
- Extends the belief-freshness signal into pass candidates:
  - Uses explicit caller-supplied `estimatedPassSpeed` to estimate pass travel time.
  - Predicts both receiver arrival position and opponent positions along the corridor using the shared EntityPredictor constant-velocity model.
  - Prediction horizon remains capped by DifficultyProfile.
  - Exposes target belief age; preserves PerceptionMemory confidence without double decay.
  - Rejects future observation timestamps and stale beliefs marked currently observed.
- Exact-head C++ workflow `52701971283` passed GCC, Clang and MSVC. Post-merge workflow `52702370650` had GCC and MSVC PASS; Clang was still in progress at this check.
- This is a bounded future-position corridor heuristic, not a calibrated interception probability. It does not yet include ball trajectory, acceleration, uncertainty envelopes, body radius, keeper behavior or offside. `estimatedPassSpeed` must be calibrated before production use.
- Still open: Carry/Shoot intents, team coordination, legal MatchPlayerCommand translation upstream of MatchRuntime and AI-vs-AI/user-controlled-player scenario harnesses.

### 336.3 Character Visual Production — base-face morph manifest

- PR #240 merged at `13bde2109f9ef5005381d75f757fbebe3ee3d43e`.
- Adds `Design/Characters/base_face_morph_set.schema.json`, a custom validator and tests for base-mesh metadata, neutral reference, normalized anatomical landmarks, identity-shape morphs, expression/rig controls, compatibility references, capture sets and provenance.
- Enforces identity-vs-expression separation, unique IDs, required landmark groups, normalized morph ranges and closed metadata fields. Demographic/identity inference fields are rejected.
- Exact-head workflow `52701738398` passed all steps, including base-face morph manifest tests; post-merge artwork workflow `52702063387` passed.
- This validates a candidate manifest only. It cannot inspect mesh topology, actual vertex deformation, corrective shapes, skinning or visual quality. No production base head or face asset is accepted.

### 336.4 Season Card — complete family register and provenance

- PR #238 historical traceability document merged at `2de723d98f81cfb3ec06d450444d51e1327d450d`. It records that older GitHub approvals covered all past/current/future catalogue scope and SS 26/27 as the initial reference, but did not explicitly enumerate SS06–SS26. The 21-season range is attributed to the Project Owner's 2026-12-30 clarification.
- PR #239 merged at `4f99144397e48b5fab141ab74874f91a37e58f02`, recording the paired accelerated CCD benchmark measurements in the companion performance document (see §336.1).
- PR #242 merged at `03a79d2dcd4d246fa424022415962e6a413d9523`. It completes the 18-family classification by adding `MGR_EVT` to optional event-linked season association. Exact-head Card Seasons workflow `52702638310` passed all steps.
- Final family classification: eight season-scoped families (`CARD_SS`, `CARD_TOTS`, `CARD_POTM`, `CARD_UCL`, `CARD_UEL`, `CARD_UECL`, conditional `CARD_CLUB`, `MGR_SS`); four optional season links (`CARD_TOTY`, `CARD_NT`, `CARD_EVT`, `MGR_EVT`); three tournament-edition families (`CARD_EURO`, `CARD_WC`, `CARD_COPA`); three historical/career families (`CARD_IC`, `CARD_LEG`, `CARD_ICON`).
- UECL campaign applicability starts SS21 (2021/22). UEFA Europa League naming is not retroactively applied to UEFA Cup seasons. Catalogue slots do not fabricate real campaign/award/roster/manager data or universal season boundaries.
- PR #242 post-merge artwork workflow `52702751150` was still in progress at this check.

### 336.5 Integration state

- PRs #229, #230, #232, #233, #236, #238, #239, #240, #241 and #242 are merged.
- No open pull requests were returned at the pre-#242-merge open-PR reconciliation; PR #242 has since merged. Recheck the open list on the next integration pass.
- Master Handoff is updated through §336; fetch-back verification is required after this commit.
- Unreal Engine remains absolute HOLD; Career remains DEFERRED.


## 337. Football command adapter merged; five-stream reconciliation (2026-12-30)

### 337.1 Football AI & Difficulty — upstream command execution boundary

- PR #243, `feat(ai): translate football candidates into MatchPlayerCommand`, merged at `58f3680f424ce76d566155ac7c8cefec7c94264e`.
- Adds `FootballCommandAdapter` upstream of MatchRuntime:
  - Support, Press, Cover and Recover map to caller-configured movement acceleration, desired heading and arrival/braking behavior.
  - Heading-relative movement converts world target direction into local acceleration when the player's `MovementConfig` requires it.
  - Pass requires a non-zero target entity and caller-supplied `BallFootActionInput` of type Pass. The adapter does not invent foot geometry, ball radius, strike impulse, pass speed or contact success.
  - Movement intents reject ball-action payloads; Pass rejects Kick/Trap payloads.
- Exact-head C++ workflow `52703832490` passed GCC, Clang and MSVC. Exact-head artwork/contract workflow `52703832541` passed.
- The adapter's MatchRuntime integration test confirms a translated Support command is consumed by `advanceMatch` and moves the actor. This validates command translation, not good football decisions or full AI match acceptance.
- The same upstream adapter can serve autonomous teams and AI teammates/opponents around a user-controlled player; user-input arbitration remains a higher-level responsibility.
- Post-merge C++ workflow `52704215764` and artwork workflow `52704215737` were queued at this check.
- Remaining AI gaps: Carry/Shoot candidates, coordination, calibrated difficulty behavior, referee/rules-aware legal action policy and scenario harnesses for AI-vs-AI plus user-controlled-player modes.

### 337.2 Reconciled five-workstream status

1. **Football AI & Difficulty:** shared DifficultyProfile and observer-limited pipeline; belief-age propagation and future receiver/opponent prediction in pass corridors; upstream command adapter merged. No calibrated interception probability or full-match acceptance yet.
2. **Simulation Core & Performance:** reusable accelerated capsule CCD workspace merged and exact/post-merge GCC/Clang/MSVC passed. Paired warmed microbenchmark measured 266 allocations/7,792 bytes/29,291.5 ns versus 0/0/25,742.9 ns for 22 queries in one Ubuntu/GCC Release run (~12.1% lower median). No whole-match performance claim.
3. **Character Visual Production:** Hybrid Visual Direction, face pipeline, anatomy/topology contract and strict base-face morph manifest validator merged. No production base-head mesh or face has passed visual/deformation review.
4. **Season Card Design:** SS06–SS26 inclusive catalogue range and all 18 families registered; nine family-specific annual motif systems paired across SS26/27 and SS27/28; historical GitHub evidence trace recorded. Campaign data, exact boundaries, real rosters, rights and final artwork remain evidence/review gated.
5. **Project Integration:** Master Handoff updated through §337; all previously opened implementation PRs are merged or superseded, and the open-PR search returned no open PRs before this Handoff commit. Fetch-back verification required after commit.

### 337.3 Season family register — final classification

- Eight season-scoped families: `CARD_SS`, `CARD_TOTS`, `CARD_POTM`, `CARD_UCL`, `CARD_UEL`, `CARD_UECL`, conditional `CARD_CLUB`, `MGR_SS`.
- Four optional season-link families: `CARD_TOTY`, `CARD_NT`, `CARD_EVT`, `MGR_EVT`.
- Three tournament-edition families: `CARD_EURO`, `CARD_WC`, `CARD_COPA`.
- Three historical/career families: `CARD_IC`, `CARD_LEG`, `CARD_ICON`.
- UECL campaign availability starts SS21 (2021/22); UEL/UEFA Cup naming continuity requires explicit historical alias policy. Catalogue range approval is not proof of campaign/content existence.

### 337.4 Governance

- Unreal Engine remains absolute HOLD: no engine builds, Play sessions, runtime tests, or UE project/source/config edits.
- Career remains DEFERRED.
- No gameplay defaults, Player DNA, OVR, physics, stamina or competitive balance values were changed by these workstreams.
- Candidate art/manifest data remains non-canonical until source provenance, identity, rights, visual QA and release gates pass.


## 338. On-ball AI, team coordination, base-head blockout, season applicability and mixed-density CCD (2026-12-30)

### 338.1 Football AI & Difficulty — Carry/Shoot candidates

- PR #244 merged at `dd5b4390c42aeeee3a880714ab9e7ec1aceb3975`.
- Adds `OnBallDecision` as a separate on-ball candidate generator:
  - Carry and Shoot are generated only when the caller explicitly confirms possession.
  - Carry advances along the attack direction and chooses a lateral escape side away from a sufficiently confident nearby opponent belief.
  - Shoot is considered inside a caller-configured range and uses profile-bounded prediction to estimate opponent occupancy of the shot corridor.
  - Both candidates respect the DifficultyProfile candidate budget and deterministic ordering.
- Exact-head C++ workflow `52706921008`: GCC, Clang and MSVC PASS. Exact-head artwork/contract workflow `52706920998`: PASS. Post-merge C++ workflow `52707371137`: GCC, Clang and MSVC PASS. Post-merge artwork workflow `52707371170`: PASS.
- Shot-lane exposure is a geometric heuristic, not a calibrated save/interception probability. Keeper reach, shot height/curve, body radius, deflection, goal-mouth geometry and foot contact are not modeled.
- Carry/Shoot are deliberately rejected by `FootballCommandAdapter` until dedicated dribble/shot execution payload contracts exist. No shot impulse, pass speed, foot geometry or dribble success is fabricated.

### 338.2 Football AI & Difficulty — team coordination signals

- PR #248 is open at head `8265442636c645ea65dc77262852ec979e786864`.
- Adds a deterministic, bounded `TeamCoordination` planner:
  - Maps Press/Cover/Support/Recover candidates to PressTarget/CoverThreat/OfferSupport/RecoverShape suggestions.
  - Resolves duplicate Press/Cover assignments by highest candidate score, with deterministic tie-breaking.
  - Allows separate press and cover roles against the same opponent.
  - Enforces `DifficultyProfile.coordinationSignalBudget`; zero disables output.
  - Pass/Carry/Shoot remain action choices, not team-role signals.
- Exact-head artwork workflow `52707778523`: PASS. Exact-head C++ workflow `52707778532`: GCC and Clang PASS; MSVC was still running at this check. PR #248 must not merge until all three compiler jobs pass and mergeability is clean.
- This is a bounded role-signal allocator, not a formation solver. Travel-time feasibility, formation slots, goalkeeper roles, offside, referee state, communication latency, role hysteresis and downstream legal command acceptance remain open.

### 338.3 Character Visual Production — base-head blockout generator

- PR #245 merged at `a387e4047c17a71dab9fbcdba16f6b2ff5b89e75`.
- Adds `Design/Characters/generate_base_head_blockout.py`:
  - Deterministic, closed, quad-dominant head/neck loft from authored cranial, jaw, midface and neck profile rings.
  - Separate proxy volumes for eye sockets, brows, nose, mouth and ears for proportion review.
  - Dedicated Blender collection; no automatic save/export and no engine dependency.
- Adds pure-Python mesh tests for deterministic vertices/faces, closed edge incidence, quad side loops and malformed-profile rejection.
- Exact-head artwork workflow `52706196455` and post-merge workflow `52707433189`: PASS.
- This is a silhouette/proportion blockout candidate only. Facial proxy volumes are separate objects, not integrated topology. No eyelid/lip/nostril loops, UVs, textures, rig, deformation, LOD or production acceptance is claimed. Blender `bpy` scene assembly has not been executed in CI; Unreal remains HOLD.

### 338.4 Season Card Design — 21 × 8 applicability matrix

- PR #246 merged at `a543d8a6d4585849f0b015e29628631021c901b9`.
- `season_edition_register_ss06_ss26.json` now contains an explicit 21-season × eight season-scoped family applicability matrix (168 cells).
- Every cell distinguishes catalogue applicability from actual issuance: `realWorldIssuanceStatus=NOT_VERIFIED`.
- Historical safeguards:
  - CARD_UECL is not applicable before SS21 (2021/22).
  - SS06–SS08 CARD_UEL cells are marked as UEFA Cup predecessor/history review, not silently relabelled UEFA Europa League.
  - CARD_CLUB remains conditional on a sourced club and accurate club-season period.
- Validator now checks canonical year metadata, all 21 season rows, eight unique family slots per row, the 18-family partition and no false issuance claims.
- Exact-head workflow `52706388141` and post-merge workflow `52707495364`: PASS.

### 338.5 Simulation Core & Performance — mixed-density CCD benchmark

- PR #247 remains open at head `b8790b42f0c8908f1d4d6c30fab67155dc5303a6`.
- Extends the diagnostic benchmark with a 22-capsule dense, moving, mixed-height workload, paired convenience-overload and caller-owned workspace runs. Collision tests compare workspace/convenience equivalence across 32 changing geometry/motion combinations.
- A first dense-workload measurement produced a zero checksum because the capsules were vertically separated from the swept sphere. The workload was corrected to align capsule heights with the swept path; the corrected paired checksums match at `-3307.3`.
- GCC Release workflow `52707912696`, job `163122724858`, measured:
  - Sparse: convenience 266 allocations / 7,792 bytes / 26,807.3 ns; reusable workspace 0 / 0 / 23,333.0 ns; checksum `-339.9` for both.
  - Dense: convenience 288 allocations / 8,320 bytes / 40,506.6 ns; reusable workspace 0 / 0 / 36,252.4 ns; checksum `-3307.3` for both.
  - Dense workload median time was about 10.5% lower with workspace reuse; sparse workload about 13.0% lower.
- These are warmed synthetic microbenchmarks, not whole-match performance claims. The scalar/array `new` counter excludes aligned allocations.
- Corrected exact-head CI: GCC and Clang PASS; MSVC was still running at this check. Exact-head artwork workflow `52707912694`: PASS. Do not merge until MSVC passes and mergeability is clean.

### 338.6 Integration and governance

- PRs #244, #245 and #246 are merged. PRs #247 and #248 remain open pending exact-head CI/mergeability.
- Master Handoff is updated through §338; fetch-back verification is required after commit.
- Unreal Engine remains absolute HOLD; Career remains DEFERRED.
- No gameplay defaults, Player DNA, OVR, stamina, physics or competitive-balance values were changed.


## 339. Mixed-density CCD and team coordination merged; exact-head CI reconciliation (2026-12-30)

### 339.1 Simulation Core & Performance — PR #247 merged

- PR #247 merged at `ac9b194e2fe0f178e69951cc304186900a72671d`.
- Corrected dense 22-capsule benchmark exact-head C++ workflow `52707912696`: GCC, Clang and MSVC all PASS. Exact-head artwork workflow `52707912694`: PASS.
- Corrected paired GCC Release benchmark, run `52707912696`, job `163122724858`:
  - Sparse convenience: 266 allocations, 7,792 bytes, 26,807.3 ns median; workspace: 0 allocations, 0 bytes, 23,333.0 ns; checksum `-339.9` both.
  - Dense convenience: 288 allocations, 8,320 bytes, 40,506.6 ns median; workspace: 0 allocations, 0 bytes, 36,252.4 ns; checksum `-3307.3` both.
- Dense workload geometry was corrected after the first attempt had no actual vertical overlap and returned zero checksum. The corrected measurement has matching non-zero paired checksums.
- Both workloads are synthetic, warmed microbenchmarks; aligned allocations are excluded. No whole-match performance claim.

### 339.2 Football AI & Difficulty — PR #248 merged

- PR #248 merged at `1e387225adf867a42a794d124965df41cfd81f9f`.
- Adds bounded deterministic PressTarget/CoverThreat/OfferSupport/RecoverShape signals from local candidate inputs.
- Duplicate press/cover assignments select the highest-scoring source; tie-breaking is deterministic. Press and cover may coexist against the same threat. Signal count is capped by `DifficultyProfile.coordinationSignalBudget`; zero disables output.
- Exact-head C++ workflow `52707778532`: GCC, Clang and MSVC all PASS. Exact-head artwork/contract workflow `52707778523`: PASS.
- This remains a signal allocator, not a complete formation solver or legal-command layer. Formation slots, teammate travel feasibility, goalkeeper/offside/referee policy, communication latency, role hysteresis and scenario harnesses remain open.
- Post-merge workflows `52708333520` (C++) and `52708333465` (artwork) were queued at this check.

### 339.3 Five-workstream integration

1. **Football AI & Difficulty:** perception/belief memory, profile-bounded prediction, pass corridor, upstream MatchPlayerCommand adapter, Carry/Shoot candidates and bounded team-role coordination. Carry/Shoot execution, formation solver and AI scenario acceptance remain incomplete.
2. **Simulation Core & Performance:** sparse and dense accelerated capsule CCD workspace benchmarks now paired and reproducible; geometry-changing equivalence tests added. Performance conclusions remain microbenchmark-scoped.
3. **Character Visual Production:** deterministic Blender base-head blockout generator and mesh sanity tests merged. The generator is not yet executed in Blender CI; no production facial topology/deformation/LOD approval.
4. **Season Card Design:** SS06–SS26 21×8 season-family applicability matrix, all 18 family classifications, historical UEL/UEFA Cup identity and UECL start boundary validated. Annual silhouettes remain concept candidates pending rendered grid/thumbnail/portrait review.
5. **Project Integration:** Master Handoff updated through §339 and fetch-back verification required. Open-PR search returned no open PRs after #247/#248 merge.

### 339.4 Governance

- Unreal Engine remains absolute HOLD; Career remains DEFERRED.
- No gameplay defaults, Player DNA, OVR, physics, stamina or competitive balance values were changed.
- Season-family catalogue slots and artwork/face blockout candidates do not imply real-world content verification, asset rights or production acceptance.


## 340. Carry/Shoot command translation — exact-head validation in progress (2026-12-30)

### 340.1 Football AI & Difficulty — PR #249

- PR #249 `feat(ai): translate Carry and Shoot candidates into MatchPlayerCommand` is open at head `79e8ddb8ea6c036df055e7143b8f54bdd9f3782b`.
- The upstream adapter now distinguishes:
  - **Carry:** requires caller-confirmed actor possession and emits a movement command only; it does not invent a dribble touch or guarantee retained possession.
  - **Shoot:** requires caller-confirmed possession and a caller-supplied `BallFootActionInput` of type Kick; the payload is forwarded unchanged and the actor faces the supplied goal target.
  - **Pass:** now also requires caller-confirmed actor possession, a non-zero target entity and a caller-supplied Pass foot-action payload.
- No impulse, loft, spin, foot geometry, shot power, pass speed or dribble success is synthesized. This is command translation, not referee/rules legality validation.
- Exact-head artwork workflow `52708946119`: PASS. Exact-head C++ workflow `52708946075`: GCC and Clang PASS; MSVC was still in progress at this check. Do not merge until MSVC passes and mergeability is clean.

### 340.2 Post-merge CI reconciliation for PRs #247 and #248

- PR #247 post-merge C++ workflow `52708316985`: GCC, Clang and MSVC PASS; post-merge artwork workflow `52708316947`: PASS.
- PR #248 post-merge C++ workflow `52708333520`: GCC, Clang and MSVC PASS; post-merge artwork workflow `52708333465`: PASS.

### 340.3 Integration state

- PRs #244–#248 are merged. PR #249 is the only known open implementation PR at this check.
- Master Handoff updated through §340; fetch-back verification required after commit.
- Unreal Engine remains absolute HOLD; Career remains DEFERRED.


## 341. Carry/Shoot adapter merged; next acceptance contracts opened (2026-12-30)

### 341.1 Football AI & Difficulty — PR #249 merged

- PR #249 merged at `583920dc010100493a1a3c3fd2b2adfc00b2bb22` (squash), exact expected head `79e8ddb8ea6c036df055e7143b8f54bdd9f3782b`; GitHub reported mergeable=true before merge.
- Exact-head C++ workflow `52708946075`: GCC, Clang and MSVC all PASS. Exact-head artwork workflow `52708946119`: PASS.
- Adapter now maps Carry to movement only when caller confirms possession; Shoot requires caller-confirmed possession and a caller-supplied Kick BallFootActionInput; Pass also requires caller-confirmed possession and a caller-supplied Pass payload. No strike physics, dribble touch, shot power, loft or spin is synthesized.
- Post-merge artwork workflows `52709912237`, `52709943482`, `52709948408`, `52709953838` and `52709962005`: PASS. Post-merge C++ workflow `52709912208` was still in progress at this update; do not record post-merge C++ success until completed.

### 341.2 Four follow-up workstream contracts opened

- PR #250: `docs(ai): define paired AI scenario harness acceptance contract`, head `f85a6a997cdc28c99144c8733b5cec8e39a048bc`. Specifies shared deterministic fixtures for autonomous AI-vs-AI and human-controlled-player modes, common AI pipeline, hidden-state and command invariants, replay trace and eight-level comparison. Implementation and calibrated behavioral thresholds remain outstanding.
- PR #251: `docs(perf): define match-like simulation benchmark matrix`, head `e3e4bc633ba92eec5b4cec1e45d7cea61e823f80`. Defines movement/contact/ball/CCD/mixed 22-player workloads and paired correctness/reporting protocol; no new measurement claimed.
- PR #252: `docs(character): define facial deformation topology acceptance`, head `b3e7efaf642396c6af70dc2e626aa39f46b19455`. Defines facial topology regions, morph compatibility, mesh checks and expression review set; no mesh/deformation acceptance claimed.
- PR #253: `docs(cards): define season card thumbnail acceptance matrix`, head `f507c936b9278911bac407298c6c22194315d711`. Defines four-size/monochrome review across 18 families, annual contour identity, safe areas and diacritic stress tests; no final artwork approval implied.
- Exact-head artwork validation runs: #251 `52710112478`, #252 `52710118822`, #253 `52710123709` were running at this update; #250 run `52710110094` was running. #250 run lookup was performed against the exact head SHA.
- These four are documentation/acceptance contracts, not substitutes for implementation. Do not merge until all required checks complete and mergeability is clean.

### 341.3 Five-workstream status and governance

1. **Football AI & Difficulty:** Carry/Shoot/Pass command translation now merged. Next implementation is the paired AI scenario harness, then formation/role feasibility and behavior calibration. Both AI-vs-AI and human-controlled-player modes must use the same pipeline.
2. **Simulation Core & Performance:** sparse/dense accelerated CCD workspace has measured paired wins with zero counted allocations in warmed workloads. Next is match-like workload coverage; no whole-match performance claim.
3. **Character Visual Production:** deterministic base-head blockout and morph manifest foundations exist. Next is actual facial loop topology and deformation candidates, with engine-independent validation only.
4. **Season Card Design:** SS06–SS26 scope and 21×8 matrix remain intact. Next is rendered evidence at portrait, collection, thumbnail and monochrome sizes; no issuance or asset-rights assumptions.
5. **Project Integration:** this handoff records §341; fetch-back verification must follow the update. PR #249 is merged; #250–#253 are the known open follow-up PRs at this point.

- Unreal Engine remains absolute HOLD. Career remains DEFERRED. No gameplay defaults, Player DNA, OVR, physics, stamina or competitive-balance values changed.


## 342. Match-like benchmark and facial topology contracts integrated (2026-12-30)

### 342.1 PR #251 — benchmark matrix merged

- PR #251 merged at `bd5b760a5007c545d5ca5b8d2fc99192a7c976e5`.
- Exact-head artwork/contract workflow `52710112478` completed PASS. This is validation of the benchmark-plan document in the repository's contract validator, not execution of the future match-like benchmark workloads.
- Contract defines sparse/dense 22-actor movement, contact, ball interaction, CCD and mixed match-slice workloads; paired correctness checks; allocations/bytes/median/p95; reproducibility and reporting. No new performance measurement or whole-match claim.

### 342.2 PR #252 — facial topology contract merged

- PR #252 merged at `d1a603387f663afa2589aecbbd65ab47b3f56f28`.
- Exact-head artwork/contract workflow `52710118822` completed PASS. It validates repository contracts and current face/base-head metadata tests; it does not prove a production facial topology mesh or deformation candidate exists.
- Contract covers eye/lid, brow, cheek/nasolabial, lips/mouth, nostrils, jaw/chin, ears and neck transitions; identity-vs-expression control separation; morph topology compatibility; automated mesh checks; and expression review.

### 342.3 PR #250 and #253 status

- PR #250 AI Scenario Harness Contract remains OPEN at head `f85a6a997cdc28c99144e8733b5cec8e39a048bc`. Its artwork validator run `52710110094` completed PASS. GitHub merge endpoint returned HTTP 409 (head branch modified); despite a transient merge-commit field in connector metadata, authoritative PR state remains open. Do not claim merged. Refresh head/base and retry only after confirming actual PR state.
- PR #253 Season Card Thumbnail Acceptance remains OPEN at head `f507c936b9278911bac407298c6c22194315d711`, mergeable=true at latest metadata refresh. Exact-head artwork workflow `52710123709` completed PASS. A merge attempt was deliberately not made after main advanced; refresh exact head and base before any merge.

### 342.4 Post-merge C++ validation for #249

- Post-merge C++ workflow `52709912208` completed success on all three jobs: GCC, Clang and MSVC.

### 342.5 Five-workstream status

1. **Football AI & Difficulty:** #249 Carry/Shoot/Pass command adapter merged. #250 specifies paired AI-vs-AI and human-controlled-player scenario acceptance; actual scenario harness implementation, formation solver and calibrated behavioral thresholds remain outstanding.
2. **Simulation Core & Performance:** #251 benchmark matrix merged. Existing sparse/dense CCD microbenchmarks remain the only measured results; match-like workload implementation and measurements remain outstanding.
3. **Character Visual Production:** #252 facial topology contract merged. Existing deterministic base-head blockout and morph manifest foundations remain; actual deformation-ready facial loops/mesh and deformation evidence remain outstanding.
4. **Season Card Design:** #253 thumbnail acceptance contract passes validation but remains open. SS06–SS26, 18 family catalogue scope is unchanged; actual multi-size render evidence and human visual acceptance remain outstanding.
5. **Project Integration:** Master Handoff updated through §342; fetch-back verification required. Known open follow-up PRs are #250 and #253. #251/#252 are merged.

- Unreal Engine remains absolute HOLD. Career remains DEFERRED. No gameplay defaults, Player DNA, OVR, physics, stamina or competitive-balance values changed.


## 343. Season Card thumbnail acceptance merged (2026-12-30)

- PR #253 `docs(cards): define season card thumbnail acceptance matrix` merged successfully at `c52e80c8fe3c6033b7ddedcd44f60facf04fe521`, exact head `f507c936b9278911bac407298c6c22194315d711`.
- Exact-head artwork validator workflow `52710123709` completed PASS, including annual silhouette structure, SS06–SS26 register, all 18 family checks, procedural face tests, base-face morph manifest tests, base-head blockout tests and artwork validator unit tests.
- The merged contract requires portrait, collection tile, small thumbnail and monochrome evidence for the paired annual silhouettes. It does not claim visual review has occurred; all render/evidence cells remain NOT_REVIEWED until actual rendered outputs and human disposition are attached.
- PR #250 remains OPEN. Latest refreshed PR metadata reports mergeable=false. A prior merge attempt returned HTTP 409; a merge_commit_sha surfaced transiently in connector metadata but PR state/merged_at still show open/null. Treat PR #250 as unmerged; refresh branch and base before retry. Its exact-head artwork validator workflow `52710110094` completed PASS.
- PR #251 and #252 remain merged at `bd5b760a5007c545d5ca5b8d2fc99192a7c976e5` and `d1a603387f663afa2589aecbbd65ab47b3f56f28` respectively.
- Post-merge PR #249 C++ workflow `52709912208` completed PASS on GCC, Clang and MSVC.

### Five-workstream status after §343

1. **Football AI & Difficulty:** #249 command translation merged. #250 scenario acceptance contract is validated but not merged; actual deterministic scenario runner and scenario behavior implementation remain outstanding.
2. **Simulation Core & Performance:** #251 benchmark matrix merged. Implementation of match-like workloads and collection of measured p95/throughput/checksum evidence remain outstanding.
3. **Character Visual Production:** #252 topology contract merged; existing base-head generator remains a blockout. Actual eyelid/lip loop topology and expression deformation candidates remain outstanding.
4. **Season Card Design:** #253 thumbnail acceptance contract merged. SS06–SS26, 18-family catalogue scope remains unchanged. Actual rendered assets at four sizes, safe-area overlays and human readability review remain outstanding.
5. **Project Integration:** Master Handoff updated through §343; fetch-back verification required. PR #250 is the known open follow-up from this batch.

- Unreal Engine remains absolute HOLD. Career remains DEFERRED. No gameplay defaults, Player DNA, OVR, physics, stamina or competitive-balance values changed.


## 344. Four executable workstream utilities merged with per-stream CI (2026-12-30)

### 344.1 CI workflow and test correction history

- Added `.github/workflows/workstream-acceptance.yml` on main at commit `52a45a073aa491ac1ee07cef6555cae38427297b`, then included the workflow in each feature branch so pull-request runs exercised the new utilities.
- Initial CI caught two real test harness defects: benchmark test fixture used a shallow copy so nested workload mutation affected both sides; fixed with deep copies. Season Card matrix initially nested editions while validator expected flat family-edition rows; fixed generator to emit exactly 18 rows (9 families × 2 editions).
- Workflow was corrected to isolate each test suite and skip only when its corresponding source directory/file is absent from a given PR merge checkout. Do not conceal actual failures; each relevant job ran on the PR that introduced its utility.

### 344.2 PR #254 — deterministic AI scenario trace runner merged

- Merge commit `ae9a19f2d358affcd1551c142f394d2f26c31fb0`.
- Exact-head `Workstream Acceptance Utilities` run `52711610376`: AI scenario, benchmark evidence, facial topology and Season Card matrix jobs all PASS. Artwork validator `52711610325`: PASS.
- Adds a deterministic SHA-256 trace digest and validator for paired autonomous AI-vs-AI / human-controlled-actor traces, hidden-state leak detection, confidence range, rejected-command application, duplicate exclusive PRESS target, human actor ownership and AI teammate activity.
- Important limitation: validates recorded traces and authored invariants; it is not a football simulation, AI behavior generator, or proof of match intelligence. Scenario fixtures and behavioral thresholds still require real integration and calibration.

### 344.3 PR #255 — paired benchmark evidence validator merged

- Merge commit `d205730ed0fc64438ebb9b5b029d5c6ee9d606f1`.
- Exact-head utility CI run `52711692722`: all four workstream utility jobs PASS. Artwork validator `52711692769`: PASS.
- Validates benchmark report schema, compiler/runner/commit/workflow provenance, finite nonnegative metrics, paired workload parameter equality and exact checksum equality. Regression tests caught and corrected a shallow-copy fixture defect.
- No new match-like benchmark measurement is claimed; workload execution and measurements remain follow-up.

### 344.4 PR #256 — facial loop topology study generator merged

- Merge commit `f3c0342a1bbe7467b7661dbb0b44cef17ec2300e`.
- Exact-head utility CI run `52711622059`: all four jobs PASS. Artwork validator `52711622062`: PASS.
- Adds deterministic disconnected quad-loop patches for left eye, right eye and mouth. Candidate is explicitly `HOLD_FOR_EVIDENCE`; these patches are not connected to the head, not production topology, not deformation-tested, and not accepted for production.

### 344.5 PR #257 — four-size Season Card evidence matrix merged

- Merge commit `b65eda4af19079d2a66d8def4b9e365d3583a4c5`.
- Exact-head utility CI run `52711763320`: all four jobs PASS. Artwork validator `52711763249`: PASS.
- Generates exactly 18 family-edition rows (9 families × SS26/27 and SS27/28), each with portrait, collection tile, small thumbnail and monochrome silhouette evidence slots. All remain `NOT_REVIEWED` until actual render path, SHA-256 and reviewer disposition are recorded. This does not itself render or approve card art.

### 344.6 Five-workstream status and remaining work

1. **Football AI & Difficulty:** #249 command adapter and #254 trace validator merged. Actual scenario production/fixture capture from live FootballSimCore, AI-vs-AI and human-controlled gameplay runs, formation solver and calibrated difficulty comparisons remain outstanding. #250 documentation contract remains open and currently has stale base/mergeability issue; do not treat as merged.
2. **Simulation Core & Performance:** #251 benchmark matrix and #255 evidence validator merged. Actual mixed 22-player/contact/ball/CCD workload and new paired performance data remain outstanding. Prior sparse/dense CCD workspace measurements remain scoped to their measured microbenchmarks.
3. **Character Visual Production:** #252 topology contract and #256 disconnected eye/mouth loop study generator merged. Next is integration into a connected head topology, deformation tests and artist review. No production facial mesh accepted.
4. **Season Card Design:** #253 thumbnail contract and #257 four-size evidence matrix merged. Catalogue remains SS06–SS26 with 18 families; all render evidence is NOT_REVIEWED. Need actual family/edition renders and human readability review; no inference of historical issuance or rights.
5. **Project Integration:** this handoff is updated through §344; verify exact blob on main after write. Four implementation/utility PRs #254–#257 are merged with their exact-head CI recorded above. #250 remains open; refresh base/mergeability before retry.

- Unreal Engine remains absolute HOLD. Career remains DEFERRED. No gameplay defaults, Player DNA, OVR, physics, stamina or competitive-balance values changed.


## 345. Post-merge CI reconciliation for workstream utilities (2026-12-30)

- PR #254 merge `ae9a19f2d358affcd1551c142f394d2f26c31fb0`: post-merge utility workflow `52711809752` all four jobs PASS; artwork validator `52711809106` PASS.
- PR #255 merge `d205730ed0fc64438ebb9b5b029d5c6ee9d606f1`: post-merge utility workflow `52711863680` all four jobs PASS; artwork validator `52711863645` PASS.
- PR #256 merge `f3c0342a1bbe7467b7661dbb0b44cef17ec2300e`: post-merge utility workflow `52711891127` all four jobs PASS; artwork validator `52711891140` PASS.
- PR #257 merge `b65eda4af19079d2a66d8def4b9e365d3583a4c5`: post-merge utility workflow `52711911835` all four jobs PASS; artwork validator `52711911837` PASS, including SS06–SS26 register, annual silhouettes, face manifest and base-head tests.
- PR #250 remains OPEN and mergeable=false on stale base SHA `583920dc010100493a1a3c3fd2b2adfc00b2bb22`; do not infer merge from its transient merge_commit_sha metadata. It is superseded in implementation coverage by #254's trace runner but its contract may still be useful; refresh/sync before any decision to merge or close.
- Main handoff is now through §345. No claim that AI behavior is human-like, match-like benchmark measurements exist, facial topology is production-ready, or Season Card renders have been visually accepted.


## 346. AI paired live pipeline integration and repository design-tree consolidation (2026-12-30)

### 346.1 PR #250 — AI Scenario Harness Contract merged
- PR #250 merged at `cecfda210e9f99dabe827b7cc7329f5fa7d15cb9`; expected head `f85a6a997cdc28c99144c8733b5cec8e39a048bc`.
- The contract remains an acceptance specification for observer-limited paired AI-vs-AI and human-controlled-actor modes. It does not itself prove football intelligence or calibrated difficulty behavior.

### 346.2 PR #258 — Design directory case consolidation merged
- PR #258 merged at `e483a84362124147264310ba30888a5b7ce1ba2c`.
- Recursive tree audit found exactly one file in lowercase `design/`: `design/card_seasons/card_design_tokens.v1.json`. It was moved byte-for-byte to `Design/SeasonCards/card_design_tokens.v1.json`; the lowercase tree is removed.
- Exact-head artwork validation checks `52712937125` and `52712956452` completed PASS. No gameplay/runtime data changed.

### 346.3 PR #259 — Paired live AI pipeline integration tests merged
- PR #259 merged at `3bb71c1d2f7bcfec8e56db80acf64a3ff8bc0c5f`; exact head `4fa0077d5f0bb4fdca3a7786acfd5bf63f8cc8cc`.
- Exact-head C++ workflow `52713245018`: GCC, Clang and MSVC jobs PASS; GCC/Clang CTest and MSVC tests PASS. Exact-head artwork validation `52713245009` PASS.
- Adds `Tests/FootballSimCore/FootballAiPipelineIntegrationTests.cpp`, registered in CMake. It executes the real PerceptionSensor -> PerceptionMemory -> EntityPredictor -> FootballDecision -> TeamCoordination -> FootballCommandAdapter -> MatchRuntime path in paired autonomous and human-controlled-actor scenarios, checks deterministic results, confidence preservation, coordination output and AI teammate activity.
- Scope limitation: this is a deterministic scripted integration scenario with two actively controlled actors and a 22-player MatchRuntime roster, not a complete 22-agent tactical match generator, not full scenario coverage, and not evidence of human-like intelligence. Further scenario generation, occlusion/scan cadence variation, formation behavior and behavioral metrics remain outstanding.
- Post-merge workflows on main: C++ run `52713690850` and artwork validation run `52713690990` were in progress at the time of this handoff update; reconcile their final outcomes before declaring post-merge CI complete.

### 346.4 Five-workstream status and immediate follow-up
1. **Football AI & Difficulty:** live paired pipeline now has one integration test through MatchRuntime. Next: generate multi-actor deterministic scenario sets, include scan/occlusion and stale-belief variation, record behavioral metrics (support spacing, pass quality, press/cover assignment, idle duration), then compare the same scenarios across all eight profiles without inventing numeric thresholds.
2. **Simulation Core & Performance:** existing 22-player MatchRuntime benchmark advances 120 fixed steps but starts the ball far from players and sends no commands. This is not a mixed contact workload. Upgrade the benchmark to use 22 explicit movement commands, controlled ball/player proximity, contacts, trajectory and possession outputs, paired checksums and median/p95/allocation reporting before making full-match performance claims.
3. **Character Visual Production:** base head remains a loft blockout with separate proxy volumes; facial loop patches remain disconnected and held. Next: produce a connected head topology candidate with eye/lid and mouth loops, verify manifold edge flow and deformation behavior outside Unreal; do not claim production acceptance yet.
4. **Season Card Design:** lowercase token file is now consolidated under `Design/SeasonCards/`. Existing 18 family-edition rows × four evidence sizes remain NOT_REVIEWED. Next: actual rendered family-edition card-face candidates, safe-area checks and small-size/monochrome review; keep non-rectangular silhouettes and annual signatures distinct.
5. **Project Integration:** #250, #258 and #259 merged. Continue design-tree path/reference audit and prepare the engine-agnostic adapter boundary; Unreal Engine 5.9 remains HOLD and no UE build/project/runtime work is authorized.

- No gameplay defaults, DifficultyProfile numeric presets, Player DNA, OVR, physics, stamina or competitive-balance values were changed. Career remains DEFERRED.


## 347. Five-workstream implementation progress and integration-ready presentation boundary (2026-12-30)

### 347.1 Football AI & Difficulty — PR #259 merged
- Merge commit: `3bb71c1d2f7bcfec8e56db80acf64a3ff8bc0c5f`; exact head: `4fa0077d5f0bb4fdca3a7786acfd5bf63f8cc8cc`.
- Exact-head C++ workflow `52713245018`: GCC, Clang and MSVC PASS; GCC/Clang CTest and MSVC tests PASS. Artwork validator `52713245009` PASS.
- Adds a C++ paired integration scenario connecting PerceptionSensor -> PerceptionMemory -> EntityPredictor -> FootballDecision -> TeamCoordination -> FootballCommandAdapter -> MatchRuntime, for autonomous AI and human-controlled actor modes. It checks deterministic replay, confidence preservation, coordination output and AI teammate command activity.
- Post-merge C++ workflow `52713690850` and artwork validation `52713690990` completed PASS on main.
- Limit: two actively controlled fixture actors in a 22-player MatchRuntime roster; not a complete 22-agent tactical match, not full scan/occlusion coverage, and not proof of human-like football intelligence. Eight-level comparative behavioral evaluation remains outstanding.

### 347.2 Simulation Core & Performance — PR #261 merged
- Merge commit: `e6810bb3b60583d0eedcdf2da48235c2ada01483`; final exact head: `b9e1ae0614ab95794ebb61d8094d92045ab05b63`.
- Final exact-head C++ workflow `52714824978`: GCC, Clang and MSVC PASS. Exact-head artwork validators also PASS.
- Benchmark now executes a deterministic one-fixed-tick MatchRuntime workload with 22 roster players, 22 explicit movement commands and one controlled moving ball/player contact. Gravity is disabled for this isolated repeatable contact tick; the benchmark is not a two-second or full-match workload.
- GCC 15.2 / Ubuntu 26.04 measurement from the successful benchmark run:
  - Median: `54,287.6 ns/substep`; min: `54,088.2 ns`; nearest-rank p95 from five samples: `54,313.0 ns`.
  - `14` scalar/array allocations and `22,504` bytes per call.
  - `1.0` contact event and `2.0` trajectory segments per call; checksum `15083.3`.
- These numbers describe this one-tick diagnostic workload only. They must not be represented as full-match throughput or a performance gate.
- Post-merge C++ workflow `52715262113`: GCC and Clang PASS; MSVC was still in progress at this handoff update. Reconcile the final MSVC result before declaring post-merge CI complete.

### 347.3 Character Visual Production — PR #262 merged
- Merge commit: `0897a52b6f684e8d2aafeaaa1c6a7a02618b9838`; exact head: `195dbfa256b2cff075f0cb25a15379e8600807b5`.
- Strengthens the Blender-independent facial loop study validator with finite-coordinate, quad integrity, winding consistency, connected-patch, manifold-edge and two-boundary-loop checks; adds regression tests for invalid geometry.
- Exact-head Workstream Acceptance Utilities workflow `52714238608`: all four jobs PASS. Exact-head artwork validation `52714238623` PASS. Post-merge runs `52714379006`, `52714379036` and `52714494971` PASS.
- Eye and mouth patches remain disconnected topology studies with `HOLD_FOR_EVIDENCE`. This is stronger validation, not a connected production head, not eyelid/lip deformation evidence, and not production asset acceptance.

### 347.4 Season Card Design — PR #263 merged
- Merge commit: `697be82ac5eac8dbdc1bf77bc24e59eaa34ce4ee`; exact head: `93fe7aeb4c266bfe13f62b2e45bd32f53f545fe2`.
- Adds an editable SVG board generator for 18 annual card-face layout candidates: nine families × SS 26/27 and SS 27/28. Uses the existing non-rectangular contours and family motifs, adds neutral portrait/name/rating placeholders, and introduces no rectangular card frames or fabricated player values.
- All candidates remain `NOT_REVIEWED`; the board is uploaded as a short-lived CI artifact for visual review. Exact-head artwork validations `52714647408` and `52714680417` PASS; the latter confirms candidate board generation, tests and artifact upload. Post-merge artwork runs `52714897720` and `52714986829` PASS.
- The 72 slots in the four-size evidence matrix remain `NOT_REVIEWED`; this candidate board does not constitute final artwork, real player portrait integration or human visual acceptance.

### 347.5 Project Integration — PR #264 merged
- Merge commit: `33348efbe2a7cc59e5f89ad2e39fa610100aa38b`; exact head: `4fa4826d5fb6ed8df6f210bfa3d4e894bd3e1344`.
- Adds `PresentationSnapshot.h/.cpp`: a value-only, engine-agnostic boundary copied from authoritative MatchState, sorted by player ID and containing no mutable simulation handles.
- Adds interpolation for player/ball pose and velocity, shortest-arc heading interpolation, and discrete possession sampling from the newer snapshot. Validates 22-player roster identity/team counts, finite state, ball identity, monotonic time and interpolation alpha.
- Exact-head C++ workflow `52715177255`: GCC, Clang and MSVC PASS; exact-head artwork validation `52715177211` PASS.
- Post-merge C++ workflow `52715592119` and artwork validation `52715592165` were queued at this handoff update; reconcile their final outcomes.
- This prepares a future engine adapter without introducing Unreal headers or touching the UE project. Simulation remains authoritative and Presentation remains read-only.

### 347.6 Repository and project control
- PR #250 (AI scenario acceptance contract), #258 (Design/design case consolidation), #259, #260 (Master Handoff §346), #261, #262 and #263 are merged; #264 is now merged.
- GitHub open-PR search returned zero open PRs immediately after #264 merge. Recheck before any subsequent integration work.
- The only lowercase `design/` file was moved byte-for-byte into `Design/SeasonCards/` under PR #258; the lowercase tree is gone.
- All five workstreams advanced in this cycle. No gameplay defaults, numeric DifficultyProfile presets, Player DNA, OVR, stamina, physics defaults or competitive-balance values were changed. Career remains DEFERRED.
- Unreal Engine 5.9 remains HOLD. No UE project/config edits, builds, editor sessions, Play sessions or runtime tests were performed.


## 348. Gate A preparation, 22-agent AI integration and five-workstream continuation (2026-12-30)

### 348.1 Project integration — PRs #267 and #270 merged
- PR #267 merged at `eb5143aa1b5a1a6d22ffe613a7664ad11b0e2a3a`; exact reviewed head `5db9cc74544d8d56780c74df0efb215dfe75efe8`.
- Adds engine-agnostic `EngineAdapterContract`: explicit identity X/Y/Z mapping, caller-supplied scale and origin, inverse position/velocity conversion, heading convention, tick-bound Human/AI command envelope, validation statuses and pure fixed-step frame planning with bounded catch-up and retained backlog.
- Adds portable round-trip, command identity/tick/ownership and frame-planner tests. Also extends 22-player replay to 600 fixed ticks / 10 seconds with periodic 22-player snapshots, all 22 player commands and repeated authoritative checksum comparison.
- Exact-head GCC, Clang and MSVC all PASS. First post-merge MSVC attempt failed in vcpkg `z-applocal` because a file was temporarily in use by another process; rerunning failed jobs completed PASS. Post-merge artwork validation PASS.
- PR #270 merged at `36002af4a293cf353163ca064f93f73aa059b47b`; exact head `7c361ba05ae093faadcecfda2ac03c6c8a3c4024`. Adds regression proof that interpolation does not mutate previous/current snapshots and that mutating the returned value cannot write back. Exact-head GCC, Clang and MSVC PASS; artwork validation PASS.
- Remaining integration boundary: the current coordinate profile explicitly uses identity X/Y/Z axes, scale and origin, but the final UE-facing axis/handedness/unit convention still requires a signed adapter review. Actual UE command queue/acknowledgement and no-double-simulation runtime evidence belong to Gate B.

### 348.2 Football AI & Difficulty — PR #268 merged
- PR #268 merged at `e689bf0281db86e010ee3289e5ebb84bfba3a310`; exact head `8fc597ced5bba7dcc6f8e9b2e0115a6e77ebb877`.
- Adds a deterministic 22-agent scenario through the existing shared pipeline: PerceptionSensor → PerceptionMemory → FootballDecision → TeamCoordination → FootballCommandAdapter → MatchRuntime.
- Each agent receives an observer-limited set of 21 other entities, exercising 462 observer-target belief relationships. Every actor generates candidates and a command; team coordination checks unique press assignments; MatchRuntime executes the 22 commands. Repeated runs compare workload counts and authoritative state checksum.
- Exact-head GCC, Clang, MSVC and artwork validation PASS. Post-merge C++ workflow `52719429876` all three compiler jobs PASS; post-merge artwork validation `52719429879` PASS.
- Scope: one fixed tick, not a complete 90-minute match, not broad scenario coverage and not evidence of human-like intelligence. Scan cadence variation, occlusion stress, formation/role behavior, long-horizon tactical evaluation and eight-level behavioral comparison remain outstanding.

### 348.3 Season Card Design — PR #269 merged
- PR #269 merged at `81e3a0c741aece1fa273abdee166bde80e3c3050`; exact head `5f950e29419c2296025816175ec5e3c3c6f080a9`.
- Adds an editable SVG four-size scale-preview board for 18 family-edition candidates × four sizes (72 slots): portrait, collection tile, small thumbnail and monochrome outer silhouette.
- Monochrome previews contain only the non-rectangular outer contour, without identity/portrait/rating decoration. Artwork CI builds, validates and uploads the preview.
- Exact-head and post-merge artwork validation PASS. All 72 slots remain NOT_REVIEWED. This is a vector scale-preview board, not rasterized device-size evidence, final artwork or human visual acceptance. The existing evidence matrix still requires real render paths, SHA-256 and reviewer dispositions.

### 348.4 Character Visual Production — PR #271 in progress
- PR #271 adds `build_integrated_face_surface_mesh()`: a deterministic 37-ring × 64-segment continuous closed head surface with analytic relief for orbital recesses, brows, cheeks, nose bridge/tip, mouth and chin.
- Adds Blender-independent checks for deterministic geometry, one connected closed manifold, bilateral symmetry and directional relief. The candidate is a separately toggleable Blender object; original base-head blockout and proxy volumes remain intact.
- Initial artwork CI detected a literal escaped-newline syntax error in the new test import. The next run then exposed two additional issues: the sculpted vertex array omitted the two loft pole vertices, and the test expected an incorrect face count. Both were corrected; exact head `7e49fb7f4720a3ddba48ea7a7b0a9f421bdeee65` passed artwork CI run `52720648183`. PR #271 merged at `7c0bb22699c86e571d44294da18812bdc550072f`.
- Scope: connected surface-relief study only, not production facial topology. True eyelid/lip/nostril loops, deformation tests, UVs, materials, rig, corrective shapes, LOD and visual acceptance remain outstanding. No facial scan is required or assumed.

### 348.5 Unreal Vertical Slice — Gate A evidence and current decision
- Gate A evidence ledger refreshed in `docs/UNREAL_VERTICAL_SLICE_INTEGRATION_READINESS_GATE_V0_1_2026-12-30.md`.
- IR-01, IR-02, IR-03, IR-04, IR-06, IR-07, IR-08 and IR-09 have portable implementation/test evidence. IR-10 is met at the design/portable-contract level; Gate B must still verify no double simulation in UE runtime.
- IR-05 remains PARTIAL: portable identity-axis/scale/origin round-trip exists, but the final UE-facing axis, handedness, units and rotation convention require signed adapter review.
- Gate A remains CLOSED pending that coordinate-convention review and Project Control review of the full evidence set. UE 5.9 remains HOLD. No UBT/UHT, UE build, Editor, Play, packaged runtime or UE-specific tests were run.
- Passing Gate A will authorize only a controlled UE vertical slice experiment, not full gameplay/product acceptance.

### 348.6 Five-workstream status and next work
1. **Football AI & Difficulty:** 22-agent shared pipeline executes deterministically for one tick; PR #273 now adds a one-second/60-tick scan-cadence, FOV/occlusion and stale-belief scenario (open, CI pending at this handoff). Next: off-ball spacing, pass lane/receiver choices, pressing/cover and human-owned actor arbitration; then paired eight-level behavioral comparison without changing numeric defaults prematurely.
2. **Simulation Core & Performance:** 10-second deterministic 22-player replay and one-tick mixed contact benchmark are separate evidence. Next: sustained 22-player workload with moving ball/contact/trajectory/possession, reproducible state checksums and median/p95/allocation reporting; do not equate current replay with full-match performance.
3. **Character Visual Production:** connected surface relief study is pending CI; next: refine facial topology into actual eye/lid and lip loops, then deformation tests on a connected head. Do not promote analytic surface relief to production topology.
4. **Season Card Design:** 72-slot vector preview now exists; next: inspect generated artifact, create actual render evidence at target sizes, validate safe areas and monochrome recognition, attach hashes and human review dispositions. All current candidates remain NOT_REVIEWED.
5. **Project Integration:** snapshot, adapter contracts and deterministic replay are in main. Next: finalize signed Core-to-UE coordinate convention and adapter mapping contract, then re-evaluate Gate A. Do not touch UE while HOLD remains.

- No gameplay defaults, numeric DifficultyProfile presets, Player DNA, OVR, stamina, physics defaults or competitive-balance values changed. Career remains DEFERRED.


## 349. Multi-tick 22-agent perception-limited AI scenario (2026-12-30)

- PR #273 merged at `2ad2375d46d1dbbaf3dc7cefcca69f1aa13dc0cf`; exact-head C++ workflow `52721072135` and post-merge C++ workflow `52721594477` all three compiler jobs PASS. Exact-head artwork validation `52721072171` and post-merge artwork validation `52721594731` PASS.
- Adds a deterministic 1-second / 60-fixed-tick scenario with 22 agents, per-agent 0.25-second PerceptionScanScheduler cadence, 270-degree field of view, range filtering, circle occlusion, PerceptionMemory updates on scan and non-scan ticks, stale-belief retention/decay, FootballDecision, TeamCoordination, command translation and MatchRuntime.
- Checks four scans per agent during the one-second window, observer-target filtering, stale beliefs between scans, continuous decision generation between scans, movement by at least 16 actors, and identical repeated authoritative checksums/workload counts.
- Uses one Level4 fixture profile only to exercise scan scheduling; no eight-level numeric presets or difficulty calibration are asserted.
- Scope: one-second deterministic integration scenario, not a full match or human-like football intelligence acceptance. No gameplay defaults, physics tuning or UE work changed.


## 350. Sustained 22-player contact replay, AI scan cadence and artwork contrast review (2026-12-30)

### 350.1 Simulation Core — PR #278 merged
- PR #278 merged at `3dae03ae1e8a04b4f04e38841a643365d7a2587f`; exact head `bb6431ab75355917f6e19fd5342d8f0acabcf2b8`.
- Adds a deterministic 10-second / 600-fixed-tick MatchRuntime scenario with 22 players, 22 movement commands per tick and a moving ball starting on a controlled player-contact path.
- Captures authoritative contact events, ball trajectory segments, ten periodic 22-player presentation snapshots and final state checksum; replays twice and compares final checksum and workload counts.
- Exact-head C++ workflow `52722589784`: GCC, Clang and MSVC PASS. Exact-head artwork validation `52722589825` PASS.
- Post-merge C++ workflow `52723154559`: GCC, Clang and MSVC all PASS. Post-merge artwork validation `52723154566` PASS.
- Gravity is disabled to isolate a deterministic moving-ball contact path. This is a 10-second integration replay, not a full 90-minute match, not calibrated full-match physics and not a performance benchmark.
- Earlier duplicate PRs #274 and #277 were closed as superseded by #278; no implementation was discarded.

### 350.2 Football AI & Difficulty — PR #273 merged
- PR #273 merged at `2ad2375d46d1dbbaf3dc7cefcca69f1aa13dc0cf`; exact head `ea466c14bc299b289d4b16474dba4c9799acdfe6`.
- Adds a deterministic one-second / 60-fixed-tick 22-agent scenario with per-agent 0.25-second perception scan cadence, 270-degree FOV, range filtering, circle occlusion, memory updates between scans, stale-belief retention/decay, candidate generation, team coordination and MatchRuntime command execution.
- Checks four scans per agent, observer-target filtering, stale beliefs between scans, decisions between scans, movement by at least 16 actors and identical replay checksums/workload counts.
- Exact-head and post-merge C++ workflows `52721072135` and `52721594477`: GCC, Clang and MSVC PASS. Exact-head and post-merge artwork validations `52721072171` and `52721594731` PASS.
- Uses one Level4 fixture profile only; no eight-level numeric preset or difficulty calibration is asserted. One-second scenario, not a full match or human-like intelligence acceptance.

### 350.3 Project Integration — PR #275 merged
- PR #275 merged at `357dde95645190606c849dc486b7e0f2ca7cd70c`; exact head `d43dff492b3e2477cc4ca75bddef1f67c6bb7122`.
- Adds invalid command-owner, zero target-tick and zero player-identity rejection tests.
- Adds a 5-second jittered render-delta sequence and verifies 40 fixed simulation ticks execute while elapsed render time equals executed fixed time plus retained backlog.
- Exact-head C++ workflow `52721935557` and post-merge C++ workflow `52722478891`: GCC, Clang and MSVC PASS. Exact-head and post-merge artwork validations `52721935624` and `52722551260` PASS.
- This strengthens the portable contract; no UE host queue/acknowledgement or runtime adapter has been implemented.

### 350.4 Season Card Design — PR #279 merged after artifact inspection
- PR #279 merged at `76c4768ae79fc188ddd2f25cf2ca8902ef64aa2c`; exact head `3e13084a028b939491398a17afdb8ffce613bd37`.
- Inspection of the generated four-size SVG preview revealed low contrast in the monochrome column. The silhouette preview is now a solid dark outer contour against the light board background; tests enforce fill/stroke contrast and ensure no identity decoration appears in silhouette cells.
- Exact-head artwork validation `52723101861` PASS; post-merge artwork validation `52723263511` PASS.
- CI artifact `season-card-four-size-visual-review-board` was regenerated. The 72 slots remain NOT_REVIEWED. This remains vector scale-preview only, not raster device evidence or human visual acceptance.

### 350.5 Core-to-Unreal coordinate convention proposal — PR #287 open
- PR #287 records proposed Core X/Y/Z ↔ UE X/Y/Z identity mapping, metre-to-centimetre scale, caller-supplied origin and heading-to-yaw conversion.
- Proposal document: `docs/CORE_TO_UNREAL_COORDINATE_CONVENTION_PROPOSAL_V0_1_2026-12-30.md`.
- The proposal distinguishes code evidence from inferred conventions and explicitly requires owner sign-off for linear units, axes, identity mapping, pitch-centred origin and yaw sign after UE verification.
- No owner approval is assumed. Gate A IR-05 remains PARTIAL; UE 5.9 remains HOLD. The proposal does not authorize UE builds/editor/Play/runtime work.

### 350.6 Five-workstream status
1. **Football AI & Difficulty:** 22-agent one-tick and one-second scan/occlusion scenarios now exist. Next: longer tactical sequences, role/shape/support/press-cover behavior metrics, human-owned actor arbitration and paired eight-level behavioral comparison without inventing final difficulty values.
2. **Simulation Core & Performance:** deterministic 10-second 22-player replay now includes a moving ball and contact/trajectory evidence. Next: longer mixed workload, possession/foot-action scenarios, allocations and latency under a declared multi-minute workload; current replay is not full-match performance.
3. **Character Visual Production:** PR #271 integrated continuous surface relief into a closed connected head study. Next: true eyelid/lip/nostril topology loops and deformation tests on connected topology; production quality remains unaccepted.
4. **Season Card Design:** 72-slot four-size preview now has high-contrast monochrome silhouettes. Next: human review, actual target-size raster renders, safe-area checks and evidence hashes; all candidate slots remain NOT_REVIEWED.
5. **Project Integration:** snapshot/interpolation, command/tick/owner and fixed-step jitter contracts are tested. Next: owner sign-off of coordinate convention, then Project Control re-evaluation of Gate A. Do not touch UE until Gate A is explicitly opened.

- No gameplay defaults, numeric DifficultyProfile presets, Player DNA, OVR, stamina, physics defaults or competitive-balance values changed. Career remains DEFERRED.


## 351. 22-agent human-control integration and inspectable character surface study (2026-12-30)

### 351.1 Football AI & Difficulty — PR #282 merged
- PR #282 merged at `a12eedbbbc75ad04334c8ec8fa1ee49f66bc8e61`; exact head `99b3a29a1101e1b11baf619a7deff563666ed24d`.
- Adds a deterministic 1-second / 60-fixed-tick 22-player scenario with one Human-owned actor and 21 AI-owned teammates/opponents.
- The human actor bypasses autonomous FootballDecision; all other agents use PerceptionSensor/Memory, candidate generation, TeamCoordination and command translation. All 21 AI agents retain a belief about the human-controlled actor.
- Every tick carries 22 unique commands through the same tick-bound envelope, with one Human owner and 21 AI owners. The human actor is not overwritten by AI.
- Exact-head C++ workflow `52724236582`: GCC, Clang and MSVC PASS. The first post-merge C++ run `52724826130` encountered a transient Boost/vcpkg HTTP 503 on MSVC; rerunning the failed job completed PASS. Post-merge artwork validation `52725275280` PASS.
- Scope: one-second scenario, not a full match or human-like intelligence acceptance. Uses one Level4 fixture profile only; no difficulty presets are calibrated.

### 351.2 Character Visual Production — PRs #283–#285 merged
- PR #283 merged at `c8dfd1ba931afee91b6bfc7fd7031fc2dc5516ff`; exact head `ce246c51b18a2b88e1c0199845241151fcb5f04c`.
  - Adds a Blender-independent OBJ + JSON exporter for `PL_IntegratedFaceSurface_Study_CANDIDATE`.
  - The artifact contains one review candidate with topology counts/types, bounds and explicit NOT_REVIEWED / not-production-accepted metadata.
  - Exact-head artwork validation `52724608809` PASS; post-merge artwork validation `52724732014` PASS.
- PR #284 merged at `88fbf550b7591e40633efe3c56dc9a47f779fb7a`; exact head `7cc602d1540e84fbdf5fb59411a5579d4942bcee`.
  - Corrects base/integrated head face winding to outward normals and positive signed volume.
  - Adds signed-volume tests and records orientation in the OBJ manifest.
  - Exact-head artwork validation `52725445178` PASS; post-merge artwork validation `52725595884` PASS.
- PR #285 merged at `e08a6abfc4310bb418148035d70652666ec5753b`; exact head `27d56549bf1287f82745d4ee78c70f8283becd41`.
  - Refines orbital rim/recess, brow, cheek, nose bridge/tip, nasal ala/nostril recess, upper/lower lip and mouth-groove relief.
  - Adds directional landmark tests while retaining bilateral symmetry, one connected closed mesh and outward winding.
  - Exact-head artwork validation `52726882006` PASS; post-merge artwork validation `52727000754` PASS.
- The latest OBJ artifact was downloaded and inspected: 2,370 vertices, 2,432 source faces (triangulated by the inspection loader), one connected component, watertight, consistent winding and positive signed volume. A front/three-quarter/profile shaded review shows early orbital, nose and mouth relief.
- Strict limitation: this remains a parametric surface-relief/blockout study. It has no true eyelid rim loops, lip-border loops, nostril openings, oral cavity, deformation/corrective-shape evidence, UVs, skin materials, rig, LOD or production acceptance. It is not a final human face. All candidate status remains NOT_REVIEWED.

### 351.3 Integration and remaining owner decision
- PR #289 was approved by the Project Owner and merged at `c2d2c56d865ae0bd88e2c7011eecfaaffc09debb`; the approved convention is recorded in `docs/CORE_TO_UNREAL_COORDINATE_CONVENTION_PROPOSAL_V0_1_2026-12-30.md` (Approved v1.0).
- PR #292 merged at `1c280540861e7e2be66d6e48f425c93d3e64b7f2`; it records the owner decision in the Integration Readiness Gate and `docs/PROJECT_CONTROL_COORDINATE_APPROVAL_ADDENDUM_2026-12-30.md`.
- Approved: Core metres; +X pitch length, +Y pitch width, +Z up; identity mapping to Unreal X/Y/Z without reflection; 100 Unreal cm per Core metre; pitch-centred recommended origin with caller-supplied adapter offset; same-sign yaw as a provisional rule.
- Gate A IR-05 is MET at owner-decision/design-contract level. Gate A overall remains CLOSED pending Project Control review of the full evidence set. Gate B is NOT_RUN; actual Unreal basis/origin/scale/cardinal-yaw behavior remains unverified.
- UE 5.9 remains HOLD. Owner approval does not authorize build, UBT/UHT, Editor, Play, packaged runtime, UE-specific tests or Unreal project/source/config changes. A separate explicit owner instruction is required to resume UE work.

### 351.4 Five-workstream next steps
1. **Football AI & Difficulty:** continue from 22-agent autonomous, scan/occlusion and human-owned actor scenarios toward longer multi-phase tactical sequences, spacing/shape, pass choice, press/cover, role behavior and human-command arbitration. Then build paired eight-level behavioral comparison without inventing numeric defaults.
2. **Simulation Core & Performance:** continue from deterministic 10-second moving-ball/contact replay toward longer declared workloads with possession changes, multiple contacts, kick/pass/trap actions, trajectory and CCD stress, allocation and latency reporting. Current replay is not full-match performance.
3. **Character Visual Production:** move from analytic relief to actual connected eye/lid/lip/nostril topology, then test deformation and corrective shapes. Retain artist-authored facial refinement; no facial scan assumed.
4. **Season Card Design:** continue human review and actual raster evidence at target sizes, safe-area checks and silhouette recognition. All 72 preview slots remain NOT_REVIEWED.
5. **Project Integration:** obtain owner sign-off for coordinate convention; then Project Control re-evaluates Gate A. Do not enter UE while HOLD remains.

- No gameplay defaults, numeric DifficultyProfile presets, Player DNA, OVR, stamina, physics defaults or competitive-balance values changed. Career remains DEFERRED.


## 352. Owner-approved Core-to-Unreal coordinate convention (2026-12-30)

### 352.1 Project Integration — PRs #289 and #292 merged
- The Project Owner explicitly approved the Core-to-Unreal coordinate convention. PR #289 merged at `c2d2c56d865ae0bd88e2c7011eecfaaffc09debb`; PR #292 merged at `1c280540861e7e2be66d6e48f425c93d3e64b7f2`.
- Approved contract: Core linear unit metre; Unreal linear unit centimetre; 100 cm per Core metre; Core +X pitch length, +Y pitch width, +Z up; identity X/Y/Z mapping with no reflection; pitch-centred recommended Unreal origin with caller-supplied adapter offset; same-sign yaw accepted provisionally, with radians-to-degrees conversion at the Unreal boundary.
- Gate A IR-05 is MET at owner-decision/design-contract level. The Integration Readiness Gate document and owner-approval addendum record this disposition.
- Gate A overall remains CLOSED pending Project Control review of all mandatory evidence. Gate B is NOT_RUN; no Unreal-side cardinal-yaw, basis-vector, origin, scale or round-trip verification has been performed.
- UE 5.9 remains HOLD. This approval does not authorize UE builds, UBT/UHT, Editor, Play, packaged runtime, UE-specific tests or modifications to Unreal project/source/config. A separate explicit owner instruction is required to resume UE work.

### 352.2 Five-workstream continuation
1. **Football AI & Difficulty:** continue longer multi-phase tactical scenarios and behavioral metrics; do not equate deterministic traces with football intelligence or claim numeric eight-level calibration.
2. **Simulation Core & Performance:** extend declared mixed workloads with possession changes, foot actions, contact/trajectory/CCD stress, allocation and latency evidence; do not extrapolate microbenchmarks to full-match performance.
3. **Character Visual Production:** progress from analytic surface relief to connected eyelid/lip/nostril topology and deformation evidence; current study remains non-production and NOT_REVIEWED.
4. **Season Card Design:** continue human review, raster evidence at target sizes, safe-area checks and silhouette recognition; preview slots remain NOT_REVIEWED until reviewed.
5. **Project Integration:** implement and test portable coordinate contract work under the approved convention; keep Gate A closed until all evidence is reviewed, and keep UE 5.9 on HOLD until separately resumed by the owner.

- No gameplay defaults, numeric DifficultyProfile presets, Player DNA, OVR, stamina, physics defaults or competitive-balance values changed. Career remains DEFERRED.


## 354. Quality-first continuation checkpoint — five core workstreams (2026-12-30)

### 354.1 Verified integration changes
- PR #293 merged at `86a6e3be2b1830f7ee1485b98246b2e855b94d11`. It resolves conflicting team-role signals so one source agent receives at most one selected coordination assignment per team/decision frame, with deterministic priority/tie-break ordering. Exact-head GCC, Clang, MSVC and artwork checks passed before merge. Post-merge GCC/Clang/MSVC checks were still running at checkpoint time; artwork post-merge passed. Do not mark post-merge compiler matrix PASS until all finish.
- PR #294 merged at `2e38fdd20107b9e3a1ad69276407a7701d98e654`. It encodes the approved 100 cm/Core metre scale in the portable presentation adapter while leaving origin caller-supplied. Exact-head GCC, Clang, MSVC and artwork checks passed before merge. Post-merge Clang and artwork passed; GCC and MSVC were still running at checkpoint time.
- These are narrow correctness/contract changes; neither establishes full football intelligence, UE Gate B, or full-match performance.

### 354.2 Five core workstreams — evidence-based focus
1. **Football AI & Difficulty**
   - New coordination arbitration is merged; next work should validate multi-phase decisions rather than add more signal labels.
   - Prior evidence includes 22-agent scenarios, perception/memory, occlusion and 60-tick scan cadence. It remains scenario/trace evidence, not proof of natural football intelligence.
   - Prioritize longer scenarios that combine off-ball support, pass option selection, pressing/cover, recovery shape, stamina/context and human-owned actor arbitration. Evaluate with behavior-specific outcome metrics and human football review. Eight levels remain framework-only; no numeric presets/default/DDA.
2. **Simulation Core & Performance**
   - Keep the match-like workload plan as the measurement contract. Expand only when the workload can demonstrate nonzero contacts, possession changes, kick/pass/trap, trajectory and CCD activity, with paired authoritative checksums.
   - Require repeated samples, warm-up, median/p95, allocations/bytes, compiler/runner/CPU, commit/workflow IDs and identical workload parameters. Do not extrapolate microbenchmarks to whole-match FPS.
3. **Character Visual Production**
   - Current 2,370-vertex/2,432-face connected watertight blockout remains a surface-relief study, not a production head.
   - Next quality gate is authored continuous eyelid, lip perimeter/mouth opening, nostril and transition topology, then expression/deformation review (blink, squint, brow, smile, jaw, lip seal, cheek and nostril). A still neutral mesh or manifold pass alone is insufficient. No facial scan dependency.
4. **Season Card Design**
   - Preserve SS06–SS26 catalogue semantics and the distinction between catalogue slots and verified historical issuance. UEFA Cup/UEL lineage and UECL SS21 boundary remain explicit.
   - 18 family-edition candidates × four sizes (72 slots) remain NOT_REVIEWED until actual raster evidence, monochrome/small-size legibility, safe-area stress and human review are recorded. Artwork discovery remains candidate-only; player identity/moment and rights require human/source review.
5. **Project Integration**
   - #293/#294 are merged portable changes. The approved coordinate convention is still only design/portable-contract evidence; Gate A remains CLOSED pending full evidence review, Gate B NOT_RUN.
   - UE 5.9 remains HOLD. No build, UBT/UHT, Editor, Play, UE-specific tests or UE project/source/config edits are authorized.

### 354.3 Execution discipline
- Continue all five core workstreams alongside the two newly approved design workstreams; do not create PRs merely to show activity.
- Prefer one bounded change with a clear invariant, regression test and exact-head CI over broad unvalidated refactors.
- No gameplay defaults, numeric difficulty values, Player DNA, OVR, stamina, physics or competitive-balance values are changed by this checkpoint.
- Career mode remains DEFERRED.
- PR #295 (new tactical/player-experience architecture baselines and code-gap audit) remains a separate Draft documentation PR; its head is based on the pre-#293/#294 main SHA and must be refreshed/reconciled before merge. Its checks passed, but stale base/mergeability must be resolved first.


## 355. Tactical System Design and Game Experience architecture reconciliation (2026-12-30)

### 355.1 Reconciled design baselines
- Reconciles the owner-approved Tactical System Design and Game Experience & Player Control scopes with main after PR #293 and #294; this supersedes the stale-base delivery attempt in PR #295 without discarding its design work.
- Canonical design documents:
  - `docs/TACTICAL_SYSTEM_DESIGN_ARCHITECTURE_V0_1_2026-12-30.md`
  - `docs/GAME_EXPERIENCE_PLAYER_CONTROL_ARCHITECTURE_V0_1_2026-12-30.md`
  - `docs/TACTICAL_PLAYER_EXPERIENCE_EXISTING_CODE_GAP_AUDIT_V0_1_2026-12-30.md`
- These remain design baselines and code-gap evidence, not production runtime schemas or acceptance.

### 355.2 Existing-code boundaries
- `MatchRuntime` remains a stateless fixed-step 11-v-11 (22-player) value-in/value-out simulation slice. It does not own pause, match rules/restarts, roster availability, substitutions, tactical profiles, formations or assignments.
- `TeamCoordination` currently emits bounded PressTarget, CoverThreat, OfferSupport and RecoverShape suggestions; it is not a complete player-role, individual-instruction or set-piece system.
- New pause/session behavior must be implemented above MatchRuntime and prove no authoritative tick/clock/AI progression while paused; it must not mutate Simulation directly from Presentation.
- Assignment eligibility/fallback must wait for a real roster/availability lifecycle. Do not invent substitutions, injuries or dismissals inside the current MatchRuntime model.
- Workbook V2.2 anchors (SYS_AI, SYS_TACTIC, SYS_MATCH, AI pipeline layers, manager tactical fields and behavior catalogue) must be reconciled before creating duplicate dictionaries or runtime contracts.

### 355.3 Delivery and acceptance
- PR #295 was based on a pre-#293/#294 main commit and remains stale; its work is being carried forward on a branch created from the current main. The replacement PR must pass exact-head validation before merge; close #295 as superseded only after the replacement is verified.
- Next design-to-code gates: pause state machine and mode authority matrix; settings schema/scope/apply/migration contracts; tactical command lifecycle and set-piece snapshot; assignment eligibility/fallback after roster lifecycle; multi-phase AI scenarios with behavior-specific metrics.
- No numeric tactical presets, settings defaults, difficulty values, physics or competitive-balance changes are authorized. Career remains DEFERRED. Unreal Engine 5.9 remains HOLD.


## 356. AI multi-phase scenario acceptance baseline (2026-12-30)

- Added `docs/AI_MULTI_PHASE_SCENARIO_ACCEPTANCE_MATRIX_V0_1_2026-12-30.md` to map workbook V2.2 behavior anchors to measurable multi-phase AI outcomes and current implementation gaps.
- Current AI code emits Support/Pass/Press/Cover/Recover candidates, OnBallDecision emits Carry/Shoot only for confirmed possession, and TeamCoordination emits bounded coordination signals. Existing 22-agent tests do not yet prove coherent multi-phase football behavior.
- Next AI milestone: deterministic observation-frame harness across build-up, on-ball choice, turnover, defensive recovery and human-owned actor modes; report phase-specific outcomes and negative cases, then require human football review.
- Set-piece/restart scenarios remain blocked on referee/restart and roster-availability lifecycle. Do not fabricate these in MatchRuntime.
- No difficulty values, DDA, gameplay defaults or hidden-information access are authorized. UE 5.9 remains HOLD.


## 357. Quality-first implementation checkpoint — pause, artwork evidence and AI acceptance (2026-12-30)

### 357.1 Verified merged changes
- PR #296 merged at `9333f5c80cc17b6727dc0abd8df66d3318297a21`: MatchRuntime benchmark now uses 21 independent batches, exact middle median and nearest-rank p95 (20th ordered sample), reported separately from maximum. Exact-head GCC, Clang, MSVC and artwork passed. GCC benchmark evidence: 22 players/22 commands, 1,000 calls × 21 batches, median 67,295.9 ns/substep, p95 68,326.6 ns, max 71,608.7 ns, 14 allocations and 22,504 bytes per call, 1 contact event and 2 trajectory segments per call, checksum 63,350. This is a diagnostic on one GCC runner, not a full-match FPS claim or proof of an optimization.
- PR #298 merged at `6d42ec84895255c509d88e88919c73185c9f42ff`: engine-independent MatchSession pause lifecycle above MatchRuntime. Pause/resume transitions commit at an authoritative tick boundary; paused/terminal state blocks new ticks; offline single-player, local shared multiplayer and server-authoritative modes have distinct pause authority. Controller does not own/mutate MatchRuntime state, clock, AI memory, RNG or commands. Exact-head GCC, Clang, MSVC and artwork passed; post-merge matrix was still running at checkpoint time.
- PR #299 merged at `03ca859061746cfc4734c4c51341b847a2e59712`: Season Card evidence validator requires actual path, SHA-256 and reviewer disposition for REVIEWED/REJECTED evidence, verifies files and hashes under an evidence root, and rejects traversal/symlink escape. All 72 slots remain NOT_REVIEWED by default. Exact-head artwork validation passed; post-merge artwork validation passed.
- PR #300 merged at `6d8580451b6d5459c472e1075e128ee2a752e05d`: AI multi-phase behavior acceptance matrix mapped to workbook V2.2 AI layers and behavior IDs. Exact-head artwork validation passed; post-merge artwork validation was queued at checkpoint time.

### 357.2 Current AI evidence boundary
- `FootballDecision` currently emits Support, Pass, Press, Cover and Recover candidates; `OnBallDecision` emits Carry/Shoot only when possession is confirmed; `TeamCoordination` emits bounded coordination signals.
- Existing 22-agent tests establish selected pipeline/ownership/replay invariants, not coherent multi-phase football intelligence.
- Canonical next AI gate: `docs/AI_MULTI_PHASE_SCENARIO_ACCEPTANCE_MATRIX_V0_1_2026-12-30.md`; implement deterministic observation-frame scenarios for build-up, final-third choice, turnover, defensive recovery and human-owned actor. Measure phase-specific outcomes and negative cases, then require human football review.
- Set-piece/restart behavior remains blocked on a real referee/restart and roster-availability lifecycle; do not fabricate these in MatchRuntime.

### 357.3 Game Experience, Tactical and Integration boundaries
- MatchSession pause lifecycle is now a portable runtime foundation, not a complete pause menu, replay controller, settings service, network consensus system or UE integration.
- Settings taxonomy, persistence/migration, input remapping and profile precedence remain design work; no setting defaults are approved by this implementation.
- Tactical roles, formation, individual instructions, matchday assignments, quick commands and set-piece plans remain design baselines until their dependent roster/rules/restart contracts exist.
- UE 5.9 remains HOLD. Gate A CLOSED; Gate B NOT_RUN. No UE build/editor/Play/source/config work is authorized.

### 357.4 Next priorities
1. Inspect post-merge CI for #298 and #300; record final results only after all jobs finish.
2. Build the first multi-phase AI observation-frame harness and behavior-specific assertions; no PR until meaningful scenario evidence exists.
3. Use benchmark allocation evidence to profile the 14 allocations/call before proposing optimization; preserve identical workload and checksum.
4. Continue continuous facial topology/deformation candidate work only when connected eyelid/lip/nasal transitions can be tested; no production approval from manifold checks alone.
5. Produce real raster candidate evidence for Season Cards while preserving NOT_REVIEWED until human review.
6. Extend MatchSession only after pause invariants are proven; then define settings registry/persistence separately.
7. Keep Tactical command lifecycle and assignment work aligned with workbook V2.2; do not invent roster availability or referee state.

### 357.5 Global controls
- Quality over PR count. Exact-head CI and post-merge CI are separate evidence.
- No uncalibrated difficulty, DDA, gameplay defaults, physics or competitive-balance changes.
- Career remains DEFERRED. Missing, Null, Unknown and Zero remain distinct.


## 358. AI possession gating and MatchSession runtime proof; Tactical command foundation (2026-12-30)

### 358.1 PR #302 — AI decision-domain correction
- Merged at `b50cec9cf31c8c1eb9ee0d1ce4bbfbcec7944931`.
- `FootballDecisionContext` now carries confirmed `hasPossession`; Pass candidates are emitted only for the confirmed possessor. Non-possessors retain Support and defensive options.
- The first turnover scenario exposed a real failure mode: non-possessing agents could generate teammate Pass candidates, consume the bounded candidate budget and crowd out Press. This is now covered by explicit possession gating.
- Added phase-specific observation-frame tests for build-up (Pass/Support and legal command translation), final-third Carry/Shoot gating, turnover Press/Cover and defensive Recover.
- Exact-head GCC, Clang, MSVC and Artwork PASS. Post-merge C++ and Artwork PASS. This is decision-frame evidence, not full-match AI intelligence; human football review and sequential scenario harness remain required.

### 358.2 PR #303 — MatchSession pause runtime integration proof
- Merged at `2a82c62d9f43a0449c2b6d9d27cc6f629b61894b`.
- Added a 22-player MatchRuntime integration test: one permitted tick advances; a pause request blocks the next MatchRuntime call; authoritative time, accumulator, ball position and all player positions remain unchanged while paused; resume permits exactly the next host-started tick.
- Exact-head GCC, Clang, MSVC and Artwork PASS. Post-merge C++ and Artwork PASS.
- This proves the host-side tick-gate usage pattern. The controller remains single-authority-thread; platform/network requests must be marshalled to the authority. Replay pause and settings remain separate systems.

### 358.3 PR #304 — Tactical Quick Command arbitration (open)
- Added typed temporary intents and semantic channels: DefensivePressure, TeamShape, AttackingWidth, PossessionTempo and GameManagement.
- Different channels may coexist. Same-channel conflicts resolve HumanManager over ManagerAutomation, then monotonic sequence, then stable request-ID tie-break.
- Requests have explicit issued and exclusive expiry ticks; future/expired windows, duplicate identities, invalid teams/enums and malformed windows are rejected with per-request status.
- Resolver is pure and does not mutate MatchRuntime, formation, roster assignments or player commands. It is not yet connected to AI execution, free-kick/corner logic or player-role assignment.
- Exact-head GCC and Clang PASS; Artwork PASS. MSVC is being rerun after a transient Windows vcpkg applocal file-lock failure in the first attempt; do not merge until the rerun and all exact-head checks conclude PASS.

### 358.4 Other active workstreams
- Simulation: PR #296 corrected 21-sample median/nearest-rank p95 reporting; diagnostic baseline remains 14 allocations and 22,504 bytes per MatchRuntime call on one GCC runner. Next: profile allocation sources before optimization.
- Character: current 2,370-vertex connected surface-relief blockout is still not eyelid/lip/nasal production topology. No superficial topology PR; require continuous authored loops and deformation evidence.
- Season Card: PR #299 validator verifies actual raster file existence, SHA-256 and safe evidence paths for reviewed/rejected slots. 72 slots remain NOT_REVIEWED; raster production and human review remain open.
- Project Integration: portable scale/coordinate contracts remain; Gate A CLOSED, Gate B NOT_RUN, Unreal Engine 5.9 HOLD.
- Tactical assignments/set pieces remain dependent on authoritative roster availability and referee/restart lifecycle; quick-command arbitration does not satisfy those systems.
- Game Experience settings, persistence/migration and replay controls remain separate follow-up work; pause is not a complete menu/settings system.

### 358.5 Global constraints
- No full-match AI, FPS, production character or card-art quality claims from partial tests.
- No numeric difficulty presets, DDA, gameplay defaults, uncalibrated tactical weights or balance changes.
- Career DEFERRED. UE 5.9 HOLD. Missing ≠ Null ≠ Unknown ≠ Zero.


## 359. Tactical quick-command arbitration merged; seven-stream continuation (2026-12-30)

### 359.1 PR #304 — merged
- Merge commit: `ffde276e7757af6ccad32f815fad03b99c80f0d4`.
- Added pure portable temporary tactical command arbitration with five semantic channels and seven typed intents. Compatible channels coexist; same-channel conflict resolves HumanManager over ManagerAutomation, then sequence, then stable request ID.
- Explicit issued/exclusive-expiry tick windows; duplicate identities, invalid team/command/issuer and malformed/future/expired windows are rejected with per-request status.
- Exact-head GCC, Clang, MSVC and Artwork PASS. Post-merge C++ and Artwork PASS; the Windows job passed on rerun after a transient vcpkg applocal file-lock failure.
- This is a tactical intent arbitration foundation only. It does not yet apply tactical effects to AI, assign players, alter formations or execute set pieces.

### 359.2 Seven workstreams — current execution focus
1. **Football AI & Difficulty:** PR #302 possession-gates Pass candidates and adds phase-specific observation tests. Next: sequential multi-phase scenario with persistent belief state, team arbitration and human football review. No full-match intelligence claim; eight difficulty levels remain framework-only.
2. **Simulation Core & Performance:** PR #296 fixes median/nearest-rank p95 reporting. Diagnostic baseline is 14 allocations/22,504 bytes per call on one GCC runner. Next: attribute allocations before optimization; keep workload/checksum identical.
3. **Character Visual Production:** no new topology PR until continuous eyelid/lip/mouth/nasal loops and deformation evidence can be produced. Current connected surface-relief blockout remains non-production.
4. **Season Card Design:** PR #299 hardens actual raster evidence path/hash/reviewer validation. 72 slots remain NOT_REVIEWED; generate real per-size raster evidence and require human review.
5. **Project Integration:** portable coordinate/scale contracts preserved; Gate A CLOSED, Gate B NOT_RUN, UE 5.9 HOLD.
6. **Tactical System Design:** PR #304 provides command transport/arbitration only. Next: connect resolved intent to AI at decision boundaries; assignments remain blocked on roster availability; set pieces remain blocked on restart/referee lifecycle.
7. **Game Experience & Player Control:** PR #298 pause lifecycle plus PR #303 MatchRuntime tick-gate integration proof. Next: replay playback controls and settings registry/persistence are separate work; no default values approved.

### 359.3 Validation and controls
- PR #296 exact-head and post-merge C++/Artwork PASS.
- PR #298 exact-head and post-merge C++/Artwork PASS.
- PR #299 exact-head/post-merge Artwork PASS; Workstream Acceptance Utilities PASS.
- PR #300 and #301 exact-head/post-merge Artwork PASS.
- PR #302 exact-head and post-merge GCC, Clang, MSVC and Artwork PASS.
- PR #303 exact-head and post-merge GCC, Clang, MSVC and Artwork PASS.
- PR #304 exact-head GCC, Clang, MSVC and Artwork PASS; post-merge pending verification.
- Quality over PR count. No uncalibrated difficulty/tactical settings, DDA, physics or gameplay defaults. Career DEFERRED. UE 5.9 HOLD.

## 360. Character surface-relief artifact audit (2026-12-30)

- Inspected the integrated face surface OBJ + JSON artifact from artwork workflow run `52739119283`.
- Measured 2,370 vertices, 2,432 faces (2,304 quads / 128 triangles), 4,800 unique edges, zero boundary edges, zero edges with incidence >2, one connected component, Euler characteristic 2 and positive signed volume.
- This confirms a closed connected manifold genus-0 surface-relief study only. Manifest remains NOT_REVIEWED and production_accepted=false; true eyelid/lip-border/nostril loops and deformation/corrective-shape evidence are explicitly absent.
- No production approval. Next character gate remains authored continuous facial loops plus blink/squint/brow/smile/jaw/lip/cheek/nostril deformation review.


## 361. Seven-stream continuation: replay, settings, AI phases, tactical decision boundary (2026-12-31)

### 361.1 Merged implementation and validation

- **PR #311** — merged at \`5a3120df8dd730878e7b3eafb931d9772733ee60\`. PRESS arbitration uniqueness is scoped by frame and team; repeated targets in later frames and independent team assignments are allowed, while same-frame/team duplicates remain invalid. Validator-only; not sequential AI execution.
- **PR #312** — merged at \`467d88b77d365b618320709b320a9c3e1ad15d0c\`. Added replay playback transport (play/pause/seek/speed/end clamp) independent of live MatchSession pause. No replay file loading, reconstruction, reverse playback or UI.
- **PR #313** — merged at \`f9952799a36c1dc653cc18a550550d1e77266b86\`. Initial raster evidence validator checks PNG signature/IHDR/dimensions in addition to path/hash/reviewer metadata.
- **PR #314** — merged at \`f6dd1ec32cb898cee524c4516142d5027a2d7e2d\`. Added numeric boundary tests for negative scale, mapped overflow, non-finite heading and render backlog overflow.
- **PR #315** — merged at \`02824243b8f6da873817386623c99ec2e6b5f64e\`. Added sequential persistent-belief decision test over three frames; this is not a full-match harness.
- **PR #316** — merged at \`dd13267ab8cff510d94884afde5db9b97f69dc30\`. Added typed in-memory SettingsRegistry with Global/Profile/Match scope, stage/apply/cancel isolation and invalid input rejection.
- **PR #317** — merged at \`e7cd8af551469a40b4978c7f7d21aa83818562f9\`. Diagnostic benchmark now reports zero-substep setup allocation and one-substep total allocation separately, plus an estimated incremental fixed-step difference. This is not per-function attribution or a performance gate. Exact-head GCC/Clang/MSVC and Artwork PASS; post-merge C++ and Artwork PASS.
- **PR #318** — merged at \`4f321653c4fb395a143f2316a5a967b53e06dd3d\`. PNG validator checks chunk framing/order, CRCs, IHDR combinations, IDAT decompression and non-interlaced scanline structure. Exact-head Artwork and Workstream Acceptance jobs PASS; post-merge Artwork and Workstream Acceptance PASS. Structural validity is not visual/art approval.
- **PR #319** — merged at \`b6306683e18b30c3b3fa11cb0ac4a5ddb6f57d06\`. Added deterministic versioned scoped snapshot export/import for SettingsRegistry. Import validates the entire payload before commit and rejects malformed, duplicate, unknown, wrong-scope, wrong-type and unsupported-version records. Omitted keys retain current values. Exact-head GCC/Clang/MSVC and Artwork PASS. Storage transport, profile identity/authentication, encryption and migration mapping remain outside this codec.

### 361.2 Open implementation PRs

- **PR #320** — merged at `0732b08cac57a54ce8898104bf09deb369c477df`. Four-phase sequential scenario covers all 22 agents per phase, persistent per-agent PerceptionMemory, possession changes, team coordination and one deliberately occluded/reacquired opponent. Exact-head GCC/Clang/MSVC and Artwork PASS. This is not a 90-minute match or human football quality review; post-merge C++ was still running at checkpoint.
- **PR #321** — closed as superseded because PR #320 changed the shared CMake file and the old branch became dirty against main.
- **PR #322** — replacement TacticalDecisionAdapter on latest main. Maps resolved commands to existing legal candidates at the upstream decision boundary; does not inflate scores or fabricate hidden-state targets. RetainPossession requires confirmed possession and chooses the lowest-risk available pass. Side overload only works if the candidate set already contains a support target on that side. Exact-head GCC and Clang PASS; MSVC is still running; Artwork PASS. Do not merge until MSVC and all exact-head checks pass.

### 361.3 Seven workstreams — current gates

1. **Football AI & Difficulty:** preserve PR #315 belief-age semantics; PR #320 adds four-phase sequential coverage to all 22 agents. Next gate is behaviorally meaningful multi-phase match execution, phase transitions, first-divergence diagnostics and human football review. Eight difficulty levels remain framework-only; no numeric presets or DDA.
2. **Simulation Core & Performance:** PR #317 separates setup and fixed-step allocation estimates. Exact-head and post-merge C++/Artwork PASS. Next: identify allocation sites by call path with profiling evidence before optimization. Do not call the delta per-function attribution or extrapolate to full-match FPS.
3. **Character Visual Production:** existing closed surface-relief and disconnected loop studies remain non-production. Next gate remains continuous authored eyelid/lip/nasal topology with blink/squint/brow/smile/jaw/lip/cheek/nostril deformation and review. No facial scan is assumed; procedural studies must not be represented as production anatomy.
4. **Season Card Design:** PR #318 validates PNG structural integrity only. The 72 evidence slots remain NOT_REVIEWED until actual per-size renders and independent identity/event/rights/art-direction review are supplied. No automatic acceptance.
5. **Project Integration:** portable coordinate/scale and numeric boundary tests continue in the engine-independent core. Gate B remains NOT_RUN; Unreal Engine 5.9 remains HOLD. No UE build/editor/runtime work.
6. **Tactical System Design:** PR #321 is the first candidate-selection bridge after PR #304 arbitration. Next: connect selected candidates to command execution with paired behavioral tests; implement assignment and set-piece behavior only after authoritative roster/restart/referee contracts exist.
7. **Game Experience & Player Control:** PR #312 supplies replay transport; PR #316/#319 supply scoped settings transactions and a deterministic snapshot codec. Next: storage adapter, profile identity, migration/recovery and UI apply/cancel/revert flows. Replay and live-match pause remain separate.

### 361.4 Global controls

- Exact-head CI and post-merge CI are separate evidence and must be tracked separately.
- No gameplay defaults, physics, difficulty values or tactical weights change without calibration evidence.
- No hidden AI omniscience, arbitrary stat boosts, rubber-banding or fabricated state.
- No production character/card claims from validator or blockout evidence.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- Missing ≠ Null ≠ Unknown ≠ Zero; historical snapshots and corrections preserve lineage.


## 362. Seven-stream continuation — tactical adapter and paired-trace matrix (2026-12-31)

### 362.1 Merged implementation

- **PR #322** — merged at `dcd47657e7777979417c2449ad32e6f3d82e400a`. Adds upstream TacticalDecisionAdapter to select from already-generated observer-limited candidates for PressNow, HoldShape, PushForward, OverloadLeft/Right, RetainPossession and TimeManagement. It validates command/team/channel/issuer/identity/window and candidate metadata. RetainPossession requires confirmed possession and chooses the lowest-interception-risk available pass. Overload selection only works when a legal support candidate already exists on the requested attack-relative side. No target synthesis, score inflation, hidden-state access or MatchRuntime mutation. Exact-head GCC, Clang, MSVC and Artwork checks passed. Post-merge checks were not confirmed at this checkpoint.
- **PR #323** — merged at `58a65e0f30a5a38b5e52aaf864868f17c6571e15`. Adds first-divergence diagnostics for paired scenario traces: event index, frame/actor context, differing fields and event-count mismatch. Exact-head AI, facial topology, benchmark evidence, Season Card matrix and artwork jobs passed. No post-merge push run was found at checkpoint. Diagnostic only; does not score decision quality.
- **PR #324** — merged at `85a6e2df3a0103e6511fa1355d7557aa2c9cab4d`. Adds `tools/ai_scenarios/paired_trace_matrix.py` and focused tests. It compares matching directories of paired JSON traces, requires exact filename pairing, validates both traces and shared scenario inputs, and aggregates identical/divergent pair counts plus first-divergence frame/actor/reason/fields. It emits deterministic JSON. Exact-head Workstream Acceptance jobs passed: 22 AI scenario tests (including 4 new matrix tests), benchmark evidence tests, facial topology tests and Season Card matrix tests; Artwork Validation passed. No post-merge push workflow run was found at checkpoint. This tool analyzes supplied traces only; it does not execute the simulator, rank decisions or establish football quality.

### 362.2 Seven workstreams — current status and next evidence gates

1. **Football AI & Difficulty:** sequential 22-agent four-phase scenario remains the current integration test foundation. PR #323 adds first-divergence diagnostics; PR #324 adds batch aggregation across matched seeds. Next: generate genuine paired AI-vs-AI and human-controlled traces from the same scenario inputs, then review the resulting decisions with football-domain criteria. Divergence frequency is not a quality score. Eight difficulty levels remain framework-only; no numeric presets, DDA or gameplay balance changes.
2. **Simulation Core & Performance:** current benchmark distinguishes zero-substep setup allocation from one-substep total and estimates incremental fixed-step cost. Next: attribute allocations to concrete call paths/operations using scoped instrumentation or a profiler, preserving identical workload and checksums. Do not infer full-match FPS from the existing microbenchmark.
3. **Character Visual Production:** current surface-relief study is a connected closed manifold but lacks production facial anatomy/deformation proof; earlier eye/mouth ring studies are disconnected patches. Next: author one continuous head surface with anatomical eyelid, lip-border and nostril loops, then prove blink/squint/brow/smile/jaw/lip/cheek/nostril deformations. No facial scan is available; no production acceptance.
4. **Season Card Design:** validators and evidence matrices are not card artwork. All 72 required raster slots still require actual per-size renders and independent identity, event, rights and visual-quality review. Do not fabricate identity/event facts or auto-promote candidates.
5. **Project Integration:** continue engine-independent Simulation–Presentation coordinate/scale/origin/yaw and invalid-input tests. Gate B remains NOT_RUN. Unreal Engine 5.9 remains HOLD; no build, editor, runtime, project/config/source or asset work.
6. **Tactical System Design:** PR #322 now selects resolved tactical commands from legal observer-limited candidates. Next: paired multi-phase behavioral tests proving how command selection changes the selected candidate over time. Player assignment still depends on authoritative roster/availability contracts; set pieces depend on restart/referee lifecycle. Do not fabricate support lanes or modify tactical weights.
7. **Game Experience & Player Control:** replay transport and scoped settings transactions/snapshot codec exist. Next: durable local storage adapter with atomic writes, profile identity boundaries, schema migration and recovery; then UI-level apply/cancel/revert integration. Keep replay playback separate from live MatchSession pause.

### 362.3 Global controls

- Exact-head CI and post-merge CI are separate evidence; do not infer one from the other.
- PR #322/#323/#324 exact-head validation passed as recorded above; post-merge CI for their merge commits was not found/confirmed at this checkpoint.
- No gameplay defaults, physics, AI difficulty values or tactical weights change without calibration evidence and owner approval.
- No hidden AI omniscience, arbitrary stat boosts, rubber-banding or fabricated state.
- No production character/card claims from validators, topology studies or candidate boards.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- Missing ≠ Null ≠ Unknown ≠ Zero; corrections preserve lineage and historical snapshots.


## 363. Seven-stream continuation — hidden-state boundary and tactical runtime execution (2026-12-31)

### 363.1 Merged implementation and validation

- **PR #325** — merged at `a10f21ae42815a2711526bc0ec5425205bc28298`. Scenario trace validation now recursively inspects actor-input dictionaries and lists for forbidden ground-truth keys (`world_truth`, `hidden_entities`, `referee_truth`, `full_match_state`) and reports the exact nested path. Added nested-object and nested-list regression tests. Exact-head Workstream Acceptance passed all four jobs; AI scenario suite ran 24 tests and passed. Exact-head Artwork Validation passed. Post-merge Workstream Acceptance and Artwork Validation both passed. This hardens serialized scenario validation only; it does not prove runtime code cannot access hidden state.
- **PR #326** — merged at `41bd15f374ab148a00f0bd904f0d6f2fe413a30d`. Adds `TacticalCommandRuntimeIntegrationTests.cpp` and CMake registration. The test exercises resolved PressNow -> existing Press candidate -> FootballCommandAdapter -> MatchRuntime fixed step; verifies selected actor movement, unchanged uncommanded teammate, no fabricated ball action, remote ball unchanged, and expired command rejection before translation. Exact-head GCC, Clang and MSVC all passed 39/39 CTest tests; Artwork Validation passed. No post-merge push workflow run was found at checkpoint. Scope is one authored Press movement fixture; this is not full AI candidate-generation or match-level tactical-effectiveness proof.

### 363.2 AUD-002 workbook gates and attribute-measurement controls

- Reviewed the uploaded AUD-002 workbook's acceptance sheet: G01 structural inventory of 88 attributes is marked passed; G02 definitions/boundaries await expert approval; G03 schema classification awaits review; G04 telemetry measurement proposals exist but have not been trialed; G05 provenance, G06 reliability, G07 0–99 calibration, G08 fairness/drift and G09 ablation remain unexecuted; G10 OVR/gameplay integration remains locked until G01–G09 and expert approval.
- Therefore, no attribute-to-OVR/gameplay mapping, 0–99 calibration, difficulty influence or hidden stat weighting may be inferred from the workbook alone.
- `ATTR_ATTACK_04` (Run Timing) is explicitly distinct from physical running speed, static attacking position and space recognition. Its proposed scenario controls pass timing, defender speed and offside line, varies runner start timing, and measures timing/space error, onside status and arrival at the receiving point. It must not be scored by goals alone. Do not implement an offside-dependent runtime metric until an authoritative offside/rules contract and controlled scenario are available.

### 363.3 Seven workstreams — next implementation gates

1. **Football AI & Difficulty:** PR #323/#324 trace diagnostics and PR #325 recursive observation-boundary validation are now integrated. Next: create paired traces from actual simulator-produced AI-vs-AI and human-controlled scenarios; extend scenario fixtures toward the workbook's distinct behavioral attributes (starting with observable, non-offside-dependent behaviors) and require football-domain review. Eight difficulty levels remain framework-only.
2. **Simulation Core & Performance:** keep the current benchmark diagnostic-only. Next: collect allocation evidence from representative 22-player calls, distinguish aligned allocation coverage and attribute high-cost paths before changing storage/capacity behavior. Do not extrapolate to full-match performance.
3. **Character Visual Production:** no scan available. Continue authored continuous head-surface topology work, but do not promote disconnected loops or surface-relief manifold studies. Production gate remains connected anatomical eyelid/lip/nasal loops plus deformation review and independent visual approval.
4. **Season Card Design:** actual 72 per-size PNG renders remain required. Preserve 18 family/edition combinations × four output sizes, with source identity/event/right provenance and independent review; validators only establish structural evidence.
5. **Project Integration:** continue engine-independent adapter round-trip, tick-bound command and invalid-input coverage. Gate B remains NOT_RUN; Unreal Engine 5.9 remains HOLD.
6. **Tactical System Design:** PR #326 proves one Press movement path reaches MatchRuntime. Next: add controlled execution coverage for shape/cover/recover and possession-retention paths, preserving legal candidate provenance and caller-supplied ball-contact payloads. Assignments and set pieces remain gated by roster and restart/referee contracts.
7. **Game Experience & Player Control:** replay transport and settings snapshot codec are present, but durable persistence/profile identity/migration/recovery remain outstanding. Implement atomic storage only with explicit cross-platform replacement semantics and failure-recovery tests; preserve per-scope apply/cancel and snapshot lineage.

### 363.4 Global controls

- PR #325 exact-head and post-merge Workstream Acceptance/Artwork checks passed.
- PR #326 exact-head GCC, Clang, MSVC (39/39 each) and Artwork Validation passed; post-merge CI not found at checkpoint.
- Do not treat validator/trace success as AI quality, visual approval or gameplay acceptance.
- No attribute calibration, OVR integration, difficulty values, gameplay defaults, physics or tactical weights without controlled evidence and required expert approval.
- No hidden AI omniscience, arbitrary stat boosts, rubber-banding or fabricated state.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- Missing ≠ Null ≠ Unknown ≠ Zero; corrections preserve lineage and historical snapshots.


## 364. Artwork discovery — non-destructive segmentation and auditable human benchmark (2026-12-31)

### 364.1 Merged implementation and CI evidence

- **PR #329** — merged at `9f5f0f9a6eba92c627a95583fd404f4ca29ce87d`. Local mask proposals now reject source aliases, symbolic-link output destinations and pre-existing masks; mask PNG publication uses a same-directory temporary file and exclusive atomic hard-link creation. Proposal evidence records the rembg package version and source/mask SHA-256. Regression tests cover source preservation, reviewed-mask preservation, symlink refusal, decoded grayscale output and temporary-file cleanup. Exact-head Artwork Validation passed; post-merge Artwork Validation run `52883206212` passed.
- **PR #330** — merged at `78b7fa6f90f87a55207cbcc417d0210be7e511dd`. Benchmark samples now require at least two distinct pseudonymous reviewer IDs, a matching reviewer count and an adjudicator identity independent from the reviewers. Exact-head Artwork Validation passed; post-merge Artwork Validation run `52883599630` passed.
- **PR #331** — merged at `d4d8e4970d72872ffaa89aebe65cd76dd9874d5b`. Benchmark samples now preserve individual reviewer records and final adjudication evidence. The evaluator checks reviewer-register consistency, unique identities, independent adjudicator, individual subject/moment/mask labels, review-time mean, final-label/adjudication consistency, written rationale and a longer rationale when reviewers disagree. Malformed and empty review records fail closed. Exact-head Artwork Validation passed; post-merge Artwork Validation run `52883902612` passed.

### 364.2 What these changes prove — and what they do not

- Mask proposal output cannot silently replace an existing source or reviewed mask under the tested filesystem behavior. Segmentation remains local candidate generation, not subject selection, identity verification, anatomy approval or production asset acceptance.
- The benchmark evaluator now requires auditable human-review provenance instead of trusting a numeric reviewer count alone. Pseudonymous reviewer IDs are study identifiers and must not contain personal data.
- The evaluator's reported metrics remain diagnostic. No production acceptance threshold has been set.
- **No real-photo benchmark dataset has yet been assembled or adjudicated.** Synthetic fixtures are unit-test evidence only. Therefore no claim is made about discovery precision/recall on real player photographs, real mask-edge quality, or reviewer throughput.
- A source-license label and source URL are provenance fields, not legal verification or proof of permission. Rights review remains independent and mandatory.

### 364.3 Eight workstreams — current gates

1. **Football AI & Difficulty:** observation-limited AI architecture, sequential belief and trace diagnostics remain implemented. Next: generate genuine paired simulator-produced AI-vs-AI and human-controlled traces, then assess football decision quality. Eight difficulty levels remain framework-only; no numeric presets or DDA.
2. **Simulation Core & Performance:** fixed-step core and diagnostic microbenchmarks remain. Next: attribute allocations and high-cost operations under representative 22-player workloads. No full-match FPS extrapolation.
3. **Character Visual Production:** connected surface studies exist, but production facial topology and deformation acceptance remain open. No facial scan is available.
4. **Season Card Design:** validators, candidate boards and SS06–SS26 register checks exist. Actual 72 per-size final PNG renders and independent identity/event/rights/visual review remain open.
5. **Project Integration:** portable adapters and scale/origin contracts continue. Gate B remains NOT_RUN. Unreal Engine 5.9 remains HOLD; do not build, launch, test or modify UE project/config/source/assets.
6. **Tactical System Design:** legal candidate-to-command adapter and Press/shape/cover/recovery/possession-retention paths continue under controlled fixtures. No unsupported tactical weight changes.
7. **Game Experience & Player Controls:** MatchSession pause/resume, replay transport and settings snapshot codec exist. Durable persistence, profile identity, migration and recovery remain open.
8. **Artwork Discovery & Player Card Automation:** non-destructive local mask proposal and reviewer-provenance evaluator are merged. Next: assemble a real-photo benchmark with traceable source records, individual independent annotations and adjudication; then measure ranking, mask defects and review time. After that, validate the full candidate-to-approved-asset-to-rendition-to-card-render path.

### 364.4 Global controls

- Exact-head CI and post-merge CI are separate evidence. PRs #329, #330 and #331 passed both Artwork Validation gates.
- No validator, fixture, candidate board or benchmark evaluator pass is equivalent to real-photo quality approval.
- Human identity, historical moment, source rights, composition and visual suitability decisions remain mandatory.
- No hidden AI omniscience, arbitrary stat boosts, rubber-banding, uncalibrated gameplay defaults, OVR binding or difficulty values.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- Missing ≠ Null ≠ Unknown ≠ Zero; corrections preserve lineage and historical snapshots.


## 365. Artwork benchmark — source-photo byte integrity and decoding gate (2026-12-31)

### 365.1 Merged implementation and validation

- **PR #333** — merged at `b31fbbe1764cc9f774c62b37c857575f440eb269`. Adds `tools/card_seasons/verify_artwork_benchmark_assets.py` and focused tests. Each benchmark sample must resolve a relative POSIX `sourceImagePath` inside an explicit, separately managed asset root. The verifier rejects absolute/parent-traversal paths, symbolic-link components, missing/non-regular files, SHA-256 mismatches, unsupported formats and images that cannot be fully decoded. Accepted static formats are JPEG, PNG and WebP.
- Exact-head Card Seasons Artwork Validation run `52888233690` passed. The artwork test suite ran 144 tests, including all 9 new source-asset integrity tests.
- Post-merge Card Seasons Artwork Validation run `52888340873` (#1463) completed successfully. The post-merge artwork validator job passed, and its log includes all 9 source-asset integrity regression tests. Exact-head and post-merge gates are therefore both PASS.

### 365.2 Scope and limitations

- The verifier binds the declared source-image hash to the actual bytes in the local asset bundle and confirms full image decoding. It does not authenticate player identity, match/moment, source-page authenticity, license rights, or human approval.
- Source photographs and reviewer personal data must remain outside the repository in a controlled/private asset bundle. Do not commit copyrighted or restricted photographs or reviewer identity data to Git.
- The metadata/review evaluator and asset verifier are separate gates. A successful asset-integrity report is not an adjudicated benchmark result, ranking-quality measurement, rights clearance or production approval.
- No real-photo benchmark dataset has yet been assembled and adjudicated. Synthetic fixtures remain unit-test evidence only; no discovery precision/recall, real mask-edge quality or reviewer-throughput claim is made.

### 365.3 Eight workstreams — continuation gates

1. **Football AI & Difficulty:** produce genuine paired traces from simulator-controlled AI-vs-AI and human-controlled scenarios, then obtain football-domain decision-quality review. Eight difficulty levels remain framework-only.
2. **Simulation Core & Performance:** attribute allocations and expensive operations in representative 22-player workloads; keep microbenchmarks diagnostic and avoid full-match FPS extrapolation.
3. **Character Visual Production:** continue connected anatomical topology and deformation review; no facial scan exists and no production topology acceptance is claimed.
4. **Season Card Design:** produce the 72 actual per-size PNG renders across the approved season/edition matrix and obtain independent identity, event, rights and visual review.
5. **Project Integration:** continue portable adapter and Gate B preparation without touching Unreal Engine 5.9; Gate B remains NOT_RUN and UE remains HOLD.
6. **Tactical System Design:** broaden controlled legal-command execution coverage and validate multi-phase behavior without uncalibrated tactical-weight changes.
7. **Game Experience & Player Controls:** implement durable persistence, profile identity, migration and recovery with atomic-write and failure-recovery evidence.
8. **Artwork Discovery & Player Card Automation:** after source-byte integrity, assemble the private real-photo dataset with provenance, independent per-sample reviews and adjudication; measure ranking and review quality; then validate the full approved-source-to-crop-to-mask-to-composition-to-rendition-to-card-render pipeline.

### 365.4 Global controls

- Exact-head and post-merge CI remain separate evidence; record each independently.
- No source hash, URL, license label, validator pass or candidate status alone proves identity, historical moment, legal permission or production suitability.
- No automatic artwork approval or production thresholds are introduced.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- No gameplay defaults, AI difficulty values, OVR binding, physics or tactical weights change without controlled calibration evidence and required approval.
- Missing ≠ Null ≠ Unknown ≠ Zero; corrections preserve lineage and historical snapshots.


## 366. Artwork benchmark — mandatory adjudication gate integrated with source-byte verification (2026-12-31)

### 366.1 Merged implementation and CI evidence

- **PR #334** — merged at `96a7c7a032f257453e412bf92fb8a5ca8afe8755`. The source-photo asset verifier now calls the complete benchmark dataset validator before opening any image bytes. It fails closed when dataset schema, source provenance fields, independent reviewer register, individual review records, adjudicator independence, adjudication labels/rationale, ranker metadata or related review constraints are invalid.
- Regression fixtures now represent a complete valid adjudicated sample. New tests prove that the asset gate rejects a sample marked non-adjudicated and rejects reviewer-register mismatch.
- Exact-head Artwork Validation run `52888679754` (#1470) passed. The job ran **146 unit tests**, including both new integrated-gate tests.
- Post-merge Artwork Validation run `52889558607` (#1471) passed on main commit `96a7c7a032f257453e412bf92fb8a5ca8afe8755`. The post-merge job also ran all 146 unit tests and both new integrated-gate tests. Exact-head and post-merge gates are independently PASS.
- Main was independently verified at merge commit `96a7c7a032f257453e412bf92fb8a5ca8afe8755`.

### 366.2 What this closes — and remaining limitations

- The benchmark asset report can no longer be generated from a minimal candidate/path/hash record while bypassing metadata, reviewer and adjudication validation. The gate order is now: complete dataset/review/adjudication validation first, then contained-path/hash/format/full-decode asset verification.
- This is a fail-closed structural and byte-integrity control. It does not establish player identity, historical match moment, legal permission, source-page authenticity, artwork suitability or production approval.
- No real-photo benchmark dataset has yet been assembled and adjudicated. Synthetic test fixtures prove validator behavior only; they do not establish discovery precision/recall, ranking quality, mask quality or reviewer throughput.
- No source photographs or reviewer personal data were committed. Keep the real-photo bundle private and reviewer identifiers pseudonymous.

### 366.3 Eight workstreams — continuation gates

1. **Football AI & Difficulty:** produce genuine paired traces from simulator-controlled AI-vs-AI and human-controlled scenarios, then obtain football-domain decision-quality review. Eight difficulty levels remain framework-only.
2. **Simulation Core & Performance:** attribute allocations and expensive operations in representative 22-player workloads; retain diagnostic-only benchmark interpretation.
3. **Character Visual Production:** continue connected anatomical topology and deformation review; no facial scan exists and no production topology acceptance is claimed.
4. **Season Card Design:** produce the 72 actual per-size PNG renders across the approved season/edition matrix and obtain independent identity, event, rights and visual review.
5. **Project Integration:** continue portable adapter and Gate B preparation without touching Unreal Engine 5.9; Gate B remains NOT_RUN and UE remains HOLD.
6. **Tactical System Design:** broaden controlled legal-command execution coverage and validate multi-phase behavior without uncalibrated tactical-weight changes.
7. **Game Experience & Player Controls:** implement durable persistence, profile identity, migration and recovery with atomic-write and failure-recovery evidence.
8. **Artwork Discovery & Player Card Automation:** metadata/review/adjudication and source-byte integrity gates are now integrated. Next: assemble the private real-photo dataset with traceable provenance, independent per-sample reviews and adjudication; measure ranking and review quality; then validate the full approved-source-to-crop-to-mask-to-composition-to-rendition-to-card-render pipeline.

### 366.4 Global controls

- PR #334 exact-head and post-merge Artwork Validation both passed; run IDs are recorded separately above.
- No validator, synthetic fixture, source hash, URL or license label alone proves identity, historical moment, legal permission or production suitability.
- No automatic artwork approval or production thresholds are introduced.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- No gameplay defaults, AI difficulty values, OVR binding, physics or tactical weights change without controlled calibration evidence and required approval.
- Missing ≠ Null ≠ Unknown ≠ Zero; corrections preserve lineage and historical snapshots.


## 367. Artwork benchmark — race-resistant source asset path traversal (2026-12-31)

### 367.1 Merged implementation and validation

- **PR #335** — merged at `40d20727324c42de017db79b6b4554cbc83dd859`. On platforms supporting descriptor-relative opens, the verifier now walks every parent directory from an already-open asset-root descriptor, requiring `O_DIRECTORY | O_NOFOLLOW` for each component. The final file is opened relative to the verified parent descriptor with `O_NOFOLLOW` and non-blocking flags, then checked via `fstat` to be a regular file before decoding.
- A deterministic adversarial test opens the trusted parent directory, swaps its pathname for a symlink to an attacker-controlled directory, then verifies the already-open descriptor still reads the original in-root file.
- The first exact-head run exposed three regressions: the test's mock changed the runtime capability probe, and missing-file/static-symlink error messages no longer matched their established contracts. These were corrected before merge; the initial failing run was not treated as acceptance evidence.
- Corrected exact-head Artwork Validation run `52890123276` (#1480) passed. The artwork suite ran **147 tests**, including the parent-directory swap test and the missing-file/static-symlink regressions.
- Post-merge Artwork Validation run `52890198303` (#1481) passed on main commit `40d20727324c42de017db79b6b4554cbc83dd859`; its log also confirms all 147 tests passed. Exact-head and post-merge gates are independently PASS.

### 367.2 Security scope and platform limits

- Descriptor-relative no-follow traversal closes the parent-directory symlink-swap race on platforms exposing the required primitives. Non-blocking open also prevents a raced FIFO from hanging the verifier; the final descriptor must identify a regular file.
- Platforms without descriptor-relative no-follow support retain a documented best-effort lstat/path-open fallback; do not describe that fallback as race-proof.
- This is filesystem path-resolution hardening only. It does not establish player identity, historical moment, source rights, source-page authenticity, artwork suitability or production approval.
- No source photographs or reviewer personal data were committed.

### 367.3 Eight workstreams — continuation gates

1. **Football AI & Difficulty:** produce genuine paired simulator-controlled AI-vs-AI and human-controlled traces, then obtain football-domain decision-quality review. Eight difficulty levels remain framework-only.
2. **Simulation Core & Performance:** attribute allocations and expensive operations in representative 22-player workloads; keep microbenchmarks diagnostic.
3. **Character Visual Production:** continue connected anatomical topology and deformation review; no facial scan exists and no production topology acceptance is claimed.
4. **Season Card Design:** produce the 72 actual per-size PNG renders across the approved season/edition matrix and obtain independent identity, event, rights and visual review.
5. **Project Integration:** continue portable adapter and Gate B preparation without touching Unreal Engine 5.9; Gate B remains NOT_RUN and UE remains HOLD.
6. **Tactical System Design:** broaden controlled legal-command execution coverage and validate multi-phase behavior without uncalibrated tactical-weight changes.
7. **Game Experience & Player Controls:** implement durable persistence, profile identity, migration and recovery with atomic-write and failure-recovery evidence.
8. **Artwork Discovery & Player Card Automation:** adjudication-before-bytes and race-resistant in-root asset reads are integrated. Next: assemble the private real-photo dataset with traceable provenance and independent adjudication, measure ranking/review quality, then validate the approved-source-to-crop-to-mask-to-composition-to-rendition-to-card-render pipeline.

### 367.4 Global controls

- PR #335 exact-head and post-merge Artwork Validation both passed; run IDs are recorded separately above.
- No validator, synthetic fixture, source hash, URL or license label alone proves identity, historical moment, legal permission or production suitability.
- No automatic artwork approval or production thresholds are introduced.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- No gameplay defaults, AI difficulty values, OVR binding, physics or tactical weights change without controlled calibration evidence and required approval.
- Missing ≠ Null ≠ Unknown ≠ Zero; corrections preserve lineage and historical snapshots.


## 368. AUD-002 V2.2 — cross-sheet measurement wording drift identified (2026-12-31)

### 368.1 Artifact identity and audit evidence

- Re-opened the user-supplied workbook `Bo_danh_muc_nen_tang_game_bong_da_v2_2_AUD002_sua_PHY02_ATTACK04.xlsx`. Its exact size (200,216 bytes) and SHA-256 (`1019c106911a4da24a16c8d3c5c2b6855e6d99d40995168d198d1d278e88b224`) match DOC-130; it contains 39 worksheets.
- Directly compared sheets 27 (measurement matrix), 36 (logical mapping) and 37 (subsystem traceability) for `ATTR_PHY_02` and `ATTR_ATTACK_04`.
- DOC-131 records a cross-sheet semantic consistency finding. Main commit: `b5b5650573b7a3f53ffbd588ab259bb77d29f51e`.
- CI for the documentation commit: Artwork Validation run `52890719285` (#1484) PASS; log confirms 147 tests passed. This CI validates repository checks, not workbook scientific validity.

### 368.2 Findings

- **ATTR_PHY_02 — Tốc độ tối đa:** sheet 27 correctly specifies peak running velocity (m/s) as the primary raw measure, with time/distance to peak and repeat variability as secondary descriptors. Sheet 36 still retains fatigue-decline wording and a maintenance/movement-cost method.
- **ATTR_ATTACK_04 — Canh thời điểm chạy chỗ:** sheet 27 correctly specifies signed run-initiation offset against a preregistered useful timing window (ms), with arrival-time error, spatial arrival error and onside margin as secondary measures. Sheet 36 still contains physical speed/fatigue and maintenance/cost wording.
- Sheet 37 does not duplicate those raw-measure/method fields; its read-only/proposed binding and measurement/calibration/ablation gates remain intact.
- Existing DOC-130 structural checks confirm matching attribute IDs across sheets 04/27/36/37, but ID-set equality does not establish semantic consistency of duplicated fields.

### 368.3 Governance and next decision

- DOC-055/DOC-056 owner-approved correction scope remains limited to the measurement matrix wording; this audit does not silently expand that scope.
- DOC-131 presents two controlled options requiring owner decision before any workbook revision: (1) propagate the approved sheet-27 measures/methods into sheet 36 for the two rows; or (2) declare sheet 27 the sole authoritative measurement source and make sheet 36 refer to it instead of duplicating those fields.
- No V2.3 workbook has been created or modified. No formal measure IDs, score formula, 0–99 anchors, OVR/G10 contribution, empirical validation or runtime binding are authorized by this finding.
- Keep AUD-002 G01–G09 evidence and expert approval gates in force; G10 remains locked. Do not infer empirical validity from structural checks or CI.


## 369. Artwork validation CI #1485 — post-audit verification (2026-12-31)

### 369.1 Exact commit and workflow result

- Commit under validation: `2783f364650047d11da94f112d4c19eb2cf3c245` (Master Handoff §368 / AUD-002 V2.2 cross-sheet audit).
- Card Seasons Artwork Validation run: `52890869000` (#1485), job `artwork-validator` ID `163742265168`: **completed / success**.
- The job log confirms **147 unit tests ran and passed** (`Ran 147 tests ... OK`).
- The job also completed the season register validation and tests, annual silhouette structural tests, procedural face candidate tests, base face morph manifest tests, base-head blockout mesh tests, integrated facial surface study export/tests, artwork JSON Schema validation, and candidate/review-board build and upload steps.

### 369.2 Interpretation and limits

- This is CI evidence for repository validators and candidate-generation steps on the recorded commit. It does not validate the scientific correctness of the user workbook, resolve the DOC-131 owner decision, or establish empirical validity of either attribute measurement.
- Candidate board generation, silhouette/morph/blockout tests and facial surface study tests do not constitute final artwork approval, production character topology acceptance, or a completed 72-render season-card set.
- The DOC-131 choice remains unresolved. Do not edit the uploaded workbook or create V2.3 until the owner explicitly selects one of its two controlled resolution options.

### 369.3 Eight workstreams — unchanged quality gates

1. **Football AI & Difficulty:** genuine paired simulator-controlled traces and football-domain decision-quality review remain required; eight levels remain framework-only.
2. **Simulation Core & Performance:** representative 22-player allocation/expensive-operation attribution remains required; microbenchmarks remain diagnostic.
3. **Character Visual Production:** connected anatomical topology and deformation review remain required; no facial scan or production topology acceptance is claimed.
4. **Season Card Design:** 72 actual per-size final PNG renders and independent identity, event, rights and visual review remain open.
5. **Project Integration:** portable integration work may continue; Gate B remains NOT_RUN and Unreal Engine 5.9 remains HOLD.
6. **Tactical System Design:** broaden controlled legal-command execution and multi-phase behavior coverage without uncalibrated tactical-weight changes.
7. **Game Experience & Player Controls:** durable persistence, profile identity, migration and failure recovery remain open.
8. **Artwork Discovery & Player Card Automation:** real-photo benchmark assembly, independent review/adjudication and full approved-source-to-card pipeline remain open.

### 369.4 Global controls

- Exact-head and post-merge CI are distinct evidence and must be recorded independently.
- No validator pass or synthetic fixture proves real-photo discovery quality, player identity, source rights, visual suitability or production readiness.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
- No gameplay defaults, difficulty values, OVR binding, physics or tactical weights change without controlled calibration and required approval.
- Missing ≠ Null ≠ Unknown ≠ Zero; corrections preserve lineage and historical snapshots.


## 370. Settings Snapshot staged-edit conflict guard — PR #337 (2026-12-31)

### 370.1 Merge and exact-head validation

- PR: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/337 — `fix(settings): reject snapshot import with pending edits`.
- Exact PR head: `6fe09d2236fb498cb3b763c37a5bc5c8ca90bf45`.
- C++ Simulation Core run `52892310244`: GCC, Clang and MSVC jobs all completed successfully.
- Card Seasons Artwork Validation run `52892310307`: completed successfully.
- No review submissions or inline review threads were present when checked; GitHub reported the PR mergeable. PR was squash-merged with expected-head SHA guard.
- Merge commit: `fb233ee812a6b59ce73d4a5ab97246d3299a9c23`.

### 370.2 Behavior and scope

- Settings import now returns explicit `SnapshotPendingChanges` when the target scope has staged edits, after complete snapshot parsing/validation and before committing imported values.
- Rejection preserves both applied values and staged edits. The caller must explicitly apply or cancel staged edits before retrying; regression coverage exercises rejection, preservation, cancel and subsequent successful import.
- Scope remains the in-memory snapshot codec boundary. No filesystem durability, atomic file replacement, profile identity/authentication, cloud sync, migration or gameplay-default changes are claimed.

### 370.3 Post-merge verification and global gates

- The merge operation succeeded. A post-merge workflow run for the merge commit was not returned by the commit-run lookup at the time of this entry; therefore post-merge CI is **NOT_VERIFIED**, not PASS.
- Keep exact-head CI and post-merge CI as separate gates. Recheck repository workflow history/merge-commit checks before treating this integration as fully verified.
- All eight workstreams remain active; this PR closes only the staged-edit overwrite hazard in workstream 7. Durable persistence, profile identity, migration and failure recovery remain open.
- Unreal Engine 5.9 remains HOLD; Career mode remains DEFERRED. No uncalibrated gameplay defaults, AI difficulty values, OVR bindings, physics or tactical weights are changed.


## 371. Settings Snapshot staged-edit conflict guard — post-merge CI verified (2026-12-31)

- Merge commit: `fb233ee812a6b59ce73d4a5ab97246d3299a9c23` (PR #337).
- Post-merge C++ Simulation Core run `52894046238`: GCC, Clang and MSVC jobs all completed successfully.
- Post-merge Card Seasons Artwork Validation run `52894046305`: artwork-validator completed successfully. A subsequent validation run `52894106269` also completed successfully.
- This closes the previously recorded post-merge CI verification gap for PR #337. It does not extend the implementation scope: settings persistence, profile identity, migration, atomic save and recovery remain open.

## 372. PR #339 — cross-compiler benchmark verification (2026-12-31)

### 372.1 Exact-head validation

- PR: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/339
- Exact head: `542b0b6b77d5c7efaee1eb7fba49e04db0f3b369`.
- C++ Simulation Core run `52895432581`: GCC job `163757338686`, Clang job `163757339046`, and MSVC job `163757339019` all completed successfully. All three executed MatchRuntime and layered diagnostic benchmarks; CTest passed 39/39 on each compiler.
- Artwork Validation run `52895432579`, job `163757338422`: completed successfully.
- The MatchRuntime benchmark checksum was `63700.0` on GCC, Clang and MSVC, establishing deterministic output parity for this fixture.

### 372.2 Observed allocation results

| Metric | GCC | Clang | MSVC |
|---|---:|---:|---:|
| Zero-substep setup allocations/call | 8 | 8 | 8 |
| One-substep total allocations/call | 14 | 14 | 15 |
| Estimated incremental allocations/call | 6 | 6 | 7 |
| Setup bytes/call | 21,736 | 21,736 | 21,814 |
| Total bytes/call | 22,504 | 22,504 | 22,622 |
| Estimated incremental bytes/call | 768 | 768 | 808 |

- The one-allocation difference and byte differences are recorded as toolchain/runtime observations, not assumed correctness defects. Cross-compiler allocation counts are not required to be identical; the benchmark's global scalar/array new shim does not cover aligned allocation.
- Layered benchmark outputs also show toolchain-specific allocation byte sizes and one MSVC-only allocation in the WorldStep fixture. Reused-workspace CCD cases report zero allocations on all three toolchains, while convenience CCD cases allocate. These are diagnostic observations, not full-match performance conclusions.
- Timing values are runner-specific and must not be ranked across these CI environments. No full-match FPS or production performance claim is made.

### 372.3 Disposition

- PR #339 remains OPEN and NOT MERGED. No review submissions or inline review threads were present at the latest check.
- The CI evidence validates build, benchmark execution and the current test suite; it does not provide scoped allocation attribution by runtime subsystem or cover aligned allocations.
- Continue with a separate, scoped attribution design before claiming that allocation hotspots have been identified. Do not change simulation behavior or optimize based solely on these aggregate microbenchmarks.

## 373. PR #339 and handoff verification PR #340 — merge disposition (2026-12-31)

### 373.1 PR #340 documentation handoff

- PR #340 (docs(handoff): verify settings post-merge CI and benchmark evidence) merged successfully.
- Merge commit: bf39f1b1c8c32b814e2e356909f65760be5d4987.
- Exact-head Artwork Validation run 52897181807, job 163763022174: completed successfully. The workflow completed its validators, candidate-board checks, schema validation and artwork unit tests.
- Post-merge Artwork Validation run 52897256374: completed successfully.
- PR #340 is documentation-only. It records PR #337 post-merge CI and PR #339 exact-head benchmark evidence; it does not establish production readiness for artwork or characters.

### 373.2 PR #339 benchmark instrumentation

- PR #339 merged successfully using expected head 542b0b6b77d5c7efaee1eb7fba49e04db0f3b369.
- Merge commit: f0100cde2070efce7abb0809967908ad1d6b6c2d.
- This supersedes §372.3's earlier OPEN / NOT MERGED disposition. Exact-head validation remains as recorded in §372.1: GCC, Clang and MSVC C++ jobs PASS, both benchmarks executed, 39/39 CTest per compiler, Artwork Validation PASS, and checksum parity 63700.0.
- A post-merge workflow run or combined status for merge commit f0100cde2070efce7abb0809967908ad1d6b6c2d was not returned by the repository workflow lookup at this check. Therefore post-merge CI is NOT_VERIFIED, not PASS.
- The merged change improves benchmark measurement hygiene only. Aligned allocations remain excluded, and no per-subsystem allocation attribution has been produced. Do not claim that allocation hotspots have been identified or that MatchRuntime performance has improved.

### 373.3 Next gates

- Recheck post-merge CI for PR #339 independently; do not infer it from exact-head CI.
- Continue with scoped allocation attribution before proposing runtime allocation optimization.
- PR #337 post-merge CI remains verified as recorded in §371.
- Unreal Engine 5.9 remains HOLD; Career mode remains DEFERRED; all eight workstreams remain active.

## 374. Nine-workstream continuation — exact-head CI and open review gates (2026-12-31)

### 374.1 PR #342 — Input Control & Accessibility
- Exact head: `d2935ed476267d2134b8384a7530176e38c2969b`.
- C++ Simulation Core run `52921747082`: completed successfully; GCC job `163843270525`, Clang job `163843270924`, and MSVC job `163843270978` all PASS.
- Artwork Validation run `52921747078`: PASS.
- The preceding head `37f8a8cfbd32c18c9417400790502769b2b89adb` exposed two failing assertions in `input_binding_tests`; the implementation semantics and test expectations were corrected. The failures were not suppressed.
- PR body was refreshed to record confirmed CI and remaining scope. PR remains OPEN, mergeable, unmerged, with no review submissions or inline review threads at the latest check.
- Ordered gesture recognition, hold/double-tap timing, device profiles, session adapter, paired semantic tests and usability/fairness playtests remain incomplete.

### 374.2 PR #347 and #349 — MatchRuntime command-density workload corpus
- PR #347 exact head: `d951b6f22396d15ec9d3b982dc2945165eee8120`; C++ Simulation Core run `52905518925` and Artwork Validation run `52905518953` both PASS.
- PR #349 exact head: `ea658b4c47cb0e84f7ab11351bb0938140419beb`; C++ Simulation Core run `52917222498` and Artwork Validation run `52917222469` both PASS. GCC, Clang and MSVC C++ jobs passed.
- The corpus separates neutral/no-command, one-player-commanded and all-22-player-commanded fixtures using the same initial 22-player state and measurement protocol.
- PR #349 is intentionally stacked on PR #347 and changes only the workload corpus file relative to that base; this avoids duplicating the base PR diff.
- These fixtures remain diagnostic only. They do not add player-player collision response, tactical AI, rules, finite pitch boundaries or full-match orchestration. No performance improvement, representative match-wide workload, allocation attribution or performance gate is claimed.
- Both PRs remain OPEN and unmerged; review/merge gates remain outstanding.

### 374.3 PR #348 — whole-candidate facial topology validation
- Exact head: `aa4483c1bba07ced79a60fe94a0416bbe6b1c066`.
- Card Seasons Artwork Validation run `52905715758` and Workstream Acceptance Utilities run `52905715729` both PASS.
- Validator now counts connected components across the complete candidate and rejects stale/contradictory connectivity metadata; regression coverage confirms the current three disconnected regions are not mislabeled as one connected mesh.
- This is validator integrity only. The facial candidate remains `HOLD_FOR_EVIDENCE`; eye, lip and nasal loops have not been connected, and no production topology/deformation acceptance is claimed.
- PR remains OPEN and unmerged.

### 374.4 PR description synchronization
- Updated PR #342 and PR #349 descriptions to replace stale pending-CI statements with the confirmed exact-head CI evidence and explicitly retained open review gates.
- This is documentation synchronization, not a change in implementation acceptance.

### 374.5 Workstream progress snapshot
Percentages are conservative engineering-completion estimates, not weighted averages of PR count or test count:
1. AI & Difficulty — 45%.
2. Simulation Core & Performance — 55%.
3. Character Visual Production — 28%.
4. Season Card Design — 32%.
5. Project Integration — 20%.
6. Tactical System Design — 55%.
7. Game Experience & Player Controls — 48%.
8. Artwork Discovery & Player Card Automation — 43%.
9. Input Control & Accessibility — 32%.

- The latest CI milestones do not independently close a full workstream. Do not raise percentages solely because validators or diagnostic fixtures pass.
- The current average is 40%; it is a tracking summary only and must not be interpreted as a product-completion score.
- UE 5.9 remains HOLD; Career Mode remains DEFERRED. No uncalibrated gameplay defaults, difficulty values, OVR bindings, physics or tactical weights are changed.


## 375. PR #349 — exact-head workload executable verification (2026-12-31)

### 375.1 CI execution evidence
- PR #349 head: `20f93416a9b8ecb032601d1b2c3484d9a092c634`.
- C++ Simulation Core workflow run `52923481820` completed successfully:
  - GCC job `163848926570`: corpus executable invoked and output captured.
  - Clang job `163848926888`: corpus executable invoked and output captured.
  - MSVC job `163848926826`: corpus executable invoked and output captured.
- All three compiler jobs ran `match_runtime_workload_corpus` after building it. Each emitted all three scenarios: `neutral_no_player_commands`, `one_player_commanded`, and `all_22_players_commanded`.
- Every scenario executed 10,500 calls and 10,500 fixed substeps. Each compiler reported checksum `10675.0` for all three scenarios.
- CTest passed 39/39 on GCC, Clang and MSVC.
- This supersedes §374.2's statement that the PR #349 corpus was only compiled / had not yet been executed. The earlier run `52917222498` remains a separate historical run and is not the evidence for executable invocation.

### 375.2 Diagnostic timing observations
Median ns/substep, in the order neutral / one-player / all-22:
- GCC runner: 46,858.8 / 47,037.9 / 49,439.3.
- Clang runner: 55,042.0 / 55,291.9 / 57,586.9.
- MSVC runner: 15,988.0 / 16,126.8 / 17,336.8.
- These are runner- and build-configuration-specific observations. Do not compare timing across different hosted runners or toolchains, extrapolate to full-match FPS, or treat the all-22 command fixture as dense collision / complete football simulation.
- The corpus reports event cardinalities and deterministic checksums, but does not provide per-scenario allocation attribution. No representative full-match workload, performance gate, or production performance claim is established.

### 375.3 PR and workstream disposition
- PR #349 description synchronized with the verified invocation, exact run/job IDs, checksums, CTest results and limitations.
- PR #349 remains OPEN, mergeable and NOT MERGED; no independent review or approval is claimed.
- Simulation Core & Performance progress remains 55%. This is an evidence milestone for the workload harness, not completion of runtime profiling or allocation attribution.
- Overall nine-workstream progress remains 40%; no percentage is raised solely for a CI/benchmark harness milestone.
- Continue with scoped allocation attribution and more representative runtime workloads. Preserve the current no-overclaim boundary.


## 376. PR #349 — workload fixture validation hardening and complete exact-head CI (2026-12-31)

### 376.1 Fixture integrity hardening
- PR #349 head: `1344bf6982ff462445a1c5b6113e24dd64fd3c23` on `workload/match-runtime-sparse-commanded-fixture`.
- The workload fixture validator now requires the exact roster IDs 1..22, unique IDs, and the expected 11-player team split.
- Every player command must reference an in-range roster player and each commanded player may appear only once.
- Added validator self-checks proving rejection of duplicate roster IDs, out-of-range roster IDs, incorrect team assignment, duplicate commands and unknown-player commands, while accepting the valid baseline fixture.

### 376.2 Exact-head CI
- C++ Simulation Core run `52928380584`: GCC job `163864908723`, Clang job `163864908809`, and MSVC job `163864908463` all completed successfully.
- Each compiler job completed its relevant configure/build, workload benchmark and test steps successfully.
- Artwork Validation run `52928380617`, job `163864908392`: PASS; all listed artwork validation, season-card board, face candidate, schema and unit-test steps completed successfully.
- This closes the previously pending MSVC and Artwork checks for this exact PR head. It does not replace independent code review or merge approval.

### 376.3 Disposition and limitations
- PR #349 remains OPEN and unmerged; no independent review/approval is claimed.
- Workload corpus remains diagnostic. It does not add player-player collision response, tactical AI, football rules, finite pitch boundaries or full-match orchestration.
- No allocation attribution, representative full-match profile, performance gate or production performance claim is established.
- Simulation Core & Performance remains 55%; overall nine-workstream tracking average remains 40%. CI completion alone does not justify a workstream percentage increase.


## 377. PR #350 — scoped MatchRuntime allocation attribution plan (2026-12-31)

- PR #350: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/pull/350
- Head: `a0fb4fcd16d733894ff9f824f3ccbaf7ee3248dc`.
- Adds `docs/DOC-132_MATCHRUNTIME_SCOPED_ALLOCATION_ATTRIBUTION_PLAN.md` as a documentation-only proposal.
- The document inventories explicit dynamic-container boundaries visible in `advanceMatch`, distinguishes source inspection from measured allocation counts, and specifies per-call metrics, result-lifetime boundaries, setup/output exclusions, separate timing and allocation passes, instrumentation options, validation gates and non-goals.
- Platform-native heap profilers are proposed for initial call-site discovery. A portable benchmark-only global allocation counter is gated on demonstrated coverage of scalar/array, aligned, sized-delete and nothrow forms across GCC, Clang and MSVC; a partial scalar-only override is explicitly insufficient.
- No runtime code/API changed. Allocation attribution remains NOT_IMPLEMENTED / NOT_MEASURED; no hotspot or optimization claim is made.
- Exact-head workflow lookup returned no runs at this check. PR #350 remains OPEN and unreviewed; do not treat this proposal as accepted or implemented until review.
- Simulation Core & Performance remains 55%; this design artifact does not satisfy the profiling/measurement acceptance gate.


## 378. All-nine-workstream execution checkpoint (2026-12-31)

This checkpoint records work initiated across all nine workstreams in the same execution cycle. It deliberately distinguishes active implementation PRs from newly opened scoped work items; opening an issue is coordination, not implementation completion.

### 378.1 Active implementation / evidence tracks
1. **AI & Difficulty:** PR #345 (football-domain trace review protocol) and PR #346 (review-record validator) remain open. Next acceptance is actual simulator-generated paired traces and domain review; serialized trace validation alone is not runtime AI validation.
2. **Simulation Core & Performance:** PR #347 (neutral/full-command workload), PR #349 (sparse workload and fixture guards), and PR #350 (allocation attribution design) remain tracked as separate proposals/implementation evidence. #349 exact-head CI is recorded in §376. Allocation counts/call-site evidence and representative full-match profiling remain unimplemented.
3. **Character Visual Production:** PR #348 validates whole-candidate connected-component claims; candidate remains disconnected and held. It does not create connected facial topology or production geometry.
4. **Season Card Design:** issue #351 opened: 72 actual PNG renders, provenance manifest, integrity validation and independent visual review. No claim that the 72 renders have been produced.
5. **Project Integration:** issue #352 opened: executable Gate B adapter parity contract, negative fixtures and machine-readable results. UE 5.9 remains HOLD.
6. **Tactical System Design:** issue #353 opened: deterministic multi-player coordination and opponent-response scenarios, specifically extending rather than duplicating existing Press/HoldShape/TimeManagement/RetainPossession coverage.
7. **Game Experience & Player Controls:** PR #343 remains open for durable persistence/recovery design. P0 policy decisions and executable storage/recovery behavior remain outstanding.
8. **Artwork Discovery & Player Card Automation:** issue #354 opened: source-backed real-player image benchmark, provenance, dual-review adjudication and measured evaluator/crop outcomes. No real-photo accuracy claim is made.
9. **Input Control & Accessibility:** PR #342 remains open with safe binding lookup/conflict validation. Hold/double-tap timing, ordered sequence representation/recognition, device profiles, session adapter and usability/fairness tests remain outstanding.

### 378.2 Work-item references
- #351 Season Card 72-render evidence set: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/issues/351
- #352 Integration Gate B parity tests: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/issues/352
- #353 Tactical multi-player scenario suite: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/issues/353
- #354 Artwork real-player benchmark: https://github.com/nguyennhk04work-prog/Football-Simulation-Game/issues/354

### 378.3 Control rules
- This is a synchronized nine-stream checkpoint, not evidence that nine code implementations were completed in one pass.
- Issues #351–#354 define bounded implementation deliverables and acceptance criteria; they do not count as completed work.
- Existing open PRs #342, #343, #345, #346, #347, #348, #349 and #350 require exact-head CI/review/merge tracking as applicable. Do not infer independent review from self-authored changes.
- Percentages remain unchanged: 01 AI 45%; 02 Simulation 55%; 03 Character 28%; 04 Season Card 32%; 05 Integration 20%; 06 Tactical 55%; 07 Experience 48%; 08 Artwork 43%; 09 Input 32%; arithmetic mean 40%.
- UE 5.9 remains HOLD; Career Mode remains DEFERRED. No uncalibrated gameplay, difficulty, OVR/G10 or physics values are introduced.


## 379. AI review-record validator hardening and nine-stream execution audit (2026-12-31)

### 379.1 AI & Difficulty — concrete code/test delta
- Extended PR #346 on branch `feat/ai-domain-review-record-validator-2026-12-31`.
- New validator checks reject duplicate phase IDs, overlapping or out-of-order inclusive frame ranges, invalid ISO-8601 calendar dates, and boolean placeholders for evidence references. The only boolean evidence field accepted is the explicit `initial_fixture_separate=true` assertion.
- Added four regression tests covering phase overlap/order, duplicate phase IDs, invalid calendar dates and boolean evidence placeholders.
- Source commit: `bddd681c385753ec7d64cfca7b192a8827587db7`; test commit / current PR head: `c4ab37249ef0707eb62fe08c7f207959e5dbd6a6`.
- Exact-head workflow runs: Workstream Acceptance Utilities run `52931023917` and Card Seasons Artwork Validation run `52931023875`; jobs reported success, including AI scenario tests. This is validator/test evidence only; it does not establish football-domain review quality or runtime AI behavior.
- PR #346 remains OPEN, has no independent review, and must not be merged solely on self-authored CI.

### 379.2 Cross-workstream verification snapshot
- Rechecked open PRs #342–#350: all nine PRs in that range remain open; review submissions are empty for #342–#350.
- Exact-head CI lookups show successful completed runs for #342, #343, #344, #345, #346, #347, #348, #349 and #350 as currently recorded. PR #349 remains the only one of these with mergeable=true at the check; others report mergeable=false and need mergeability/conflict diagnosis before merge.
- PR #349's three-compiler C++ core workflow run `52928380584` reports GCC, Clang and MSVC jobs successful. Its benchmark evidence remains limited to the three current MatchRuntime input-density fixtures and must not be extrapolated to full-match performance.
- PR #348's workflow run `52905715729` reports topology and supporting acceptance jobs successful; its candidate is still three disconnected facial patches, not a connected production mesh.
- No new implementation evidence was produced in this cycle for 04 Season Card, 05 Integration, 06 Tactical multi-player coordination, 07 durable storage/recovery, or 08 real-player artwork benchmark. Issues #351–#354 remain scoped work, not completed implementation.

### 379.3 Progress control
- Percentages remain unchanged pending acceptance evidence: 01 AI 45%; 02 Simulation 55%; 03 Character 28%; 04 Season Card 32%; 05 Integration 20%; 06 Tactical 55%; 07 Experience 48%; 08 Artwork 43%; 09 Input 32%; arithmetic mean 40%.
- This cycle's accepted implementation delta is confined to AI review-record validation hardening and regression coverage. The other eight streams were audited for current PR/CI/review state; that audit is not counted as implementation progress.
- UE 5.9 remains HOLD; Career Mode remains DEFERRED.


## 380. Synchronized nine-stream implementation cycle — 2026-12-31 afternoon

This section records code/test deltas made in one cycle across the workstreams. All new PRs are drafts/open pending independent review. A CI result is attributed only to the exact head SHA reported below; queued/in-progress/no-run states are not treated as passes.

### 380.1 Concrete changes and references
1. **AI & Difficulty — PR #346**
   - Added regression coverage for duplicate phase IDs, overlapping/out-of-order inclusive frame ranges, invalid ISO calendar dates and boolean evidence-reference placeholders.
   - Hardened the review validator to enforce these constraints; adjusted its own test discovery/import setup.
   - Exact head `e1a8e8120d7158947ab14447ca8c2424de729bc7`; Workstream Acceptance Utilities and Card Seasons Artwork Validation both PASS (runs `52934902244`, `52934902247`).
   - Remains review-record validation only; no live simulator-generated traces or football-domain adjudication have been delivered.

2. **Simulation Core & Performance — PR #349**
   - Added a benchmark preflight that reverses the supplied player-command vector and rejects fixtures whose authoritative output checksum changes with caller command ordering.
   - Exact head `f706b0d724930c76d33bdd382d26db521f5d7fcf`; C++ Simulation Core run `52935431782` and Artwork Validation run `52935431790` both completed SUCCESS. The preflight checks command-order invariance for the fixture outputs; this remains a benchmark diagnostic, not a performance result.
   - Allocation attribution and representative full-match workload remain unimplemented.

3. **Character Visual Production — PR #348**
   - Hardened whole-candidate topology validation against boolean values masquerading as schema version or connected-component integer metrics; added regression tests.
   - CI exposed that the shared acceptance workflow attempted to import the review-record test module on branches that do not yet contain its source module. Added a conditional test-module skip for those branches; the review-record suite remains active on PR #346 where its module is present.
   - Latest head `9e8b0e38bdbbfb3964340ffd5ff164bcac5976e9`; no workflow run was returned for this exact head after the shared-test-scope correction. Previous head had a failing AI utility job because its base did not contain the pending review-record module; do not mark this PR CI-green until a fresh run is recorded.
   - Candidate remains three disconnected patches; no connected anatomical topology or production mesh is claimed.

4. **Season Card Design — PR #356**
   - Added an opt-in `--require-complete` evidence gate requiring all 72 family/edition/size slots to be REVIEWED or REJECTED, with 72 distinct render paths and 72 distinct raster digests.
   - Default matrix generation remains NOT_REVIEWED and unchanged in intent; gate does not create renders or replace visual review.
   - Added tests for incomplete slots and reused render artifacts. Latest head `9b4432efce2dd1859ad65c2a3f206710c730ca6f`; Workstream Acceptance Utilities run `52935629892` and Artwork Validation run `52935629890` both completed SUCCESS.
   - The 72 actual PNGs have not been produced; stream percentage remains unchanged.

5. **Project Integration — PR #358**
   - Added portable coordinate adapter round-trip tests across signed/large coordinates, multiple origins and positive scales.
   - Exact head `1ec13c3d3783aefd1cf87123868a38a887d47b08`; no exact-head CI run available at checkpoint.
   - This is numerical coverage of the existing portable adapter, not cross-adapter parity. Gate B remains NOT_RUN/OPEN; no Unreal adapter is enabled while UE 5.9 is HOLD.

6. **Tactical System Design — PR #355**
   - Added a deterministic two-actor integration scenario: each explicitly selected actor receives an existing legal Press candidate and executes through MatchRuntime; the other 20 players receive no synthesized movement; no ball action is invented.
   - Corrected the test to assert movement toward each actor's target independent of whether the target lies to the left or right.
   - Exact head `006b8ae58534afb375b00f645f5110822a014c45`; C++ Simulation Core and Artwork Validation both PASS (runs `52934926563`, `52934926493`).
   - This proves multi-actor command execution only, not coordinated press/cover, opponent response or team-level tactical quality.

7. **Game Experience & Player Controls — PR #359**
   - Added a SettingsRegistry regression test proving a Global snapshot import does not publish a pending Profile edit or alter an already-applied Match setting.
   - Exact head `6bbbf68abe0abeb2bac276219de52a578f881c55`; C++ Simulation Core run `52935401576` and Artwork Validation run `52935401561` both completed SUCCESS.
   - This strengthens in-memory scope isolation only; durable storage, identity, atomic replacement and crash recovery remain unimplemented and P0 policy remains unapproved.

8. **Artwork Discovery & Player Card Automation — PR #357**
   - Source image SHA-256 metadata now requires exactly 64 lowercase hexadecimal characters; regression tests reject uppercase, non-hex, truncated and boolean placeholder values.
   - Exact head `7e90abd16ec8b24f909cabf5e0514e6448c1967c`; Artwork Validation run `52935126772` PASS.
   - This proves canonical digest syntax only, not identity, image rights, discovery precision or visual quality.

9. **Input Control & Accessibility — PR #342**
   - Added regression tests rejecting invalid device/action enum values, unknown context bits and exact duplicate physical-to-semantic mappings; duplicate entries must not resolve by vector order.
   - Exact head `13ac0965ad48c257ed1a676c4f89ee77f14b8725`; no exact-head C++ workflow run was returned at checkpoint. Do not claim CI acceptance yet.
   - Hold/double-tap recognition, ordered sequences, device profiles, session adapter and usability/fairness validation remain incomplete.

### 380.2 Merge/review/acceptance controls
- New draft PRs: #355 Tactical, #356 Season Card, #357 Artwork Discovery, #358 Integration, #359 Experience/Settings. All remain open and unmerged.
- Existing PRs #342, #346, #348, #349 remain open and unmerged. PR #346 exact-head CI passed; PR #355 exact-head CI passed; PR #357 Artwork Validation passed. PR #349, #355, #356, #357 and #359 have exact-head successful CI; PR #346 has exact-head successful acceptance CI. PR #342 and #358 have no exact-head CI run returned, and PR #348 has no exact-head run returned after its latest correction.
- No independent review is claimed for any of these changes.
- PR #342, #346, #348, #355, #356, #357, #358 and #359 currently report mergeable=false on refresh; PR #349 reports mergeable=true. Do not merge solely on self-authored CI; independent review is still absent.
- No local C++/Python test execution is claimed; evidence here is from GitHub Actions only.

### 380.3 Progress percentages — unchanged
01 AI 45%; 02 Simulation 55%; 03 Character 28%; 04 Season Card 32%; 05 Integration 20%; 06 Tactical 55%; 07 Experience 48%; 08 Artwork 43%; 09 Input 32%. Arithmetic mean remains 40%.
- New tests and validators improve quality gates but do not satisfy their respective product-level acceptance milestones. Therefore no percentage is increased.
- UE 5.9 remains HOLD; Career Mode remains DEFERRED.


## 381. Nine-stream lock-in checkpoint — 2026-12-31

### 381.1 New implementation delta
- **Character Visual Production / PR #348**: hardened `_count_connected_components` so malformed region containers, non-list vertex arrays and non-list quad arrays do not crash topology summarization. Structural defects remain the responsibility of `_validate_patch`; summary generation now safely skips malformed containers. Added regression cases for `None`, integer and string containers.
- Latest PR #348 head: `797b7a8aafe7cbb059ff6ef33f06e64eda854ffc`.
- Exact-head GitHub Actions push run `52938023193` (Card Seasons Artwork Validation) completed SUCCESS. This validates the configured artwork workflow on that commit; it is not evidence of connected character topology or a production mesh.

### 381.2 Exact-head workflow refresh
All nine currently tracked PR heads have a successful exact-head **Card Seasons Artwork Validation** push run:
- #342 `13ac0965ad48c257ed1a676c4f89ee77f14b8725` — run `52934160955`.
- #346 `e1a8e8120d7158947ab14447ca8c2424de729bc7` — run `52934895309`.
- #348 `797b7a8aafe7cbb059ff6ef33f06e64eda854ffc` — run `52938023193`.
- #349 `f706b0d724930c76d33bdd382d26db521f5d7fcf` — run `52935424633`.
- #355 `006b8ae58534afb375b00f645f5110822a014c45` — run `52934920504`.
- #356 `9b4432efce2dd1859ad65c2a3f206710c730ca6f` — run `52935625217`.
- #357 `7e90abd16ec8b24f909cabf5e0514e6448c1967c` — run `52935119015`.
- #358 `1ec13c3d3783aefd1cf87123868a38a887d47b08` — run `52935348082`.
- #359 `6bbbf68abe0abeb2bac276219de52a578f881c55` — run `52935395389`.
- These are artwork-workflow results only. They do not substitute for the relevant C++/domain workflow or product acceptance evidence. In particular, no exact-head C++ workflow result was returned in this refresh for #342 or #358.

### 381.3 Review and merge control
- PRs #342, #346, #348, #349, #355, #356, #357, #358 and #359 remain OPEN and UNMERGED at this checkpoint.
- Review submissions: zero on each of the nine PRs; inline review threads: zero on the sampled review refresh. No independent review or approval is claimed.
- Mergeability snapshot: #349 and #355–#357 reported mergeable=true; #342, #346, #348, #358 and #359 reported mergeable=false in the latest metadata refresh. Recheck mergeability before any merge; do not merge solely on self-authored CI.

### 381.4 Progress accounting
- Keep the last accepted progress baseline unchanged: 01 AI 45%; 02 Simulation 55%; 03 Character 28%; 04 Season Card 32%; 05 Integration 20%; 06 Tactical 55%; 07 Experience 48%; 08 Artwork 43%; 09 Input 32%; arithmetic mean 40%.
- The new Character validator hardening and nine passing artwork workflow runs strengthen test/evidence hygiene, but do not complete production acceptance milestones. No percentage is increased.
- UE 5.9 remains HOLD; Career Mode remains DEFERRED. No local test execution, independent review, or PR merge is claimed.


## 382. Artwork benchmark path portability hardening — 2026-12-31

- **Workstream 08 / PR #357** found a real validation defect: the source-image path guard previously searched for a doubled backslash sequence, so a single Windows-style backslash could pass the POSIX-path precheck and be interpreted differently across platforms.
- Corrected `_open_regular_file` to reject any backslash character in `sourceImagePath`, preserving the manifest's portable relative-POSIX-path contract.
- Added regression test `test_rejects_single_backslash_path_separator` using exactly one runtime backslash.
- PR #357 latest head: `b0304850060b3c3623cc56c4a257a0d668bb207e`.
- Exact-head Artwork Validation run `52938685706` completed SUCCESS. This run includes the artwork validator/test workflow; it is not an independent visual review, rights verification or player-identity adjudication.
- PR #357 remains OPEN, UNMERGED and draft. No independent review is claimed.
- This is a meaningful hardening of the artwork source-asset gate, but it does not satisfy the real-photo benchmark dataset, provenance or dual-review acceptance milestone. Workstream 08 remains 43%.

### 382.1 Nine-stream progress control
No other stream receives a percentage increase from this change. Maintain the last accepted baseline: 01 AI 45%; 02 Simulation 55%; 03 Character 28%; 04 Season Card 32%; 05 Integration 20%; 06 Tactical 55%; 07 Experience 48%; 08 Artwork 43%; 09 Input 32%; mean 40%.


## 383. LOCK-IN portfolio execution cycle — 2026-12-31

### 383.1 Mandatory protocol and live-state refresh
- Read the full `docs/PROJECT_WORKING_PROTOCOL_9_WORKSTREAMS.md` (blob `b507a0dfdaf95ab27a21b9a9f9f02acc4d5359b7`) before work.
- Read the Master Handoff authority section and reconciled current PR, issue, branch, head SHA, review and workflow state directly from GitHub.
- Nine PRs remain OPEN and UNMERGED: #342, #346, #348, #349, #355, #356, #357, #358, #359.
- Review submissions and inline review threads: zero on all nine PRs at this cycle's refresh.
- Mergeability snapshot: #349 reported mergeable=true; the other eight reported mergeable=false. Recheck before any future merge.
- Open dedicated acceptance issues remain #351 (72 Season Card renders), #352 (Gate B adapter parity), #353 (multi-player tactical coordination/opponent response), #354 (real-player artwork benchmark and dual review).

### 383.2 New implementation findings and changes
**Workstream 03 — Character Visual Production / PR #348**
- Found a concrete crash path in `_validate_patch`: malformed vertex records (e.g. `None`, integer or string) were first recorded as validation errors, but a later face-validation expression called `len(vertex)` and iterated its contents without checking its type. This converted a useful validation result into an uncaught TypeError.
- Changed the validator to track whether all vertex records are structurally valid and skip geometry calculations for malformed vertex data.
- Added regression cases for malformed vertex records and boolean coordinate values.
- Source commit: `feecd9da37358ead255d7a06507b81d5835748f0`; test/head commit: `92db8e8b7b275ae1397bfa9736ad8d211985d028`.
- At checkpoint, no workflow run was returned for the new exact head. Status: IMPLEMENTED, CI NOT YET VERIFIED. Do not claim PASS.

**Workstream 04 — Season Card Design / PR #356**
- Found Python's bool/int subtype edge case: `True == 1`, so the existing `schema_version != 1` check accepted boolean `True` as schema version 1.
- Hardened schema validation to require an integer and explicitly reject booleans.
- Added regression test `test_rejects_boolean_schema_version`.
- Source commit: `fdbc3b47bd04351eacac217590f5a3341a249e7d`; test/head commit: `bb143a79af050a63148b5d580256918f2351939a`.
- Exact-head Workstream Acceptance Utilities run `52941242892` and Card Seasons Artwork Validation run `52941242980` were IN_PROGRESS at checkpoint. No PASS claimed.

### 383.3 Live exact-head workflow snapshot
- #342 `13ac0965ad48c257ed1a676c4f89ee77f14b8725`: no pull_request run returned; push run `52934160955` is Artwork Validation only. Relevant C++ workflow remains unverified at exact head.
- #346 `e1a8e8120d7158947ab14447ca8c2424de729bc7`: Workstream Acceptance Utilities `52934902244` PASS; Artwork Validation `52934902247` PASS.
- #348 `92db8e8b7b275ae1397bfa9736ad8d211985d028`: no exact-head workflow run returned after the new validator fix.
- #349 `f706b0d724930c76d33bdd382d26db521f5d7fcf`: C++ Simulation Core `52935431782` PASS; Artwork Validation `52935431790` PASS.
- #355 `006b8ae58534afb375b00f645f5110822a014c45`: C++ Simulation Core `52934926563` PASS; Artwork Validation `52934926493` PASS.
- #356 `bb143a79af050a63148b5d580256918f2351939a`: Workstream Acceptance Utilities `52941242892` IN_PROGRESS; Artwork Validation `52941242980` IN_PROGRESS.
- #357 `b0304850060b3c3623cc56c4a257a0d668bb207e`: Artwork Validation `52938692273` PASS.
- #358 `1ec13c3d3783aefd1cf87123868a38a887d47b08`: no pull_request run returned; push run `52935348082` is Artwork Validation only. Relevant C++ workflow remains unverified at exact head.
- #359 `6bbbf68abe0abeb2bac276219de52a578f881c55`: C++ Simulation Core `52935401576` PASS; Artwork Validation `52935401561` PASS.
- Workflow PASS refers only to the named workflow, not product acceptance. No local test execution is claimed.

### 383.4 Portfolio findings and remaining work by stream
1. **AI & Difficulty / #346** — validator and record-completeness tooling only; no simulator-generated paired AI-vs-AI/Human-vs-AI traces or football-domain adjudication. Continue with real trace production and review; do not infer AI quality from schema tests.
2. **Simulation Core & Performance / #349** — sparse/neutral/full-command workload corpus runs in CI, but runner-local microbenchmarks are diagnostic only. Allocation attribution and representative full-match workload remain absent; no full-match performance claim.
3. **Character Visual / #348** — validator crash path fixed but exact-head CI pending; facial candidate remains three disconnected patches, not a connected production mesh or approved rig/deformation asset.
4. **Season Card / #356** — boolean schema defect fixed; actual 72 PNG outputs, provenance, independent visual review and exact-head workflow completion remain outstanding.
5. **Project Integration / #358** — portable coordinate round-trip tests only; no second adapter enabled and Gate B cross-adapter parity remains NOT_RUN. UE 5.9 remains HOLD.
6. **Tactical System / #355** — deterministic multi-actor command execution coverage exists; coordinated press/cover, opponent response and team-level tactical quality remain unproven; issue #353 tracks the next acceptance suite.
7. **Game Experience / #359** — in-memory settings scope isolation test passes; durable storage, identity, atomic replacement, crash recovery and P0 policy remain unresolved.
8. **Artwork Discovery / #357** — path portability and canonical SHA-256 validation are hardened; real-player benchmark, image rights/provenance, identity adjudication, dual review and metrics remain outstanding under issue #354.
9. **Input & Accessibility / #342** — binding validation rejects ambiguity and unsupported sequence representation; hold/double-tap/ordered sequence recognizers, device profiles, session adapter and usability/fairness tests remain incomplete. Exact-head C++ CI not verified in this refresh.

### 383.5 Progress accounting
- Keep baseline unchanged: 01 AI 45%; 02 Simulation 55%; 03 Character 28%; 04 Season Card 32%; 05 Integration 20%; 06 Tactical 55%; 07 Experience 48%; 08 Artwork 43%; 09 Input 32%; arithmetic mean 40%.
- The two fixes above improve validator robustness, but do not meet product-level acceptance milestones. No percentage increase.
- UE 5.9 remains HOLD; Career Mode remains DEFERRED. No PR merge or independent review is claimed.

### 383.6 Next actions
- Verify exact-head CI for #348 and completion of both #356 runs; inspect job logs, not just aggregate conclusion.
- Resolve why #342 and #358 have no relevant exact-head C++ workflow result; do not treat Artwork Validation as a substitute.
- Continue independent, evidence-backed work in all nine streams, prioritizing product-level acceptance blockers and not adding unsupported gameplay or content assumptions.


### 383.7 Final verification refresh
- Season Card PR #356 exact head `bb143a79af050a63148b5d580256918f2351939a`:
  - Workstream Acceptance Utilities run `52941242892`: all four jobs PASS, including season-card-matrix-tests.
  - Card Seasons Artwork Validation run `52941242980`: artwork-validator PASS.
  - This verifies the boolean schema-version regression test on the exact PR #356 head. It does not create or review the 72 production renders.
- Character PR #348 remains at `92db8e8b7b275ae1397bfa9736ad8d211985d028`; no exact-head push or pull_request workflow run was returned by the final refresh. The new malformed-vertex regression remains IMPLEMENTED but CI NOT VERIFIED.
- The prior section 383.3 CI snapshot should be read together with this update; #356 is now PASS rather than IN_PROGRESS.
