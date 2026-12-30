#!/usr/bin/env python3
"""Discover real footballer/manager photographs and stage them for Card Seasons review.

Providers:
- Wikimedia Commons: public MediaWiki API, no key required.
- Openverse: public image index, requires OPENVERSE_CLIENT_ID and
  OPENVERSE_CLIENT_SECRET for OAuth client credentials.

Search results are candidates only. This tool never marks an image approved.
"""
import argparse
import datetime
import hashlib
import json
import os
import re
import tempfile
import sys
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path
from PIL import Image, UnidentifiedImageError
TOOL_DIR = Path(__file__).resolve().parent
if str(TOOL_DIR) not in sys.path:
    sys.path.insert(0, str(TOOL_DIR))

USER_AGENT = "FootballSimulationGame-CardSeasonsArtworkBot/1.0 (personal research prototype)"
MAX_IMAGE_BYTES = 20 * 1024 * 1024
ALLOWED_HOSTS = {"upload.wikimedia.org", "images.unsplash.com", "live.staticflickr.com", "images.pexels.com"}
ALLOWED_HOSTS.update(host.strip().lower() for host in os.environ.get("CARD_SEASONS_ALLOWED_IMAGE_HOSTS", "").split(",") if host.strip())
EXTENSIONS = {"JPEG": ".jpg", "PNG": ".png", "WEBP": ".webp", "TIFF": ".tiff"}


def slug(value):
    value = re.sub(r"[^a-z0-9]+", "-", value.lower()).strip("-")
    return value[:64] or "unknown"


def tokenize(value):
    return {x for x in re.findall(r"[a-z0-9]{2,}", (value or "").lower())}


def build_query(subject_name, moment, season_label=""):
    parts = [subject_name.strip(), moment.strip(), season_label.strip(), "football"]
    return " ".join(part for part in parts if part)


def request_json(url, headers=None, timeout=20):
    request = urllib.request.Request(url, headers={"User-Agent": USER_AGENT, **(headers or {})})
    with urllib.request.urlopen(request, timeout=timeout) as response:
        if response.status != 200:
            raise RuntimeError(f"HTTP {response.status} from {urllib.parse.urlsplit(url).netloc}")
        return json.loads(response.read().decode("utf-8"))


def commons_search(query, limit=20, opener=request_json):
    params = {
        "action": "query", "format": "json", "generator": "search",
        "gsrsearch": f"filetype:bitmap {query}", "gsrnamespace": 6,
        "gsrlimit": min(max(limit, 1), 50), "prop": "imageinfo",
        "iiprop": "url|size|mime|extmetadata",
    }
    url = "https://commons.wikimedia.org/w/api.php?" + urllib.parse.urlencode(params)
    payload = opener(url)
    pages = payload.get("query", {}).get("pages", {})
    results = []
    for page in pages.values():
        info = (page.get("imageinfo") or [{}])[0]
        meta = info.get("extmetadata", {})
        def meta_value(key):
            value = meta.get(key, {}).get("value", "")
            return re.sub(r"<[^>]+>", " ", str(value)).strip()
        image_url = info.get("thumburl") or info.get("url")
        if not image_url:
            continue
        results.append({
            "provider": "wikimedia_commons",
            "title": page.get("title", ""),
            "pageUrl": "https://commons.wikimedia.org/wiki/" + urllib.parse.quote(page.get("title", "").replace(" ", "_")),
            "imageUrl": image_url,
            "width": info.get("width"),
            "height": info.get("height"),
            "mime": info.get("mime"),
            "photographer": meta_value("Artist") or None,
            "license": meta_value("LicenseShortName") or None,
            "description": meta_value("ImageDescription"),
        })
    return results


