#!/usr/bin/env python3
"""Run safe technical-intake jobs from the artwork registry.

Identity/event jobs are routed to manual review; this worker never verifies or
approves a player's identity, historical moment, or DOC-095 artwork quality.
"""
import argparse
import hashlib
import json
import tempfile
import time
from contextlib import closing
from pathlib import Path

from PIL import Image
import importlib.util

QUALITY_SPEC = importlib.util.spec_from_file_location(
    "analyze_artwork_quality", Path(__file__).with_name("analyze_artwork_quality.py"))
QUALITY = importlib.util.module_from_spec(QUALITY_SPEC)
QUALITY_SPEC.loader.exec_module(QUALITY)

from artwork_pipeline_registry import (
    claim_job, connect, enqueue_job, finish_job, initialize, renew_lease,
)


def _contained_file(root, relative_path):
    root = Path(root).resolve()
    path = (root / relative_path).resolve()
    if not path.is_relative_to(root):
        raise ValueError("asset path escapes configured asset root")
    if not path.is_file():
        raise ValueError("asset source binary is missing")
    return path


def process_one(database, asset_root, worker_id, lease_seconds=300, now=None):
    job = claim_job(database, worker_id, lease_seconds=lease_seconds, now=now)
    if job is None:
        return None

    with closing(connect(database)) as db:
        row = db.execute("SELECT metadata_json FROM assets WHERE asset_id=?",
                         (job["asset_id"],)).fetchone()
    if row is None:
        finish_job(database, job["job_id"], worker_id, "failed",
                   error="registered asset metadata is missing", now=now)
        return {"job_id": job["job_id"], "status": "failed", "error": "missing asset metadata"}

    metadata = json.loads(row["metadata_json"])
    if job["stage"] == "candidate_intake_validation":
        try:
            file_record = metadata.get("file") or {}
            source = _contained_file(asset_root, file_record.get("path", ""))
            from register_discovered_candidates import sha256_file
            digest = sha256_file(source)
            if digest != file_record.get("checksumSha256"):
                raise ValueError("source SHA-256 differs from registered metadata")
            with Image.open(source) as image:
                image.verify()
            with Image.open(source) as image:
                image.load()
                facts = {"format": image.format, "width": image.width,
                         "height": image.height, "mode": image.mode}
            if facts["width"] != file_record.get("width") or facts["height"] != file_record.get("height"):
                raise ValueError("decoded image dimensions differ from metadata")
            if metadata.get("status") not in {"candidate", "draft"}:
                raise ValueError("technical intake refuses non-candidate asset status")
            finish_job(database, job["job_id"], worker_id, "completed",
                       output={"sourceSha256": digest, "decodedImage": facts,
                               "approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "completed", "decodedImage": facts}
        except Exception as exc:
            finish_job(database, job["job_id"], worker_id, "rejected",
                       error=str(exc), output={"approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "rejected", "error": str(exc)}

    if job["stage"] == "quality_diagnostics":
        try:
            file_record = metadata.get("file") or {}
            source = _contained_file(asset_root, file_record.get("path", ""))
            from register_discovered_candidates import sha256_file
            digest = sha256_file(source)
            if digest != metadata.get("file", {}).get("checksumSha256"):
                raise ValueError("source SHA-256 differs from registered metadata")
            report = QUALITY.analyze_image(source)
            report.update({
                "assetId": job["asset_id"],
                "sourceSha256": digest,
                "identityVerified": False,
                "momentVerified": False,
                "approvalGranted": False,
            })
            finish_job(database, job["job_id"], worker_id, "completed",
                       output=report, now=now)
            return {"job_id": job["job_id"], "status": "completed",
                    "warnings": report["warnings"], "reviewRequired": True}
        except Exception as exc:
            finish_job(database, job["job_id"], worker_id, "rejected",
                       error=str(exc), output={"approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "rejected", "error": str(exc)}

    if job["stage"] == "identity_event_manual_review":
        finish_job(database, job["job_id"], worker_id, "manual_review",
                   output={
                       "reviewRequired": True,
                       "checks": ["player_identity", "club_or_national_team",
                                  "match_or_event", "exact_moment", "DOC-095"],
                       "approvalGranted": False,
                       "note": "Automated discovery scores are not identity or event verification."
                   }, now=now)
        return {"job_id": job["job_id"], "status": "manual_review",
                "asset_id": job["asset_id"]}

    if job["stage"] == "mask_proposal":
        try:
            file_record = metadata.get("file") or {}
            source = _contained_file(asset_root, file_record.get("path", ""))
            from register_discovered_candidates import sha256_file
            digest = sha256_file(source)
            if digest != file_record.get("checksumSha256"):
                raise ValueError("source SHA-256 differs from registered metadata")
            proposer_spec = importlib.util.spec_from_file_location(
                "propose_artwork_mask", Path(__file__).with_name("propose_artwork_mask.py"))
            proposer = importlib.util.module_from_spec(proposer_spec)
            proposer_spec.loader.exec_module(proposer)
            model = job.get("model") or "u2net_human_seg"
            output_path = Path(asset_root) / "mask_proposals" / job["asset_id"] / (job["job_id"] + ".png")
            proposal = proposer.generate_mask(source, output_path, model)
            if proposal["sourceSha256"] != digest:
                raise ValueError("mask proposal source checksum changed during inference")
            proposal.update({
                "assetId": job["asset_id"],
                "reviewRequired": True,
                "approvalGranted": False,
                "policy": "DOC-104",
            })
            finish_job(database, job["job_id"], worker_id, "manual_review",
                       output=proposal, now=now)
            return {"job_id": job["job_id"], "status": "manual_review",
                    "asset_id": job["asset_id"], "maskSha256": proposal["maskSha256"]}
        except ImportError as exc:
            finish_job(database, job["job_id"], worker_id, "retry",
                       error="optional rembg/ONNX dependency unavailable: " + str(exc),
                       retry_delay=300, now=now)
            return {"job_id": job["job_id"], "status": "retry",
                    "error": "optional segmentation dependency unavailable"}
        except Exception as exc:
            finish_job(database, job["job_id"], worker_id, "rejected",
                       error=str(exc), output={"approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "rejected", "error": str(exc)}

    if job["stage"] == "production_card_render":
        try:
            with closing(connect(database)) as db:
                asset = db.execute(
                    "SELECT source_sha256,review_status FROM assets WHERE asset_id=?",
                    (job["asset_id"],)
                ).fetchone()
            if asset is None or asset["review_status"] != "approved_for_prototype":
                raise PermissionError("card rendering requires current approved_for_prototype status")
            presentation = metadata.get("presentation") or {}
            player_name = presentation.get("playerName")
            series_label = presentation.get("seriesLabel")
            if not isinstance(player_name, str) or not player_name.strip():
                finish_job(database, job["job_id"], worker_id, "manual_review",
                           output={"reason": "verified presentation.playerName is required",
                                   "approvalGranted": False}, now=now)
                return {"job_id": job["job_id"], "status": "manual_review",
                        "reason": "missing verified player display name"}
            if not isinstance(series_label, str) or not series_label.strip():
                finish_job(database, job["job_id"], worker_id, "manual_review",
                           output={"reason": "verified presentation.seriesLabel is required",
                                   "approvalGranted": False}, now=now)
                return {"job_id": job["job_id"], "status": "manual_review",
                        "reason": "missing verified season/series label"}
            rendition = Path(asset_root) / "renditions" / job["asset_id"] / "card.jpg"
            if not rendition.is_file():
                rendition = Path(asset_root) / "renditions" / job["asset_id"] / "card.png"
            if not rendition.is_file():
                raise FileNotFoundError("approved card rendition is missing")
            renderer_spec = importlib.util.spec_from_file_location(
                "render_player_card_batch", Path(__file__).with_name("render_player_card_batch.py"))
            renderer = importlib.util.module_from_spec(renderer_spec)
            renderer_spec.loader.exec_module(renderer)
            render_data = {
                "player_name": player_name.strip(),
                "series_label": series_label.strip(),
                "club_label": presentation.get("clubLabel", ""),
                "subtitle": presentation.get("subtitle", ""),
                "event_label": presentation.get("eventLabel", ""),
                "date_label": presentation.get("dateLabel", ""),
                "layout": presentation.get("layout", "hero"),
                "palette": presentation.get("palette", "midnight_gold"),
            }
            output_path = Path(asset_root) / "cards" / job["asset_id"] / "player-card.png"
            renderer.render(rendition, output_path, render_data)
            from register_discovered_candidates import sha256_file
            output_digest = sha256_file(output_path)
            fingerprint = hashlib.sha256(json.dumps({
                "sourceSha256": asset["source_sha256"],
                "cardSha256": output_digest,
                "renderer": "render_player_card_batch",
                "rendererVersion": "1",
            }, sort_keys=True, separators=(",", ":")).encode("utf-8")).hexdigest()
            qa_job_id = enqueue_job(database, job["asset_id"], "final_visual_qa", fingerprint)
            finish_job(database, job["job_id"], worker_id, "completed",
                       output={"cardPath": output_path.relative_to(Path(asset_root)).as_posix(),
                               "cardSha256": output_digest, "renderData": render_data,
                               "finalQaJobId": qa_job_id, "approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "completed",
                    "cardPath": output_path.relative_to(Path(asset_root)).as_posix(),
                    "finalQaJobId": qa_job_id}
        except Exception as exc:
            finish_job(database, job["job_id"], worker_id, "rejected",
                       error=str(exc), output={"approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "rejected", "error": str(exc)}

    if job["stage"] == "final_visual_qa":
        try:
            card_path = Path(asset_root) / "cards" / job["asset_id"] / "player-card.png"
            card_path = _contained_file(asset_root, card_path.relative_to(Path(asset_root).resolve()).as_posix())
            from register_discovered_candidates import sha256_file
            digest = sha256_file(card_path)
            with Image.open(card_path) as image:
                image.verify()
            with Image.open(card_path) as image:
                image.load()
                dimensions = {"width": image.width, "height": image.height,
                              "format": image.format, "mode": image.mode}
            if dimensions != {"width": 1200, "height": 1800, "format": "PNG", "mode": "RGB"}:
                raise ValueError("rendered card does not match the required 1200x1800 RGB PNG profile")
            report = QUALITY.analyze_image(card_path)
            output = {
                "cardSha256": digest, "dimensions": dimensions,
                "qualityMetrics": report["metrics"], "warnings": report["warnings"],
                "automatedChecksPassed": True, "humanVisualReviewRequired": True,
                "identityVerified": False, "momentVerified": False,
                "approvalGranted": False,
                "note": "Automated file/profile checks passed; this does not approve player identity, moment, composition, or final visual quality.",
            }
            finish_job(database, job["job_id"], worker_id, "completed",
                       output=output, now=now)
            return {"job_id": job["job_id"], "status": "completed",
                    "humanVisualReviewRequired": True, "cardSha256": digest}
        except Exception as exc:
            finish_job(database, job["job_id"], worker_id, "rejected",
                       error=str(exc), output={"approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "rejected", "error": str(exc)}

    if job["stage"] == "rendition_generation":
        try:
            with closing(connect(database)) as db:
                asset = db.execute(
                    "SELECT source_sha256,review_status FROM assets WHERE asset_id=?",
                    (job["asset_id"],)
                ).fetchone()
            if asset is None or asset["review_status"] != "approved_for_prototype":
                raise PermissionError("asset no longer has approved_for_prototype status")
            file_record = metadata.get("file") or {}
            source = _contained_file(asset_root, file_record.get("path", ""))
            from register_discovered_candidates import sha256_file
            digest = sha256_file(source)
            if digest != asset["source_sha256"] or digest != file_record.get("checksumSha256"):
                raise ValueError("source checksum differs from the reviewed registry master")
            generator_spec = importlib.util.spec_from_file_location(
                "generate_artwork_renditions",
                Path(__file__).with_name("generate_artwork_renditions.py"))
            generator = importlib.util.module_from_spec(generator_spec)
            generator_spec.loader.exec_module(generator)
            with tempfile.TemporaryDirectory(prefix="artwork-rendition-meta-") as temp_dir:
                metadata_path = Path(temp_dir) / "asset.json"
                metadata_path.write_text(
                    json.dumps(metadata, ensure_ascii=False), encoding="utf-8")
                manifest = generator.generate(
                    metadata_path, asset_root,
                    output_root=Path(asset_root) / "renditions")
            presentation = metadata.get("presentation") or {}
            if presentation.get("playerName") and presentation.get("seriesLabel"):
                render_fingerprint = hashlib.sha256(json.dumps({
                    "sourceSha256": digest,
                    "presentation": presentation,
                    "renderer": "render_player_card_batch",
                    "rendererVersion": "1",
                }, sort_keys=True, separators=(",", ":")).encode("utf-8")).hexdigest()
                render_job_id = enqueue_job(
                    database, job["asset_id"], "production_card_render", render_fingerprint)
            else:
                render_job_id = None
            finish_job(database, job["job_id"], worker_id, "completed",
                       output={"manifest": manifest, "approvalGranted": True,
                               "sourceSha256": digest,
                               "processor": "generate_artwork_renditions",
                               "processorVersion": "1",
                               "productionCardRenderJobId": render_job_id}, now=now)
            return {"job_id": job["job_id"], "status": "completed",
                    "asset_id": job["asset_id"],
                    "renditionCount": len(manifest["renditions"]),
                    "productionCardRenderJobId": render_job_id}
        except Exception as exc:
            finish_job(database, job["job_id"], worker_id, "rejected",
                       error=str(exc), output={"approvalGranted": False}, now=now)
            return {"job_id": job["job_id"], "status": "rejected", "error": str(exc)}

    finish_job(database, job["job_id"], worker_id, "failed",
               error="no worker handler registered for stage: " + job["stage"], now=now)
    return {"job_id": job["job_id"], "status": "failed", "error": "unknown stage"}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", type=Path, default=Path("artwork_assets/registry.sqlite3"))
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--worker-id", required=True)
    parser.add_argument("--lease-seconds", type=int, default=300)
    parser.add_argument("--max-jobs", type=int, default=1,
                        help="maximum jobs to claim in this invocation (1-10000)")
    parser.add_argument("--idle-sleep", type=float, default=0,
                        help="pause between empty polls when processing multiple jobs")
    args = parser.parse_args()
    if not 1 <= args.max_jobs <= 10000:
        parser.error("--max-jobs must be between 1 and 10000")
    if not 0 <= args.idle_sleep <= 60:
        parser.error("--idle-sleep must be between 0 and 60")
    initialize(args.db)
    results = []
    for index in range(args.max_jobs):
        result = process_one(args.db, args.asset_root, args.worker_id, args.lease_seconds)
        if result is None:
            if args.idle_sleep and index + 1 < args.max_jobs:
                time.sleep(args.idle_sleep)
            else:
                break
        else:
            results.append(result)
    print(json.dumps({"workerId": args.worker_id, "processedCount": len(results),
                      "results": results}, indent=2))
    return 1 if any(item["status"] == "failed" for item in results) else 0


if __name__ == "__main__":
    raise SystemExit(main())
