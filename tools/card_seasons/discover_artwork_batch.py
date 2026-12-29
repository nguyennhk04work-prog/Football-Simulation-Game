#!/usr/bin/env python3
"""Run resumable, rate-limited artwork discovery for a player/manager batch."""
import argparse
import hashlib
import json
import sys
import time
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
if str(TOOL_DIR) not in sys.path:
    sys.path.insert(0, str(TOOL_DIR))

from discover_artwork import discover


def _target_key(target):
    canonical = {key: target.get(key) for key in (
        "subjectName", "subjectId", "moment", "seasonLabel", "seasonProfileId", "cardVariantId"
    )}
    canonical["subjectType"] = target.get("subjectType", "player")
    encoded = json.dumps(canonical, sort_keys=True, ensure_ascii=False, separators=(",", ":"))
    return hashlib.sha256(encoded.encode("utf-8")).hexdigest()


def run_batch(targets, asset_root, limit=20, providers=("commons", "openverse"),
              delay_seconds=1.0, resume=False, discover_fn=discover,
              report_path=None, sleep_fn=time.sleep):
    if not isinstance(targets, list):
        raise ValueError("batch input must be a JSON array")
    if not 1 <= limit <= 50:
        raise ValueError("limit must be between 1 and 50")
    if delay_seconds < 0 or delay_seconds > 60:
        raise ValueError("delay_seconds must be between 0 and 60")
    root = Path(asset_root)
    root.mkdir(parents=True, exist_ok=True)
    report_file = Path(report_path) if report_path else root / "batch_discovery_report.json"

    prior = {}
    if resume and report_file.is_file():
        previous = json.loads(report_file.read_text(encoding="utf-8"))
        for item in previous.get("results", []):
            fingerprint = item.get("targetFingerprint")
            if "error" not in item and fingerprint:
                prior[fingerprint] = item

    results = []
    seen_identities = set()
    for index, target in enumerate(targets):
        if not isinstance(target, dict):
            results.append({"index": index, "error": "target must be a JSON object"})
            continue
        required = ("subjectName", "subjectId", "moment")
        missing = [key for key in required if not isinstance(target.get(key), str) or not target[key].strip()]
        if missing:
            results.append({"index": index, "subjectId": target.get("subjectId"),
                            "error": "missing required fields: " + ", ".join(missing)})
            continue
        subject_type = target.get("subjectType", "player")
        if subject_type not in {"player", "manager"}:
            results.append({"index": index, "subjectId": target["subjectId"],
                            "error": "subjectType must be player or manager"})
            continue
        identity = (subject_type, target["subjectId"])
        if identity in seen_identities:
            results.append({"index": index, "subjectId": target["subjectId"],
                            "error": "duplicate canonical subject identity in batch"})
            continue
        seen_identities.add(identity)
        fingerprint = _target_key(target)
        if fingerprint in prior:
            results.append({**prior[fingerprint], "resumed": True})
            continue
        try:
            result = discover_fn(
                target["subjectName"], target["subjectId"], target["moment"],
                target.get("seasonLabel", ""), root, limit, tuple(providers),
                target.get("seasonProfileId"), target.get("cardVariantId"),
            )
            for item in result.get("staged", []):
                metadata_path = Path(item["metadata"]).resolve()
                if root.resolve() not in metadata_path.parents:
                    raise ValueError("staged metadata path escapes asset root")
                metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
                metadata["assetKind"] = "manager_photo" if subject_type == "manager" else "player_photo"
                metadata["subject"]["subjectType"] = subject_type
                metadata["subject"]["seasonProfileId"] = target.get("seasonProfileId")
                metadata["subject"]["cardVariantId"] = target.get("cardVariantId")
                metadata_path.write_text(json.dumps(metadata, indent=2, ensure_ascii=False), encoding="utf-8")
            result["subjectType"] = subject_type
            result["subjectId"] = target["subjectId"]
            result["subjectName"] = target["subjectName"]
            result["moment"] = target["moment"]
            result["seasonLabel"] = target.get("seasonLabel", "")
            result["seasonProfileId"] = target.get("seasonProfileId")
            result["cardVariantId"] = target.get("cardVariantId")
            result["targetFingerprint"] = fingerprint
            results.append(result)
        except Exception as exc:
            results.append({"index": index, "subjectId": target["subjectId"], "subjectType": subject_type,
                            "error": str(exc)})
        report_file.parent.mkdir(parents=True, exist_ok=True)
        report_file.write_text(json.dumps({
            "targetCount": len(targets),
            "completedCount": sum("error" not in item for item in results),
            "failedCount": sum("error" in item for item in results),
            "results": results,
            "resumeEnabled": resume,
        }, indent=2, ensure_ascii=False), encoding="utf-8")
        if delay_seconds and index < len(targets) - 1:
            sleep_fn(delay_seconds)

    report = {
        "targetCount": len(targets),
        "completedCount": sum("error" not in item for item in results),
        "failedCount": sum("error" in item for item in results),
        "results": results,
        "resumeEnabled": resume,
    }
    report_file.parent.mkdir(parents=True, exist_ok=True)
    report_file.write_text(json.dumps(report, indent=2, ensure_ascii=False), encoding="utf-8")
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--targets", required=True, type=Path, help="JSON array with subjectName/subjectId/moment")
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--limit", type=int, default=20)
    parser.add_argument("--delay-seconds", type=float, default=1.0,
                        help="pause between target queries to avoid hammering providers (0-60)")
    parser.add_argument("--resume", action="store_true", help="reuse completed targets from the previous batch report")
    parser.add_argument("--providers", nargs="+", choices=("commons", "openverse"), default=("commons", "openverse"))
    args = parser.parse_args()
    if not 1 <= args.limit <= 50:
        parser.error("--limit must be between 1 and 50")
    if not 0 <= args.delay_seconds <= 60:
        parser.error("--delay-seconds must be between 0 and 60")
    targets = json.loads(args.targets.read_text(encoding="utf-8"))
    report = run_batch(targets, args.asset_root, args.limit, tuple(args.providers),
                       args.delay_seconds, args.resume)
    report_path = args.asset_root / "batch_discovery_report.json"
    print(json.dumps({"report": str(report_path), "targetCount": report["targetCount"],
                      "completedCount": report["completedCount"], "failedCount": report["failedCount"],
                      "resumeEnabled": report["resumeEnabled"]}, indent=2))
    return 1 if report["failedCount"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
