# SESSION 01 — SESSION 05 ARTWORK STAGING / FILESYSTEM BOUNDARY AUDIT
- Date: 2026-12-29 (UTC+7)
- Owner: Session 01 — Project Control & Game Director
- Status: **READ-ONLY SOURCE AUDIT — findings for review; no source changes**
- Scope: current live heads of PRs #120, #121, #122, #124 and #130. This is not artwork identity/rights approval, production acceptance or Unreal validation.

## 1. Live PR state at audit time

| PR | Head branch | Exact head | State | Mergeable |
|---|---|---|---|---|
| #120 | `session05/artwork-catalog-revision-index-20261229` | `762cc3f3e6c67445599d27b08f3dadca0908e6ce` | OPEN / DRAFT / NOT MERGED | true |
| #121 | `session05/artwork-rendition-revision-isolation-20261229` | `cb07ca9dfa7212d50080e8b5645d823dac5373a` | OPEN / DRAFT / NOT MERGED | true |
| #122 | `session05/artwork-batch-malformed-target-guard-20261229` | `4e81c63d03132f7588d05ac96ca54a7519207f99` | OPEN / DRAFT / NOT MERGED | true |
| #124 | `session05/artwork-processing-no-overwrite-20261229` | `c494d7c70817e93082893253db4b28e6caece540` | OPEN / DRAFT / NOT MERGED | true |
| #130 | `session05/duplicate-scanner-symlink-boundary-20261229` | `daf19d32986aefcc93f32bc26b300d8a1459d5cd` | OPEN / DRAFT / NOT MERGED | true |

Mergeability is not review approval or authorization to merge. No PR state or branch was changed.

## 2. Exact-head source inspection

The following files were fetched from the corresponding live PR heads:
- PR #120: `tools/card_seasons/build_artwork_catalog.py`; `tools/card_seasons/tests/test_build_artwork_catalog.py`.
- PR #121: `tools/card_seasons/generate_artwork_renditions.py`; `tools/card_seasons/tests/test_generate_artwork_renditions.py`; `docs/DOC-100_ARTWORK_RENDITION_GENERATION_CONTRACT.md`.
- PR #122: `tools/card_seasons/discover_artwork_batch.py`; `tools/card_seasons/tests/test_discover_artwork_batch.py`.
- PR #124: `tools/card_seasons/process_artwork.py`; `tools/card_seasons/tests/test_process_artwork.py`.
- PR #130: `tools/card_seasons/scan_artwork_duplicates.py`; `tools/card_seasons/tests/test_scan_artwork_duplicates.py`.

### 2.1 Verified implementation controls

