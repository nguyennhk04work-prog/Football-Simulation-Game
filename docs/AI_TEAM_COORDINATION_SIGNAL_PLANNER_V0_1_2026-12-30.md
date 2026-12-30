# Bounded Team Coordination Signal Planner — v0.1

## Purpose

Convert locally generated tactical candidates into a bounded set of teammate coordination suggestions. This is an upstream AI layer; it does not inspect hidden MatchState, override individual decision-making, issue MatchPlayerCommand or change MatchRuntime.

## Role mapping

- Press candidate → PressTarget signal.
- Cover candidate → CoverThreat signal.
- Support candidate → OfferSupport signal.
- Recover candidate → RecoverShape signal.
- Pass, Carry and Shoot are ball-action decisions, not team-role signals, and are excluded.

## Conflict resolution and limits

- Duplicate PressTarget signals for the same team/opponent are reduced to one assignment.
- Duplicate CoverThreat signals for the same team/opponent are reduced to one assignment.
- The highest-scoring candidate wins a duplicate role; deterministic tie-breaking uses team, role, target and source entity IDs.
- Different roles against the same opponent may coexist, allowing one player to press while another covers.
- The output count is capped by DifficultyProfile.coordinationSignalBudget. A zero budget disables signals.
- Candidate confidence, score, risk and belief age are validated; no hidden world state is consulted.

## Limitations

This is a deterministic signal allocator, not a complete tactical formation solver. It does not yet model formation slots, offside line, teammate travel-time feasibility, goalkeeper role, referee state, communication latency or role persistence/hysteresis. Signals require a downstream controller to accept/reject them and translate them into legal commands. AI-vs-AI and user-controlled-player scenario harnesses remain required.
