#!/usr/bin/env python3
"""Run online artwork discovery for a JSON batch of player/manager card targets."""
import argparse
import datetime
import json
import os
import sys
import tempfile
from pathlib import Path

# Support both direct CLI execution and importlib-based unit tests.
TOOL_DIR = Path(__file__).resolve().parent
if str(TOOL_DIR) not in sys.path:
    sys.path.insert(0, str(TOOL_DIR))

from discover_artwork import discover


def run_batch(targets, asset_root, limit=20, providers=("commons", "openverse")):
    if not isinstance(targets, list):
        raise ValueError("batch input must be a JSON array")
    results = []
    for index, target in enumerate(targets):
        if not isinstance(target, dict):
            results.append({"index": index, "error": "target must be a JSON object"})
            continue
        required = ("subjectName", "subjectId", "moment")
        missing = [key for key in required if not isinstance(target.get(key), str) or not target[key].strip()]
        if missing:
            results.append({"index": index, "error": "missing required fields: " + ", ".join(missing)})
            continue
        subject_type = target.get("subjectType", "player")
        if not isinstance(subject_type, str) or subject_type not in {"player", "manager"}:
            results.append({"index": index, "subjectId": target["subjectId"], "error": "subjectType must be player or manager"})
            continue
        optional_strings = ("seasonLabel", "seasonProfileId", "cardVariantId")
        invalid_optional = [key for key in optional_strings
                            if target.get(key) is not None and not isinstance(target.get(key), str)]
        if invalid_optional:
            results.append({"index": index, "subjectId": target["subjectId"],
                            "error": "optional fields must be strings: " + ", ".join(invalid_optional)})
            continue
        try:
            result = discover(
                target["subjectName"], target["subjectId"], target["moment"],
                target.get("seasonLabel", ""), Path(asset_root), limit,
                tuple(providers), target.get("seasonProfileId"), target.get("cardVariantId"),
            )
            # Preserve actual subject kind. Publish the sidecar update atomically so an
            # interrupted metadata rewrite cannot leave truncated JSON.
            for item in result["staged"]:
                metadata_path = Path(item["metadata"])
                metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
                metadata["assetKind"] = "manager_photo" if subject_type == "manager" else "player_photo"
                metadata["subject"]["subjectType"] = subject_type
                temporary = None
                try:
                    with tempfile.NamedTemporaryFile(
                        mode="w", encoding="utf-8", dir=metadata_path.parent,
                        prefix=f".{metadata_path.name}.", suffix=".tmp", delete=False,
                    ) as stream:
                        temporary = Path(stream.name)
                        stream.write(json.dumps(metadata, indent=2, ensure_ascii=False) + "\n")
                        stream.flush()
                        os.fsync(stream.fileno())
                    os.replace(temporary, metadata_path)
                finally:
                    if temporary is not None:
                        temporary.unlink(missing_ok=True)
            result["subjectType"] = subject_type
            results.append(result)
        except Exception as exc:
            # One target's provider, filesystem or metadata error must not abort later targets.
            results.append({"index": index, "subjectId": target["subjectId"],
                            "subjectType": subject_type, "error": f"target processing failed: {exc}"})
    return {"targetCount": len(targets), "completedCount": sum("error" not in item for item in results),
            "failedCount": sum("error" in item for item in results), "results": results}



def write_batch_report(asset_root, report):
    """Persist each batch run independently; never replace a previous report."""
    report_dir = Path(asset_root) / "reports"
    report_dir.mkdir(parents=True, exist_ok=True)
    run_id = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    report_path = report_dir / f"batch_discovery_report_{run_id}.json"
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(
            mode="w", encoding="utf-8", dir=report_dir,
            prefix=f".{report_path.name}.", suffix=".tmp", delete=False,
        ) as stream:
            temporary = Path(stream.name)
            stream.write(json.dumps(report, indent=2, ensure_ascii=False) + "\n")
            stream.flush()
            os.fsync(stream.fileno())
        # Atomic exclusive publication: no partial report and no replacement on collision.
        os.link(temporary, report_path)
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)
    return report_path

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--targets", required=True, type=Path, help="JSON array with subjectName/subjectId/moment")
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--limit", type=int, default=20)
    parser.add_argument("--providers", nargs="+", choices=("commons", "openverse"), default=("commons", "openverse"))
    args = parser.parse_args()
    if not 1 <= args.limit <= 50:
        parser.error("--limit must be between 1 and 50")
    targets = json.loads(args.targets.read_text(encoding="utf-8"))
    report = run_batch(targets, args.asset_root, args.limit, tuple(args.providers))
    report_path = write_batch_report(args.asset_root, report)
    print(json.dumps({"report": str(report_path), "targetCount": report["targetCount"],
                      "completedCount": report["completedCount"], "failedCount": report["failedCount"]}, indent=2))
    return 1 if report["failedCount"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
