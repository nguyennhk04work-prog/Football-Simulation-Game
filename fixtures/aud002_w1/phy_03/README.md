# AUD-002 W1 — PHY_03 vertical-slice fixtures

- Package: `AUD002_W1_PHY03_SYNTHETIC_SLICE`
- Schema candidate: DOC-063 v0.4.0
- Protocol reference: DOC-061 v0.2.0
- Scenario matrix reference: DOC-062 v0.2.0
- Scope: three synthetic fixtures for ATTR_PHY_03 / agility, PREPLANNED stratum only.
- Status: **SYNTHETIC STRUCTURAL EXAMPLES — MANUAL REVIEW ONLY; NOT A VALIDATED TEST SUITE**

## Included cases

| Fixture | Purpose | Expected assessment handling |
|---|---|---|
| AG-01 | Valid preplanned trial with synthetic observations | ELIGIBLE / ASSESSED |
| AG-03 | Approach-speed precondition explicitly invalid in synthetic case | INELIGIBLE / INVALID; excluded from denominator |
| AG-05 | Tracking terminates before stabilization horizon | ELIGIBLE / CENSORED; eligible opportunity retained, stabilization observation absent |

## Non-negotiable limitations

1. Every numeric value, actor, event, adjudication and environment identifier is synthetic test data. None is player data, a benchmark, a performance norm, a calibrated threshold or empirical evidence.
2. `SYNTHETIC_BAND_A_NOT_A_REAL_PROTOCOL_THRESHOLD` is only a fixture label. It does not define an approach-speed interval.
3. The AUD-002 source/workbook definition version is explicitly UNAVAILABLE in these files. V2.2 has not been independently inspected in this cycle; no source claim is inferred.
4. Expected assertions test data separation and state handling only. They do not establish construct validity, reliability, football realism or a player's ability.
5. These JSON files have not been run through a W1 JSON Schema or validator. The existing repository validator/CI covers W0 pilots, not these W1 fixtures.
6. No formal measure ID, threshold, 0–99 rating, weight, OVR/G10 contribution or runtime binding is introduced.

## Manual review checklist

- [x] Three distinct scenarios map to DOC-062 AG-01, AG-03 and AG-05.
- [x] Each file declares schema/protocol references and explicit unavailable source provenance.
- [x] Opportunity eligibility and assessment state are represented separately.
- [x] Native units are retained and raw observations are not collapsed into a composite.
- [x] Event-type and observation-variable references resolve to explicitly synthetic, versioned vocabularies.
- [x] The invalid trial is not converted to zero/failure or included in the denominator.
- [x] The censored trial preserves its eligible opportunity cohort membership, excludes only the unobserved stabilization endpoint from its complete-case denominator, and does not fabricate stabilization.
- [x] Opportunity-cohort and endpoint-assessable denominator memberships are separate and versioned.
- [x] All actors and observations are synthetic.
- [ ] Domain/measurement reviewer approval.
- [ ] Machine-enforced JSON Schema and W1 validator implementation.
- [ ] Independent review of event/variable vocabularies and denominator policy.

The checked items above are a documentation/manual consistency review only, not a test execution result.
