#!/usr/bin/env python3
"""Import staged discovery candidates into the persistent registry.

Only candidate intake and manual identity/event review jobs are enqueued here.
This adapter never approves images or schedules production rendering.
"""
import argparse
import hashlib
import json
from pathlib import Path

from artwork_pipeline_registry import initialize, register_asset, enqueue_job


def sha256_file(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def _inside(root, candidate):
    resolved = Path(candidate).resolve()
    if not resolved.is_relative_to(root):
        raise ValueError("candidate path escapes asset root")
    return resolved


def import_discovery_report(database, asset_root, report_path):
    root = Path(asset_root).resolve()
    report = json.loads(Path(report_path).read_text(encoding="utf-8"))
    staged = []
    for result in report.get("results", []):
        if "error" in result:
            continue
        for item in result.get("staged", []):
            staged.append(item)

    imported, errors = [], []
    for item in staged:
        try:
            metadata_path = _inside(root, item["metadata"])
            metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
            asset_id = metadata.get("assetId")
            if not asset_id or asset_id != item.get("assetId"):
                raise ValueError("staged asset ID does not match its metadata sidecar")
            file_record = metadata.get("file") or {}
            image_path = _inside(root, root / file_record.get("path", ""))
            if not image_path.is_file():
                raise ValueError("candidate source binary is missing")
            actual_digest = sha256_file(image_path)
            declared_digest = file_record.get("checksumSha256")
            if not declared_digest or actual_digest != declared_digest:
                raise ValueError("candidate source SHA-256 does not match metadata sidecar")
            if metadata.get("status") not in {"candidate", "draft"}:
                raise ValueError("discovery intake may only register draft/candidate assets")
            register_asset(database, asset_id, actual_digest, metadata)
            fingerprint = hashlib.sha256(
                (actual_digest + json.dumps(metadata, sort_keys=True, ensure_ascii=False)).encode("utf-8")
            ).hexdigest()
            intake_job = enqueue_job(database, asset_id, "candidate_intake_validation", fingerprint)
            quality_job = enqueue_job(database, asset_id, "quality_diagnostics",\n                                       hashlib.sha256((fingerprint + ":quality-v1").encode()).hexdigest())\n            review_job = enqueue_job(database, asset_id, "identity_event_manual_review",
                                     hashlib.sha256((fingerprint + ":DOC-095-review-v1").encode()).hexdigest())
            imported.append({
                "assetId": asset_id,
                "sourceSha256": actual_digest,
                "intakeJobId": intake_job,
                "qualityJobId": quality_job,\n                "manualReviewJobId": review_job,
                "status": "candidate",
            })
        except Exception as exc:
            errors.append({"assetId": item.get("assetId"), "metadata": item.get("metadata"), "error": str(exc)})

    return {
        "discoveredCandidateCount": len(staged),
        "registeredCandidateCount": len(imported),
        "errorCount": len(errors),
        "assets": imported,
        "errors": errors,
        "approvalGranted": False,
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--db", type=Path, default=Path("artwork_assets/registry.sqlite3"))
    parser.add_argument("--report", type=Path, required=True,
                        help="batch_discovery_report.json produced by discover_artwork_batch.py")
    args = parser.parse_args()
    initialize(args.db)
    result = import_discovery_report(args.db, args.asset_root, args.report)
    print(json.dumps({
        "discoveredCandidateCount": result["discoveredCandidateCount"],
        "registeredCandidateCount": result["registeredCandidateCount"],
        "errorCount": result["errorCount"],
        "approvalGranted": False,
    }, indent=2))
    return 1 if result["errorCount"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
