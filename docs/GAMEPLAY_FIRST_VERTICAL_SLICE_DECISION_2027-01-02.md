# Gameplay-First Playable Football Vertical Slice — Decision & Delivery Contract

Status: OWNER-APPROVED; explicitly confirmed by Owner on 2027-01-02  
Decision issue: #374  
Effective: 2027-01-02

## 1. Strategic objective
Replace broad parallel feature expansion as the primary delivery objective with a Playable Football Vertical Slice. The next meaningful product milestone is a reproducible, observable football simulation driven by the real FootballSimCore, first through a lightweight 2D debug/replay viewer and then through increasingly complete match scenarios.

Preserve existing source, tests, tools, data and design work. This is reprioritization and scope freeze, not a destructive reset.

## 2. Priority order
1. Simulation Core: real match loop, movement, ball interaction, possession and deterministic stepping.
2. Integration: expose actual Core output to the viewer; keep presentation read-only and engine-independent.
3. AI & Difficulty: close perception → decision → team coordination → legal command → MatchRuntime execution against live simulator state.
4. Tactical System: team behavior and legal command execution in the live loop.
5. Game Experience + basic Input: minimum controls and observability needed to inspect and operate the slice.
6. Deferred workstreams: Character Visual, Season Card and Artwork Automation are maintenance-only for now. No new feature expansion unless it directly unblocks gameplay or addresses critical correctness, security, provenance, rights or data-loss risk.

## 3. Work allocation target
Planning target only; not a measured staffing or time report:
- 70% gameplay core and integration.
- 20% verification, debugging, observability and defect correction.
- 10% maintenance of deferred workstreams.
Revisit allocation only with evidence of capacity, dependencies or a changed critical path.

## 4. Delivery sequence
### A. Technical audit and debt triage
Verify source review findings against the default branch and tests:
- Same-namespace MatchState / MatchAdvanceResult declarations across MatchCore and MatchRuntime headers.
- Runtime and PresentationSnapshot fixed 22-player validation.
- Exception use at engine-facing boundaries and Unreal compatibility.
- Hot-path allocations using representative benchmark evidence.
- Boost multiprecision's actual dependency and value; no removal without correctness/performance comparison.
- Stale README entry points and misplaced tools/card_seasons/README.md content.
- Licensing ownership/rights before adding a LICENSE file.

### B. 2D snapshot viewer
Use existing makePresentationSnapshot read-only value boundary. Prefer a dependency-free viewer and a narrow export contract over introducing a second simulation engine. The viewer must render imported real snapshot data and must not fabricate live gameplay state. First view covers pitch coordinate plane, players, ball, velocity direction, IDs and possession where present. AI overlays wait until the runtime snapshot exposes those values.

### C. Minimal gameplay loop
- 1v1 / 2v2: player movement, ball movement, ball contact and basic control.
- 5v5: passing, possession, shooting, goalkeeper and basic team attack/defence.
- 11v11: expand roster and prove full match lifecycle/rules needed for intended slice.

Flexible player-count support is an engineering capability, not permission to bypass team, competition or match-law validation. Preserve a distinct full-match 11v11 acceptance profile.

### D. Unreal integration
Retain Unreal Engine 5.9 as current target. Its explicit HOLD remains active until the existing cross-workstream readiness gate is found, read and satisfied. A 2D viewer does not unlock UE integration or select a different engine.

## 5. Scope freeze and PR policy
- No new feature expansion in Character Visual, Season Card and Artwork Automation unless it unblocks the vertical slice or fixes critical correctness/security/provenance/rights/data-loss issues.
- Keep Game Experience and Input active only for minimum vertical-slice operation and inspection; defer complex chord/gesture recognition.
- Do not mass-close or mass-merge existing PRs. Classify each as: (a) direct vertical-slice dependency, (b) critical maintenance/correctness, (c) deferred feature expansion, or (d) obsolete/duplicate.
- Existing independent review, exact-head CI, branch protection and acceptance requirements remain unchanged.
- Do not open additional workstreams or governance documents without a demonstrated dependency on the vertical slice.

## 6. Acceptance evidence
A milestone is not complete because code, schema, test or viewer shell exists. Evidence must demonstrate:
- Viewer opens and consumes data produced from makePresentationSnapshot on real MatchRuntime state.
- Player and ball poses update across real simulation steps.
- Replay can reproduce a captured sequence.
- 1v1/2v2 movement and ball interactions are demonstrated before claiming that milestone.
- 5v5 passing, possession, shooting, goalkeeper and team behaviors are demonstrated before claiming the 5v5 milestone.
- A complete-match claim requires 11v11, match lifecycle and applicable rules/edge cases.
- Attach reproducible run steps and representative screenshots/video or equivalent output, plus known limitations.

## 7. Reporting
Report three separate layers: engineering implementation/tests; demonstrated gameplay behaviors; player-visible product readiness.
No progress percentage increases from documentation, scaffolding, validator-only changes or tests alone. Keep existing percentages unchanged until the relevant gameplay acceptance milestone is demonstrated.

## 8. Decision record and trade-offs
- Recommendation accepted: prioritize a 2D viewer and small vertical slice over continued broad workstream expansion.
- Alternatives considered: (i) continue all nine feature tracks equally — rejected because core gameplay is not yet observable; (ii) switch engine now — rejected because no comparative end-to-end evidence exists and the Core is intentionally engine-independent; (iii) immediately build full 11v11 — deferred until smaller scenarios expose movement/ball/AI defects faster.
- Trade-offs: slower card/art/character production; earlier exposure of simulation defects; additional viewer/export maintenance; no change to final engine commitment.
- Confidence: high for strategic pivot; medium for first viewer implementation pending a real Core exporter.
- Revisit if the viewer cannot consume the snapshot contract without compromising Core boundaries, or comparative measured evidence shows a materially better approach.
- Hard boundaries retained: legal/licensing/privacy, safety/security, independent review, CI, branch protections, product acceptance, UE 5.9 HOLD, Career Mode DEFERRED and AUD-002 authoritative-source invariants.
