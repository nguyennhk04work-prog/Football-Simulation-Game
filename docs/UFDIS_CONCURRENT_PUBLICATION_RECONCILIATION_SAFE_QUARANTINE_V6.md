# UFDIS Concurrent Publication Reconciliation & Safe Quarantine V6

## Scope
V6 adds a durable quarantine protocol for corrupt content-addressed snapshot objects. It does not change source approval, provider policy, football data semantics, gameplay, physics, or OVR.

## Protocol
1. A publication must already be classified `corrupt` by the existing reconciliation flow.
2. The manager validates the canonical digest-derived source path and computes the observed bytes' SHA-256.
3. In a SQLite `BEGIN IMMEDIATE` transaction it confirms the publication is corrupt, confirms no unexpired task lease exists, and inserts one durable `prepared` quarantine intent. The unique publication ID prevents duplicate intents.
4. It creates an exclusive same-filesystem hard link at the deterministic quarantine destination (`link` fails if the destination already exists), fsyncs the destination directory, then re-verifies the destination is a regular file with the same device/inode and recorded observed hash before unlinking the original name and fsyncing the source directory.
5. Startup fsyncs the snapshot-root parent and snapshot root after ensuring the quarantine directory exists, so a prior interrupted directory-creation durability step is retried. It marks the intent `quarantined` only after the source name is removed.
6. An idempotent replay of a terminal quarantine verifies the destination against the recorded observed hash before returning success; modified quarantined bytes fail closed. If the process crashes after hard-link creation but before source unlink or state finalization, reconciliation verifies the destination hash and re-fsyncs the destination directory before any source unlink or database finalization. If source and destination both exist, it also verifies they are the same inode before safely completing the unlink. If the source name was already unlinked before the crash, it verifies the destination hash, re-fsyncs the destination directory and finalizes the database state.

## Safety properties
- Original corrupt bytes are preserved; quarantine is not deletion.
- The target is deterministic per publication and cannot be overwritten by a second publication intent.
- An active task lease blocks quarantine. A versioned prepared-intent trigger fences both owner changes and generation changes on lease reclaim (including databases that already had the earlier owner-only trigger), including an expired lease reclaimed by the same `owner_id`; heartbeats that retain the generation remain permitted.
- A changed source, mismatched destination, symlink at the deterministic quarantine destination, or symlink/non-directory quarantine root fails closed; the resolved quarantine directory must remain a direct child of the snapshot root, and this boundary is rechecked before reconciliation filesystem operations.
- If both source and destination exist, recovery only removes the source name when both names resolve to the same device/inode and the destination matches the recorded hash; otherwise it preserves both and reports a conflict.
- Independent processes serialize intent creation through SQLite.
- Repeated reconciliation is idempotent for completed intents.

## Limits and explicit non-guarantees
- SQLite and filesystem operations are not one distributed transaction; the durable intent bridges the crash boundary.
- Same-filesystem hard-link support is required. Cross-device moves and filesystems that disallow hard links fail closed.
- Exclusive hard-link creation prevents overwriting an existing destination. Recovery only removes a duplicate source name when source and destination are proven to be the same inode and match the recorded hash.
- This is single-host/shared-SQLite-file coordination, not multi-host distributed locking.
- The implementation does not automatically delete quarantined data.
- A prepared intent with a missing source and missing destination remains unresolved for operator review.
- Existing publication reconciliation and quarantine require an operator-triggered invocation; no background daemon is implied.

## Tests
Synthetic local fixtures cover quarantine byte preservation, crash recovery after intent creation, after exclusive hard-link creation but before source unlink, after source unlink but before SQLite state commit, and recovery after a destination-directory fsync failure; startup fsync of quarantine directory entries; tampered terminal-object replay rejection; symlink destination and symlinked-parent rejection; destination collision without overwrite, active-lease blocking, same-owner expired-generation reclaim fencing, missing source/destination recovery, permission-denied hard-link failure, source-unlink failure recovery, destination disappearance after link fsync, unsupported hard links, and two independent processes racing to quarantine the same publication.
