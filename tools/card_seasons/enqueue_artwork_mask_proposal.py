#!/usr/bin/env python3
"""Enqueue one opt-in local segmentation mask proposal; never approves artwork."""
import argparse
import hashlib
import json
from contextlib import closing
from pathlib import Path

from artwork_pipeline_registry import connect, enqueue_job, initialize
from propose_artwork_mask import ALLOWED_MODELS


def enqueue_mask_proposal(database, asset_id, model="u2net_human_seg"):
    if model not in ALLOWED_MODELS:
        raise ValueError("model is not in the local ONNX allowlist")
    with closing(connect(database)) as db:
        row = db.execute(
            "SELECT source_sha256,metadata_json,review_status FROM assets WHERE asset_id=?",
            (asset_id,),
        ).fetchone()
    if row is None:
        raise KeyError(asset_id)
    metadata = json.loads(row["metadata_json"])
    file_record = metadata.get("file") or {}
    if file_record.get("checksumSha256") != row["source_sha256"]:
        raise ValueError("registered source checksum and metadata checksum differ")
    fingerprint_data = {
        "sourceSha256": row["source_sha256"],
        "model": model,
        "proposalProcessor": "rembg-only-mask",
        "proposalProcessorVersion": "1",
        "policy": "DOC-104",
    }
    fingerprint = hashlib.sha256(json.dumps(
        fingerprint_data, sort_keys=True, separators=(",", ":")
    ).encode("utf-8")).hexdigest()
    return enqueue_job(database, asset_id, "mask_proposal", fingerprint)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", type=Path, default=Path("artwork_assets/registry.sqlite3"))
    parser.add_argument("--asset-id", required=True)
    parser.add_argument("--model", choices=sorted(ALLOWED_MODELS), default="u2net_human_seg")
    args = parser.parse_args()
    initialize(args.db)
    print(json.dumps({
        "jobId": enqueue_mask_proposal(args.db, args.asset_id, args.model),
        "stage": "mask_proposal",
        "model": args.model,
        "humanReviewRequired": True,
        "approvalGranted": False,
    }, indent=2))


if __name__ == "__main__":
    main()
