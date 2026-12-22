# DOC-064 — AUD-002 W1 Fixture-to-Schema Mapping Audit

- **Document ID:** DOC-064
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** MAPPING AUDIT — DESIGN REVIEW REQUIRED; NO EXECUTABLE W1 FIXTURES
- **Parents:** DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.1.0, DEC-027
- **Scope:** Coverage and field-readiness audit of every fixture row in DOC-062 against the candidate envelope and field contracts in DOC-063.

## 1. Executive result

The current DOC-062 matrix contains **67 scenario rows across 13 fixture groups**, covering **14 source attribute IDs**. TECH_02 and BALL_01 share one first-touch research group under DEC-027.

This is scenario coverage in prose—not 67 machine-readable fixture files and not 67 executed tests. DOC-063 provides a useful common envelope, but DOC-062 rows do not yet supply the event, opportunity, observation, provenance and expected-assertion records needed for deterministic execution.

No W1 validator run or W1 CI result is claimed.

## 2. Coverage inventory

| DOC-062 group | Attribute coverage | Fixture IDs | Count | Primary schema extension needed |
|---|---|---|---:|---|
| First touch shared track | ATTR_TECH_02 + ATTR_BALL_01 | FT-01..FT-07 | 7 | Shared reception/opportunity identity; contact and post-contact observation families; no independent score output |
| Close control | ATTR_TECH_03 | CC-01..CC-05 | 5 | Sequence boundary, playable-envelope excursion, touch sequence and intentional release |
| Dribbling | ATTR_TECH_04 | DR-01..DR-05 | 5 | Attempt eligibility, active defender/lane, bypass and retained-control outcome taxonomy |
| Through ball | ATTR_TECH_08 | TB-01..TB-05 | 5 | Predeclared corridor, receiver feasibility at release, release/arrival timing and defender-access separation |
| Crossing | ATTR_TECH_09 | CR-01..CR-05 | 5 | Delivery-family stratum, target corridor, release/landing/contest events |
| Finishing | ATTR_TECH_11 | FN-01..FN-05 | 5 | Strike initiation/contact, target-intent declaration state and keeper/defender downstream outcomes |
| Shielding | ATTR_BALL_03 | SH-01..SH-05 | 5 | Eligible pressure onset/access path, body-ball-opponent geometry, release/interruption |
| Agility | ATTR_PHY_03 | AG-01..AG-05 | 5 | Trial stratum, approach-speed validity, cue timing, turn and stabilization windows |
| Attacking positioning | ATTR_ATTACK_01 | AP-01..AP-04 | 4 | Role/phase snapshot, feasible-choice state, versioned tactical rubric |
| Off-ball movement | ATTR_ATTACK_02 | OM-01..OM-05 | 5 | Movement episode, support/lane change, shared team-space event and attribution allocation |
| Exploiting space | ATTR_ATTACK_05 | ES-01..ES-05 | 5 | Actor-visible space window, onset/closure, feasible action set, choice and execution separation |
| Defensive awareness | ATTR_DEF_01 | DA-01..DA-05 | 5 | Actor-visible cue, detection response, false-alarm opportunity and annotation adjudication |
| Catching | ATTR_GK_03 | GK-01..GK-06 | 6 | Independent catchability adjudication, keeper action taxonomy, contact/rebound and uncertainty |
| **Total** | **14 attribute IDs** | **13 groups** | **67** | **Scenario matrix only** |

## 3. Common mapping status

The following table assesses the current DOC-062 content—not hypothetical future JSON files.

