# Manager Season Registry v1

- Date: 2026-12-24
- Status: **MANAGER DOMAIN DESIGN DRAFT — NO RELEASE FAMILY APPROVAL**
- Authority: DOC-116 Universal Season Identity contract
- Scope: Manager Cards and Manager Season Profiles.

## 1. Separate managerial identity

A Manager Season Profile represents a specific manager, team and tenure/season context. It must not reuse Player Season Profile as its identity source or copy player DNA/attribute fields into manager records.

## 2. Manager identity envelope

Required fields:
- manager_id (stable identity key)
- manager_profile_id (immutable profile identifier)
- season_id / season_label
- team_id / team_label
- tenure_start / tenure_end where evidenced
- profile_scope: tenure | season | competition_edition (subject to approved taxonomy)
- profile_status, schema_version, data_version
- evidence_bundle_id, confidence, reviewer and audit history

## 3. Tactical identity dimensions

Each dimension is qualitative/evidence-backed until a separate approved manager gameplay model exists:
- tactical philosophy and principles;
- base and alternative formations;
- build-up approach and progression routes;
- pressing triggers, intensity context and pressing shape;
- defensive block height, compactness and coverage;
- attacking and defensive transitions;
- width, depth, overloads and occupation of spaces;
- set-piece approach where evidence is available;
- squad/role organization and player usage;
- in-match adaptation, substitutions and response to opponent;
- strengths, structural vulnerabilities and tactical trade-offs.

Do not turn these labels into numerical sliders, formation bonuses or AI multipliers without separate approval and simulation tests.

## 4. Manager profile purpose statement

Every candidate profile answers:
1. Which manager, team and exact tenure/season?
2. What tactical principles were consistently observable?
3. What changed compared with adjacent tenures/seasons?
4. Which structures and behaviors were characteristic?
5. What strengths and vulnerabilities followed from those choices?
6. Against what opponent/context did the approach work or struggle?
7. What evidence supports each claim and how confident is it?
8. How will the game express the identity without scripting match outcomes?

## 5. Manager card family register

No manager family code is approved by this document. Candidate families must be proposed separately with:
- canonical code/name and registry status;
- whether it represents a tenure, season, tournament or presentation-only release;
- eligibility and evidence rules;
- profile linkage;
- visual and rights constraints;
- release cadence and retirement policy;
- explicit owner decision reference.

Do not assume player families such as SS, TOTS, UCL, WC, LEG or EVT automatically apply to managers.

## 6. Tactical validation

Each manager identity hypothesis must be tested across:
- at least one favorable matchup and one counter-matchup;
- different opponent shapes and pressing approaches;
- home/away or equivalent context where relevant;
- squad-quality and role-fit variations;
- match states requiring adaptation;
- repeatability and exploit/regression checks.

The exact number of scenarios, quantitative thresholds and AI parameters remain for the existing simulation approval process. This document does not define new ones.

## 7. Evidence and confidence

Use the same confidence vocabulary as the player identity contract: verified, supported, provisional, unavailable, rejected. Prefer match footage, tactical analysis, team records and contemporaneous reporting. Separate observable facts from analyst interpretation.

## 8. Acceptance gate

- Manager identity, team and tenure/season are verified.
- Tactical philosophy is described with evidence, not reputation alone.
- At least one strength and one structural vulnerability are recorded.
- Adjacent manager profiles are materially distinguishable.
- Proposed in-game expression is compatible with the approved simulation/AI architecture.
- No unapproved numeric modifiers or match-outcome scripting.
- Rights, likeness and visual asset review completed.
- Explicit manager-family approval exists before release.

## 9. Change log

- v1 (2026-12-24): Establishes manager-specific profile fields, tactical dimensions, evidence and acceptance gates; does not approve manager series names or numerical effects.
