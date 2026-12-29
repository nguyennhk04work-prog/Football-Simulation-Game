#!/usr/bin/env python3
"""Create a conservative candidate metadata sidecar for a processed artwork image."""
import argparse
import hashlib
import io
import json
import re
from pathlib import Path
from PIL import Image

KINDS={"player":"player_photo","manager":"manager_photo","generic":"generic_artwork"}

def digest(path):
    h=hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda:f.read(1024*1024),b""): h.update(chunk)
    return h.hexdigest()

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("--asset-root",type=Path,default=Path("."))
    p.add_argument("--image",type=Path,required=True,help="processed derivative relative to asset root")
    p.add_argument("--asset-id",required=True)
    p.add_argument("--revision",type=int,default=1,help="positive asset revision; increment when the derivative or composition changes")
    p.add_argument("--season-profile-id",help="optional exact PSCIS season-profile mapping")
    p.add_argument("--card-variant-id",help="optional exact Card Variant mapping")
    p.add_argument("--subject-type",choices=KINDS,required=True)
    p.add_argument("--subject-id",required=True)
    p.add_argument("--mode",choices=("isolated_cutout","contextual_group"),default="isolated_cutout")
    p.add_argument("--source-label")
    p.add_argument("--output",type=Path,help="sidecar path; defaults to IMAGE.metadata.json")
    a=p.parse_args()
    if not re.fullmatch(r"[a-z0-9][a-z0-9._-]*",a.asset_id): p.error("asset-id must be lowercase stable identifier")
    if a.revision < 1: p.error("revision must be >= 1")
    root=a.asset_root.resolve()
    image=(root/a.image).resolve() if not a.image.is_absolute() else a.image.resolve()
    if not image.is_relative_to(root) or not image.is_file(): p.error("image must exist inside asset root")
    try:
        # Decode and checksum one immutable byte snapshot so dimensions and digest
        # cannot describe different versions if the file changes during processing.
        image_bytes = image.read_bytes()
        image_checksum = hashlib.sha256(image_bytes).hexdigest()
        with Image.open(io.BytesIO(image_bytes)) as im:
            im.load(); width,height=im.size
            ext=image.suffix.lower().lstrip(".")
            if ext not in {"png","jpg","jpeg","webp","tif","tiff"}: p.error("unsupported image extension")
    except Exception as exc: p.error(f"cannot decode image: {exc}")
    rel=image.relative_to(root).as_posix()
    metadata={
      "schemaVersion":"1.0.0","assetId":a.asset_id,"revision":a.revision,
      "assetKind":KINDS[a.subject_type],
      "subject":{"subjectType":a.subject_type,"subjectId":a.subject_id},
      "file":{"path":rel,"format":ext,"width":width,"height":height,"colorSpace":"unknown","checksumSha256":image_checksum},
      "composition":{"mode":a.mode,"focalPoint":{"x":0.5,"y":0.5},"cropRect":{"x":0,"y":0,"width":1,"height":1}},
      "presentation":{"renditions":[],"backgroundTreatment":"unknown" if a.mode=="isolated_cutout" else "original"},
      "validation":{"sourceIdentityReviewed":False,"momentReviewed":False,"doc095Reviewed":False,"visualQaPassed":False,
                    "primarySubjectDominant":False if a.mode=="contextual_group" else None,
                    "supportingPeopleRelevant":False if a.mode=="contextual_group" else None,
                    "reviewNotes":"Generated automatically as candidate metadata; all human review gates remain open."},
      "status":"candidate"
    }
    # Preserve optional PSCIS mapping when explicitly supplied; never infer it.
    if a.season_profile_id: metadata["subject"]["seasonProfileId"]=a.season_profile_id
    if a.card_variant_id: metadata["subject"]["cardVariantId"]=a.card_variant_id
    # Omit null-valued fields not permitted/needed by the schema.
    if a.mode=="isolated_cutout":
        metadata["validation"].pop("primarySubjectDominant")
        metadata["validation"].pop("supportingPeopleRelevant")
    if a.source_label: metadata["source"]={"sourceLabel":a.source_label}
    output=a.output or Path(str(a.image)+".metadata.json")
    out=(root/output).resolve() if not output.is_absolute() else output.resolve()
    if not out.is_relative_to(root): p.error("metadata output must stay inside asset root")
    if out == image: p.error("metadata output must not overwrite the source image")
    out.parent.mkdir(parents=True,exist_ok=True)
    try:
        # Exclusive creation prevents reruns from replacing human review decisions.
        with out.open("x", encoding="utf-8") as stream:
            stream.write(json.dumps(metadata,indent=2,ensure_ascii=False)+"\n")
    except FileExistsError:
        p.error("metadata output already exists; refusing to overwrite existing sidecar")
    print(json.dumps({"status":"candidate_metadata_created","metadata":out.relative_to(root).as_posix(),
                      "imageSha256":metadata["file"]["checksumSha256"],"revision":metadata["revision"],"humanReviewRequired":True,
                      "automaticApproval":False},indent=2))
    return 0

if __name__=="__main__": raise SystemExit(main())