| DOC-063 area | Current DOC-062 coverage | Mapping result | Required work |
|---|---|---|---|
| Fixture identity/version | Fixture IDs exist; per-fixture version absent | PARTIAL | Add fixture_version and package/schema refs at conversion |
| Attribute/protocol refs | Attribute names/groups are explicit; machine IDs and protocol refs are not embedded in every row | PARTIAL | Bind exact IDs and DOC-061 version during conversion |
| Source provenance | Source baseline is documented at document level; no per-fixture source/definition provenance | GAP | Add exact registry/workbook/definition version or explicit unavailable reason |
| Scenario/environment | Human-readable scenario text exists; build, physics, tracking, clock and seed absent | GAP | Declare deterministic environment envelope or explicit NOT_APPLICABLE |
| Actor/participants | Often implied by scenario; actor IDs and attribution evidence absent | GAP | Add pseudonymous actors and participant links where required |
| Opportunities | Some rows state eligible/no-opportunity/exclusion in prose; no opportunity IDs/rule versions/denominator membership | PARTIAL | Formalize eligibility and adjudication records |
| Events | Event sequence is implied but event IDs/types/timestamps/causal links are absent | GAP | Create stable event records and controlled vocabulary |
| Raw observations | Observable variables are discussed in DOC-061, but individual fixture values/units/quality records are absent | GAP | Map variable IDs, values, units, timestamps and provenance |
| Annotations | Actor visibility, tactical rubric and catchability are described; annotation records/adjudication evidence absent | PARTIAL | Add label vocabulary, evidence window, adjudication and provenance |
| Expected results | Expected handling is stated in prose | PARTIAL | Convert to deterministic assertion objects with target and comparison mode |
| Uncertainty/censoring | Some cases mention ambiguity, tracking dropout or censoring | PARTIAL | Link typed uncertainty/censoring records to affected entities |
| Cross-record integrity | No explicit machine references exist in prose rows | GAP | Validate references, uniqueness, denominator membership and shared-event rules |

## 4. Attribute-specific extension gaps

DOC-063 v0.1.0 names extensions for only a subset of the 14 attributes. The following extension candidates are required to represent DOC-061/062 without overloading generic fields.

### 4.1 First-touch shared track — TECH_02 / BALL_01
- One `reception_track_id`, `opportunity_id` and shared first-contact event identity.
- Incoming ball state and reachability adjudication before contact.
- Contact event/surface and post-contact ball state as separate raw observation families.
- Explicit intent-dependent variable availability.
- Deduplication assertion for FT-06.
- Prohibit independent ability-score outputs and duplicate denominator entries under DEC-027.

### 4.2 TECH_03 — Close control
- Sequence start/end and termination reason.
- Versioned playable envelope and ball-player relationship observations.
- Corrective-touch sequence and control-excursion events.
- Explicit intentional-release vs uncontrolled-loss termination.

### 4.3 TECH_04 — Dribbling
- Attempt declaration and attempt denominator eligibility.
- Defender activity/reachability and viable-lane adjudication at attempt start.
- Bypass event, retained-control horizon and outcome taxonomy.
- Distinguish pass choice, inactive defender, interruption and actual execution.

### 4.4 TECH_08 — Through ball
- Corridor declared before release and corridor version.
- Receiver-feasibility snapshot at release, independent of eventual run outcome.
- Pass release, corridor crossing/arrival and receiver opportunity events.
- Defender access/interception stored separately from pass execution classification.

### 4.5 TECH_09 — Crossing
- Versioned delivery-family value set (OPEN_PLAY, SET_PIECE, CUT_BACK and approved extensions).
- Predeclared target/contest corridor and release location.
- Landing/arrival and contest events.
- Receiver feasibility and defender/keeper outcomes kept separate.

### 4.6 TECH_11 — Finishing
- Strike/contact event and target-intent state (DECLARED or UNAVAILABLE).
- Target declaration timestamp and provenance when declared.
- Keeper save, defender block and deflection as downstream events.
- No inferred target ground truth from goal/save outcome.

### 4.7 BALL_03 — Shielding
- Pressure opportunity start based on opponent challenge envelope plus feasible access path.
- Ball/body/opponent geometry and pressure-sector observations.
- Control retention, opponent access, intentional release and interruption states.
- Proximity without feasible challenge must not enter the opportunity denominator.

### 4.8 PHY_03 — Agility
- PREPLANNED vs REACTIVE task stratum.
- Approach-speed band and validity adjudication.
- Cue onset/visibility and cue-to-movement latency for reactive trials.
- Turn completion, route deviation, exit velocity and stabilization events.

### 4.9 ATTACK_01 — Attacking positioning
- Snapshot timestamp, phase, role and instruction versions.
- Feasible position-choice state and target-region/rubric reference.
- Distinguish fixed assignment/no-choice from an assessable positioning decision.
- Endpoint assessment must not inherit path or reception outcomes.

