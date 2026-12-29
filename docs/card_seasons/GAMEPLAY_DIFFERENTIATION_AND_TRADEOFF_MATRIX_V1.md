# Gameplay Differentiation and Trade-off Matrix v1

- Date: 2026-12-24
- Status: **DESIGN / QA CONTRACT — NO NUMERIC TUNING**
- Authority: DOC-011, DOC-116, existing simulation and physics contracts
- Scope: All player-card families and manager profiles.

## 1. Objective

Make season versions meaningfully different through context-dependent football behavior, not linear stat inflation. A profile is differentiated only when evidence-backed identity produces observable behavior in appropriate scenarios and retains credible limitations.

## 2. Differentiation matrix

| Identity dimension | Example of valid seasonal difference | Test context | Required trade-off / counter-context |
|---|---|---|---|
| Role and positioning | Wide forward vs central creator | Different defensive shapes and available space | Role may reduce impact when central/wide lanes are closed. |
| Ball progression | Carrying through pressure vs quick combination | High press, compact midfield, transition | Carrying exposes possession risk; quick play depends on support angles. |
| Chance creation | Final pass and vision vs depth runs and finishing | Low block vs high line | Creator may need runners; runner may have less influence in settled build-up. |
| Physical profile | Burst and agility vs strength and shielding | Tight spaces, shoulder contests, fatigue | Agility is not strength; shielding is not acceleration. Respect physical limits. |
| Defensive contribution | Pressing and counter-press vs positional screening | Build-up under pressure and settled defense | Aggressive pressure can open space; conservative screening may concede territory. |
| Ball interaction | Close control vs first-time execution | Congested area vs open transition | Close control may slow release; first-time play depends on pass quality and body orientation. |
| Movement | Sharp turns and short accelerations vs long stride / sustained running | Direction changes, recovery runs, open field | Every movement style has context limits; no movement bypasses physics. |
| Form | Temporary strong/poor run | Separate dated form window | Form decays/changes under its approved model; it cannot rewrite season baseline. |
| Manager structure | High press vs compact mid/low block | Opponent build-up and game state | High press risks space behind; compact block may concede possession/territory. |

Examples illustrate how to test differences; they are not assignments to any named player or manager.

## 3. Required comparison design

For every proposed profile pair:
- define the nearest historical comparison and why it is the correct baseline;
- hold team, tactic, role, opponent, match state and execution constant where possible;
- isolate the smallest approved attribute/DNA dimensions that explain the difference;
- test favorable, neutral and unfavorable contexts;
- measure both intended advantage and its cost;
- record exploitability, variance and regression results;
- retain replayable seeds/configuration and data version where supported by the existing test harness.

Do not compare cards solely by OVR, rarity, card art, price or release date.

## 4. No-power-creep acceptance

A newer or premium card is not accepted because it wins more aggregate tests. It must:
- express a distinct evidence-backed identity;
- gain advantage in defined contexts;
- retain credible disadvantages and counters;
- avoid universal dominance across unrelated scenarios;
- remain within approved OVR, attribute, movement, collision, fatigue, stamina and action constraints;
- pass existing simulation balance and regression gates.

No new thresholds or physics constants are defined here. Use only thresholds already approved in the relevant runtime contracts.

## 5. Review outcome vocabulary

- distinct_and_balanced
- distinct_but_needs_tuning
- insufficient_evidence
- redundant_profile
- power_creep_risk
- runtime_contract_violation
- rejected

Every outcome includes reviewer, evidence, scenario results, unresolved issues and decision reference.

## 6. Change log

- v1 (2026-12-24): Establishes context/trade-off QA approach without introducing new ratings, formulas, constants or gameplay code.
