# DOC-104 — LOCAL SEGMENTATION MASK PROPOSAL

- Version: 1.0.0
- Status: OPTIONAL LOCAL TOOL — HUMAN REVIEW REQUIRED

## Decision

Use rembg with ONNX Runtime CPU as the first optional local mask-proposal backend. Its documented human segmentation model (`u2net_human_seg`) is suitable for proposing human foreground masks; general-purpose and lightweight models remain selectable for comparison. The tool is not treated as a player identity detector or a guaranteed single-person selector.

SAM 2 is retained as a future interactive refinement candidate rather than the default batch backend: it supports promptable segmentation from user points/boxes, but its PyTorch installation and model footprint are substantially heavier. A human operator must still choose the intended subject. See upstream documentation for rembg models and SAM 2 installation/model behavior.

## Privacy and execution

- Inference is local; source photos are not sent to a cloud API.
- Model weights may need an initial download and are cached locally. After cache is populated, inference can run offline.
- The CLI allowlists local ONNX model names and does not expose rembg's cloud backend.
- Optional dependencies are isolated in `requirements-artwork-ai.txt`; core CI does not download large model weights.

## Safety and quality boundary

The generated mask is a proposal only. It may contain several people, omit parts of a player, include background, or fail around hair, limbs, shadows and overlapping bodies. It cannot establish which person matches the target Player identity or season moment.

For isolated cutout, the operator must select the correct player, refine the mask and review the complete body/edges. If the player is occluded or separation would require reconstruction, reject or request manual review. For contextual groups, retain the photograph and use a reviewed crop; do not use a person mask to erase teammates.

The CLI writes only a grayscale PNG mask and a JSON summary. It does not create an approved card asset, modify the source master, or set approval metadata.

## Usage

```bash
python -m pip install -r tools/card_seasons/requirements-artwork-ai.txt
python tools/card_seasons/propose_artwork_mask.py --source masters/player.jpg --output-mask masks/player-proposal.png
python tools/card_seasons/process_artwork.py --asset-root ./assets isolated_cutout --source masters/player.jpg --mask masks/player-reviewed.png --output derivatives/player.png
```

Do not pass a proposal directly into production. Review/refine it first, then use the existing processor and validator approval gates.

## References

- rembg model list and local ONNX model behavior: https://github.com/danielgatis/rembg
- SAM 2 promptable segmentation, installation and checkpoints: https://github.com/facebookresearch/sam2
