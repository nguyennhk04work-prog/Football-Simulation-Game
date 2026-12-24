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
        from rembg import new_session, remove
    except ImportError:
        parser.error('optional dependency missing; install with: pip install -r tools/card_seasons/requirements-artwork-ai.txt')

    try:
        session = new_session(args.model)
        source_bytes = args.source.read_bytes()
        # only_mask requests a matte, not a finished card or synthesized image.
        mask_bytes = remove(source_bytes, session=session, only_mask=True)
        with Image.open(io.BytesIO(mask_bytes)) as mask_image:
            mask_image.load()
            mask = mask_image.convert("L")
        with Image.open(args.source) as source_image:
            if mask.size != source_image.size:
                parser.error("model mask dimensions differ from source; refusing to resize silently")
        args.output_mask.parent.mkdir(parents=True, exist_ok=True)
        mask.save(args.output_mask, format="PNG")
        print(json.dumps({
            "status": "mask_proposal_only",
            "model": args.model,
            "sourceSha256": sha256(args.source),
            "maskSha256": sha256(args.output_mask),
            "width": mask.width,
            "height": mask.height,
            "localInference": True,
            "imageUploaded": False,
            "identityVerified": False,
            "targetPlayerSelected": False,
            "humanReviewRequired": True,
            "mayApproveAutomatically": False
        }, indent=2))
    except Exception as exc:
        parser.error(f"local mask proposal failed: {exc}")


if __name__ == "__main__":
    main()
