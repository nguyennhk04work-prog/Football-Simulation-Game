"""V6 durable quarantine tests, including independent-process contention."""
from __future__ import annotations

import asyncio
import hashlib
import multiprocessing
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from tools.ufdis.snapshot_store import ImmutableSnapshotStore
from tools.ufdis.sqlite_store import SQLiteDatabase, SQLiteRunLedger
from tools.ufdis.snapshot_quarantine import SnapshotQuarantine


def _quarantine_worker(db_path: str, root: str, publication_id: str, queue) -> None:
    async def run():
        manager = SnapshotQuarantine(SQLiteDatabase(db_path), root)
        return await manager.quarantine_publication(publication_id)
    try:
        result = asyncio.run(run())
        queue.put(("already" if result.startswith("already:") else "ok", result))
    except Exception as exc:
        queue.put(("error", str(exc)))


class SnapshotQuarantineV6Tests(unittest.IsolatedAsyncioTestCase):
    async def asyncSetUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = Path(self.temp.name)
        self.db = SQLiteDatabase(self.root / "state.sqlite")
        self.ledger = SQLiteRunLedger(self.db)
        self.store = ImmutableSnapshotStore(self.root / "snapshots")
        await self.ledger.create_run({"runId": "RUN-Q6", "status": "running"})
        self.lease = await self.ledger.claim_task_lease(
            "RUN-Q6", "TASK-Q6", "SRC-Q6", "worker", 0.05)
        self.content = b"original payload that will be corrupted"
        digest = hashlib.sha256(self.content).hexdigest()
        self.path = self.store.root / digest[:2] / digest[2:]
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.path.write_bytes(b"corrupt payload")
        self.publication_id = "RUN-Q6:TASK-Q6:1:sha256:" + digest
        self.assertTrue(await self.ledger.begin_snapshot_publication(
            "RUN-Q6", "TASK-Q6", "SRC-Q6", "worker", self.lease["generation"],
            f"sha256:{digest}", str(self.path)))
        await self.ledger.release_task_lease(
            "RUN-Q6", "TASK-Q6", "worker", self.lease["generation"])
        # Mark the intent corrupt using the public resolver after lease release.
        self.assertTrue(await self.ledger.resolve_snapshot_publication(
            self.publication_id, "corrupt"))
        self.manager = SnapshotQuarantine(self.db, self.store.root)

    async def asyncTearDown(self):
        self.temp.cleanup()

    async def test_constructor_rejects_preexisting_symlink_quarantine_directory(self):
        import os
        root = self.root / "symlink-root"
        root.mkdir()
        outside = self.root / "outside-quarantine"
        outside.mkdir()
        try:
            (root / "quarantine").symlink_to(outside, target_is_directory=True)
        except (OSError, NotImplementedError) as exc:
            self.skipTest(f"symlinks unavailable: {exc}")
        with self.assertRaisesRegex(RuntimeError, "quarantine_directory_not_real_directory"):
            SnapshotQuarantine(self.db, root)
        self.assertEqual(list(outside.iterdir()), [])

    async def test_reconcile_rejects_quarantine_directory_replaced_by_symlink(self):
        import os
        real_directory = self.store.root / "quarantine-real"
        self.manager.quarantine_root.rename(real_directory)
        outside = self.root / "outside-replacement"
        outside.mkdir()
        try:
            self.manager.quarantine_root.symlink_to(outside, target_is_directory=True)
        except (OSError, NotImplementedError) as exc:
            real_directory.rename(self.manager.quarantine_root)
            self.skipTest(f"symlinks unavailable: {exc}")
        with self.db.connect() as db:
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-parent-symlink", self.publication_id, str(self.path),
                 str(self.manager.quarantine_root / "escaped.quarantine"),
                 hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        result = await self.manager.reconcile()
        self.assertEqual(result, {"quarantined": 0, "deferred_or_conflicted": 1})
        self.assertTrue(self.path.exists())
        self.assertEqual(list(outside.iterdir()), [])

    async def test_quarantine_directory_entries_are_fsynced_on_startup(self):
        import os
        fresh_root = self.root / "fresh-snapshot-root"
        with patch("tools.ufdis.snapshot_quarantine.os.fsync", wraps=os.fsync) as fsync:
            manager = SnapshotQuarantine(self.db, fresh_root)
        self.assertTrue(manager.quarantine_root.is_dir())
        # Parent entry for the snapshot root and child quarantine entry.
        self.assertEqual(fsync.call_count, 2)

    async def test_quarantine_preserves_bytes_and_is_idempotent(self):
        qid = await self.manager.quarantine_publication(self.publication_id)
        target = self.store.root / "quarantine" / (
            hashlib.sha256(self.content).hexdigest() + "." +
            hashlib.sha256(self.publication_id.encode()).hexdigest() + ".quarantine")
        self.assertTrue(target.exists())
        self.assertEqual(target.read_bytes(), b"corrupt payload")
        self.assertFalse(self.path.exists())
        self.assertEqual(await self.manager.reconcile(), {
            "quarantined": 0, "deferred_or_conflicted": 0})
        self.assertEqual(qid, hashlib.sha256(self.publication_id.encode()).hexdigest())

    async def test_idempotent_replay_rejects_modified_quarantined_bytes(self):
        await self.manager.quarantine_publication(self.publication_id)
        target = self.store.root / "quarantine" / (
            hashlib.sha256(self.content).hexdigest() + "." +
            hashlib.sha256(self.publication_id.encode()).hexdigest() + ".quarantine")
        target.write_bytes(b"tampered after quarantine")
        with self.assertRaisesRegex(RuntimeError, "quarantine_destination_integrity_conflict"):
            await self.manager.quarantine_publication(self.publication_id)
        self.assertTrue(target.exists())
        self.assertEqual(target.read_bytes(), b"tampered after quarantine")

    async def test_reconcile_completes_crash_after_intent_before_link_creation(self):
        with self.db.connect() as db:
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-crash", self.publication_id, str(self.path),
                 str(self.store.root / "quarantine" / "recovered.quarantine"),
                 hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        result = await self.manager.reconcile()
        self.assertEqual(result["quarantined"], 1)
        self.assertTrue((self.store.root / "quarantine" / "recovered.quarantine").exists())

    async def test_reconcile_recovers_crash_after_exclusive_link_before_source_unlink(self):
        target = self.store.root / "quarantine" / "recovered-link.quarantine"
        target.parent.mkdir(parents=True, exist_ok=True)
        with self.db.connect() as db:
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-link-crash", self.publication_id, str(self.path),
                 str(target), hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        # Simulate process death after link() committed the target name but
        # before unlink(original) could run.
        import os
        os.link(self.path, target)
        self.assertEqual(self.path.stat().st_ino, target.stat().st_ino)
        result = await self.manager.reconcile()
        self.assertEqual(result["quarantined"], 1)
        self.assertFalse(self.path.exists())
        self.assertEqual(target.read_bytes(), b"corrupt payload")

    async def test_reconcile_recovers_crash_after_source_unlink_before_state_commit(self):
        target = self.store.root / "quarantine" / "recovered-unlink.quarantine"
        target.parent.mkdir(parents=True, exist_ok=True)
        with self.db.connect() as db:
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-unlink-crash", self.publication_id, str(self.path),
                 str(target), hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        # Simulate process death after the source name is unlinked but before
        # the SQLite transaction can commit state='quarantined'.
        import os
        os.link(self.path, target)
        self.path.unlink()
        self.assertFalse(self.path.exists())
        self.assertEqual(target.read_bytes(), b"corrupt payload")
        result = await self.manager.reconcile()
        self.assertEqual(result, {"quarantined": 1, "deferred_or_conflicted": 0})
        with self.db.connect() as db:
            state = db.execute(
                "SELECT state FROM ufdis_snapshot_quarantines WHERE quarantine_id=?",
                ("qid-unlink-crash",)).fetchone()["state"]
        self.assertEqual(state, "quarantined")

    async def test_reconcile_retries_destination_fsync_before_source_unlink(self):
        import os
        target = self.store.root / "quarantine" / (
            hashlib.sha256(self.content).hexdigest() + "." +
            hashlib.sha256(self.publication_id.encode()).hexdigest() + ".quarantine")
        real_fsync = os.fsync
        with patch("tools.ufdis.snapshot_quarantine.os.fsync",
                   side_effect=OSError("destination fsync failed")):
            with self.assertRaisesRegex(OSError, "destination fsync failed"):
                await self.manager.quarantine_publication(self.publication_id)
        self.assertTrue(self.path.exists())
        self.assertTrue(target.exists())
        self.assertEqual(self.path.stat().st_ino, target.stat().st_ino)

        with patch("tools.ufdis.snapshot_quarantine.os.fsync", wraps=real_fsync) as fsync:
            result = await self.manager.reconcile()
        self.assertEqual(result, {"quarantined": 1, "deferred_or_conflicted": 0})
        self.assertGreaterEqual(fsync.call_count, 2)
        self.assertFalse(self.path.exists())
        self.assertEqual(target.read_bytes(), b"corrupt payload")

    async def test_destination_disappearing_after_link_fsync_never_unlinks_source(self):
        target = self.store.root / "quarantine" / (
            hashlib.sha256(self.content).hexdigest() + "." +
            hashlib.sha256(self.publication_id.encode()).hexdigest() + ".quarantine")
        real_fsync_directory = self.manager._fsync_directory

        def remove_destination_after_fsync(directory):
            real_fsync_directory(directory)
            if Path(directory) == target.parent and target.exists():
                target.unlink()

        with patch.object(self.manager, "_fsync_directory",
                          side_effect=remove_destination_after_fsync):
            with self.assertRaisesRegex(RuntimeError, "quarantine_destination_disappeared_or_changed"):
                await self.manager.quarantine_publication(self.publication_id)
        self.assertTrue(self.path.exists())
        self.assertFalse(target.exists())
        with self.db.connect() as db:
            state = db.execute(
                "SELECT state FROM ufdis_snapshot_quarantines WHERE publication_id=?",
                (self.publication_id,)).fetchone()["state"]
        self.assertEqual(state, "prepared")

    async def test_source_unlink_failure_leaves_recoverable_hardlink(self):
        real_unlink = Path.unlink
        failed = {"done": False}

        def fail_source_unlink(path_obj, *args, **kwargs):
            if path_obj == self.path and not failed["done"]:
                failed["done"] = True
                raise PermissionError("source unlink denied")
            return real_unlink(path_obj, *args, **kwargs)

        with patch.object(Path, "unlink", fail_source_unlink):
            with self.assertRaisesRegex(PermissionError, "source unlink denied"):
                await self.manager.quarantine_publication(self.publication_id)
        target = self.store.root / "quarantine" / (
            hashlib.sha256(self.content).hexdigest() + "." +
            hashlib.sha256(self.publication_id.encode()).hexdigest() + ".quarantine")
        self.assertTrue(self.path.exists())
        self.assertTrue(target.exists())
        result = await self.manager.reconcile()
        self.assertEqual(result, {"quarantined": 1, "deferred_or_conflicted": 0})
        self.assertFalse(self.path.exists())
        self.assertEqual(target.read_bytes(), b"corrupt payload")

    async def test_missing_source_and_destination_remains_prepared_for_review(self):
        with self.db.connect() as db:
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-both-missing", self.publication_id, str(self.path),
                 str(self.store.root / "quarantine" / "missing.quarantine"),
                 hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        self.path.unlink()
        result = await self.manager.reconcile()
        self.assertEqual(result, {"quarantined": 0, "deferred_or_conflicted": 1})
        with self.db.connect() as db:
            state = db.execute(
                "SELECT state FROM ufdis_snapshot_quarantines WHERE quarantine_id=?",
                ("qid-both-missing",)).fetchone()["state"]
        self.assertEqual(state, "prepared")

    async def test_hard_link_permission_denied_preserves_source_and_intent(self):
        with patch("tools.ufdis.snapshot_quarantine.os.link",
                   side_effect=PermissionError("hard link permission denied")):
            with self.assertRaisesRegex(PermissionError, "hard link permission denied"):
                await self.manager.quarantine_publication(self.publication_id)
        self.assertTrue(self.path.exists())
        with self.db.connect() as db:
            state = db.execute(
                "SELECT state FROM ufdis_snapshot_quarantines WHERE publication_id=?",
                (self.publication_id,)).fetchone()["state"]
        self.assertEqual(state, "prepared")

    async def test_unsupported_hard_link_fails_closed_and_keeps_intent_recoverable(self):
        with patch("tools.ufdis.snapshot_quarantine.os.link",
                   side_effect=OSError("Operation not supported")):
            with self.assertRaisesRegex(OSError, "Operation not supported"):
                await self.manager.quarantine_publication(self.publication_id)
            result = await self.manager.reconcile()
        self.assertEqual(result, {"quarantined": 0, "deferred_or_conflicted": 1})
        self.assertTrue(self.path.exists())
        with self.db.connect() as db:
            row = db.execute(
                "SELECT state FROM ufdis_snapshot_quarantines WHERE publication_id=?",
                (self.publication_id,)).fetchone()
        self.assertEqual(row["state"], "prepared")
        self.assertEqual(self.path.read_bytes(), b"corrupt payload")

    async def test_symlink_destination_cannot_be_mistaken_for_quarantine_hardlink(self):
        target = self.store.root / "quarantine" / "symlink-conflict.quarantine"
        target.parent.mkdir(parents=True, exist_ok=True)
        try:
            target.symlink_to(self.path)
        except (OSError, NotImplementedError) as exc:
            self.skipTest(f"symlinks unavailable: {exc}")
        with self.db.connect() as db:
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-symlink", self.publication_id, str(self.path), str(target),
                 hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        result = await self.manager.reconcile()
        self.assertEqual(result, {"quarantined": 0, "deferred_or_conflicted": 1})
        self.assertTrue(self.path.exists())
        self.assertTrue(target.is_symlink())
        self.assertEqual(target.read_bytes(), b"corrupt payload")

    async def test_destination_conflict_is_never_overwritten(self):
        target = self.store.root / "quarantine" / (
            hashlib.sha256(self.content).hexdigest() + "." +
            hashlib.sha256(self.publication_id.encode()).hexdigest() + ".quarantine")
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_bytes(b"unrelated external object")
        with self.assertRaisesRegex(RuntimeError, "quarantine_destination_integrity_conflict"):
            await self.manager.quarantine_publication(self.publication_id)
        self.assertEqual(target.read_bytes(), b"unrelated external object")
        self.assertTrue(self.path.exists())

    async def test_active_lease_blocks_quarantine(self):
        replacement = await self.ledger.claim_task_lease(
            "RUN-Q6", "TASK-Q6", "SRC-Q6", "replacement", 30)
        self.assertIsNotNone(replacement)
        with self.assertRaisesRegex(RuntimeError, "active_task_lease"):
            await self.manager.quarantine_publication(self.publication_id)

    async def test_prepared_intent_fences_expired_same_owner_generation_reclaim(self):
        with self.db.connect() as db:
            # Preserve the same owner identity but expire its lease. A reclaim
            # increments generation even though owner_id does not change.
            db.execute("""UPDATE ufdis_task_leases
                SET owner_id='worker', lease_expires_at=0, generation=7
                WHERE run_id='RUN-Q6' AND task_id='TASK-Q6'""")
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-same-owner-fence", self.publication_id, str(self.path),
                 str(self.store.root / "quarantine" / "same-owner-fenced.quarantine"),
                 hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        with self.assertRaisesRegex(Exception, "snapshot_quarantine_in_progress"):
            await self.ledger.claim_task_lease(
                "RUN-Q6", "TASK-Q6", "SRC-Q6", "worker", 30)
        with self.db.connect() as db:
            lease = db.execute("""SELECT owner_id,generation,lease_expires_at
                FROM ufdis_task_leases WHERE run_id='RUN-Q6' AND task_id='TASK-Q6'""").fetchone()
        self.assertEqual(lease["owner_id"], "worker")
        self.assertEqual(lease["generation"], 7)
        self.assertEqual(lease["lease_expires_at"], 0)

    async def test_prepared_quarantine_intent_fences_new_worker_claim(self):
        with self.db.connect() as db:
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared','now','now')""",
                ("qid-fence", self.publication_id, str(self.path),
                 str(self.store.root / "quarantine" / "fenced.quarantine"),
                 hashlib.sha256(self.content).hexdigest(),
                 hashlib.sha256(b"corrupt payload").hexdigest()))
        with self.assertRaisesRegex(Exception, "snapshot_quarantine_in_progress"):
            await self.ledger.claim_task_lease(
                "RUN-Q6", "TASK-Q6", "SRC-Q6", "new-worker", 30)
        result = await self.manager.reconcile()
        self.assertEqual(result["quarantined"], 1)
        replacement = await self.ledger.claim_task_lease(
            "RUN-Q6", "TASK-Q6", "SRC-Q6", "new-worker", 30)
        self.assertIsNotNone(replacement)

    async def test_two_processes_cannot_quarantine_twice(self):
        # The unique publication_id intent is the cross-process serialization point.
        ctx = multiprocessing.get_context("spawn")
        queue = ctx.Queue()
        workers = [ctx.Process(target=_quarantine_worker, args=(
            str(self.db.path), str(self.store.root), self.publication_id, queue))
            for _ in range(2)]
        for worker in workers:
            worker.start()
        outcomes = [queue.get(timeout=20) for _ in workers]
        for worker in workers:
            worker.join(timeout=20)
            self.assertEqual(worker.exitcode, 0)
        self.assertTrue((self.store.root / "quarantine").exists())
        self.assertEqual(sum(status == "ok" for status, _ in outcomes), 1)


if __name__ == "__main__":
    unittest.main()
