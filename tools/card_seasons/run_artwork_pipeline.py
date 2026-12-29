#!/usr/bin/env python3
"""Orchestrate online photo discovery into a local, human-reviewable candidate library.

The runner searches, downloads, deduplicates through the discovery provider flow,
builds a contact sheet and catalog. It never approves, segments, or renders a
candidate as final artwork.
"""
import argparse
import json
import os
import re
import sys
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
if str(TOOL_DIR) not in sys.path:
    sys.path.insert(0, str(TOOL_DIR))

from discover_artwork import discover
from build_artwork_contact_sheet import build_contact_sheet
from build_artwork_catalog import build_catalog

def _slug(value):
    return re.sub(r"[^a-z0-9]+", "-", value.lower()).strip("-")[:64] or "unknown"

def validate_targets(targets):
    if not isinstance(targets, list) or not targets:
        raise ValueError("targets must be a non-empty JSON array")
    seen = set()
    normalized = []
    for index, target in enumerate(targets):
        if not isinstance(target, dict):
            raise ValueError(f"target {index} must be an object")
        for key in ("subjectName", "subjectId", "moment"):
            if not isinstance(target.get(key), str) or not target[key].strip():
                raise ValueError(f"target {index} missing non-empty {key}")
        subject_type = target.get("subjectType", "player")
        if subject_type not in {"player", "manager"}:
            raise ValueError(f"target {index} subjectType must be player or manager")
        identity = (subject_type, target["subjectId"])
        if identity in seen:
            raise ValueError(f"duplicate target identity: {identity}")
        seen.add(identity)
        normalized.append({**target, "subjectType": subject_type})
    return normalized

def run_pipeline(targets, asset_root, limit=20, providers=None, discover_fn=discover,
                 contact_sheet_fn=build_contact_sheet, catalog_fn=build_catalog):
    targets = validate_targets(targets)
    root = Path(asset_root).resolve()
    root.mkdir(parents=True, exist_ok=True)
    selected_providers = tuple(providers or (("commons", "openverse")
        if os.environ.get("OPENVERSE_CLIENT_ID") and os.environ.get("OPENVERSE_CLIENT_SECRET")
        else ("commons",)))
    if not selected_providers or any(x not in {"commons", "openverse"} for x in selected_providers):
        raise ValueError("providers must contain commons and/or openverse")
    target_results = []
    for target in targets:
        result = discover_fn(
            target["subjectName"], target["subjectId"], target["moment"],
            target.get("seasonLabel", ""), root, limit, selected_providers,
            target.get("seasonProfileId"), target.get("cardVariantId")
        )
        # Preserve the canonical kind/profile mapping on every staged sidecar.
        for staged in result.get("staged", []):
            metadata_path = Path(staged["metadata"]).resolve()
            if root not in metadata_path.parents:
                raise ValueError("staged metadata path escapes asset root")
            metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
            metadata["assetKind"] = "manager_photo" if target["subjectType"] == "manager" else "player_photo"
            metadata["subject"]["subjectType"] = target["subjectType"]
            metadata["subject"]["seasonProfileId"] = target.get("seasonProfileId")
            metadata["subject"]["cardVariantId"] = target.get("cardVariantId")
            metadata_path.write_text(json.dumps(metadata, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
        target_results.append({
            "subjectId": target["subjectId"], "subjectType": target["subjectType"],
            "subjectName": target["subjectName"], "moment": target["moment"],
            "candidateCount": len(result.get("staged", [])),
            "foundCount": result.get("found", 0),
            "hardRejectedCount": result.get("hardRejected", 0),
            "providerErrors": result.get("providerErrors", []),
            "downloadErrors": result.get("downloadErrors", []),
            "discoveryReport": str(root / "inbox" / _slug(target["subjectId"]) / "discovery_report.json")
        })
    review_dir = root / "review"
    contact = contact_sheet_fn(root, review_dir / "contact-sheet.jpg")
    catalog = catalog_fn(root)
    catalog_path = root / "artwork_catalog.json"
    catalog_path.write_text(json.dumps(catalog, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    report = {
        "pipelineVersion": "1.0.0",
        "targetCount": len(targets),
        "candidateCount": sum(item["candidateCount"] for item in target_results),
        "providers": list(selected_providers),
        "targets": target_results,
        "contactSheet": contact,
        "catalogPath": str(catalog_path),
        "catalogAssetCount": catalog.get("assetCount", 0),
        "catalogErrorCount": catalog.get("errorCount", 0),
        "approvalGranted": False,
        "finalArtworkProduced": False,
        "humanReviewRequired": True,
        "notes": [
            "All discovered files remain candidates until identity, exact moment, composition and visual quality are reviewed.",
            "This runner does not create segmentation masks, approve assets, or generate final card renditions."
        ]
    }
    report_path = root / "pipeline_report.json"
    report_path.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    return report

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--targets", required=True, type=Path, help="JSON array containing canonical player/manager targets")
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--limit", type=int, default=20, help="Maximum candidates staged per target")
    parser.add_argument("--providers", nargs="+", choices=("commons", "openverse"))
    args = parser.parse_args()
    if not 1 <= args.limit <= 50:
        parser.error("--limit must be between 1 and 50")
    try:
        targets = json.loads(args.targets.read_text(encoding="utf-8"))
        report = run_pipeline(targets, args.asset_root, args.limit, args.providers)
    except Exception as exc:
        parser.error(str(exc))
    print(json.dumps({
        "status": "candidate_library_built_review_required",
        "targetCount": report["targetCount"],
        "candidateCount": report["candidateCount"],
        "catalogAssetCount": report["catalogAssetCount"],
        "contactSheet": report["contactSheet"].get("contactSheet"),
        "report": str(Path(args.asset_root).resolve() / "pipeline_report.json"),
        "approvalGranted": False
    }, indent=2, ensure_ascii=False))
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
