#!/usr/bin/env python3
"""Persistent, idempotent SQLite registry and resumable work queue for artwork jobs.

This is orchestration infrastructure, not an identity verifier or approval engine.
It stores hashes and stage state; human/DOC-095 approval remains an independent gate.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import sqlite3
import time
import uuid
from contextlib import closing
from pathlib import Path

SCHEMA_VERSION = 2
PRODUCTION_GATED_STAGES = {
    'rendition_generation', 'production_card_render', 'final_visual_qa'
}
ACTIVE_STATES = {"pending", "running", "retry"}
FINAL_STATES = {"completed", "manual_review", "rejected", "failed"}


def connect(database):
    path = Path(database)
    path.parent.mkdir(parents=True, exist_ok=True)
    db = sqlite3.connect(path, timeout=30, isolation_level=None)
    db.row_factory = sqlite3.Row
    db.execute("PRAGMA journal_mode=WAL")
    db.execute("PRAGMA synchronous=FULL")
    db.execute("PRAGMA foreign_keys=ON")
    db.execute("PRAGMA busy_timeout=30000")
    return db


def initialize(database):
    with closing(connect(database)) as db:
        db.executescript("""
        CREATE TABLE IF NOT EXISTS registry_meta (
            key TEXT PRIMARY KEY,
            value TEXT NOT NULL
        );
        CREATE TABLE IF NOT EXISTS assets (
            asset_id TEXT PRIMARY KEY,
            source_sha256 TEXT NOT NULL,
            metadata_json TEXT NOT NULL,
            review_status TEXT NOT NULL DEFAULT 'candidate',
            created_at REAL NOT NULL,
            updated_at REAL NOT NULL
        );
        CREATE UNIQUE INDEX IF NOT EXISTS assets_source_sha256
            ON assets(source_sha256);
        CREATE TABLE IF NOT EXISTS jobs (
            job_id TEXT PRIMARY KEY,
            asset_id TEXT NOT NULL REFERENCES assets(asset_id),
            stage TEXT NOT NULL,
            input_fingerprint TEXT NOT NULL,
            status TEXT NOT NULL,
            attempts INTEGER NOT NULL DEFAULT 0,
            max_attempts INTEGER NOT NULL DEFAULT 5,
            available_at REAL NOT NULL,
            lease_owner TEXT,
            lease_until REAL,
            last_error TEXT,
            output_json TEXT,
            created_at REAL NOT NULL,
            updated_at REAL NOT NULL,
            UNIQUE(asset_id, stage, input_fingerprint)
        );
        CREATE INDEX IF NOT EXISTS jobs_claim
            ON jobs(status, available_at, created_at);
        CREATE INDEX IF NOT EXISTS jobs_lease
            ON jobs(status, lease_until);
        CREATE TABLE IF NOT EXISTS review_decisions (
            review_id TEXT PRIMARY KEY,
            asset_id TEXT NOT NULL REFERENCES assets(asset_id),
            reviewer TEXT NOT NULL,
            reviewed_at TEXT NOT NULL,
            evidence_json TEXT NOT NULL,
            checklist_json TEXT NOT NULL,
            decision TEXT NOT NULL CHECK(decision IN ('approved','rejected','needs_changes')),
            rationale TEXT NOT NULL,
            policy_version TEXT NOT NULL,
            created_at REAL NOT NULL
        );
        CREATE INDEX IF NOT EXISTS review_decisions_asset
            ON review_decisions(asset_id, created_at);
        """)
        db.execute(
            "INSERT OR REPLACE INTO registry_meta(key,value) VALUES('schema_version',?)",
            (str(SCHEMA_VERSION),),
        )


def register_asset(database, asset_id, source_sha256, metadata):
    if not isinstance(asset_id, str) or not asset_id.strip():
        raise ValueError("asset_id is required")
    digest = str(source_sha256).lower()
    if len(digest) != 64 or any(c not in "0123456789abcdef" for c in digest):
        raise ValueError("source_sha256 must be a 64-character hexadecimal SHA-256")
    encoded = json.dumps(metadata, sort_keys=True, ensure_ascii=False)
    now = time.time()
    with closing(connect(database)) as db:
        db.execute("BEGIN IMMEDIATE")
        existing = db.execute(
            "SELECT asset_id FROM assets WHERE source_sha256=?", (digest,)
        ).fetchone()
        if existing and existing["asset_id"] != asset_id:
            db.rollback()
            raise ValueError("source checksum already belongs to another asset_id")
        row = db.execute("SELECT source_sha256 FROM assets WHERE asset_id=?", (asset_id,)).fetchone()
        if row and row["source_sha256"] != digest:
            db.rollback()
            raise ValueError("asset_id already registered with a different source checksum")
        db.execute("""
            INSERT INTO assets(asset_id,source_sha256,metadata_json,created_at,updated_at)
            VALUES(?,?,?,?,?)
            ON CONFLICT(asset_id) DO UPDATE SET
                metadata_json=excluded.metadata_json, updated_at=excluded.updated_at
        """, (asset_id, digest, encoded, now, now))
        db.commit()
    return asset_id


def enqueue_job(database, asset_id, stage, input_fingerprint, max_attempts=5):
    if not all(isinstance(x, str) and x.strip() for x in (asset_id, stage, input_fingerprint)):
        raise ValueError("asset_id, stage and input_fingerprint are required")
    if not 1 <= int(max_attempts) <= 100:
        raise ValueError("max_attempts must be between 1 and 100")
    now = time.time()
    job_id = str(uuid.uuid5(uuid.NAMESPACE_URL, f"{asset_id}:{stage}:{input_fingerprint}"))
    with closing(connect(database)) as db:
        if stage in PRODUCTION_GATED_STAGES:
            asset = db.execute("SELECT review_status FROM assets WHERE asset_id=?",
                               (asset_id,)).fetchone()
            if asset is None or asset["review_status"] != "approved_for_prototype":
                raise PermissionError(
                    f"stage {stage} requires an audited approved_for_prototype review"
                )
        db.execute("""
            INSERT OR IGNORE INTO jobs(
                job_id,asset_id,stage,input_fingerprint,status,max_attempts,
                available_at,created_at,updated_at
            ) VALUES(?,?,?,?, 'pending', ?, ?, ?, ?)
        """, (job_id, asset_id, stage, input_fingerprint, int(max_attempts), now, now, now))
        row = db.execute("SELECT job_id FROM jobs WHERE job_id=?", (job_id,)).fetchone()
        if row is None:
            raise RuntimeError("job enqueue failed")
    return job_id


def recover_expired_leases(database, now=None):
    now = time.time() if now is None else float(now)
    with closing(connect(database)) as db:
        db.execute("BEGIN IMMEDIATE")
        cur = db.execute("""
            UPDATE jobs SET status=CASE WHEN attempts < max_attempts THEN 'retry' ELSE 'failed' END,
                lease_owner=NULL, lease_until=NULL,
                last_error=COALESCE(last_error,'worker lease expired'),
                available_at=?, updated_at=?
            WHERE status='running' AND lease_until IS NOT NULL AND lease_until < ?
        """, (now, now, now))
        count = cur.rowcount
        db.commit()
    return count


def claim_job(database, worker_id, lease_seconds=300, now=None):
    if not isinstance(worker_id, str) or not worker_id.strip():
        raise ValueError("worker_id is required")
    if not 1 <= float(lease_seconds) <= 86400:
        raise ValueError("lease_seconds must be between 1 and 86400")
    now = time.time() if now is None else float(now)
    recover_expired_leases(database, now)
    with closing(connect(database)) as db:
        db.execute("BEGIN IMMEDIATE")
        row = db.execute("""
            SELECT * FROM jobs
            WHERE status IN ('pending','retry') AND available_at <= ?
              AND attempts < max_attempts
              AND (stage NOT IN ('rendition_generation','production_card_render','final_visual_qa')
                   OR EXISTS (SELECT 1 FROM assets
                             WHERE assets.asset_id=jobs.asset_id
                               AND assets.review_status='approved_for_prototype'))
            ORDER BY available_at, created_at, job_id LIMIT 1
        """, (now,)).fetchone()
        if row is None:
            db.commit()
            return None
        lease_until = now + float(lease_seconds)
        cur = db.execute("""
            UPDATE jobs SET status='running', attempts=attempts+1,
                lease_owner=?, lease_until=?, updated_at=?
            WHERE job_id=? AND status IN ('pending','retry')
        """, (worker_id, lease_until, now, row["job_id"]))
        if cur.rowcount != 1:
            db.rollback()
            return None
        claimed = db.execute("SELECT * FROM jobs WHERE job_id=?", (row["job_id"],)).fetchone()
        db.commit()
        return dict(claimed)



def renew_lease(database, job_id, worker_id, lease_seconds=300, now=None):
    if not 1 <= float(lease_seconds) <= 86400:
        raise ValueError("lease_seconds must be between 1 and 86400")
    now = time.time() if now is None else float(now)
    lease_until = now + float(lease_seconds)
    with closing(connect(database)) as db:
        db.execute("BEGIN IMMEDIATE")
        cur = db.execute("""
            UPDATE jobs SET lease_until=?, updated_at=?
            WHERE job_id=? AND status='running' AND lease_owner=?
              AND lease_until IS NOT NULL AND lease_until >= ?
        """, (lease_until, now, job_id, worker_id, now))
        if cur.rowcount != 1:
            db.rollback()
            raise RuntimeError("cannot renew a missing, expired, or unowned worker lease")
        db.commit()
    return lease_until


def finish_job(database, job_id, worker_id, status, output=None, error=None, retry_delay=30, now=None):
    allowed = {"completed", "retry", "manual_review", "rejected", "failed"}
    if status not in allowed:
        raise ValueError(f"status must be one of {sorted(allowed)}")
    now = time.time() if now is None else float(now)
    encoded = None if output is None else json.dumps(output, sort_keys=True, ensure_ascii=False)
    with closing(connect(database)) as db:
        db.execute("BEGIN IMMEDIATE")
        row = db.execute("SELECT * FROM jobs WHERE job_id=?", (job_id,)).fetchone()
        if row is None:
            db.rollback()
            raise KeyError(job_id)
        if row["status"] != "running" or row["lease_owner"] != worker_id:
            db.rollback()
            raise RuntimeError("job lease is not owned by this worker")
        final_status = status
        available_at = now
        if status == "retry" and row["attempts"] >= row["max_attempts"]:
            final_status = "failed"
        elif status == "retry":
            available_at = now + max(0, float(retry_delay))
        db.execute("""
            UPDATE jobs SET status=?, available_at=?, lease_owner=NULL, lease_until=NULL,
                last_error=?, output_json=?, updated_at=? WHERE job_id=?
        """, (final_status, available_at, error, encoded, now, job_id))
        db.commit()
    return final_status


def submit_review(database, asset_id, reviewer, reviewed_at, evidence,
                  checklist, decision, rationale, policy_version):
    """Append a human decision; only a complete DOC-095 approval unlocks production."""
    required_checks = {
        "player_identity", "club_or_national_team", "match_or_event",
        "exact_moment", "doc095_visual_quality", "source_integrity",
    }
    if decision not in {"approved", "rejected", "needs_changes"}:
        raise ValueError("decision must be approved, rejected, or needs_changes")
    if not all(isinstance(value, str) and value.strip()
               for value in (reviewer, reviewed_at, rationale, policy_version)):
        raise ValueError("reviewer, reviewed_at, rationale and policy_version are required")
    if not isinstance(evidence, dict) or not evidence:
        raise ValueError("review evidence must be a non-empty object")
    if not isinstance(checklist, dict) or not required_checks.issubset(checklist):
        raise ValueError("review checklist is missing required DOC-095 checks")
    if any(not isinstance(checklist[key], bool) for key in required_checks):
        raise ValueError("all required DOC-095 checklist values must be booleans")
    if decision == "approved" and not all(checklist[key] for key in required_checks):
        raise ValueError("approval requires every identity, event, integrity and DOC-095 check")
    review_id = str(uuid.uuid4())
    now = time.time()
    new_status = "approved_for_prototype" if decision == "approved" else (
        "rejected" if decision == "rejected" else "needs_changes"
    )
    with closing(connect(database)) as db:
        db.execute("BEGIN IMMEDIATE")
        asset = db.execute("SELECT asset_id,source_sha256,metadata_json FROM assets WHERE asset_id=?",
                           (asset_id,)).fetchone()
        if asset is None:
            db.rollback()
            raise KeyError(asset_id)
        db.execute("""
            INSERT INTO review_decisions(
                review_id,asset_id,reviewer,reviewed_at,evidence_json,
                checklist_json,decision,rationale,policy_version,created_at
            ) VALUES(?,?,?,?,?,?,?,?,?,?)
        """, (review_id, asset_id, reviewer, reviewed_at,
              json.dumps(evidence, sort_keys=True, ensure_ascii=False),
              json.dumps(checklist, sort_keys=True), decision, rationale,
              policy_version, now))
        db.execute("UPDATE assets SET review_status=?,updated_at=? WHERE asset_id=?",
                   (new_status, now, asset_id))
        if decision == "approved":
            metadata = json.loads(asset["metadata_json"])
            fingerprint_payload = {
                "sourceSha256": asset["source_sha256"],
                "composition": metadata.get("composition", {}),
                "processor": "generate_artwork_renditions",
                "processorVersion": "1",
                "presets": ["thumbnail", "card", "hero"],
            }
            fingerprint = hashlib.sha256(json.dumps(
                fingerprint_payload, sort_keys=True, separators=(",", ":")
            ).encode("utf-8")).hexdigest()
            job_id = str(uuid.uuid5(
                uuid.NAMESPACE_URL,
                f"{asset_id}:rendition_generation:{fingerprint}"
            ))
            db.execute("""
                INSERT OR IGNORE INTO jobs(
                    job_id,asset_id,stage,input_fingerprint,status,max_attempts,
                    available_at,created_at,updated_at
                ) VALUES(?,?, 'rendition_generation', ?, 'pending', 5, ?, ?, ?)
            """, (job_id, asset_id, fingerprint, now, now, now))
        db.commit()
    return {"review_id": review_id, "asset_id": asset_id,
            "review_status": new_status, "decision": decision}


def review_history(database, asset_id):
    with closing(connect(database)) as db:
        rows = db.execute("""
            SELECT review_id,reviewer,reviewed_at,evidence_json,checklist_json,
                   decision,rationale,policy_version,created_at
            FROM review_decisions WHERE asset_id=? ORDER BY created_at,review_id
        """, (asset_id,)).fetchall()
    return [{
        "review_id": row["review_id"], "reviewer": row["reviewer"],
        "reviewed_at": row["reviewed_at"],
        "evidence": json.loads(row["evidence_json"]),
        "checklist": json.loads(row["checklist_json"]),
        "decision": row["decision"], "rationale": row["rationale"],
        "policy_version": row["policy_version"], "created_at": row["created_at"],
    } for row in rows]

def summary(database):
    with closing(connect(database)) as db:
        assets = db.execute("SELECT COUNT(*) AS n FROM assets").fetchone()["n"]
        rows = db.execute("SELECT status,COUNT(*) AS n FROM jobs GROUP BY status").fetchall()
    counts = {row["status"]: row["n"] for row in rows}
    return {"asset_count": assets, "job_count": sum(counts.values()), "jobs_by_status": counts}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", type=Path, default=Path("artwork_assets/registry.sqlite3"))
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("init")
    status = sub.add_parser("status")
    args = parser.parse_args()
    initialize(args.db)
    if args.command == "status":
        print(json.dumps(summary(args.db), indent=2))
    else:
        print(json.dumps({"database": str(args.db), "schema_version": SCHEMA_VERSION}))


if __name__ == "__main__":
    main()
