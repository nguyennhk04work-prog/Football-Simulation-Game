# 2D Match Snapshot Viewer

A dependency-free browser viewer for inspecting FootballSimCore presentation snapshots.

## Current status
- Viewer UI: implemented as a static HTML file.
- Input: caller-provided JSON export conforming to the contract below.
- C++ snapshot JSON serializer and controlled MatchRuntime replay executables: implemented.
- Full-roster 11v11 replay: 31 frames generated through MatchRuntimeFrameDriver and EnginePresentationAdapter.
- Observer-limited AI 1v1 replay: Carry/Press/Kick fixture runs through MatchRuntimeFrameDriver and the same snapshot export contract.
- A production host's continuous/live MatchRuntime capture path: NOT YET IMPLEMENTED.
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

The C++ serializer/export API and portable host tick/frame drivers are implemented. The bundled 22-player demo advances the real MatchRuntime through MatchRuntimeFrameDriver, validates the engine-facing value snapshot, and serializes the canonical Core PresentationSnapshot values. It is still a clearly labelled controlled debug fixture with synthetic starting positions and scripted commands; it is not a production live-match capture. Do not hand-author runtime snapshots and describe them as simulator output. The runtime's default full-match profile is 11v11. A caller may configure smaller scenario profiles (for example 1v1, 2v2 or 5v5); the presentation snapshot/export contract accepts any roster with at least one player per team.

## Visible overlays
- Team 0 / Team 1 player markers and IDs.
- Player velocity direction vectors (visual scale is illustrative).
- Ball position and horizontal speed.
- Possession-owner ring.
- Frame stepping and timestamp-based replay playback.

Not represented: player-player collisions, AI intent/perception, goalkeeper state, referee/rules, finite pitch boundaries, tactical shape semantics or animation.

## Generate the full-roster 22-player host replay

Build and run the C++ demo target:

```sh
cmake -S . -B build -DFOOTBALLSIM_BUILD_BENCHMARKS=ON
cmake --build build --target match_viewer_demo
./build/match_viewer_demo match_viewer_demo.json
```

On a multi-configuration Windows generator, the executable may be under build/Release; run it with an output path such as .\\match_viewer_demo.json.

The demo creates synthetic 11v11 starting positions, then advances 30 render frames with two tick-bound command batches per frame through MatchRuntimeFrameDriver. It validates a 22-player EnginePresentationAdapter snapshot and exports 31 canonical Core PresentationSnapshot frames. The JSON is explicitly marked controlled_debug_fixture. It is a host/runtime/viewer integration smoke, not licensed player data, a production live-match capture, calibrated AI/gameplay or product acceptance.

## Generate the observer-limited AI replay

```sh
cmake --build build --target match_ai_viewer_demo
./build/match_ai_viewer_demo match_ai_viewer_demo.json
```

This 1v1 fixture exercises observer-limited perception, candidate generation, Carry/Press/Kick commands and the portable MatchRuntimeFrameDriver. Its provenance is explicitly observer_limited_ai_fixture. It remains a synthetic AI integration fixture, not production AI acceptance.

## CI evidence artifact

The Chromium viewer workflow publishes an artifact named `pitchs-legends-2d-viewer-22-player-smoke` containing the exact 22-player JSON replay and a browser screenshot. The browser smoke checks 22-player import, playback controls, malformed JSON rejection and duplicate-ID import cleanup.
