# 2D Match Snapshot Viewer

A dependency-free browser viewer for inspecting real FootballSimCore presentation snapshots.

## Current status
- Viewer UI: implemented as a static HTML file.
- Browser validation: Playwright Chromium smoke covers JSON import, schema/duplicate-ID rejection, canvas rendering, frame controls, playback and mobile layout; exact CI evidence is tracked in DOC-116.
- Input: caller-provided JSON export conforming to the contract below.
- C++ snapshot JSON serializer and controlled MatchRuntime debug replay executable: implemented.\n- A production host's continuous/live MatchRuntime capture path: NOT YET IMPLEMENTED.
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

The C++ serializer/export API is implemented. A production host can capture snapshots and serialize them; the bundled demo generates a clearly labelled controlled debug fixture. Do not hand-author runtime snapshots and describe them as simulator output. The runtime's default full-match profile remains 11v11. A caller may configure smaller scenario profiles (for example 1v1, 2v2 or 5v5); the presentation snapshot/export contract accepts any roster with at least one player per team.

## Visible overlays
- Team 0 / Team 1 player markers and IDs.
- Player velocity direction vectors (visual scale is illustrative).
- Ball position and horizontal speed.
- Possession-owner ring.
- Frame stepping and timestamp-based replay playback.

Not represented: player-player collisions, AI intent/perception, goalkeeper state, referee/rules, finite pitch boundaries, tactical shape semantics or animation.

## Generate a controlled MatchRuntime debug replay

Build the C++ demo target:

```sh
cmake -S . -B build
cmake --build build --target match_viewer_demo
./build/match_viewer_demo match_viewer_demo.json
```

On a multi-configuration Windows generator, the executable may be under build/Debug; run it with an output path such as .\\match_viewer_demo.json.

Then open index.html in a browser and load the generated JSON. This scenario starts from synthetic 1v1 positions but advances the real MatchRuntime fixed-step simulation and serializes its PresentationSnapshot values. The file is explicitly marked controlled_debug_fixture. It is a tooling/physics smoke scenario, not AI gameplay, a real player-data match, or product acceptance.
