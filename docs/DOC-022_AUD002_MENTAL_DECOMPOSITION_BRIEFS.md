# DOC-022 — AUD-002 Candidate Decomposition Briefs: Mental and Cognitive Attributes

- **Document ID:** DOC-022
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED MEASUREMENT CONTRACTS
- **Scope:** Ten mental/cognitive attributes whose source measurement rows use the repeated generic template.

## 1. Interpretation

These are candidate observables derived from the workbook's scenarios. They are deliberately separated from physical execution, tactical instruction quality, teammate behavior and match outcomes. They are not validated psychological tests and must not be used for clinical, personality or real-world player claims.

## 2. Candidate decomposition

| Attribute | Candidate observable dimensions | Boundary / controls | Open questions |
|---|---|---|---|
| ATTR_MENTAL_01 — Bình tĩnh | Change in decision latency under pressure; change in decision quality under matched opportunities; execution degradation after pressure manipulation | Compare matched normal/pressure conditions; hold action difficulty, information and execution capacity constant; report pressure-induced delta rather than raw success alone | How to isolate pressure from fatigue, opponent quality and time constraint; define ethical, repeatable pressure manipulation |
| ATTR_MENTAL_02 — Phán đoán | Forecast accuracy for next action/trajectory; probabilistic calibration; forecast horizon sensitivity | Freeze video/game state at pre-outcome points; prohibit hindsight information; control scenario prevalence and difficulty | Define target event taxonomy and scoring rule; distinguish anticipation from general visual recognition |
| ATTR_MENTAL_03 — Ra quyết định | Expected-value regret of selected option; choice quality against a pre-registered option set; decision consistency under equivalent states | Separate choice from execution; freeze available information and option feasibility; use context-aware reference values | How to define expected value without encoding one tactical style as universally optimal |
| ATTR_MENTAL_05 — Nhận thức | Detection rate and false-alarm rate for relevant events; detection latency; correct identification of event class | Include occlusion, distractors and false cues; hold visual access and event prevalence constant | Which events are relevant to this attribute versus defensive awareness and spatial awareness |
| ATTR_MENTAL_06 — Nhận thức không gian | Error in relative-position/distance estimates; orientation and open-space identification error; spatial-map consistency across viewpoints | Vary viewpoint and occlusion systematically; distinguish perceived space from actual movement execution | Define coordinate frame and ground-truth representation; avoid double counting with positioning |
| ATTR_MENTAL_07 — Tư duy chiến thuật | Role/shape adherence under a defined tactical instruction; response to tactical triggers; maintenance of team distances and support relationships | Specify tactical instruction, role, phase and trigger before test; account for instruction ambiguity and teammate movement | Separate player tactical understanding from coach instruction quality and teammate coordination |
| ATTR_MENTAL_08 — Đánh giá rủi ro | Calibration of estimated loss probability/cost; expected-utility ranking across choices; risk estimate error under different score/time states | Provide explicit outcome distributions or repeatable simulations; control risk preference and game-state utility | Distinguish accurate risk estimation from willingness to accept risk; avoid labeling aggressive but informed choices as poor |
| ATTR_MENTAL_09 — Sáng tạo | Number of feasible non-default options generated; novelty relative to a defined baseline; expected value of generated options after execution is controlled | Keep option feasibility and execution quality separate; score novelty against context-specific alternatives, not rarity alone | Define novelty reference set and guard against rewarding arbitrary or low-value actions |
| ATTR_MENTAL_10 — Thích nghi | Trials/episodes required to adjust after opponent behavior changes; reduction in repeated exploited choices; recovery of decision quality after change | Use controlled opponent strategy shifts; hold available information and exposure constant; distinguish learning from random variation | Define adaptation window and what counts as a meaningful strategic change |
| ATTR_MENTAL_11 — Lãnh đạo | Change in teammate spacing/coordination after observable communication or direction; response latency and alignment to a shared cue | Compare with matched no-signal/control conditions; control captain role, teammate familiarity and tactical authority | How to attribute team-level change to one player without confounding teammate skill and coach instructions |

## 3. Construct separation safeguards

- **Awareness vs anticipation:** awareness detects/identifies current relevant cues; anticipation predicts what happens next.
- **Spatial awareness vs positioning:** spatial awareness concerns internal representation/estimation; positioning is the resulting movement/placement behavior.
- **Decision quality vs risk assessment:** decision quality evaluates the selected option in context; risk assessment evaluates estimation of possible loss/cost and its uncertainty.
- **Creativity vs novelty:** novelty alone is not value; options must remain feasible and contextually useful.
- **Calmness vs consistency:** calmness is pressure-related change; consistency across repetitions is not by itself evidence of calmness.
- **Leadership:** team-level effects require counterfactual/control designs and must not be inferred from raw wins or teammate outcomes.

## 4. Required contract fields before approval

Each component requires an explicit task and event definition, information boundary, unit/type, scoring rule, reference distribution, protocol version, provenance, uncertainty, missingness, reliability, validity and acceptance evidence. These fields remain TBD until reviewed.

## 5. Explicit non-decisions

- No measure_id is minted.
- No psychological or clinical interpretation is authorized.
- No units, weights, 0–99 anchors or gameplay effects are approved.
- No runtime binding is authorized.
- Existing attribute IDs and taxonomy remain unchanged.
- No empirical validation is claimed.

## 6. Review gate

Review against DOC-016 operational definitions and workbook sheets 20 and 27. Resolve construct boundaries and reference-value governance before creating component-level registry entries or validator rules.
