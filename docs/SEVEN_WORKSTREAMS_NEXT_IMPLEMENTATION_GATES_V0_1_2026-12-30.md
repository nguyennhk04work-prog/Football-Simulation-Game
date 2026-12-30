# Seven Workstreams — Next Implementation Gates v0.1

Date: 2026-12-30 (UTC+7)
Base: `9b20ef4da53d04885cccb0360806d0518a71e783`
Status: execution contract; no gameplay defaults or Unreal work authorized.

This document turns the seven-stream checkpoint into concrete implementation gates. It is deliberately evidence-first: a stream is not complete because a document, test harness, generated artifact or PR exists. Each gate names the smallest valid evidence that can move the stream forward.

## 1. Football AI & Difficulty — sequential scenario gate

### Current boundary
The current phase-specific tests exercise individual observation frames. They do not prove that belief memory survives transitions or that the AI behaves coherently over a sequence.

### Required harness
Build an engine-independent deterministic scenario runner around the existing shared pipeline. The runner must:
- Own fixture ground truth separately from each actor's observation input. Candidate generation and decision code must receive only the actor's observation/belief view.
- Persist belief memory by stable actor identity across frames; age observations explicitly and expire them by declared policy rather than silently replacing unknown with zero.
- Advance authoritative scenario state only through legal commands and the existing MatchRuntime/rules interfaces. Never teleport possession or fabricate a restart, injury, substitution or referee event.
- Record every frame's observation, belief revision/age/confidence, candidates, candidate rejection reasons, coordination signals, selected intent, legal command, command result, and deterministic hash.
- Support AI-vs-AI and Human-vs-AI with the same perception/decision pipeline. Human ownership suppresses autonomous command emission only for the owned actor; all other actors continue.
- Replay the same seed/config/profile twice and report the first divergent frame and field.

### Minimum sequential fixtures
1. Build-up → receive under pressure → pass or carry.
2. Possession loss → nearest-player press → second-defender cover → recovery shape.
3. Human-controlled carrier → AI teammate support/width/depth → AI opponent pressure/cover.
4. Occlusion and stale observation → belief update → changed but evidence-bounded decision.

### Metrics and acceptance
Report per-fixture possession outcome, useful options, spacing/shape error, press-cover duplication, unassigned threat, invalid command rate, idle actor duration, decision latency and trace hash. Do not invent pass-rate or win-rate thresholds. Calibrate thresholds from reviewed repeated-seed baselines. All hard invariants must pass before football review. Run eight difficulty framework levels only when profiles exist; assert configured resource/quality budgets, not monotonic match outcomes. No default level, numeric preset, DDA or hidden-state access.

## 2. Simulation Core & Performance — allocation attribution gate

The 14 allocations / 22,504 bytes per call result is a diagnostic baseline from one GCC runner, not an optimization target by itself.

Before changing runtime code:
1. Add scoped allocation attribution around the same benchmark workload, separating setup/fixture construction, command preparation, runtime step, collision/contact, trajectory/event output and result copying.
2. Ensure the measured region excludes harness setup and output formatting; state the exact inclusion boundary.
3. Preserve 22 players, 22 commands, contacts, possession changes, pass/kick/trap, trajectory and CCD workload, compiler flags, warm-up, 21 independent batches, checksum and runner identity.
4. Report allocation count/bytes per category and per call, median, nearest-rank p95, max, compiler, CPU, commit and workflow run.
5. Repeat on the same runner and compare checksums before proposing any optimization.

An optimization is accepted only if correctness/replay checksums are unchanged and repeated measurements demonstrate a material improvement beyond observed run-to-run noise. Never infer full-match FPS from this microbenchmark.

## 3. Character Visual Production — connected facial topology gate

The current integrated surface is a closed manifold surface-relief study, not a production head.

The next candidate must be authored as one anatomically continuous facial surface, not disconnected patches or a vertex-count increase. Required edge-flow regions:
- continuous upper/lower eyelid rims that wrap the eye opening and transition into surrounding orbital loops;
- continuous lip vermilion perimeter and mouth opening, with topology supporting lip seal and jaw opening;
- nasal bridge, alar wings, nostril rims/openings and transitions into cheek/upper lip;
- cheek-to-nasolabial and brow-to-orbit transitions without pinched poles in primary deformation zones.

Deliver a neutral mesh, topology-zone annotations, landmark manifest, mesh validator output and deformation captures for blink, squint, brow raise/furrow, smile, jaw open, lip seal/pucker, cheek raise and nostril flare. Test representative combined expressions, not only isolated morphs. Record intersections, fold collapse, silhouette drift and normal discontinuity.

A manifold check is necessary but insufficient. Production acceptance additionally requires art review, deformation review, UV/material/rig/LOD readiness, provenance and a representative performance profile. Do not claim engine integration while UE 5.9 is HOLD.

