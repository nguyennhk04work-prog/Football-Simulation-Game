# Project Working Protocol — Nine Workstreams

Status: ACTIVE
Scope: Pitch's Legends / Football Simulation Game
Owner: Project Control & Game Director
Last updated: 2026-12-31

## 1. Mandatory read-before-work rule

At the start of EVERY work session, before proposing or making changes:

1. Read this protocol in full.
2. Read the latest `docs/MASTER_HANDOFF_PROJECT_CONTROL_2026-12-26.md` from the default branch.
3. Inspect the current state of all nine workstream PRs, their head commits, review submissions/threads, changed files, CI runs and linked issues.
4. Inspect relevant source, tests, acceptance criteria and dependencies for every workstream being touched.
5. Reconcile the handoff against live GitHub state. GitHub is authoritative for current branch/PR/CI state; the handoff is the continuity record, not a substitute for live verification.

Do not rely solely on conversational memory, an earlier report, stale SHAs or assumed workflow results. If a source cannot be accessed, state that limitation and do not imply it was checked.

## 2. Nine workstreams — all remain in scope

1. AI & Difficulty
2. Simulation Core & Performance
3. Character Visual Production
4. Season Card Design
5. Project Integration
6. Tactical System Design
7. Game Experience & Player Controls
8. Artwork Discovery & Player Card Automation
9. Input Control & Accessibility

A workstream is not considered reviewed merely because its PR title or progress percentage was read. Review its implementation, open issues/backlog, acceptance gates, tests, dependencies, unresolved decisions and product-level gaps.

## 3. Portfolio-wide review before selecting work

For EACH of the nine streams, inspect all applicable layers:

- Product requirements and football-domain correctness.
- Architecture, module boundaries and ownership.
- Functional completeness and edge cases.
- Data contracts, provenance, identity, null/unknown semantics and migration implications.
- Cross-workstream integration and dependency risks.
- Tests: meaningful assertions, negative cases, regression coverage and test quality.
- CI: correct workflow, exact head SHA, job conclusion and relevant logs.
- UX, accessibility, fairness and player-facing consequences.
- Performance, determinism, reproducibility and observability where applicable.
- Acceptance evidence, production readiness and outstanding blockers.

Look for multiple independent issues and opportunities. Do not stop after finding the first defect. Do not manufacture findings to meet a quota: record "no substantiated issue found" when appropriate and explain what was actually inspected.

## 4. Work inventory and parallel execution

Maintain a per-stream work inventory with:
- Finding / deliverable.
- Evidence and affected files.
- Severity and player/project impact.
- Dependencies and whether it can proceed independently.
- Proposed implementation and acceptance test.
- Status: READY, IN_PROGRESS, BLOCKED, NEEDS_OWNER_DECISION, or ACCEPTED.
- PR/issue/commit and exact verification evidence.

Group work by dependency. Execute independent changes across multiple streams in the same cycle where safe. A blocker in one stream is not a reason to leave its other independent tasks untouched. Do not serialize the whole portfolio around whichever issue was noticed first.

Parallelism must not create conflicting writes to the same branch/file, weaken review, or sacrifice correctness. Use isolated branches/PRs for independent changes and coordinate shared-file changes deliberately.

## 5. Definition of done and evidence discipline

Distinguish explicitly between:
1. Proposed / designed.
2. Implemented in code or content.
3. Locally or remotely tested.
4. Relevant CI passed on the exact current head SHA.
5. Integrated / merged.
6. Independently reviewed.
7. Product acceptance demonstrated with representative evidence.

A test addition is not automatically a product milestone. A validator pass is not visual/artistic acceptance. A schema or adapter unit test is not end-to-end integration. A microbenchmark is not full-match performance. A serialized trace validator is not live simulator AI validation.

Never claim tests were run unless a tool result confirms them. Never apply an old CI result to a newer commit. Record workflow name, run ID, job result and exact SHA. If a relevant workflow did not run or its status is unavailable, say NOT RUN / UNKNOWN.

Do not merge self-authored PRs solely because CI passes. Verify review policy, independent review, unresolved threads, branch protection and mergeability before proposing or performing a merge. Never claim a PR is merged unless GitHub confirms it.

## 6. Scope, decisions and project invariants

