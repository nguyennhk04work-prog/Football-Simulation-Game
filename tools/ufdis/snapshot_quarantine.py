"""Durable, recoverable quarantine for corrupt content-addressed snapshots.

Quarantine uses an exclusive same-filesystem hard link followed by source
unlink, backed by a durable SQLite intent. It preserves the corrupt bytes and
never deletes the quarantined object as cleanup.
"""
from __future__ import annotations

import asyncio
import hashlib
import os
import stat
from pathlib import Path
from typing import Any

from .sqlite_store import SQLiteDatabase, utc_now


class SnapshotQuarantine:
    def __init__(self, database: SQLiteDatabase, snapshot_root: str | Path) -> None:
        self.database = database
        self.root = Path(snapshot_root).resolve()
        self.quarantine_root = self.root / "quarantine"
        self.root.mkdir(parents=True, exist_ok=True)
        self.quarantine_root.mkdir(parents=True, exist_ok=True)
        self._validate_quarantine_directory()
        # Re-fsync the parent and child directory entries on every startup.
        # This also recovers an earlier mkdir whose parent fsync failed.
        self._fsync_directory(self.root.parent)
        self._fsync_directory(self.root)
        with self.database.connect() as db:
            db.execute("""
                CREATE TABLE IF NOT EXISTS ufdis_snapshot_quarantines (
                    quarantine_id TEXT PRIMARY KEY,
                    publication_id TEXT NOT NULL UNIQUE,
                    original_path TEXT NOT NULL,
                    quarantine_path TEXT NOT NULL UNIQUE,
                    expected_sha256 TEXT NOT NULL,
                    observed_sha256 TEXT NOT NULL,
                    state TEXT NOT NULL,
                    created_at TEXT NOT NULL,
                    updated_at TEXT NOT NULL
                )
            """)
            # A prepared quarantine intent fences new task ownership until the
            # filesystem move is reconciled. Heartbeats for an existing owner
            # are not blocked by these triggers.
            db.executescript("""
                CREATE TRIGGER IF NOT EXISTS ufdis_quarantine_blocks_lease_insert
                BEFORE INSERT ON ufdis_task_leases
                WHEN EXISTS (
                    SELECT 1 FROM ufdis_snapshot_quarantines q
                    JOIN ufdis_snapshot_publications p USING(publication_id)
                    WHERE p.run_id=NEW.run_id AND p.task_id=NEW.task_id
                      AND q.state='prepared'
                )
                BEGIN
                    SELECT RAISE(ABORT, 'snapshot_quarantine_in_progress');
                END;
                CREATE TRIGGER IF NOT EXISTS ufdis_quarantine_blocks_lease_reclaim_generation_v2
                BEFORE UPDATE OF owner_id, generation ON ufdis_task_leases
                WHEN (NEW.owner_id <> OLD.owner_id OR NEW.generation <> OLD.generation)
                  AND EXISTS (
                    SELECT 1 FROM ufdis_snapshot_quarantines q
                    JOIN ufdis_snapshot_publications p USING(publication_id)
                    WHERE p.run_id=NEW.run_id AND p.task_id=NEW.task_id
                      AND q.state='prepared'
                )
                BEGIN
                    SELECT RAISE(ABORT, 'snapshot_quarantine_in_progress');
                END;
            """)

    def _paths(self, publication: dict[str, Any]) -> tuple[Path, Path, str, str]:
        snapshot_id = str(publication["snapshot_id"])
        if not snapshot_id.startswith("sha256:"):
            raise ValueError("snapshot_id_invalid")
        expected = snapshot_id.removeprefix("sha256:")
        if len(expected) != 64 or any(c not in "0123456789abcdef" for c in expected):
            raise ValueError("snapshot_digest_invalid")
        original = Path(publication["storage_path"]).resolve()
        canonical = (self.root / expected[:2] / expected[2:]).resolve()
        if original != canonical or original.parent.parent != self.root:
            raise ValueError("snapshot_path_invalid")
        quarantine_id = hashlib.sha256(str(publication["publication_id"]).encode()).hexdigest()
        target = self.quarantine_root / f"{expected}.{quarantine_id}.quarantine"
        if target.parent != self.quarantine_root:
            raise ValueError("quarantine_path_invalid")
        return original, target, expected, quarantine_id

    async def quarantine_publication(self, publication_id: str) -> str:
        return await asyncio.to_thread(self._quarantine_publication, publication_id)

    def _quarantine_publication(self, publication_id: str) -> str:
        with self.database.connect() as db:
            publication = db.execute(
                "SELECT * FROM ufdis_snapshot_publications WHERE publication_id=?",
                (publication_id,)).fetchone()
            if publication is None:
                raise KeyError("publication_not_found")
            item = dict(publication)
        original, target, expected, quarantine_id = self._paths(item)
        if not original.is_file():
            # A completed intent is a successful idempotent replay, not a new move.
            with self.database.connect() as db:
                existing = db.execute(
                    "SELECT state,observed_sha256 FROM ufdis_snapshot_quarantines WHERE publication_id=?",
                    (publication_id,)).fetchone()
            if existing is not None and existing["state"] == "quarantined" and target.is_file():
                if target.is_symlink():
                    raise RuntimeError("quarantine_destination_symlink_conflict")
                actual = hashlib.sha256(target.read_bytes()).hexdigest()
                if actual != existing["observed_sha256"]:
                    raise RuntimeError("quarantine_destination_integrity_conflict")
                return f"already:{quarantine_id}"
            raise FileNotFoundError("corrupt_snapshot_not_present")
        observed = hashlib.sha256(original.read_bytes()).hexdigest()
        if observed == expected:
            raise ValueError("snapshot_is_not_corrupt")
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            current = db.execute(
                "SELECT state FROM ufdis_snapshot_publications WHERE publication_id=?",
                (publication_id,)).fetchone()
            if current is None or current["state"] != "corrupt":
                raise RuntimeError("publication_not_marked_corrupt")
            active = db.execute("""SELECT 1 FROM ufdis_task_leases
                WHERE run_id=? AND task_id=? AND lease_expires_at>?""",
                (item["run_id"], item["task_id"], __import__("time").time())).fetchone()
            if active:
                raise RuntimeError("active_task_lease")
            db.execute("""INSERT INTO ufdis_snapshot_quarantines
                (quarantine_id,publication_id,original_path,quarantine_path,
                 expected_sha256,observed_sha256,state,created_at,updated_at)
                VALUES(?,?,?,?,?,?,'prepared',?,?)
                ON CONFLICT(publication_id) DO NOTHING""",
                (quarantine_id, publication_id, str(original), str(target),
                 expected, observed, utc_now(), utc_now()))
        result = self._finish_intent(quarantine_id)
        return f"already:{quarantine_id}" if result == "already_quarantined" else quarantine_id

    def _validate_quarantine_directory(self) -> None:
        # Never follow a pre-existing or substituted symlink as the quarantine
        # directory. The resolved directory must remain a direct child of root.
        try:
            mode = self.quarantine_root.lstat().st_mode
        except FileNotFoundError as exc:
            raise RuntimeError("quarantine_directory_missing") from exc
        if stat.S_ISLNK(mode) or not stat.S_ISDIR(mode):
            raise RuntimeError("quarantine_directory_not_real_directory")
        if self.quarantine_root.resolve() != self.quarantine_root:
            raise RuntimeError("quarantine_directory_escaped_snapshot_root")
        if self.quarantine_root.parent != self.root:
            raise RuntimeError("quarantine_directory_parent_invalid")

    @staticmethod
    def _fsync_directory(path: Path) -> None:
        fd = os.open(path, os.O_RDONLY)
        try:
            os.fsync(fd)
        finally:
            os.close(fd)

    def _finish_intent(self, quarantine_id: str) -> str:
        # Keep the SQLite write reservation across validation, filesystem
        # operations and state transition. Independent reconcilers serialize
        # here: the second sees the committed terminal state.
        with self.database.connect() as db:
            db.execute("BEGIN IMMEDIATE")
            row = db.execute("SELECT * FROM ufdis_snapshot_quarantines WHERE quarantine_id=?",
                             (quarantine_id,)).fetchone()
            if row is None:
                raise KeyError("quarantine_intent_not_found")
            intent = dict(row)
            if intent["state"] == "quarantined":
                return "already_quarantined"
            if intent["state"] != "prepared":
                raise RuntimeError("quarantine_intent_state_invalid")
            original, target = Path(intent["original_path"]), Path(intent["quarantine_path"])
            self._validate_quarantine_directory()
            if target.parent != self.quarantine_root:
                raise RuntimeError("quarantine_path_invalid")
            if target.is_symlink():
                raise RuntimeError("quarantine_destination_symlink_conflict")
            if target.exists():
                actual = hashlib.sha256(target.read_bytes()).hexdigest()
                if actual != intent["observed_sha256"]:
                    raise RuntimeError("quarantine_destination_integrity_conflict")
                # A previous attempt may have created the link but failed
                # while fsyncing its directory. Re-establish destination-name
                # durability before removing the source name or committing.
                self._fsync_directory(target.parent)
                if original.exists():
                    # A crash may occur after the exclusive hard-link creation
                    # but before unlinking the source. Only identical inode
                    # identity proves this is our interrupted move.
                    source_stat = original.stat()
                    target_stat = target.stat()
                    if (source_stat.st_dev, source_stat.st_ino) != (target_stat.st_dev, target_stat.st_ino):
                        raise RuntimeError("quarantine_source_and_destination_both_exist")
                    original.unlink()
                    self._fsync_directory(original.parent)
            else:
                if not original.is_file():
                    raise FileNotFoundError("quarantine_source_and_destination_missing")
                actual = hashlib.sha256(original.read_bytes()).hexdigest()
                if actual != intent["observed_sha256"]:
                    raise RuntimeError("quarantine_source_changed")
                target.parent.mkdir(parents=True, exist_ok=True)
                # link() creates the destination atomically and fails if it
                # already exists; unlike rename(), it cannot overwrite an
                # externally-created quarantine object. Both paths temporarily
                # name the same inode until source unlink completes.
                os.link(original, target)
                self._fsync_directory(target.parent)
                # Re-verify the newly published name after its directory
                # fsync and before removing the only remaining source name.
                if target.is_symlink() or not target.is_file():
                    raise RuntimeError("quarantine_destination_disappeared_or_changed")
                source_stat = original.stat()
                target_stat = target.stat()
                if (source_stat.st_dev, source_stat.st_ino) != (target_stat.st_dev, target_stat.st_ino):
                    raise RuntimeError("quarantine_source_and_destination_inode_mismatch")
                if hashlib.sha256(target.read_bytes()).hexdigest() != intent["observed_sha256"]:
                    raise RuntimeError("quarantine_destination_integrity_conflict")
                original.unlink()
                self._fsync_directory(original.parent)
            db.execute("""UPDATE ufdis_snapshot_quarantines
                SET state='quarantined',updated_at=?
                WHERE quarantine_id=? AND state='prepared'""",
                (utc_now(), quarantine_id))
        return "quarantined"

    async def reconcile(self) -> dict[str, int]:
        return await asyncio.to_thread(self._reconcile)

    def _reconcile(self) -> dict[str, int]:
        with self.database.connect() as db:
            rows = db.execute("""SELECT quarantine_id FROM ufdis_snapshot_quarantines
                WHERE state='prepared' ORDER BY created_at""").fetchall()
        counts = {"quarantined": 0, "deferred_or_conflicted": 0}
        for row in rows:
            try:
                result = self._finish_intent(row["quarantine_id"])
                if result == "quarantined":
                    counts["quarantined"] += 1
            except (OSError, RuntimeError, ValueError):
                counts["deferred_or_conflicted"] += 1
        return counts
