# DOC-065 — AUD-002 W1 PHY_03 Synthetic Fixture Slice Review

- **Document ID:** DOC-065
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** MANUAL STRUCTURAL REVIEW — NOT DOMAIN APPROVAL, NOT A W1 VALIDATOR RUN
- **Parents:** DOC-061 v0.2.0, DOC-062 v0.2.0, DOC-063 v0.4.0, DOC-064 v0.1.0
- **Scope:** A narrow vertical slice for ATTR_PHY_03 (agility), PREPLANNED stratum only.

## 1. Why this slice

DOC-061 defines preplanned and reactive agility trials as separate strata and requires valid approach-speed conditions, direction-change observations and stabilization handling. DOC-062 provides explicit scenarios AG-01, AG-03 and AG-05. The PREPLANNED slice avoids introducing actor-visible cognition labels or reactive cue latency and can be represented with synthetic controlled inputs without claiming empirical ground truth.

## 2. Files created

All files are under `fixtures/aud002_w1/phy_03/`:

| Fixture | DOC-062 case | Expected handling |
|---|---|---|
| `AG-01_preplanned_valid_synthetic.json` | AG-01 | ELIGIBLE / ASSESSED; one sequence-level opportunity |
| `AG-03_invalid_approach_synthetic.json` | AG-03 | INELIGIBLE / INVALID; denominator false |
| `AG-05_censored_stabilization_synthetic.json` | AG-05 | ELIGIBLE / PARTIAL; retained in eligible-opportunity cohort; stabilization endpoint CENSORED and excluded from its complete-case assessable denominator |

The README in the same folder records package scope and limitations.

## 3. Manual structural review

The three JSON files were fetched back from GitHub and parsed as JSON. A bounded manual structural script checked:
- schema version is DOC-063 v0.3.0;
- event, opportunity and observation IDs are unique within each fixture;
- observation event/opportunity references resolve;
- event-type vocabulary references resolve to declared synthetic, versioned vocabulary entries;
- observation variable references resolve to the declared synthetic measurement dictionary;
- expected execution and expected assessment namespaces are present;
- expected assessment opportunity references resolve.

**Result after DOC-063 v0.4.0 revision: 3/3 JSON files parsed; 3/3 passed the updated bounded manual consistency checks.** The updated checks additionally verified that (a) the deprecated single denominator boolean is absent, (b) opportunity and expected-assessment scoped denominator memberships match, (c) opportunity and expected endpoint assessments match, and (d) AG-05 remains in the eligible-opportunity cohort while only its stabilization endpoint is censored and excluded from the complete-case assessable denominator. This was a one-off manual consistency check, not a committed validator, JSON Schema execution, W1 CI run or scientific test.

## 4. Important limitations

1. All actor IDs, event data, numeric observations, labels, environment values and adjudications are synthetic. They are not player data, calibrated values, performance norms or empirical evidence.
2. The synthetic approach-speed band identifier is only a test label; no numeric band boundary is defined.
3. AUD-002 source/workbook definition provenance is explicitly unavailable in each fixture. The V2.2 binary was not independently inspected.
4. The synthetic event vocabulary and measurement dictionary prove reference wiring only; they are not production domain vocabularies.
5. The current schema/fixture slice does not establish domain validity, reliability, fairness, football realism or player ability.
6. No formal measure ID, threshold, 0–99 rating, weight, OVR/G10 contribution or runtime binding is introduced.

## 5. Review findings and next gates

- The slice demonstrates the separation between fixture execution status and opportunity assessment state, and between eligible-opportunity cohort membership and endpoint-specific assessability.
- AG-03 keeps invalid trial conditions out of the denominator rather than translating them into a zero/failure.
- AG-05 retains the eligible opportunity in the opportunity cohort, marks observed approach/turn endpoints ASSESSED, marks only stabilization CENSORED, and excludes that endpoint from its complete-case assessable denominator while retaining the censoring ledger.
- DOC-063 v0.4.0 replaces the ambiguous single denominator boolean with scoped, versioned denominator memberships; cohort eligibility and endpoint assessability are not interchangeable.
- The schema was advanced to v0.3.0 to make event-type vocabulary and observation-variable dictionary provenance explicit, then v0.4.0 to separate eligible-opportunity cohorts from endpoint-specific assessable denominators and allow mixed endpoint states. Fixtures point to explicitly synthetic versioned registries.
- Remaining gates: domain/measurement review of PHY_03 eligibility and denominator policy, including whether complete-case endpoint denominators are suitable for each intended estimand; approval of production event/variable vocabularies; source-version verification when V2.2 becomes available; machine-enforced schema and W1 validator design; tests preserving W0 behavior.

## 6. Explicit non-decisions

This review does not approve DOC-061/062 protocols, production schema, source definitions, measurement thresholds, validator implementation, CI integration, empirical claims, scoring, OVR/G10 or runtime use. It does not generalize from three synthetic fixtures to the other 64 DOC-062 scenarios or 13 fixture groups.

DOC-065 records a bounded implementation-readiness experiment only.


## 7. Machine-enforced structural/semantic regression — DOC-067

After the manual review above, an isolated W1 JSON Schema/semantic validator and CI steps were added. GitHub Actions run [51004438026](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/51004438026) completed SUCCESS and explicitly executed the W1 schema/semantic tests and CLI against this three-file PHY_03 slice, in addition to the existing W0 tests and 88-attribute registry structural validator.

This later CI result supersedes the earlier statement that no W1 validator/CI run existed, but it does not supersede the limitations above: the three fixtures remain synthetic, only PREPLANNED PHY_03 is covered, source provenance is unavailable, and domain/measurement approval and empirical validation remain outstanding. See DOC-067 for implementation details and the exact boundary of the result.