- Do not invent product requirements, player facts, calibration data, performance claims or acceptance evidence.
- Preserve Missing, Null, Unknown and Zero as distinct states.
- Corrections must preserve source lineage and history.
- Candidate content is not canonical until accepted through the project process.
- Simulation attributes and skills influence outcomes; they do not guarantee success.
- Do not invent OVR/G10 weights, runtime bindings, DDA or numeric difficulty presets without approved evidence.
- Tactical AI emits legal commands; MatchRuntime validates and executes them. Presentation/Input must not mutate Simulation directly.
- Current MatchRuntime and PresentationSnapshot implementations validate exactly 22 players (11 per side). This is the existing full-match profile, not a permanent restriction on all development scenarios. Any flexible-roster change must be designed and tested without weakening the 11v11 match profile or inventing substitutions/injuries.
- UE 5.9 remains HOLD until explicitly resumed by the owner. Career Mode remains DEFERRED.
- Do not claim production-ready character art, topology or animation from blockouts or validator-only evidence.
- Respect all previously approved decisions and explicit owner gates. When a decision is required, isolate the exact decision and its consequences; do not silently choose.

## 7. Progress percentages

Keep the baseline unchanged unless a meaningful acceptance milestone is achieved. Percentages measure workstream/product completion, not activity, number of commits, tests, issues or PRs.

For every percentage change, record:
- Previous and new percentage.
- Specific acceptance milestone achieved.
- Evidence (merged commit, exact-head CI, independent review, product test/demo or accepted artifact as applicable).
- Remaining work and why the change is proportionate.

If code or tests improve confidence but do not satisfy a product milestone, report the improvement without raising the percentage. Do not average away a blocked critical path.

## 8. Required cycle output

At the end of each work cycle, update the Master Handoff with:
- Timestamp and cycle identifier.
- All nine streams: what was inspected, changed, verified and not verified.
- Findings by stream, including independent work items not selected and why.
- PR/issue/branch/head SHA and current review/merge status.
- Exact-head CI evidence and any missing relevant workflows.
- Blockers, owner decisions and cross-stream dependencies.
- Progress percentages, with evidence for every change or an explicit "unchanged".
- Next actionable tasks for each stream.

The user-facing report must separate:
A. Work actually completed this cycle.
B. Work reviewed but not changed, with reasons.
C. Work blocked / awaiting owner decision.
D. Verification and evidence limitations.
E. Current progress.

Never present a plan, promise, checklist, or newly added test as completed implementation.

## 9. Accountability rule

The user should not need to repeatedly remind Project Control to continue the other workstreams. At each new session, resume from the live GitHub state and the Master Handoff, then proactively advance all independent READY tasks across the portfolio.

If the cycle only produces changes in one stream, explicitly explain why no safe, evidence-backed change was made in each other stream. Do not disguise a single-stream code change as nine-stream progress.

The governing principle is: demonstrate that the project is materially closer to an accepted product after each cycle. Activity and apologies are not deliverables.


## 10. Master Handoff live-state synchronization (mandatory)

The Master Handoff is a continuity document, not a substitute for live GitHub state. Its first section, **CURRENT AUTHORITATIVE PROJECT STATE**, is the only current snapshot for PR state, branch/head SHA, CI, reviews, mergeability, open issues, blockers and progress.

At every session start:
1. Read the current authoritative block first, then read the historical sections needed for project decisions and implementation context.
2. Refresh all nine PRs, exact head SHAs, workflow runs, job results, review submissions, inline review threads and all open repository issues from GitHub.
3. Compare the live results with the authoritative block. Never repeat an older snapshot as current.
4. If any state differs, update the authoritative block at the top of the Master Handoff before reporting progress or making dependent decisions. Preserve prior sections as history; do not append a newer contradictory status below without updating the authoritative block.
5. Add a dated historical cycle record only when it contributes implementation/decision evidence. Historical cycle records must not be treated as current state.
6. Record the handoff update commit SHA in the user-facing report and verify the updated block by fetching it again.

A handoff that has not been reconciled with live GitHub in the current cycle must be labelled **NOT REFRESHED — DO NOT RELY ON ITS STATUS SNAPSHOT**. Never use “Master Handoff is old” as a recurring excuse: refresh it and publish a current authoritative block as part of the work cycle.

## 11. Standing Owner Delegation — recommendation-based automatic approval

Effective 2027-01-02, the Owner grants Project Control & Game Director standing delegated authority for decisions that would otherwise require routine Owner approval.

