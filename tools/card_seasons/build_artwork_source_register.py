#!/usr/bin/env python3
"""Build a source/provenance register for every staged artwork candidate."""
import argparse
import json
from pathlib import Path


def build_source_register(asset_root):
    root = Path(asset_root).resolve()
    records, errors = [], []
    for metadata_path in sorted(root.rglob("metadata.json")):
        try:
            resolved = metadata_path.resolve()
            if root not in resolved.parents:
                raise ValueError("metadata path escapes asset root")
            data = json.loads(resolved.read_text(encoding="utf-8"))
            source = data.get("source", {})
            discovery = data.get("discovery", {})
            file_data = data.get("file", {})
            records.append({
                "assetId": data.get("assetId"),
                "revision": data.get("revision", 1),
                "status": data.get("status", "draft"),
                "subjectType": data.get("subject", {}).get("subjectType"),
                "subjectId": data.get("subject", {}).get("subjectId"),
                "seasonProfileId": data.get("subject", {}).get("seasonProfileId"),
                "cardVariantId": data.get("subject", {}).get("cardVariantId"),
                "compositionMode": data.get("composition", {}).get("mode", "isolated_cutout"),
                "sourceProvider": discovery.get("provider") or source.get("sourceLabel"),
                "sourcePageUrl": source.get("sourceUrl"),
                "imageUrl": discovery.get("imageUrl"),
                "title": discovery.get("title"),
                "photographer": source.get("photographer"),
                "licenseLabel": discovery.get("licenseLabel"),
                "filePath": file_data.get("path"),
                "checksumSha256": file_data.get("checksumSha256"),
                "sourceRecordComplete": bool(source.get("sourceUrl") and
                    (discovery.get("provider") or source.get("sourceLabel"))),
                "humanReviewRequired": data.get("status") not in {"approved_for_prototype", "imported"},
                "approvalGranted": data.get("status") in {"approved_for_prototype", "imported"},
            })
        except Exception as exc:
            errors.append({"metadataPath": str(metadata_path), "error": str(exc)})
    records.sort(key=lambda item: (item.get("subjectType") or "", item.get("subjectId") or "",
                                   item.get("cardVariantId") or "", item.get("assetId") or ""))
    return {
        "registerVersion": "1.0.0",
        "assetCount": len(records),
        "incompleteSourceRecordCount": sum(not item["sourceRecordComplete"] for item in records),
        "candidateCount": sum(item["status"] == "candidate" for item in records),
        "approvedOrImportedCount": sum(item["approvalGranted"] for item in records),
        "errorCount": len(errors),
        "assets": records,
        "errors": errors,
        "note": "This register preserves provenance for traceability. Missing source details are reported, not used as an automatic approval or rejection gate."
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--output", type=Path, default=Path("artwork_assets/source_register.json"))
    args = parser.parse_args()
    report = build_source_register(args.asset_root)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\\n", encoding="utf-8")
    print(json.dumps({key: report[key] for key in (
        "assetCount", "incompleteSourceRecordCount", "candidateCount",
        "approvedOrImportedCount", "errorCount")}, indent=2))
    return 1 if report["errorCount"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
