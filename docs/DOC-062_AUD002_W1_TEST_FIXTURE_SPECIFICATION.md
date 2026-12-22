# DOC-062 — AUD-002 W1 Test Fixture Specification (Candidate)

- **Document ID:** DOC-062
- **Version:** 0.2.0
- **Date:** 2026-12-22
- **Status:** TEST-DESIGN PROPOSAL — NOT AN APPROVED VALIDATOR OR SCIENTIFIC TEST
- **Parent:** DOC-051, DOC-054, DOC-058, DOC-060, DOC-061
- **Scope:** Fixture design for the 14 W1 candidate protocols consolidated in DOC-061.

## 1. Purpose

Define deterministic test scenarios and expected classifications so future software validators can detect structural mistakes, boundary confusion and invalid opportunity handling. This document does not set performance thresholds, score anchors or scientific pass marks. "Expected" below means expected event classification/data handling, not an expected player ability rating.

## 2. Common fixture envelope

Every fixture should carry:
- fixture_id, attribute_id, scenario_version and protocol_version;
- actor/player ID pseudonym, task/episode ID and stable event IDs;
- source/definition version and simulation/physics build;
- timezone-aware event timestamps and declared timestamp precision;
- raw observations with native units and tracking-quality flags;
- opportunity eligibility, eligibility rationale and exclusion/censoring reason;
- context: role, instruction, opponent state, environment, ball state and actor-visible information where relevant;
- expected classification and reason;
- uncertainty/annotation provenance where labels are human-authored.

### 2.1 Required global validator behaviors

| Case | Expected handling |
|---|---|
| Eligible opportunity and valid observation | ASSESSED; retain raw observation |
| No eligible opportunity | NOT_ASSESSED / NOT_APPLICABLE; never zero/failure |
| Invalid/missing tracking | INVALID or PARTIAL with reason; never silently impute worst performance |
| Occluded cue unavailable to actor | Exclude from actor detection denominator; retain occlusion annotation |
| Censored event horizon | CENSORED with reason and last valid observation |
| Duplicate event ID | Reject or quarantine duplicate; do not double count |
| Missing denominator for a rate | Reject contract result as structurally incomplete |
| Success/outcome unavailable | Preserve unknown/unresolved state; do not infer from unrelated future event |
| Team outcome with no attribution evidence | Keep as team-level outcome; do not assign individual credit |
| Unknown protocol/definition version | Reject or quarantine; do not silently use latest version |

## 3. Attribute-specific fixture matrix

### 3.1 TECH_02 and BALL_01 — shared first-touch research track (DEC-027)
Both attributes must reference the same reception opportunity/event identity in this test family. No independent score fields or duplicate scoring output may be emitted.

| Fixture | Scenario | Expected handling |
|---|---|---|
| FT-01 | Matched incoming ball, valid first contact, controlled post-contact state | One eligible shared reception; retain contact and post-contact observations; no independent TECH_02/BALL_01 scores |
| FT-02 | Contact mechanics appear clean but ball exits outside playable envelope | Preserve both raw descriptor families; flag post-contact control issue; do not force a distinct construct conclusion |
| FT-03 | Contact mechanics appear imperfect but post-contact ball remains usable | Preserve mixed observations; no automatic pass/fail based on one descriptor |
| FT-04 | Incoming delivery is outside preregistered reachable envelope | NOT_ASSESSED for reception execution; reason UNPLAYABLE_INPUT |
| FT-05 | Opponent deflects ball before evaluated player contact | Exclude from first-contact opportunity; retain deflection event |
| FT-06 | Duplicate first-touch event appears under both attributes | Deduplicate by shared event ID; prohibit duplicate ability credit |
| FT-07 | Match telemetry has no declared intended exit vector | Mark intent-dependent variable UNAVAILABLE; do not infer target from next pass/shot |

### 3.2 TECH_03 — Close control
| Fixture | Scenario | Expected handling |
|---|---|---|
| CC-01 | Multi-touch sequence inside tight-space task with valid tracking | One sequence-level eligible observation |
| CC-02 | Ball remains close but exits playable envelope and is lost | Record control excursion/loss; proximity alone must not imply success |
| CC-03 | Deliberate pass/release ends sequence | End sequence as INTENTIONAL_RELEASE; not uncontrolled loss |
| CC-04 | Opponent tackles before a valid close-control challenge window | Exclude or classify as opponent challenge according to protocol; do not label as pure control failure |
| CC-05 | Tracking dropout during sequence | PARTIAL/INVALID with censoring; no fabricated completion metric |