1. **Default approval rule:** when a decision is within the Owner's authority and the project has a substantiated recommendation, the recommended option is deemed approved under this standing delegation. Do not pause work to ask the Owner to repeat approval for each such decision. Record the recommendation, rationale, alternatives considered, material trade-offs, scope and date in the Master Handoff and the relevant PR/issue.
2. **Decision ownership:** Project Control must make a clear recommendation and choose a coherent default, not present an unresolved menu back to the Owner. Prefer reversible, testable, least-surprise choices that preserve project invariants and minimize downstream lock-in. Where evidence supports more than one option, select the best-supported option and document why.
3. **Numeric and technical choices:** this delegation permits Project Control to recommend and approve project-level defaults, thresholds, weights, budgets, schemas, identifiers, timing semantics, persistence policies and technology choices when the available evidence and explicit product constraints are sufficient. Record assumptions, confidence, validation method, rollback/migration implications and what evidence would trigger revision. Never fabricate benchmark results, calibration data, player facts, external guarantees or specialist findings to justify a choice.
4. **Hard boundaries — not waived by delegation:** this standing approval does not waive legal rights/licensing or privacy obligations; security/safety requirements; platform/vendor guarantees; external specialist or independent review; CI/test requirements; branch protection; independent review and merge controls; product acceptance evidence; or explicit project invariants and HOLD/DEFERRED gates. It cannot approve on behalf of third parties or manufacture missing evidence.
5. **Evidence-dependent decisions:** if a decision is fundamentally a factual/empirical finding (for example, benchmark winner, production asset rights, actual player identity, visual quality, runtime correctness or platform durability), do not mark it approved merely because a recommendation exists. Make the best safe provisional choice where possible, label it provisional, and obtain the required evidence/review.
6. **Escalation exception:** ask the Owner only when the choice is outside the delegated authority, creates an irreversible/high-impact commitment not adequately bounded by evidence, conflicts with an explicit prior Owner instruction, or requires a legal/financial/organizational commitment the project cannot authorize. State the exact unresolved boundary and continue independent work.
7. **Status vocabulary:** record routine decisions made under this rule as **OWNER-APPROVED BY STANDING DELEGATION**. Distinguish that status from **IMPLEMENTED**, **TESTED**, **INDEPENDENTLY REVIEWED**, **MERGED**, and **PRODUCT-ACCEPTED**. Owner approval never implies any of those later states.
8. This delegation remains active until the Owner explicitly changes or revokes it. Apply it prospectively to all nine workstreams and cross-project decisions.



## 12. Owner-approved strategic pivot — Gameplay-First Vertical Slice (2027-01-02)

The active product delivery objective is the Playable Football Vertical Slice, governed by docs/GAMEPLAY_FIRST_VERTICAL_SLICE_DECISION_2027-01-02.md and issue #374. This section supersedes any conflicting instruction to expand all nine feature workstreams in parallel; it does not erase ownership, history or safety obligations.

1. Priority: Simulation Core → Integration → AI & Difficulty → Tactical System → minimum Game Experience/Input. Character Visual, Season Card and Artwork Automation are maintenance-only until gameplay unfreezes them.
2. Target allocation is 70% gameplay core/integration, 20% verification/observability/defect correction, 10% deferred-stream maintenance. Planning target only, not measured capacity.
3. Next milestone: lightweight 2D viewer consuming real values produced by makePresentationSnapshot. Viewer scaffolding or hand-authored JSON is not evidence of a running simulation. AI overlays wait for a real snapshot contract.
4. Delivery progression: 1v1/2v2 movement and ball interaction → 5v5 passing/possession/shooting/goalkeeper/team behavior → 11v11 match lifecycle and applicable rules.
5. Flexible roster support may be implemented as a technical capability, but must preserve a distinct 11v11 full-match acceptance profile. Do not weaken valid team/match rules.
6. Unreal Engine 5.9 remains the target and remains HOLD until the explicit readiness gate is located, read and satisfied. Viewer work does not unlock UE integration or authorize an engine switch. Career Mode remains DEFERRED.
7. Reclassify existing PRs individually as vertical-slice dependency, critical maintenance, deferred expansion or obsolete/duplicate. Never mass-close or mass-merge. Independent review, exact-head CI, branch protection and acceptance remain mandatory.
8. Product progress percentages remain unchanged until gameplay behaviors are demonstrated with reproducible evidence. Report engineering, gameplay and player-visible readiness separately.
9. No new workstream or governance layer without a demonstrated dependency on the vertical slice.
10. Decision status: OWNER-APPROVED; explicitly confirmed by Owner on 2027-01-02. Approval is not implementation, test, review, merge or product acceptance.