def openverse_token(opener=request_json):
    client_id = os.environ.get("OPENVERSE_CLIENT_ID")
    client_secret = os.environ.get("OPENVERSE_CLIENT_SECRET")
    if not client_id or not client_secret:
        raise RuntimeError("Openverse needs OPENVERSE_CLIENT_ID and OPENVERSE_CLIENT_SECRET environment variables")
    credentials = urllib.parse.urlencode({
        "grant_type": "client_credentials", "client_id": client_id,
        "client_secret": client_secret,
    }).encode()
    request = urllib.request.Request(
        "https://api.openverse.org/v1/auth_tokens/token/",
        data=credentials,
        headers={"User-Agent": USER_AGENT, "Content-Type": "application/x-www-form-urlencoded"},
        method="POST",
    )
    with urllib.request.urlopen(request, timeout=20) as response:
        return json.loads(response.read().decode("utf-8"))["access_token"]


def openverse_search(query, limit=20, opener=request_json, token_fn=openverse_token):
    token = token_fn()
    params = urllib.parse.urlencode({"q": query, "page_size": min(max(limit, 1), 50), "mature": "false"})
    payload = opener("https://api.openverse.org/v1/images/?" + params, {"Authorization": "Bearer " + token})
    results = []
    for item in payload.get("results", []):
        image_url = item.get("thumbnail") or item.get("url")
        if not image_url:
            continue
        results.append({
            "provider": "openverse",
            "title": item.get("title") or "",
            "pageUrl": item.get("foreign_landing_url") or item.get("detail_url") or "",
            "imageUrl": image_url,
            "width": item.get("width"),
            "height": item.get("height"),
            "mime": item.get("mime_type"),
            "photographer": item.get("creator"),
            "license": item.get("license"),
            "description": item.get("description") or "",
        })
    return results


def candidate_score(item, subject_name, moment):
    target = tokenize(subject_name)
    title = tokenize(item.get("title", "") + " " + item.get("description", ""))
    subject_overlap = len(target & title) / max(1, len(target))
    moment_tokens = tokenize(moment)
    moment_overlap = len(moment_tokens & title) / max(1, len(moment_tokens))
    width, height = item.get("width") or 0, item.get("height") or 0
    resolution = min(1.0, (width * height) / (1600 * 1000)) if width and height else 0.0
    portrait_bonus = 0.08 if width and height and height >= width * 0.85 else 0.0
    # Deliberately heuristic: this cannot establish identity or historical moment.
    score = 0.58 * subject_overlap + 0.27 * moment_overlap + 0.10 * resolution + portrait_bonus
    return round(min(score, 1.0), 4)


def download_image(url, destination, opener=urllib.request.urlopen):
    parsed = urllib.parse.urlsplit(url)
    if parsed.scheme != "https" or not parsed.hostname:
        raise ValueError("image URL must use HTTPS")
    if parsed.hostname.lower() not in ALLOWED_HOSTS:
        raise ValueError(f"image host is not allowlisted: {parsed.hostname}")
    request = urllib.request.Request(url, headers={"User-Agent": USER_AGENT})
    with opener(request, timeout=30) as response:
        final_host = urllib.parse.urlsplit(response.geturl()).hostname
        if final_host not in ALLOWED_HOSTS:
            raise ValueError(f"image host is not allowlisted: {final_host}")
        content_type = response.headers.get("Content-Type", "").split(";")[0].lower()
        if not content_type.startswith("image/"):
            raise ValueError(f"response is not an image: {content_type or 'unknown content type'}")
        data = response.read(MAX_IMAGE_BYTES + 1)
    if len(data) > MAX_IMAGE_BYTES:
        raise ValueError("image exceeds 20 MiB download limit")
    destination.parent.mkdir(parents=True, exist_ok=True)
    created = False
    try:
        # Exclusive creation closes the check-then-write race between concurrent discovery runs.
        with destination.open("xb") as stream:
            created = True
            stream.write(data)
            stream.flush()
            os.fsync(stream.fileno())
        with Image.open(destination) as image:
            image_format = image.format
            width, height = image.size
            image.verify()
        with Image.open(destination) as image:
            image.load()
        if image_format not in EXTENSIONS:
            raise ValueError(f"unsupported decoded image format: {image_format}")
    except FileExistsError:
        # Another run (or a human) owns this path; never remove or replace it.
        raise
    except (OSError, ValueError, UnidentifiedImageError) as exc:
        if created:
            destination.unlink(missing_ok=True)
        raise ValueError(f"downloaded image failed full decode: {exc}") from exc
    return {"format": ("jpg" if image_format == "JPEG" else image_format.lower()), "extension": EXTENSIONS[image_format], "width": width, "height": height,
            "sha256": hashlib.sha256(data).hexdigest(), "bytes": len(data)}