### 4.10 ATTACK_02 — Off-ball movement
- Off-ball episode boundary and movement/hold-support state.
- Lane/support-option changes and relevant teammate/opponent context.
- Team-space creation event with attribution rubric and allocation/uncertainty.
- Prevent duplicate full credit for shared space outcomes.

### 4.11 ATTACK_05 — Exploiting space
- Actor-visible space window onset and closure timestamps.
- Occlusion/view evidence and actor observation envelope.
- Feasible action set, selected action and decision timestamp.
- Separate recognition/selection from movement execution and arrival.

### 4.12 DEF_01 — Defensive awareness
- Actor-visible cue onset, view/occlusion evidence and cue category.
- Detection/identification response and timestamp.
- Non-cue opportunity ground truth for false-alarm cases.
- Annotation disagreement/adjudication state; future outcomes excluded from prior cue truth.

### 4.13 GK_03 — Catching
- Catchability adjudication independent of catch outcome, with rule/version and uncertainty.
- Keeper action taxonomy distinguishing catch, spill/drop, parry and punch.
- Contact/rebound/retention events.
- Traffic, line-of-sight and interference evidence.

## 5. Fixture-level risks requiring explicit handling

1. **Circular ground truth:** FN-03/FN-04/FN-05, ES-05, DA-05 and GK-05 can leak downstream outcomes into prior execution/awareness labels. Assertions must target the declared independent evidence, not result.
2. **Denominator contamination:** FT-04/FT-05, DR-03/DR-04, TB-05, CR-05, SH-03, AP-03, ES-02 and GK-04 must encode ineligible/no-opportunity or excluded states explicitly, not zero performance.
3. **Shared event duplication:** FT-06 must reference one event and opportunity; TECH_02/BALL_01 must not create two counts or score outputs.
4. **Attribution ambiguity:** OM-03/OM-04 and SH-05 require explicit actor attribution or unresolved/partial state.
5. **Intentional action vs failure:** CC-03, DR-04, SH-04 and OM-05 must not be converted into failed execution because the player did not move/continue the expected action.
6. **Censoring and tracking quality:** CC-05, AG-05 and SH-05 require the last valid event/time and reason; no fabricated completion or outcome.
7. **Actor-visible evidence:** ES-02, DA-02/DA-05 and relevant ATTACK_05/DEF_01 cases need view/occlusion provenance; omniscient simulation state is not actor-visible evidence.
8. **Independent adjudication:** GK-01/02/04/05/06 need a catchability rule not derived from the keeper's actual action/outcome.

## 6. Conversion gate before executable JSON

Do not bulk-convert the 67 prose rows into JSON by filling placeholder values. Each fixture must have:
- exact attribute ID(s), fixture/version and protocol/source refs;
- scenario/environment with declared values or explicit unavailable/NOT_APPLICABLE reasons;
- opportunity eligibility and denominator handling;
- stable event IDs and timestamps/ordering;
- observation variable IDs, native units, values or explicit missingness;
- annotation evidence/adjudication where required;
- machine-readable expected assertions;
- uncertainty/censoring references;
- deterministic test data and no hidden dependency on match outcome.

A fixture may be structurally valid while its expected domain label remains UNRESOLVED; that is not permission to invent ground truth. Domain adjudication must precede an executable assertion for any disputed label.

## 7. Recommended next sequence

1. Review DOC-064 coverage and extension inventory.
2. Revise DOC-063 to v0.2.0 by adding the missing per-attribute extension contracts and clarifying expected fixture status vs expected assessment status.
3. Select a small vertical slice with deterministic controlled inputs (recommended: PHY_03 preplanned trials or TECH_03 sequence boundaries) and author actual JSON fixtures with complete provenance and expected structural assertions.
4. Validate the slice manually against DOC-063 before writing a validator.
5. Only then propose additive Python tests that preserve W0 behavior and CI.

## 8. Explicit non-decisions

This audit does not approve or implement:
- 67 machine-readable JSON files or executable tests;
- production JSON Schema, database or telemetry contract;
- W1 validator or CI integration;
- new measurement thresholds, score anchors, measure IDs, 0–99 ratings, weights, OVR or G10;
- source workbook changes or claims of V2.2 independent verification;
- independent TECH_02/BALL_01 scoring;
- construct validity, reliability or football-realism conclusions.

DOC-064 is a mapping audit and implementation-readiness document only.
