"""Lease-fenced parse artifact publication.

The filesystem object is immutable and content-addressed. SQLite intent creation and
final visibility (published state + review queue rows) are each fenced by the same
processing lease generation. A stale worker may leave an unreferenced immutable file,
but cannot publish it or expose review work.
"""
from __future__ import annotations

from pathlib import Path
from typing import Any

from .parse_artifacts import (
    SQLiteParseArtifactStore,
    ParseArtifactError,
    ParseArtifactIntegrityError,
    _artifact_identity,
    _canonical_bytes,
    _digest,
)
from .processing_lease import ProcessingLease, SQLiteProcessingLeaseStore
from .sqlite_store import utc_now


class LeaseFencedParseArtifactStore(SQLiteParseArtifactStore):
    """Parse artifact store whose database mutations require a current run lease."""

    def __init__(self, database, root: str | Path,
                 lease_store: SQLiteProcessingLeaseStore) -> None:
        super().__init__(database, root)
        if Path(database.path).resolve() != Path(lease_store.path).resolve():
            raise ValueError("artifact_database_must_match_lease_database")
        self.lease_store = lease_store

    def publish(self, *, snapshot_id: str, parser_id: str, parser_version: str,
                config: dict[str, Any], payload: dict[str, Any],
                lease: ProcessingLease) -> dict[str, Any]:
        if not isinstance(payload, dict):
            raise ValueError("parse_artifact_payload_must_be_object")
        if payload.get("snapshot", {}).get("snapshotId") != snapshot_id:
            raise ParseArtifactError("parse_artifact_snapshot_binding_mismatch")
        parser = payload.get("parser", {})
        if parser.get("parserId") != parser_id or parser.get("parserVersion") != parser_version:
            raise ParseArtifactError("parse_artifact_parser_binding_mismatch")
        artifact_id, config_hash = _artifact_identity(
            snapshot_id, parser_id, parser_version, config)
        content = _canonical_bytes(payload)
        digest = _digest(content)
        expected_path = str(self._path_for(digest))
        now = utc_now()

        def persist_intent(db):
            row = db.execute(
                "SELECT * FROM ufdis_parse_artifacts WHERE artifact_id=?", (artifact_id,)
            ).fetchone()
            if row is not None:
                if (row["snapshot_id"], row["parser_id"], row["parser_version"],
                    row["config_sha256"]) != (
                    snapshot_id, parser_id, parser_version, config_hash):
                    raise ParseArtifactIntegrityError("parse_artifact_identity_collision")
                if row["content_sha256"] != digest:
                    raise ParseArtifactIntegrityError("parse_artifact_non_deterministic_output")
                if row["state"] == "published" and self._inspect(
                    row["storage_path"], digest, len(content)) == "valid":
                    self._enqueue_in_transaction(db, artifact_id, payload, now)
                    return "published"
                db.execute("""UPDATE ufdis_parse_artifacts SET state='prepared',
                    updated_at=? WHERE artifact_id=?""", (now, artifact_id))
            else:
                db.execute("""INSERT INTO ufdis_parse_artifacts
                    (artifact_id,snapshot_id,parser_id,parser_version,config_sha256,
                     content_sha256,byte_length,storage_path,state,created_at,updated_at)
                    VALUES(?,?,?,?,?,?,?,?, 'prepared',?,?)""",
                    (artifact_id, snapshot_id, parser_id, parser_version, config_hash,
                     digest, len(content), expected_path, now, now))
            return "prepared"

        intent_state = self.lease_store.run_fenced_transaction(lease, persist_intent)
        if intent_state == "published":
            return {"artifactId": artifact_id, "contentSha256": digest,
                    "state": "published", "idempotent": True}

        published_digest, storage_path = self._publish_bytes(content)
        if published_digest != digest:
            raise ParseArtifactIntegrityError("published_artifact_digest_mismatch")
        if self._inspect(storage_path, digest, len(content)) != "valid":
            raise ParseArtifactIntegrityError("parse_artifact_file_not_verified")

        def publish_and_enqueue(db):
            row = db.execute("""SELECT content_sha256,state FROM ufdis_parse_artifacts
                WHERE artifact_id=?""", (artifact_id,)).fetchone()
            if row is None or row["content_sha256"] != digest:
                raise ParseArtifactIntegrityError("parse_artifact_intent_missing_or_changed")
            if row["state"] not in {"prepared", "retry_required", "published"}:
                raise ParseArtifactIntegrityError("parse_artifact_state_not_publishable")
            db.execute("""UPDATE ufdis_parse_artifacts SET state='published',
                storage_path=?,updated_at=? WHERE artifact_id=? AND content_sha256=?""",
                (storage_path, utc_now(), artifact_id, digest))
            self._enqueue_in_transaction(db, artifact_id, payload, utc_now())

        self.lease_store.run_fenced_transaction(lease, publish_and_enqueue)
        return {"artifactId": artifact_id, "contentSha256": digest,
                "state": "published", "idempotent": False}
