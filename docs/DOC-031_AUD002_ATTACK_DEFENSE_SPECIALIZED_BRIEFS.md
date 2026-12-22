# DOC-031 — AUD-002 Specialized Attacking and Defensive Measurement Briefs

- **Document ID:** DOC-031
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED CONTRACTS
- **Scope:** ATTR_ATTACK_04, ATTR_ATTACK_06, ATTR_DEF_02, ATTR_DEF_05.

## Candidate decomposition

| Attribute | Candidate observables | Boundaries and controls | Open questions |
|---|---|---|---|
| ATTR_ATTACK_04 — Canh thời điểm chạy chỗ | Run initiation timing error relative to pass release/defensive-line movement; offside-margin distribution; arrival timing in the target space | Replay matched scenarios with fixed pass timing, defender speed/line and runner start state; separate timing from sprint speed and route selection | Define valid timing reference and whether offside avoidance and target-arrival timing are distinct components |
| ATTR_ATTACK_06 — Thoát áp sát | Probability of retaining a viable possession/passing option after pressure; time and spatial error to create an escape lane; forced turnover cost | Standardize pressure geometry, opponent behavior, support availability and ball state; separate choice of escape from dribbling/passing execution | Clarify whether the construct is scanning/choice, technical execution, or combined pressure resistance |
| ATTR_DEF_02 — Cắt đường chuyền | Interception opportunity detection; distance/time-to-intercept error; probability of entering the passing corridor before ball arrival | Fix passer/target and vary lane geometry, ball speed/curve and defender starting location; separate anticipation from acceleration and tackle contact | Define eligible interceptable passes and ground-truth corridor geometry |
| ATTR_DEF_05 — Tắc bóng đứng | Clean ball-contact probability; ball-winning/control outcome; foul/missed-contact cost; post-action recovery readiness | Standardize 1v1 geometry, opponent feints, approach speed and legal contact window; separate decision/timing from standing-tackle technique | Define clean contact, possession-control window and referee/foul variance treatment |

## Separation safeguards

- Run timing is distinct from raw running speed and route selection.
- Escaping pressure must not become a duplicate of dribbling, passing, shielding or decision-making.
- Interception is distinct from defensive awareness and physical reach.
- Standing tackle execution is distinct from choosing whether/when to tackle and from sliding tackle technique.

## Contract fields still pending

Task taxonomy, phase boundaries, opportunity denominator, coordinate/time reference, raw type/unit, protocol version, provenance, uncertainty, missingness, reliability and validity evidence remain TBD.

## Non-decisions

No measure_id, threshold, 0–99 anchor, OVR weight, gameplay effect or runtime binding is approved. No empirical validation is claimed.