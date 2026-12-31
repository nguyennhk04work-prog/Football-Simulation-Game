# Input Cross-Game Feature Normalization Inventory v0.1
Date: 2026-12-31
Status: Research baseline — proposals only; no gameplay defaults or ranked eligibility approved.

## 1. Purpose and evidence rules

This inventory translates FC 27, eFootball and FC Online reference behaviors into one Pitch's Legends gameplay vocabulary. It deliberately separates:
- **Observed reference behavior**: what a cited source actually documents.
- **Canonical candidate**: the capability Pitch's Legends could implement.
- **Decision status**: proposed normalization, not approval.
- **Input invocation**: controller and keyboard routes must call the same action resolver.

Evidence labels:
- **Official**: first-party product documentation or patch notes.
- **Secondary**: reputable guide/community documentation; useful for discovery, not sufficient for final implementation acceptance.
- **Unverified**: exact current-version behavior or platform parity not established.

A feature name or key is not evidence of equivalent gameplay semantics. Historical FC Online/FO4 guides may describe older builds; their mappings must be rechecked in the current client before any shipped binding is chosen.

## 2. Source-backed feature inventory

| Reference | Feature / observed behavior | Evidence and limits | Pitch's Legends canonical candidate | Proposed disposition |
|---|---|---|---|---|
| FC 27 | **Player Lock**: controller user can lock the currently selected player, independent of automatic switching. EA's beta feedback says the user can manually move an off-ball player while the ball carrier continues in its current direction; CPU carrier passing error was increased to add risk and counterplay. | Official accessibility documentation and official beta feedback. Documented invocation is both analog sticks; keyboard invocation is not established by these sources. [EA accessibility](https://www.ea.com/games/ea-sports-fc/fc-27/accessibility), [EA beta feedback](https://www.ea.com/games/ea-sports-fc/fc-27/news/fc-27-closed-beta-feedback-update). | `PLG.Control.OffBallPlayerLock` — acquire a legal teammate, enter lock, issue bounded off-ball movement/support intent, release/cancel, recover control. Ball carrier remains governed by normal AI and its normal error model (no hidden protection). | **Normalize candidate**. Requires equal target selection, movement authority, duration, cancellation and feedback on keyboard/controller. Not approved until parity and AI interaction tests pass. |
| FC 27 | **Power Shot**: dedicated shot type with a longer wind-up than regular shot, giving defenders time to challenge. | Official EA shooting guide describes the longer wind-up and need for space; exact complete timing/binding varies by platform/configuration. [EA shooting guide](https://help.ea.com/en/articles/ea-sports-fc/how-to-shoot/). | `PLG.Shot.CommittedPower` — committed shot variant within the common shot execution pipeline; shared wind-up/telegraph, aim, execution error, block/interception window and recovery. | **Distinct capability inside shared shot family**. Do not equate its semantics to eFootball Stunning Shot or FC Online power pass/shot based on labels alone. |
| FC 27 | **Dinked pass**: official beta feedback says double-tap Through Pass plus manual aim; repeated Ground Pass must remain Ground Pass to avoid accidental triggering. | Official beta feedback; input timing is a reference behavior, not a proposed Pitch's Legends default. [EA beta feedback](https://www.ea.com/games/ea-sports-fc/fc-27/news/fc-27-closed-beta-feedback-update). | `PLG.Pass.Dinked` — trajectory/height variant of a pass with explicit aim and distinct receiver/space targeting rules. | **Normalize candidate** as a pass subtype; double-tap is only an invocation candidate. Both devices must share timing recognition and accidental-trigger protection. |
| FC 27 | **Low Driven modifier**: after setting shot power, press shot input again; can combine with several shot types except Chip Shot. | Official EA shooting guide. [EA shooting guide](https://help.ea.com/en/articles/ea-sports-fc/how-to-shoot/). | `PLG.Shot.LowTrajectoryModifier` — shot trajectory modifier with explicit compatibility rules. | **Normalize candidate** into shot pipeline; do not make double-tap latency advantage device-specific. |
| eFootball | **Stunning Shot / Stunning Pass / Stunning Cross**: fully press Dash/trigger modifier with the corresponding kick command; manual documents a common controller command family. | Official Konami controller manual. Exact physical control glyphs/platform layouts differ. [Konami controls manual](https://www.konami.com/efootball/en-us/page/mobile_controller). | `PLG.Shot.CommittedPower`, `PLG.Pass.Committed`, `PLG.Cross.Committed` only if frame-by-frame behavior proves equivalent; otherwise separate subtypes under shared shot/pass/cross resolvers. | **Distinct until proven equivalent**. “Stunning” is not assumed to be FC Power Shot. Compare wind-up, trajectory, error, recovery and defensive response before consolidation. |
| eFootball | **Match-up / Pressure / Shoulder Charge / Sliding Tackle / Manual Cursor Change / Call for Pressure** are separately listed defensive commands. | Official Konami controls manual. Some commands have contextual restrictions (e.g. shoulder charge while opponent dribbles; clear when opponent does not possess ball in own half). [Konami controls manual](https://www.konami.com/efootball/en-us/page/mobile_controller). | `PLG.Defence.MatchUp`, `PLG.Defence.Pressure`, `PLG.Defence.ShoulderChallenge`, `PLG.Defence.SlideTackle`, `PLG.Control.SwitchPlayerDirectional`, `PLG.Team.CallPressure`. | **Separate canonical intents** where preconditions/effects differ. Do not collapse all into generic “defend”. Need legal-state and teammate-authority tests. |
| eFootball | **Feints**: command type (Easy/Smart/Advanced) changes how feints are invoked; detailed manual documents directional and advanced feint command paths. | Official Konami controls manual and official overview. [Controls manual](https://www.konami.com/efootball/en-us/page/mobile_controller), [Smart Assist overview](https://www.konami.com/efootball/en-us/page/overview). | `PLG.Skill.Feint` with semantic move intent and one common execution/eligibility resolver; invocation profiles may differ. | **Normalize invocation variants**, not separate gameplay powers. Validate skill eligibility, direction, animation commitment, recovery and counterplay. |
| eFootball | **Controller command configuration** was added to Play Settings in v6.2.0 for iOS/Android. | Official release note explicitly scopes this addition to iOS/Android. Do not infer that the same feature or menu is identical on console/PC. [Konami v6.2.0](https://www.konami.com/efootball/en-us/topic/news/6189). | Device-neutral remapping and semantic action configuration in Pitch's Legends. | **Adopt design principle, not UI copy**. Keep platform capability matrix explicit. |
| FC Online | **Giật bóng / drag-back**: secondary guides describe Z + directional input as a ball manipulation action that pulls/sets the ball and changes direction; an older FO4 guide describes Q+Z as a related drag-back variant and gives a controller chord equivalent. | Secondary sources only; version age and current FC Online patch behavior need in-client verification. [ONE Esports skill guide](https://www.oneesports.vn/ea-fc/fo4-cac-skill-5-6-sao-qua-nguoi/), [FO4VN technique guide](https://www.fo4vn.tv/ky-thuat-giat-lui-bong-trong-fifa-online-4), [FO4VN Q+Z guide](https://www.fo4vn.tv/ky-nang-giat-bong-qz). | `PLG.BallControl.DragBack` — controlled ball-retreat/reposition action, direction constrained by body orientation, momentum, pressure and ball-control ability. | **Normalize candidate** as ball-control/skill action, not Player Lock and not a generic skill button. Must validate current FC Online behavior and controller equivalence before final mapping. |
| FC Online | **Z+S** is also documented in official Garena update notes as a strong ground pass (chuyền sệt mạnh), distinct from “giật Z”. | Official FC Online update note. This is an important naming collision: Z is not a unique semantic action. [Garena FC Online update archive](https://fconline.garena.vn/category/ban-tin-cap-nhat/). | `PLG.Pass.GroundDriven` separate from `PLG.BallControl.DragBack`. | **Separate canonical actions**. Do not map solely by shared Z key. |
| FC Online | **Power Shot (FD)** appears in community gameplay guides as a long wind-up shot requiring space. | Secondary guide; not a first-party mechanics specification. [TheThao247 guide](https://thethao247.vn/454-nhung-dieu-luu-y-giup-cac-hlv-tan-cong-hay-hon-trong-fc-online-d313910.html). | `PLG.Shot.CommittedPower` candidate, same resolver as other committed-power shot implementations only if observed mechanics match. | **Unverified equivalence** with FC 27 Power Shot and eFootball Stunning Shot. Keep separate in the reference inventory until comparative tests demonstrate equivalence. |

## 3. Critical disambiguation: “giật Z”

The current evidence supports treating the user's “giật Z” reference as a **ball manipulation / drag-back family**, not Player Lock:
- It acts on the ball carrier and changes ball position/direction.
- Player Lock changes which teammate the user directly controls off the ball.
- Power Shot is a committed shooting action.
- FC Online also uses Z in other combinations (e.g. Z+S strong ground pass), so the physical key cannot define the semantic identity.

The exact current FC Online action, allowed directions, skill-star requirements, acceleration restrictions, animation branches, cancellation, ball displacement, collision interaction and controller chord must be captured from a current client session before this row can become **Verified**. Historical guides are discovery evidence only.

## 4. Canonical action model proposed for Pitch's Legends

| Action ID | Domain | Required semantic contract | Device parity requirement |
|---|---|---|---|
| `PLG.Control.OffBallPlayerLock` | Control | Legal teammate acquisition, bounded manual off-ball intent, ball-carrier AI continuity, release/cancel/recovery. | Both devices choose same legal target and receive same authority/feedback. |
| `PLG.Shot.CommittedPower` | Ball action | Shared wind-up, commitment, aim, error, block/interception window, recovery. | Same charge/commit semantics; no shorter keyboard/controller wind-up. |
| `PLG.Shot.LowTrajectoryModifier` | Ball action | Compatible shot types, trajectory envelope, execution and error model. | Modifier window recognized equivalently. |
| `PLG.Pass.Dinked` | Ball action | Explicit trajectory and aim/target-space behavior; safe double-tap handling. | Same gesture window and no accidental conversion. |
| `PLG.Pass.GroundDriven` | Ball action | Driven ground-pass intent, power/receiver selection and error model. | Same pass semantics; never conflated with Z key. |
| `PLG.BallControl.DragBack` | Ball control | Ball retreat/reposition, legal body/ball state, momentum, control error, opponent counterplay. | Equivalent directional precision and command timing. |
| `PLG.Skill.Feint` | Ball control | Skill eligibility, directional intent, commitment/recovery and defensive response. | Same move availability and execution envelope. |
| `PLG.Defence.MatchUp` | Defence | Controlled jockey/match-up intent with movement and facing constraints. | Same movement envelope and AI interaction. |
| `PLG.Team.CallPressure` | Team control | Request teammate pressure through team coordinator; no direct command authority bypass. | Same selected teammate/legality/cooldown semantics. |
| `PLG.Control.SwitchPlayerDirectional` | Control | Select only eligible teammates using shared directional target resolver. | Equivalent target cone/selection policy; analog vs digital normalization documented. |

These IDs are candidate namespace proposals, not yet committed runtime enum values.

## 5. Competitive parity acceptance tests

For each adopted action, run paired trials from identical MatchRuntime snapshots and player attributes:
1. Keyboard and controller request the same canonical Action ID and target/aim intent.
2. Both resolve to the same precondition result and authoritative execution path.
3. Normalize only device-specific analog sampling; do not alter gameplay parameters.
4. Compare legal activation frame, wind-up, commit/cancel boundaries, movement/ball displacement, execution error, stamina/resource cost, recovery and opponent counterplay.
5. Test remapping, chord/sequence recognition, input buffering, repeat rate, key rollover, controller polling and device hot-switching.
6. Confirm neither device can issue more legal gameplay commands per simulation step or evade cooldown/commitment.
7. Verify accessibility assistance separately and explicitly declare mode eligibility; never hide an aim/decision assist in a binding profile.

Acceptance requires deterministic paired-test coverage plus independent football-design and competitive-fairness review. Statistical similarity alone does not excuse different legal authority or timing windows.

## 6. Open evidence gaps / blocked decisions

- Current FC Online client capture is still required for “giật Z”, Q+Z variants, current controller equivalent, skill eligibility and patch-specific changes.
- EA's public Player Lock documentation currently describes controller invocation; keyboard parity must be tested/verified rather than assumed.
- EA Power Shot, eFootball Stunning Shot and FC Online Power Shot require comparative frame/state analysis before sharing a canonical subtype.
- eFootball v6.2.0 controller remapping note is mobile-only; platform-specific UI/availability must remain separate.
- No numeric wind-up, recovery, stamina, accuracy, cooldown or gesture thresholds are approved here.
- No ranked/competitive eligibility is approved.

### Gate B implementation boundary (2026-12-31)

The portable binding record currently stores one primary control and one optional modifier. It is therefore sufficient for basic press/hold/double-tap metadata and two-control chords, but it cannot encode an ordered multi-control/directional sequence. The C++ validator now returns `UnsupportedGesture` for `DirectionSequence`, and lookup ignores such bindings. Do not serialize or ship a direction-sequence profile as valid until a versioned sequence representation (ordered controls, device semantics, timing/timeout policy, cancellation and prefix arbitration) plus deterministic recognizer tests exist. This is an explicit safe limitation, not a completed sequence feature. The current code is a binding metadata/resolution slice; it is not yet a full input event recognizer.

## 7. Gate impact

- Gate A evidence inventory: **partial** — several official sources captured, FC Online Z remains secondary/unverified.
- Gate B binding/conflict model: **partial implementation only**. Device-neutral action binding and contextual collision checks exist. `DirectionSequence` is explicitly rejected until the model can store an ordered sequence; this prevents a one-control placeholder from being treated as executable. Hold/double-tap timing recognition, sequence recognition, input buffering/cancellation and paired semantic action tests remain absent.
- Gate C controller/keyboard profiles: **blocked** pending verified feature mapping and invocation parity.
- Gate D session integration: **blocked** pending canonical action contracts and command adapter review.
- Gate E usability/fairness: **blocked** pending matched tasks, paired tests and independent review.
- Gate F engine/presentation: **HOLD** until UE 5.9 is explicitly resumed.

This document does not approve gameplay features, defaults, tuning values, or competitive policy.
