# Animation, Signature and Celebration Presentation Contract v1

- Date: 2026-12-24
- Status: **PRESENTATION CONTRACT DRAFT — SIMULATION REMAINS AUTHORITATIVE**
- Authority: DOC-011 and DOC-116; artwork/animation rights requirements remain applicable.

## 1. Core rule

Animation, signature moves, celebrations, kit and equipment communicate the identity/state produced by simulation. They never decide success, change collision, add hidden movement, bypass stamina or override match outcomes.

## 2. Evidence record per reference

Every proposed player-specific presentation reference records:
- player_id and profile_id;
- action category (run, turn, dribble, pass, shot, defensive action, celebration, keeper action);
- source match/event and date;
- source locator and rights/permission status;
- confidence and reviewer;
- observed characteristics (timing, posture, body orientation, rhythm, preparation/follow-through);
- compatible game states and applicable action families;
- prohibited/incompatible states and fallback animation.

A resemblance claim without identifiable evidence remains provisional.

## 3. State compatibility

- Animation selection is downstream of valid simulation state/action eligibility.
- Signature presentation may only decorate an action already selected by the simulation.
- A celebration is eligible only after the authoritative match event and must respect interruption, opponent proximity, time, injuries and other state rules already present in runtime.
- No animation root motion may create unapproved speed, distance, acceleration, contact force or collision advantage.
- Blend, transition and fallback behavior must preserve locomotion and gameplay determinism as required by runtime contracts.
- If the signature asset is missing, unlicensed, incompatible or rejected, use the approved generic fallback without blocking the match.

## 4. Kit, equipment and historical appearance

Historical kit/equipment is tied to profile season/team evidence. Club crests, manufacturer marks, competition marks, sponsor marks and likeness require rights review. Do not infer a player's season kit from a card theme. A visual mismatch must be flagged rather than silently substituted.

## 5. QA checklist

- [ ] Correct player and season context evidenced.
- [ ] Action is simulation-authorized before presentation begins.
- [ ] No gameplay-affecting root motion or hidden parameter override.
- [ ] State transitions, interruption and fallback tested.
- [ ] Celebration event gate verified.
- [ ] No stamina, collision, acceleration or action-limit bypass.
- [ ] Asset rights and likeness cleared.
- [ ] Missing asset falls back safely.
- [ ] Presentation does not alter replay/match result determinism.

## 6. Change log

- v1 (2026-12-24): Defines evidence, state compatibility and fallback guardrails; adds no runtime behavior or animation assets.
