# DOC-037 — AUD-002 OVL-002 Dribbling, Shielding and Pressure-Escape Boundary Proposal

- **Document ID:** DOC-037
- **Version:** 0.1.0
- **Date:** 2026-12-22
- **Status:** DOMAIN-REVIEW CANDIDATE — NO MEASURE CONTRACT APPROVED
- **Source basis:** Workbook V2.1 sheets 18, 21, 24 and 27.
- **Related cluster:** OVL-002 in DOC-035.

## 1. Scope and source-defined intent

| Attribute | Source-defined construct | Candidate event window | Boundary to preserve |
|---|---|---|---|
| ATTR_TECH_04 — Rê bóng | Use ball-carrying/handling actions to bypass or eliminate an opponent while retaining control | Ball-carrier 1v1 or take-on episode, from committed attempt to resolution | Opponent bypass is essential; simply retaining possession or moving away is not a successful dribble |
| ATTR_TECH_05 — Che chắn bóng | Place the body between opponent and ball, maintain posture and control during legal physical contest | Contact/shielding episode while protecting ball | Body-ball-opponent geometry and legal contact; not raw muscular strength |
| ATTR_BALL_03 — Bảo vệ bóng | Maintain control under close pressure through body placement, ball distance and timing of turn/release | Pressured possession episode, including protect/turn/release choices | Broader ball-protection outcome; may overlap with shielding mechanics but includes timing and ball-distance regulation |
| ATTR_ATTACK_06 — Thoát áp sát | Recreate useful separation or passing angle under close pressure, with or without the ball | Pressure episode ending when a usable passing option/separation is created or pressure is escaped | Separation and support availability; explicitly includes off-ball escape, unlike dribbling |

## 2. Main construct boundary

The four attributes should not be collapsed into a single "resist pressure" score at this stage. Their candidate causal sequence may be:

1. **Pressure context:** opponent proximity, approach vector, number of pressers, available support and legal exits.
2. **Escape/separation behavior:** player creates a useful angle or distance, potentially with or without the ball (ATTR_ATTACK_06).
3. **Ball protection behavior:** if in possession, player uses body-ball geometry and ball-distance control to retain a playable state (ATTR_TECH_05 / ATTR_BALL_03).
4. **Take-on behavior:** player deliberately attempts to bypass an opponent while carrying the ball (ATTR_TECH_04).

This sequence is only a conceptual decomposition. Actual actions can occur in a different order or overlap in time. Labels must be attached to observable action windows, not inferred from the final possession result alone.

## 3. Candidate event decomposition

### A. Take-on / dribbling episode — ATTR_TECH_04
Record:
- defender identity and initial relative position/velocity;
- attacker control state and declared/observable take-on attempt;
- route and ball trajectory relative to defender;
- whether the attacker passed the defender's challenge line;
- whether control was retained after bypass;
- whether bypass was achieved by carrying the ball rather than a pass or teammate action.

A successful take-on requires a defined opponent-bypass criterion and retained playable control. A defender retreating or being bypassed by a pass is not a dribble success.

### B. Shielding/contact episode — ATTR_TECH_05
Record:
- legal contact opportunity and opponent force/direction class;
- body orientation and body position between opponent and ball;
- ball distance and playable control state;
- possession retention, foul and loss events;
- whether the player released/passed at a tactically appropriate point.

Do not infer strength from shielding success without controlling body mass, leverage, opponent action and contact conditions.

### C. Ball-protection episode — ATTR_BALL_03
Record:
- pressure intensity and direction;
- ball-to-body and ball-to-opponent geometry;
- protective body adjustment, touch corrections and turn/release timing;
- playable possession state and loss/foul events.

Potential overlap with ATTR_TECH_05 is substantial. The key review question is whether BALL_03 captures a broader integrated ball-protection skill while TECH_05 captures the specific body-shielding technique. If no reliable distinction can be operationalized, a merge candidate may be considered later, but no merge is authorized here.

### D. Pressure-escape episode — ATTR_ATTACK_06
Record:
- pressure state onset and number/direction of pressers;
- whether player has possession at onset;
- separation distance/angle and creation of a safe passing lane;
- support availability and teammate movement;
- time until pressure is escaped or a useful receiving option is available;
- whether escape occurs with the ball, by off-ball movement, or through a coordinated action.

Separate on-ball and off-ball task strata. Do not use sprint speed or distance covered as a proxy for pressure escape quality.

## 4. Pairwise separation tests

| Pair | Controlled contrast | Required evidence |
|---|---|---|
| TECH_04 vs TECH_05 | Take-on task with bypass objective vs contact-protection task without bypass objective | Dribbling performance changes with defender challenge geometry; shielding performance changes with contact direction/load |
| TECH_05 vs BALL_03 | Same pressure/contact conditions; compare body-shielding technique labels against broader ball-protection outcomes | Distinct incremental information after controlling opponent pressure and body size; otherwise retain as merge candidate for domain review |
| TECH_04 vs BALL_03 | Take-on requires opponent bypass; ball protection task requires retention without bypass | Different response to bypass objective and opponent challenge line |
| ATTACK_06 vs TECH_04 | Pressure escape with and without possession vs on-ball opponent bypass | Off-ball escape must be measurable independently; passing-lane/separation outcome should not be scored as a take-on |
| ATTACK_06 vs TECH_05/BALL_03 | Create separation or passing angle vs retain/protect the ball during contact | Separation may succeed without contact or possession; protection may succeed without escaping pressure |

These contrasts are experimental proposals, not completed tests.

## 5. Confounds and controls

- Defender skill, approach angle, speed, body mass, tackle intent and legal contact behavior.
- Attacker body size, balance, strength, footedness, dominant side and movement capacity.
- Number of pressers, boundary proximity, pitch location, available teammates and passing outlets.
- Tactical instruction and role: a safe recycle pass may be better than attempting a take-on.
- Ball physics, animation selection, input latency and assistance settings.
- Opportunity denominator: no viable take-on or no legal contact opportunity is not a failed attempt.
- Outcome attribution: teammate support or defender error must not be credited wholly to the individual.

## 6. Candidate review posture

| Attribute | Provisional posture | Reason |
|---|---|---|
| ATTR_TECH_04 | KEEP DISTINCT — pending evidence | Explicit opponent bypass while carrying the ball |
| ATTR_TECH_05 | KEEP DISTINCT — pending evidence | Specific body-shielding technique under legal contact |
| ATTR_BALL_03 | MERGE CANDIDATE with TECH_05 — pending evidence | Broad protection construct may duplicate shielding unless broader observable scope is established |
| ATTR_ATTACK_06 | KEEP DISTINCT — pending evidence | Useful separation/escape includes off-ball behavior and passing-lane creation |

These are review postures only. They do not change the 88-attribute registry, approve a merge, or authorize a scalar score.

## 7. Open domain-review decisions

1. Is ATTR_BALL_03 intended as an integrated outcome profile, or is it duplicative of the shielding technique in ATTR_TECH_05?
2. Should pressure escape (ATTR_ATTACK_06) maintain separate on-ball and off-ball profiles?
3. What objective geometric criterion defines an opponent as bypassed in a take-on?
4. What counts as a useful separation or safe passing lane, accounting for teammate and tactical context?
5. Which contact classes are legal and comparable for shielding tests?

## 8. Explicit non-decisions

No measure IDs, units, numerator/denominator, thresholds, scoring formula, 0–99 anchors, OVR weights, runtime bindings, merge decisions or empirical validation are approved.
