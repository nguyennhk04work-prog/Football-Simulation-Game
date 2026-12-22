# DOC-023 — AUD-002 Candidate Decomposition Briefs: Attacking and Defensive Behavior

- **Document ID:** DOC-023
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Scope:** Thirteen attacking/defensive attributes whose source measurement rows use the repeated generic template.

## 1. Interpretation

The candidates below focus on tactical behavior and positioning choices, not raw speed, technical execution, match result or teammate quality. They are design hypotheses derived from the workbook's test scenarios. They require domain review and controlled evaluation.

## 2. Candidate decomposition

| Attribute | Candidate observable dimensions | Boundary / controls | Open questions |
|---|---|---|---|
| ATTR_ATTACK_01 — Chọn vị trí tấn công | Position value relative to ball, goal, defenders and passing lanes; availability of viable receiving options; time spent in useful zones | Freeze role, team shape, ball state and teammate locations; score location choice before pass/result | Define role-specific reference positioning and avoid rewarding static occupation |
| ATTR_ATTACK_02 — Di chuyển không bóng | Creation/maintenance of passing lanes; space created for self/teammate; timing and direction of support/run; shape disruption cost | Distinguish movement intent from distance covered; control team structure and available options | How to attribute space creation between runner and teammate exploiting it |
| ATTR_ATTACK_03 — Di chuyển trong vòng cấm | Arrival timing relative to ball trajectory; selection of near/far/penalty/drop zones; separation from defenders; availability at delivery | Stratify cross, cut-back, rebound and central-combination situations; exclude shot execution | Define zone ground truth and separate movement quality from delivery quality |
| ATTR_ATTACK_05 — Khai thác khoảng trống | Detection of exploitable space; action timing before window closes; chosen route/option value | Control number and positions of defenders, teammate support and ball state | Distinguish identifying space from physical ability to reach it |
| ATTR_ATTACK_07 — Phối hợp nhóm | Timing and spatial synchronization across a defined 2–3 player pattern; continuation options; sequence completion under fixed instructions | Standardize pattern and teammate capability; separately score each player's contribution where possible | Avoid making one player's attribute depend primarily on teammate execution |
| ATTR_ATTACK_08 — Chuyển trạng thái tấn công | Choice among fast progression, retention and reorganization; time to first useful forward action; expected value of transition choice | Stratify numerical balance, ball location, opponent recovery and score/time state; separate execution from choice | Define when transition phase begins/ends and context-dependent utility |
| ATTR_DEF_01 — Nhận thức phòng ngự | Detection of threats/runs/passing cues; detection latency; false alarms and missed threats | Vary occlusion and cue salience; separate detection from subsequent positioning/action | Separate from general awareness and anticipation constructs |
| ATTR_DEF_03 — Kèm người | Relative distance/orientation to assigned opponent; access denial; response to direction changes and feints | Fix man-mark assignment and help rules; stratify opponent speed and ball location | How to score when tactical instruction intentionally allows temporary separation |
| ATTR_DEF_04 — Xoạc bóng | Contact timing and target quality; clean ball-contact probability; foul/miss cost; recovery readiness | Only compare eligible sliding-tackle windows; hold approach angle/speed and ball state comparable | Separate technique execution from decision to attempt the tackle |
| ATTR_DEF_06 — Bọc lót | Covering position relative to teammate, threat and goal; reduction in exposed space; response timing after teammate is bypassed | Control defensive line, teammate action and available cover options | Attribute individual cover contribution without using team outcome alone |
| ATTR_DEF_07 — Giữ vị trí phòng ngự | Positional error relative to role/line/compactness target; distance maintenance between units; response to ball-side shifts | Predefine formation, role, phase and tactical instruction; control teammate movement | Distinguish correct disciplined position from passive failure to engage |
| ATTR_DEF_08 — Tư duy áp sát | Approach angle; closure of preferred escape lane; pressure timing; forcing direction toward a support trap | Hold defender speed and starting geometry comparable; record opponent options | Separate tactical press angle from physical acceleration and tackle outcome |
| ATTR_DEF_09 — Canh thời điểm tranh chấp | Timing error relative to the valid intervention window; value gained/lost; foul/overcommit cost | Present comparable intervention windows and technique; separate timing from physical reach and referee variance | Define valid window and cost model without hindsight bias |

## 3. Construct separation safeguards

- **Positioning vs movement:** positioning scores the selected spatial state; movement scores the path/timing used to reach or create a state.
- **Awareness vs tactical behavior:** detection of a threat is distinct from the subsequent marking, covering or pressing response.
- **Tackle timing vs tackle technique:** deciding when to intervene is distinct from the quality of the physical execution.
- **Individual vs collective outcomes:** team-level space, coordination and transition value require controls or counterfactuals; do not attribute the whole result to one player.
- **Choice vs execution:** score option selection separately from passing, running, tackling or shooting execution.

## 4. Required contract fields before approval

Every component needs explicit event/phase boundaries, role and tactical context, eligible opportunities, raw type/unit, direction, scoring reference, protocol version, source/provenance, uncertainty, missingness, reliability and validity evidence. These remain TBD.

## 5. Explicit non-decisions

No measure_id, unit, threshold, 0–99 anchor, OVR weight or gameplay effect is approved. No runtime binding is authorized. Existing attribute IDs remain unchanged. No empirical validation is claimed.

## 6. Review gate

Review against DOC-016 operational definitions and workbook sheets 21, 22 and 27. Resolve attribution, role-context and phase-boundary questions before component IDs or validator rules are created.
