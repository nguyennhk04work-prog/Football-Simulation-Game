# Football AI Trace Domain-Review Protocol v0.1

**Status:** review protocol / evidence template; not a behavioral score or acceptance claim.  
**Date:** 2026-12-31  
**Applies to:** paired AI-vs-AI and Human-vs-AI scenario traces produced by the existing scenario runner and paired-trace matrix.

## 1. Purpose and non-purpose

The existing trace runner validates serialized invariants (observation-boundary keys, belief metadata, command acceptance/application consistency, press-target exclusivity, human ownership and active AI teammates). The paired-trace matrix reports identity/divergence and first-difference diagnostics.

Neither tool decides whether a football action is good. This protocol supplies a repeatable human-review process for that missing layer.

It does not:
- infer quality from divergence count, candidate count, movement count or deterministic checksum;
- treat AI-vs-AI and Human-vs-AI as a skill ranking without controlling actor ownership and scenario inputs;
- create a single opaque intelligence score;
- authorize difficulty values, rubber-banding, stat boosts, tactical weights or gameplay defaults;
- claim full-match quality from a short decision-frame fixture.

## 2. Evidence packet required before review

A review packet must include, for every trace pair:

1. Exact scenario ID, fixture revision/hash, seed, phase sequence and tick/frame range.
2. Exact code commit, compiler/build configuration and DifficultyProfile revision/level.
3. Control mode and actor ownership map for every frame.
4. Initial authoritative fixture state held separately from the agent's observation inputs.
5. Per-agent observation/belief timeline: observed entity IDs, confidence, observation age, visibility/occlusion and scan cadence.
6. Candidate intents, selected intent, coordination signals, translated command, acceptance/rejection and MatchRuntime result.
7. Replay digest and first-divergence report, if paired.
8. Explicit list of fields unavailable in the trace. Missing evidence must remain Missing, not be inferred as zero or failure.

A trace lacking the actor ownership map, phase context or the observation/belief timeline may be reviewed descriptively but cannot pass the corresponding domain criterion.

## 3. Review dimensions

Review each dimension independently. Use the dispositions **Good**, **Concern**, **Failure**, or **Not Observable**. A reviewer must cite concrete frame/event indices and explain the football consequence. Do not sum dispositions into a numeric intelligence score.

| Dimension | Reviewer question | Evidence to inspect | Typical failure pattern |
|---|---|---|---|
| Possession support | Does the team create useful, reachable options without crowding the ball carrier? | Support positions, pass options, lane openness, receiver availability across frames | Teammates converge on the ball or occupy the same lane |
| On-ball choice | Does the carrier account for pressure, space, available support and goal threat? | Confirmed possession, observed pressure, candidate set, selected intent and resulting command | Shoot/carry/pass intent ignores a clearly observed constraint |
| Pass selection | Is the chosen receiver reachable and is the lane risk understood from the agent's available belief? | Receiver belief age/confidence, corridor/defender observations, command result | Selects an occluded/unavailable target or ignores a visible interception threat |
| Pressing | Is pressure assigned to a useful opponent with feasible support behind it? | Press target, team arbitration, actor distance/role, cover assignment | Several players chase one target or no teammate covers the exposed lane |
| Cover and recovery | Does the team protect dangerous lanes and recover coherently after turnover? | Cover threat, recovery commands, shape over successive frames | Defenders all collapse toward the ball or leave central/weak-side gaps |
| Perception honesty | Are decisions consistent with what the agent has actually observed or retained? | Belief timestamps, confidence, occlusion, scan cadence, selected target | Acts on hidden ground truth or treats stale belief as current certainty |
| Execution quality | Does the translated legal command produce the intended movement without implausible discontinuity? | Command validation, MatchRuntime state deltas, trajectory/contact outputs | Legal intent is translated into no-op, conflicting or physically implausible movement |
| Human ownership | Does the human-controlled actor remain exclusively human-owned while other agents remain active? | Per-frame owner map, command source, AI teammate activity | AI overwrites human actor or other agents stop making decisions |
| Adaptation across phases | Does behavior respond appropriately when possession, pressure, visibility or phase changes? | Sequential phase timeline, first divergence, belief and coordination updates | Stale intent persists after turnover or choices remain invariant under material context changes |

## 4. Paired-trace review rules

- Pair only identical scenario revision, seed, authoritative initial fixture, difficulty/profile revision and actor-input fixture. The intended control-mode difference must be explicitly documented.
- For a difficulty comparison, hold control mode, fixture, seed, code revision and actor ownership constant; only the approved profile revision may differ. The current paired-mode validator is not itself a difficulty-sweep validator.
- Review AI-vs-AI and Human-vs-AI separately. Human ownership changes the controlled actor's command source and may legitimately change downstream events; do not interpret every divergence as a regression.
- Review first divergence in context, then inspect the subsequent phase. The earliest difference is a diagnostic location, not necessarily the causal defect or a quality verdict.
- If traces have different event counts, determine whether this reflects valid alternate behavior, a missing event, a command rejection or instrumentation incompleteness.
- Where the trace cannot establish a fact (for example, offside legality without a referee/rules model), mark Not Observable and block that criterion rather than infer it.

## 5. Reviewer record template

For each reviewed scenario, record:

- Scenario ID / fixture revision / seed:
- Code commit / profile revision / difficulty level:
- Control mode / human-owned actor:
- Phase(s) and frame/event range reviewed:
- Evidence packet completeness: Complete / Partial / Insufficient
- Per-dimension disposition and cited frame/event indices:
- Concrete strengths:
- Concrete failures and football consequence:
- Ambiguous or unobservable facts:
- Suggested defect or follow-up experiment:
- Reviewer role/qualification and review date:
- Independent second-review disposition, where required:

A review is **conclusive** only when evidence is sufficient for the criterion and the reviewer explains the observable football consequence. Disagreement between reviewers must be recorded and adjudicated; do not average labels.

## 6. Release and calibration gates

1. **Trace integrity:** scenario runner and paired-trace matrix pass; exact source commit and fixture hashes recorded.
2. **Behavior coverage:** relevant phases and negative cases exist; a short one-second scenario cannot stand in for a multi-phase sequence.
3. **Domain review:** at least one qualified football-domain reviewer records dimension-level dispositions; critical or disputed findings receive independent second review.
4. **Defect closure:** failures become reproducible scenario regressions with expected behavior and negative-case coverage.
5. **Difficulty comparison:** all eight levels are evaluated on matched scenario sets with the same observation constraints. Compare dimension-level behavior distributions; do not force monotonic action frequency or invent thresholds.
6. **Calibration approval:** numeric presets or competitive-balance changes require separate controlled evidence, review and owner approval. This protocol alone authorizes none.

## 7. Current project disposition

Existing evidence includes 22-agent deterministic scenarios, scan cadence/occlusion/stale-belief tests, human-owned actor arbitration, multi-phase sequential traces, first-divergence diagnostics and paired-trace aggregation. Those are valuable engineering foundations, but they are not a completed human football review.

No production-level AI intelligence claim, eight-level numeric calibration, DDA, hidden-state access, stat boost or tactical-weight change is approved by this document.