### 3.3 TECH_04 — Dribbling
| Fixture | Scenario | Expected handling |
|---|---|---|
| DR-01 | Active defender, viable lane, attempt bypasses defender and retains control | Eligible attempt; classify successful take-on |
| DR-02 | Defender bypassed but ball is immediately lost | Eligible attempt; classify bypass-with-loss, not successful retained take-on |
| DR-03 | Defender is inactive/out of reach | NOT_ASSESSED; not a failed dribble |
| DR-04 | Player selects a pass instead of attempting a take-on | No take-on attempt; do not include in attempt denominator |
| DR-05 | Foul/contact interrupts before execution can be assessed | INTERRUPTED/EXCLUDED with reason |

### 3.4 TECH_08 — Through ball
| Fixture | Scenario | Expected handling |
|---|---|---|
| TB-01 | Declared corridor, receiver run feasible, pass trajectory fits corridor and time window | Assess passer delivery variables as valid; receiver outcome remains separate |
| TB-02 | Correct corridor but release pace is unsuitable | Assess delivery execution error; do not attribute to receiver |
| TB-03 | Accurate pass but receiver run is late | Separate receiver timing from passer execution; do not fail pass solely due to run |
| TB-04 | Defender intercepts despite technically feasible delivery because access was available | Record interception/defender access separately; not automatic pass error |
| TB-05 | No feasible receiver corridor at release | NOT_ASSESSED for through-pass execution; no opportunity |

### 3.5 TECH_09 — Crossing
| Fixture | Scenario | Expected handling |
|---|---|---|
| CR-01 | Open-play cross to predeclared target corridor with valid trajectory | Assess delivery geometry |
| CR-02 | Delivery reaches target but receiver run cannot contest | Delivery and receiver feasibility stored separately |
| CR-03 | Set-piece cross | Classify SET_PIECE stratum; do not pool blindly with open play |
| CR-04 | Cut-back/low cross | Classify CUT_BACK stratum |
| CR-05 | Cross blocked before ball release | No delivery attempt; exclude from execution denominator |

### 3.6 TECH_11 — Finishing
| Fixture | Scenario | Expected handling |
|---|---|---|
| FN-01 | Controlled shot with target declared before strike | Target-plane error can be assessed |
| FN-02 | Match shot with no recorded target intent | Target-intent metric UNAVAILABLE; retain observable release trajectory only |
| FN-03 | Accurate execution saved by goalkeeper | Preserve execution observations and save as separate keeper outcome |
| FN-04 | Poor execution results in goal due to keeper error/deflection | Do not label execution accurate from goal result |
| FN-05 | Defender blocks before shooter contact | No valid strike execution; classify BLOCKED_BEFORE_CONTACT |

### 3.7 BALL_03 — Shielding
| Fixture | Scenario | Expected handling |
|---|---|---|
| SH-01 | Player retains controllable possession under an eligible opponent challenge | Assess eligible shielding episode; retain pressure geometry and control outcome |
| SH-02 | Ball remains close but opponent has a clear access path and wins possession | Record exposed-ball/control-loss outcome; proximity alone is not shielding success |
| SH-03 | Opponent is nearby but cannot reach or challenge the ball | NOT_ASSESSED; no eligible pressure opportunity |
| SH-04 | Player deliberately releases a pass before the challenge resolves | End episode as INTENTIONAL_RELEASE; do not classify as shielding failure |
| SH-05 | Unrelated collision or tracking dropout prevents attribution of control loss | INTERRUPTED/PARTIAL/INVALID with reason; do not assign loss to shielding execution without evidence |

### 3.8 PHY_03 — Agility
| Fixture | Scenario | Expected handling |
|---|---|---|
| AG-01 | Valid preplanned direction-change trial at declared approach speed | Assess motor execution in PREPLANNED stratum |
| AG-02 | Unexpected cue trial | Assess only in REACTIVE stratum; keep cue latency separate |
| AG-03 | Approach speed outside protocol band | INVALID_TRIAL; do not compare as valid agility performance |
| AG-04 | Fast completion but route outside tolerance | Preserve time and route error separately; no single composite conclusion |
| AG-05 | Tracking ends before stabilization horizon | CENSORED/PARTIAL; stabilization unavailable |

