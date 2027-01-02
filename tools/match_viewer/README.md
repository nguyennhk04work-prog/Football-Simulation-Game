# 2D Match Snapshot Viewer

A dependency-free browser viewer for inspecting real FootballSimCore presentation snapshots.

## Current status
- Viewer UI: implemented as a static HTML file.
- Input: caller-provided JSON export conforming to the contract below.
- Live MatchRuntime capture/export: NOT YET IMPLEMENTED.
- AI perception/intent overlays: not yet available in PresentationSnapshot V1.
- The viewer does not simulate players, synthesize a match, or verify imported-file provenance.

## Run
Open index.html in a modern browser, choose Load snapshot JSON, then load an exported snapshot/replay file. No server, package manager, network access or external JavaScript library is required.

## JSON contract (schema version 1)
A single snapshot uses this shape:
- schemaVersion: 1
- source: "FootballSimCore.PresentationSnapshot"
- optional pitchBounds: minX, maxX, minY, maxY (finite, increasing presentation bounds)
- snapshot: one frame, or frames: an array of frames with strictly increasing timeSeconds.

Each frame contains timeSeconds, players[], ball and optional possessionPlayerId.
Each player contains playerId (positive safe integer), teamId (0 or 1), position {x,y}, velocity {x,y}, headingRadians.
Ball contains ballId, position {x,y,z}, velocity {x,y,z}, radius.

All displayed numeric values must be finite. Player IDs must be unique in each frame. Possession may be null/absent or identify a player in that frame.

pitchBounds is optional presentation metadata. If omitted, the viewer auto-fits observed positions and deliberately does not draw regulation pitch markings or claim real pitch dimensions. Example coordinates must not be interpreted as project gameplay constants.

## Mapping
The producer must obtain data from makePresentationSnapshot(const MatchState&) and serialize its values without changing simulation:
- timeSeconds from MatchPresentationSnapshot.timeSeconds
- playerId, teamId, position, velocity, headingRadians from PresentationPlayerPose
- ballId, position, velocity, radius from PresentationBallPose
- possessionPlayerId from the snapshot

The producer/exporter must consume an authoritative MatchState/MatchRuntime result; do not hand-author runtime snapshots and describe them as simulator output. Core snapshots support 1-11 players per team (up to 22 total), so the same viewer contract can inspect the staged 1v1/2v2, 5v5 and 11v11 development profiles. This presentation-layer flexibility does not weaken MatchRuntime's configured roster validation or match rules.

## Visible overlays
- Team 0 / Team 1 player markers and IDs.
- Player velocity direction vectors (visual scale is illustrative).
- Ball position and horizontal speed.
- Possession-owner ring.
- Frame stepping and timestamp-based replay playback.

Not represented: player-player collisions, AI intent/perception, goalkeeper state, referee/rules, finite pitch boundaries, tactical shape semantics or animation.
