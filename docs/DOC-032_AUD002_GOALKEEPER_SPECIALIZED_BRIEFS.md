# DOC-032 — AUD-002 Specialized Goalkeeper Measurement Briefs

- **Document ID:** DOC-032
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** PROPOSAL — NOT APPROVED CONTRACTS
- **Scope:** ATTR_GK_01, ATTR_GK_03, ATTR_GK_09.

## Candidate decomposition

| Attribute | Candidate observables | Boundaries and controls | Open questions |
|---|---|---|---|
| ATTR_GK_01 — Phản xạ thủ môn | Stimulus-to-movement initiation latency; time to reach a defined displacement; response consistency across directions | Standardize starting stance, stimulus onset/visibility, ball trajectory and response target; separate pre-release anticipation from post-release response | Define response onset and whether hand/foot responses require separate task classes |
| ATTR_GK_03 — Bắt bóng | Secure-catch probability for eligible catchable balls; rebound/handling-error rate; control retention after contact | Define catchable-ball envelope and exclude unsafe catches; stratify speed, spin, height, weather/ball condition, traffic and contact | Define secure-control interval and separate catch decision from hand technique |
| ATTR_GK_09 — Phát bóng | Landing/arrival error and target-zone probability; time-to-release; distribution choice quality under a frozen state | Stratify throw, punt, drop-kick and pass; control distance, target movement, pressure, stance and ball state | Decide whether distribution technique and tactical choice are separate components; do not score solely by teammate retaining possession |

## Separation safeguards

- Reaction begins after a defined stimulus; anticipation uses information before it.
- Catching quality is conditional on a ball being catchable; choosing not to catch an unsafe ball is not a handling failure.
- Distribution execution is distinct from tactical selection and receiver outcome.

## Contract fields still pending

Stimulus/event definitions, eligible opportunity rules, timing/coordinate frame, raw type/unit, protocol version, equipment calibration, provenance, uncertainty, missingness, reliability and validity evidence remain TBD.

## Non-decisions

No measure_id, threshold, 0–99 anchor, OVR weight, gameplay effect or runtime binding is approved. No empirical validation is claimed.