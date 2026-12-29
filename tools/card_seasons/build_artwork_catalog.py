#!/usr/bin/env python3
"""Build and query a deterministic read-only index of Card Seasons artwork metadata."""
import argparse
import json
import os
import tempfile
from pathlib import Path


APPROVED_STATES = {"approved_for_prototype", "imported"}


def build_catalog(asset_root):
    root = Path(asset_root).resolve()
    records, errors, seen = [], [], {}
    # Support both legacy directory metadata and sidecars emitted by the writer.
    metadata_paths = set(root.rglob("metadata.json")) | set(root.rglob("*.metadata.json"))
    for metadata_path in sorted(metadata_paths):
        try:
            resolved_metadata = metadata_path.resolve()
            if resolved_metadata != root and root not in resolved_metadata.parents:
                raise ValueError("metadata path escapes asset root")
            data = json.loads(resolved_metadata.read_text(encoding="utf-8"))
            asset_id = data["assetId"]
            if not isinstance(asset_id, str) or not asset_id:
                raise ValueError("assetId must be a non-empty string")
            revision = data.get("revision", 1)
            if isinstance(revision, bool) or not isinstance(revision, int) or revision < 1:
                raise ValueError("revision must be a positive integer")
            asset_key = (asset_id, revision)
            if asset_key in seen:
                errors.append({"path": str(metadata_path), "error": f"duplicate assetId/revision {asset_id}@{revision}; first seen at {seen[asset_key]}"})
                continue
            status = data.get("status", "draft")
            if not isinstance(status, str):
                raise ValueError("status must be a string")
            subject = data["subject"]
            if not isinstance(subject, dict):
                raise ValueError("subject must be an object")
            for field in ("subjectType", "subjectId", "seasonProfileId", "cardVariantId"):
                value = subject.get(field)
                if value is not None and not isinstance(value, str):
                    raise ValueError(f"subject.{field} must be a string")
            file_data = data["file"]
            if not isinstance(file_data, dict) or not isinstance(file_data.get("path"), str):
                raise ValueError("file.path must be a string")
            file_path = (root / file_data["path"]).resolve()
            if file_path != root and root not in file_path.parents:
                raise ValueError("asset file path escapes asset root")
            records.append({
                "assetId": asset_id,
                "revision": revision,
                "assetKind": data.get("assetKind"),
                "subjectType": subject.get("subjectType"),
                "subjectId": subject.get("subjectId"),
                "seasonProfileId": subject.get("seasonProfileId"),
                "cardVariantId": subject.get("cardVariantId"),
                "status": status,
                "metadataPath": metadata_path.relative_to(root).as_posix(),
                "filePath": data["file"]["path"],
                "fileAvailable": file_path.is_file(),
                "renditions": data.get("presentation", {}).get("renditions", []),
                "sourceLabel": data.get("source", {}).get("sourceLabel"),
            })
            seen[asset_key] = str(metadata_path)
        except Exception as exc:
            errors.append({"path": str(metadata_path), "error": str(exc)})
    records.sort(key=lambda item: (item["subjectType"] or "", item["subjectId"] or "",
                                  item["cardVariantId"] or "", item["assetId"], item["revision"]))
    return {"catalogVersion": "1.0.0", "assetRoot": ".", "assetCount": len(records),
            "errorCount": len(errors), "assets": records, "errors": errors}


def write_catalog(catalog, asset_root, output_path):
    """Atomically write a catalog without ever replacing source or metadata files."""
    root = Path(asset_root).resolve()
    output = Path(output_path)
    if output.is_symlink():
        raise ValueError("catalog output must not be a symbolic link")
    destination = output.resolve()
    protected = set()
    # Protect every discovered sidecar, including malformed entries omitted from the index.
    metadata_paths = set(root.rglob("metadata.json")) | set(root.rglob("*.metadata.json"))
    for metadata_path in metadata_paths:
        resolved_metadata = metadata_path.resolve()
        protected.add(resolved_metadata)
        try:
            metadata = json.loads(resolved_metadata.read_text(encoding="utf-8"))
            file_data = metadata.get("file") if isinstance(metadata, dict) else None
            source_path = file_data.get("path") if isinstance(file_data, dict) else None
            if isinstance(source_path, str):
                protected.add((root / source_path).resolve())
        except (OSError, ValueError, json.JSONDecodeError):
            # Even unreadable or malformed metadata remains protected above.
            pass
    for asset in catalog["assets"]:
        protected.add((root / asset["metadataPath"]).resolve())
        protected.add((root / asset["filePath"]).resolve())
    if destination in protected:
        raise ValueError("catalog output must not overwrite an artwork metadata or source file")
    destination.parent.mkdir(parents=True, exist_ok=True)
    payload = json.dumps(catalog, indent=2, ensure_ascii=False) + "\n"
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(
            mode="w", encoding="utf-8", dir=destination.parent, prefix=f".{destination.name}.", suffix=".tmp",
            delete=False,
        ) as stream:
            temporary = Path(stream.name)
            stream.write(payload)
            stream.flush()
            os.fsync(stream.fileno())
        os.replace(temporary, destination)
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)


def search_catalog(catalog, subject_id=None, profile_id=None, variant_id=None, status=None):
    result = catalog["assets"]
    for key, value in (("subjectId", subject_id), ("seasonProfileId", profile_id),
                       ("cardVariantId", variant_id), ("status", status)):
        if value is not None:
            result = [item for item in result if item.get(key) == value]
    return result


def resolve_artwork(catalog, subject_id, profile_id=None, variant_id=None):
    exact = search_catalog(catalog, subject_id, profile_id, variant_id)
    approved = [item for item in exact if item["status"] in APPROVED_STATES and item["fileAvailable"]]
    if approved:
        approved.sort(key=lambda item: (item["status"] != "imported", -item["revision"], item["assetId"]))
        return {"state": "available", "asset": approved[0]}
    # Deliberately do not silently fall back to another player's image or unrelated variant.
    return {"state": "unavailable", "asset": None,
            "reason": "No approved, available artwork matches the exact subject/profile/variant mapping."}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--output", type=Path, default=Path("artwork_assets/artwork_catalog.json"))
    parser.add_argument("--subject-id")
    parser.add_argument("--profile-id")
    parser.add_argument("--variant-id")
    parser.add_argument("--status")
    args = parser.parse_args()
    catalog = build_catalog(args.asset_root)
    if any((args.subject_id, args.profile_id, args.variant_id, args.status)):
        print(json.dumps(search_catalog(catalog, args.subject_id, args.profile_id,
                                        args.variant_id, args.status), indent=2, ensure_ascii=False))
    else:
        write_catalog(catalog, args.asset_root, args.output)
        print(json.dumps({"output": str(args.output), "assetCount": catalog["assetCount"],
                          "errorCount": catalog["errorCount"]}, indent=2))
    return 1 if catalog["errorCount"] else 0


if __name__ == "__main__":
    raise SystemExit(main())