**Catalog (#120)**
- Metadata symlink targets are resolved and rejected when they escape the asset root before parsing.
- Asset file paths are resolved and checked for root containment.
- Catalog output rejects symlink destinations, protects discovered metadata/source paths (including malformed sidecars), writes a same-directory temporary file, flushes/fsyncs and atomically replaces the output.
- CLI publication uses the guarded writer; malformed sidecars do not reserve an asset/revision key before a valid record is appended.
- Tests in the PR source cover outside-root metadata symlinks, protected output paths, malformed sidecars and atomic output behavior.

**Rendition generation (#121)**
- Asset IDs are constrained to one safe path component; revision and quality are strictly typed/ranged.
- Source path is resolved and checked against the asset root.
- Source bytes are read once; decoding and source checksum use the same in-memory byte snapshot.
- Output is staged under the rendition root; files and manifest are completed before directory publication; an existing revision is refused.
- DOC-100 v1.1 explicitly says the generator manifest is standalone and the catalog does not discover/validate rendition manifests from an output root. This is an explicit integration gap, not a defect to solve by guessing a path convention.

**Batch discovery (#122)**
- Invalid targets and per-target discovery/filesystem/report exceptions are isolated so later targets can continue.
- Optional identity/profile/variant fields are type-checked.
- Sidecar rewrites use same-directory temporary output and atomic replace.
- Batch reports use temporary files and exclusive hard-link publication to avoid exposing partial final reports.

**Artwork processing (#124)**
- CLI source, mask and output paths are resolved under the configured asset root.
- Output must differ from source/mask and must not already exist.
- Derivatives are written to a same-directory temporary file and published through exclusive hard-link creation; a concurrent winner is not overwritten.
- Human-reviewed mask remains explicit for cutout; output is marked candidate, identity unverified, and no anatomy reconstruction is claimed.

**Duplicate scanner (#130)**
- Resolved image targets outside the artwork root are rejected and reported per file.
- SHA-256 is retained for exact duplicate pair filtering, avoiding repeated membership scans.
- A regression scenario covers an image symlink pointing outside the selected root.

These are source-level findings. This audit did not execute the tests or independently verify CI on every current head.

## 3. Residual risks / verification gaps

1. **Path-check/open TOCTOU:** catalog and duplicate-scanner flows resolve/check a path and then open it by pathname. Rendition source checks similarly resolve before reading. If an untrusted concurrent actor can replace a checked path/symlink between validation and open, the earlier containment decision may no longer describe the opened object. Current inspected tests establish static symlink rejection, not adversarial concurrent path replacement. This is a hardening question; exploitability depends on the actual directory-writer threat model.
2. **Metadata input boundary in rendition generator:** `generate()` reads the supplied metadata path before validating its location. The source image is contained under asset root, but the metadata file itself is not explicitly required by this function to reside under that root. Whether this is intended (external metadata input supported) or a missing restriction must be decided against the CLI/API contract before changing behavior.
3. **Hard-link provenance:** resolved-path containment does not establish that an in-root file has no hard link elsewhere. The inspected code does not attempt to enforce inode provenance. No requirement currently establishes that such enforcement is required.
4. **Filesystem capability assumptions:** atomic directory rename and exclusive hard-link publication depend on filesystem/platform semantics. Unit tests cover selected local behavior, but cross-volume, network filesystem, Windows permission and unsupported-hardlink behavior are not established by this source inspection.
5. **Rendition catalog linkage:** DOC-100 explicitly leaves the generator manifest disconnected from catalog discovery. Do not infer that `presentation.renditions` is validated against generated files or that a matching revision is discoverable.
6. **Recovery semantics:** the inspected staging cleanup is exception/finally based. Process termination/power loss can leave abandoned staging directories; this audit did not find evidence of a startup recovery/quarantine policy for those directories. Do not claim crash-recovery acceptance.
7. **CI freshness:** Master Handoff records earlier successful runs for particular historical PR heads. Those results must not be carried forward to the refreshed heads above without exact-head workflow/check evidence. No fresh test run was performed here.

## 4. Proposed additional tests (NOT RUN)

- ART-FS-01: replace an in-root metadata symlink between containment check and file open; verify the opened object cannot escape the approved root (or document the trusted-writer assumption).
- ART-FS-02: same race for duplicate scanner and rendition source reads.
- ART-FS-03: pass metadata outside the asset root; assert behavior matches the explicit API contract.
- ART-FS-04: inject process termination after staging creation and after each rendition/manifest write; verify startup cleanup/quarantine/reconciliation behavior.
- ART-FS-05: run on supported filesystems/platforms with hard-link creation unavailable; verify safe failure and no partial output.
- ART-FS-06: verify catalog reports manifest missing, malformed, wrong asset/revision or checksum mismatch only after a future owner-approved manifest-link contract exists. Until then this test is blocked by the unresolved linkage decision.
- ART-FS-07: verify an existing rendition revision cannot be replaced by a concurrent publisher, including the final publication race.
- ART-FS-08: verify batch sidecar atomic replacement preserves the previous valid file after simulated interruption.

## 5. Disposition

- **Confirmed:** meaningful source-level protections exist for atomic output, no-overwrite, candidate isolation and static symlink containment across the inspected PR heads.
- **Not confirmed:** adversarial TOCTOU resistance, crash/power-loss staging recovery, cross-filesystem guarantees, current-head CI success, catalog/rendition manifest linkage, artwork identity/rights approval or production readiness.
- **Owner review required:** metadata input-root contract; threat model for concurrent untrusted filesystem writers; catalog/rendition linkage; whether staging recovery is a release requirement.
- **No implementation action taken:** source code, tests, PRs and branches remain untouched. No merge, main write, artwork approval or Unreal operation occurred.