### 3.9 ATTACK_01 — Attacking positioning
| Fixture | Scenario | Expected handling |
|---|---|---|
| AP-01 | Valid role/phase snapshot with multiple feasible position choices | Assess occupied-position quality against versioned rubric |
| AP-02 | Same final position reached by different movement paths | Same endpoint-position assessment; path belongs elsewhere |
| AP-03 | Fixed set-piece assignment with no position choice | NOT_ASSESSED for choice-quality opportunity |
| AP-04 | Position is useful but player never receives pass | Do not downgrade solely due to no reception |

### 3.10 ATTACK_02 — Off-ball movement
| Fixture | Scenario | Expected handling |
|---|---|---|
| OM-01 | Short movement opens a feasible passing lane | Record movement and lane change; individual attribution requires rubric |
| OM-02 | Long run creates no additional option | Distance retained as descriptor; do not mark high utility from volume |
| OM-03 | Decoy run pins defender and creates teammate space | Team-space event retained; individual credit only with attribution rule |
| OM-04 | Two runners contribute to same space opening | Do not double-credit full team outcome to both; require allocation/uncertainty |
| OM-05 | Stationary position is valid support | Permit HOLD_SUPPORT classification; movement distance is not required |

### 3.11 ATTACK_05 — Exploiting space
| Fixture | Scenario | Expected handling |
|---|---|---|
| ES-01 | Visible actionable gap; feasible entry selected before closure | Assess recognition/selection; record movement execution separately |
| ES-02 | Gap is occluded from actor | Exclude from actor detection denominator; retain OCCLUDED |
| ES-03 | Player recognizes gap but chooses another valid tactical action | Do not label as failed exploitation without action-set/rubric evidence |
| ES-04 | Correct choice but player lacks speed to arrive | Recognition/choice and locomotor execution remain separate |
| ES-05 | Fast arrival after gap has closed | Do not label as successful exploitation based on arrival alone |

### 3.12 DEF_01 — Defensive awareness
| Fixture | Scenario | Expected handling |
|---|---|---|
| DA-01 | Visible runner cue is detected | Eligible cue and detection latency recorded |
| DA-02 | Runner is fully occluded/unavailable to actor | Exclude from missed-threat denominator |
| DA-03 | No threat cue but actor emits threat detection | False alarm only if non-cue opportunity ground truth exists |
| DA-04 | Threat label is ambiguous or annotation disagreement unresolved | UNRESOLVED_LABEL; do not score |
| DA-05 | Cue later leads to goal but was not actor-visible initially | Do not use future goal as prior detection label |

### 3.13 GK_03 — Catching
| Fixture | Scenario | Expected handling |
|---|---|---|
| GK-01 | Ball is independently classified catch-eligible and securely caught | Eligible catch attempt; secure-catch category |
| GK-02 | Catch-eligible ball spills after contact | Eligible attempt; spill/drop outcome |
| GK-03 | Ball is punch-appropriate and keeper punches safely | Not a failed catch; separate decision/execution category |
| GK-04 | Ball is outside catchable envelope | Exclude from catch-success denominator |
| GK-05 | Catchability label depends on eventual catch result | Reject fixture ground truth as circular |
| GK-06 | Catchability is ambiguous due to tracking/traffic uncertainty | AMBIGUOUS/NOT_ASSESSED; retain uncertainty |

## 4. Acceptance criteria for a future validator

A validator implementation may be considered structurally ready only when:
- Every fixture has stable unique IDs and required provenance/version fields.
- Expected classification is machine-readable and deterministic for the fixture version.
- No-opportunity, invalid, censored, unavailable, ambiguous and assessed states remain distinct.
- Rates expose numerator and denominator and use only eligible opportunities.
- The validator rejects duplicate events and unknown protocol versions.
- The shared TECH_02/BALL_01 event cannot generate duplicate independent ability scores.
- The fixture suite covers positive, negative, boundary and confound cases for every covered attribute.
- Tests run in CI and the exact run is recorded; no test pass is described as scientific validity.

## 5. Explicit non-decisions

No thresholds, score anchors, normalized ratings, 0–99 conversions, measure IDs, composite weights, OVR/G10 changes, source-definition changes, workbook updates, production schema or runtime bindings are approved. All fixtures are test-design proposals pending domain/measurement review.