## 4. Season Card Design — real raster evidence gate

The 18 family × 4 size matrix remains 72 NOT_REVIEWED slots. An SVG preview/contact board is not raster evidence.

Build a deterministic rasterization job that consumes the approved vector/source revision and emits, for every matrix slot:
- actual PNG raster at the contract's exact dimensions and color mode;
- source revision, renderer/tool version, canonical crop/focal metadata and safe-area revision;
- SHA-256, dimensions, color profile and render timestamp;
- stress variants for long names and Vietnamese diacritics where specified;
- machine-readable evidence manifest linked to the exact family/edition/size slot.

Validate output path containment, file existence, dimensions, hash, non-empty pixel content and source lineage. Automated checks may reject technical failures but must never set human visual review to approved. Human reviewers must assess silhouette distinction, legibility, safe areas, image identity/moment and rights. Missing art remains neutral unavailable presentation; never substitute another player's image.

## 5. Project Integration — portable contract gate

Maintain the Core coordinate and unit contract: metres, +X pitch length, +Y width, +Z up, identity axis mapping and 100 cm/Core metre at the Unreal adapter. Keep adapter origin caller-supplied.

Before any engine work, complete portable contract evidence for transform round-trip, scale conversion, origin translation, yaw convention, bounds and invalid-input behavior. Gate A remains CLOSED only at the previously defined owner-decision/design-contract scope; Gate B remains NOT_RUN. UE 5.9 remains HOLD: no UBT/UHT, editor, Play, runtime test, project/config/source modification or engine-dependent artifact.

## 6. Tactical System Design — AI boundary integration gate

PR #304 currently resolves temporary intent only. It does not affect AI behavior.

Next, add a pure adapter at the AI decision boundary:
- Input is the resolved per-team/per-channel command snapshot and current decision tick.
- Output is a bounded tactical context for candidate generation/evaluation; it is not a MatchPlayerCommand and cannot mutate MatchRuntime.
- Expired/cancelled commands disappear at the documented exclusive expiry boundary.
- A command can bias only its mapped semantic dimension. It cannot create knowledge, boost attributes, force a pass/shot, override legality or assign every player to the same action.
- Human-owned player commands remain authoritative; team-level intent may influence AI teammates and opponents according to team ownership only.
- Missing, null and unknown tactical context remain distinct.

Add paired scenarios with and without each command. Measure the intended behavior delta and guardrails (shape/spacing, possession risk, defensive coverage, invalid commands, human ownership). A command is not accepted merely because it appears in a trace; football review must confirm that the effect is contextual and plausible. Do not implement player assignment until roster availability/substitution/dismissal lifecycle exists. Do not implement set-piece execution until referee/restart lifecycle exists.

## 7. Game Experience & Player Control — settings and replay contracts

Keep live-match pause, replay transport and settings persistence as separate services.

### Settings registry
Define a versioned registry with stable setting IDs, typed value domains, scope (global/profile/match), owner, apply policy (immediate/restart/reopen), platform capability, default provenance, migration rule and validation. Defaults must be explicitly marked unset until approved; do not silently assign product defaults.

Persistence must distinguish absent key, explicit null where allowed, unknown future value and numeric zero. Load uses deterministic precedence and reports rejected/migrated values. Save must be atomic or recoverable from interruption; migration must preserve the prior snapshot and expose diagnostics. Input remapping must reject duplicate/conflicting bindings only according to a documented conflict policy and preserve a recoverable reset path.

### Replay transport
Replay controls operate on recorded snapshots/events and must not call the live MatchSession pause controller. Define play/pause, seek, speed, step-frame, timeline bounds, event markers, deterministic replay identity and unavailable/corrupt-segment behavior. Seeking must reconstruct from an authoritative checkpoint plus event sequence; it must not mutate the live match.

### Acceptance
Test round-trip persistence, version migration, corrupt/partial file recovery, precedence, unknown future keys, unset vs zero, apply/cancel/revert, platform capability rejection, replay seek determinism and isolation from live match state. Do not select UI defaults or implement UE-facing UI while UE 5.9 is HOLD.

## Cross-stream release discipline

- Every code change must have focused tests, exact-head CI and post-merge CI recorded separately.
- Every artifact must carry source revision, generator/tool version, reproducible inputs and disposition.
- A passing schema/test is evidence only for the property it actually checks.
- Do not bundle unrelated changes merely to increase PR count. Split a stream when ownership, test environment or rollback boundary differs.
- Do not change gameplay defaults, difficulty numbers, physics, competitive balance or DDA without reviewed calibration evidence.
- Career mode remains DEFERRED. Unreal Engine 5.9 remains HOLD.