def write_json_exclusive(destination, payload):
    """Atomically publish JSON without replacing a concurrent or pre-existing sidecar."""
    destination = Path(destination)
    destination.parent.mkdir(parents=True, exist_ok=True)
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(
            mode="w", encoding="utf-8", dir=destination.parent,
            prefix=f".{destination.name}.", suffix=".tmp", delete=False,
        ) as stream:
            temporary = Path(stream.name)
            stream.write(json.dumps(payload, indent=2, ensure_ascii=False) + "\n")
            stream.flush()
            os.fsync(stream.fileno())
        # Hard-link creation is atomic and fails if destination already exists.
        os.link(temporary, destination)
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)


def discover(subject_name, subject_id, moment, season_label, asset_root, limit=20,
             providers=("commons", "openverse"), season_profile_id=None, card_variant_id=None,
             commons_fn=commons_search, openverse_fn=openverse_search):
    query = build_query(subject_name, moment, season_label)
    from rank_artwork_candidates import rank_candidate, build_query_variants
    query_variants = build_query_variants(subject_name, moment, season_label)
    found, provider_errors = [], []
    for provider in providers:
        for search_query in query_variants:
            try:
                if provider == "commons":
                    found.extend(commons_fn(search_query, limit))
                elif provider == "openverse":
                    found.extend(openverse_fn(search_query, limit))
                else:
                    provider_errors.append(f"unknown provider: {provider}")
            except Exception as exc:
                provider_errors.append(f"{provider} [{search_query}]: {exc}")
    unique, seen = [], set()
    for item in found:
        key = item.get("imageUrl")
        if key and key not in seen:
            seen.add(key)
            rank = rank_candidate(item, subject_name, moment)
            item["score"] = rank["score"]
            item["hardReject"] = rank["hardReject"]
            item["hardRejectReasons"] = rank["hardRejectReasons"]
            item["rankingSignals"] = rank["signals"]
            unique.append(item)
    unique.sort(key=lambda item: (\n        item.get("hardReject", False),\n        -item.get("rankingSignals", {}).get("semanticPriority", 0.0),\n        -item.get("rankingSignals", {}).get("subjectTextMatch", 0.0),\n        -item.get("rankingSignals", {}).get("momentTextMatch", 0.0),\n        -item["score"],\n        str(item.get("title", "")),\n    ))
    staged, download_errors, skipped_existing = [], [], []
    batch = slug(subject_id)
    for index, item in enumerate([x for x in unique if not x.get('hardReject')][:limit], 1):
        candidate_id = f"{batch}-{index:03d}-{hashlib.sha1(item['imageUrl'].encode()).hexdigest()[:8]}"
        ext = Path(urllib.parse.urlsplit(item["imageUrl"]).path).suffix.lower()
        if ext not in {".jpg", ".jpeg", ".png", ".webp", ".tif", ".tiff"}:
            ext = ".img"
        candidate_dir = asset_root / "inbox" / batch / candidate_id
        image_path = candidate_dir / ("original" + ext)
        metadata_path = candidate_dir / "metadata.json"
        # A prior metadata sidecar may contain human review or approval decisions.
        # Never overwrite an existing candidate record or its source image on rerun.
        if metadata_path.exists() or image_path.exists():
            skipped_existing.append({
                "assetId": candidate_id,
                "metadata": str(metadata_path) if metadata_path.exists() else None,
                "reason": "candidate metadata or source image already exists; manual review/provenance preserved",
            })
            continue
        owned_image_path = None
        try:
            facts = download_image(item["imageUrl"], image_path)
            owned_image_path = image_path
            if image_path.suffix == ".img":
                renamed = image_path.with_suffix(facts["extension"])
                # Do not let a concurrent run replace a file at the decoded extension.
                os.link(image_path, renamed)
                image_path.unlink()
                image_path = renamed
                owned_image_path = image_path
            relative_path = image_path.relative_to(asset_root).as_posix()
            metadata = {
                "schemaVersion": "1.0.0",
                "assetId": candidate_id,
                "revision": 1,
                "assetKind": "player_photo",
                "subject": {"subjectType": "player", "subjectId": subject_id,
                            "seasonProfileId": season_profile_id, "cardVariantId": card_variant_id},
                "source": {"sourceUrl": item.get("pageUrl") or item["imageUrl"],
                           "sourceLabel": item.get("provider"),
                           "photographer": item.get("photographer"),
                           "capturedAt": None,
                           "notes": "Automatically discovered candidate; verify identity and exact moment against DOC-095."},
                "file": {"path": relative_path, "format": facts["format"], "width": facts["width"],
                         "height": facts["height"], "colorSpace": "unknown", "checksumSha256": facts["sha256"]},
                "composition": {"aspectRatio": facts["width"] / facts["height"],
                                "focalPoint": {"x": 0.5, "y": 0.38},
                                "cropRect": {"x": 0, "y": 0, "width": 1, "height": 1}},
                "presentation": {"renditions": [], "backgroundTreatment": "original"},
                "validation": {"sourceIdentityReviewed": False, "momentReviewed": False,
                               "doc095Reviewed": False, "visualQaPassed": False, "reviewNotes": None},
                "status": "candidate",
                "discovery": {"provider": item.get("provider"), "query": query,
                              "candidateScore": item["score"], "hardReject": item.get("hardReject", False),
                              "hardRejectReasons": item.get("hardRejectReasons"),
                              "rankingSignals": item.get("rankingSignals"), "title": item.get("title"),
                              "description": item.get("description"), "licenseLabel": item.get("license")}
            }
            candidate_dir.mkdir(parents=True, exist_ok=True)
            write_json_exclusive(metadata_path, metadata)
            staged.append({"assetId": candidate_id, "path": relative_path, "metadata": str(metadata_path),
                           "score": item["score"], "title": item.get("title"), "provider": item.get("provider")})
        except Exception as exc:
            download_errors.append({"title": item.get("title"), "url": item.get("imageUrl"), "error": str(exc)})
            if owned_image_path is not None:
                owned_image_path.unlink(missing_ok=True)
    report = {"query": query, "subject": subject_name, "moment": moment, "found": len(unique),
              "hardRejected": sum(1 for x in unique if x.get("hardReject")), "queryVariants": query_variants,
              "staged": staged, "skippedExisting": skipped_existing,
              "providerErrors": provider_errors, "downloadErrors": download_errors,
              "note": "Scores are search heuristics only. Candidate status is never auto-approved; verify identity and exact moment."}
    run_id = datetime.datetime.now(datetime.timezone.utc).strftime("%Y%m%dT%H%M%S%fZ")
    report_path = asset_root / "inbox" / batch / "reports" / f"discovery_report_{run_id}.json"
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    report["reportPath"] = str(report_path)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--subject", required=True, help="Player or manager display name")
    parser.add_argument("--subject-id", required=True, help="Canonical PSCIS subject ID")
    parser.add_argument("--moment", required=True, help="Specific match, tournament, season or iconic moment")
    parser.add_argument("--season-label", default="")
    parser.add_argument("--season-profile-id")
    parser.add_argument("--card-variant-id")
    parser.add_argument("--asset-root", type=Path, default=Path("artwork_assets"))
    parser.add_argument("--limit", type=int, default=20)
    parser.add_argument("--providers", nargs="+", choices=("commons", "openverse"), default=("commons", "openverse"))
    args = parser.parse_args()
    if not 1 <= args.limit <= 50:
        parser.error("--limit must be between 1 and 50")
    report = discover(args.subject, args.subject_id, args.moment, args.season_label, args.asset_root,
                      args.limit, tuple(args.providers), args.season_profile_id, args.card_variant_id)
    print(json.dumps(report, indent=2, ensure_ascii=False))
    return 0 if report["staged"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
