#!/usr/bin/env python3
"""Propose a local human-segmentation mask; never approves or applies it.

The image is processed locally by rembg/ONNX Runtime. The selected model is
restricted to local ONNX models; cloud backends are not accepted. Model weights
may be downloaded on first use and cached locally. Once cached, inference is offline.
"""
import argparse
import hashlib
import io
import json
from pathlib import Path

from PIL import Image

ALLOWED_MODELS = {"u2net_human_seg", "u2net", "u2netp", "isnet-general-use"}


def sha256(path):
    digest = hashlib.sha256()
    with Path(path).open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def generate_mask(source_path, output_path, model="u2net_human_seg"):
    source_path, output_path = Path(source_path), Path(output_path)
    if model not in ALLOWED_MODELS:
        raise ValueError("model is not in the local ONNX allowlist")
    if not source_path.is_file():
        raise FileNotFoundError("source image does not exist")
    if source_path.resolve() == output_path.resolve():
        raise ValueError("mask output must not overwrite source")
    from rembg import new_session, remove
    session = new_session(model)
    mask_bytes = remove(source_path.read_bytes(), session=session, only_mask=True)
    with Image.open(io.BytesIO(mask_bytes)) as mask_image:
        mask_image.load()
        mask = mask_image.convert("L")
    with Image.open(source_path) as source_image:
        if mask.size != source_image.size:
            raise ValueError("model mask dimensions differ from source; refusing to resize silently")
    output_path.parent.mkdir(parents=True, exist_ok=True)
    mask.save(output_path, format="PNG")
    return {
        "status": "mask_proposal_only", "model": model,
        "sourceSha256": sha256(source_path), "maskSha256": sha256(output_path),
        "width": mask.width, "height": mask.height,
        "localInference": True, "imageUploaded": False,
        "identityVerified": False, "targetPlayerSelected": False,
        "humanReviewRequired": True, "mayApproveAutomatically": False,
        "outputPath": str(output_path),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--output-mask", type=Path, required=True)
    parser.add_argument("--model", choices=sorted(ALLOWED_MODELS), default="u2net_human_seg")
    args = parser.parse_args()

    if not args.source.is_file():
        parser.error("source image does not exist")
    if args.source.resolve() == args.output_mask.resolve():
        parser.error("mask output must not overwrite source")

    try:
        result = generate_mask(args.source, args.output_mask, args.model)
        print(json.dumps(result, indent=2))
    except Exception as exc:
        parser.error(f"local mask proposal failed: {exc}")


if __name__ == "__main__":
    main()
