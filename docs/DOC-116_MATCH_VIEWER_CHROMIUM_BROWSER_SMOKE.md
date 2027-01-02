# DOC-116 — Match Viewer Chromium Browser Smoke

- **Version:** 0.1.3
- **Status:** BROWSER TEST IMPLEMENTED — EXACT-HEAD CI VERIFIED
- **Verified commit:** `fcb1ac8b520014a75f470c1efedbf592df030500`
- **C++ Simulation Core workflow:** run [53276961082](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/53276961082) — SUCCESS on this exact head. GCC, Clang and MSVC build/test jobs and the dependent `match-viewer-browser` Playwright Chromium job all completed successfully.
- **Artwork Validation workflow:** run [53276960968](https://github.com/nguyennhk04work-prog/Football-Simulation-Game/actions/runs/53276960968) — SUCCESS.
- **Scope:** Headless Chromium validation of the static PresentationSnapshot viewer using a generated synthetic MatchRuntime replay.

## Test path

1. Build and run the synthetic AI MatchRuntime demo to generate PresentationSnapshot JSON.
2. Serve the repository root over local HTTP in the CI runner.
3. Launch Chromium through Playwright and open tools/match_viewer/index.html.
4. Import the generated JSON using the real file input.
5. Verify the loaded frame count, player metric, canvas dimensions and painted canvas background.
6. Verify Next/Previous frame controls, timeline seeking and Play/Pause playback.
7. Resize to a mobile viewport and assert the document does not overflow horizontally.
8. Import invalid top-level JSON and a duplicate-player-ID frame; verify both are rejected and playback controls disable.
9. Reload the valid replay and assert no uncaught browser page errors.

## Boundaries

- This validates the static viewer's browser behavior and its import contract against a generated synthetic replay.
- It does not validate a production host, live streaming, Unreal integration, real-player data, AI decision quality, full-match gameplay or product acceptance.
- The replay is the synthetic observer-limited 1v1 fixture documented in DOC-115.
- This is CI-hosted headless Chromium evidence; no local browser execution is claimed.
