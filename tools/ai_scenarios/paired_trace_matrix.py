"""Compare matched batches of recorded paired scenario traces.

This is a trace-diagnostics tool only. It does not execute the simulator,
score decisions, or infer which control mode performs better.
"""
from __future__ import annotations

import argparse
import json
from collections import Counter
from pathlib import Path

from scenario_trace_runner import first_divergence, validate_pair, validate_scenario


def load_trace(path: Path) -> dict:
    value = json.loads(path.read_text(encoding="utf-8"))
    if not isinstance(value, dict):
        raise ValueError(f"{path}: trace root must be an object")
    return value


def compare_trace_directories(first_dir: Path, second_dir: Path) -> dict:
    if not first_dir.is_dir() or not second_dir.is_dir():
        raise ValueError("both trace inputs must be directories")
    first_files = {p.name: p for p in first_dir.glob("*.json") if p.is_file()}
    second_files = {p.name: p for p in second_dir.glob("*.json") if p.is_file()}
    if not first_files or not second_files:
        raise ValueError("each directory must contain at least one .json trace")
    if set(first_files) != set(second_files):
        missing_second = sorted(set(first_files) - set(second_files))
        missing_first = sorted(set(second_files) - set(first_files))
        raise ValueError(
            f"trace pairing mismatch; missing_second={missing_second}; "
            f"missing_first={missing_first}"
        )

    pairs = []
    reason_counts = Counter()
    frame_counts = Counter()
    actor_counts = Counter()
    field_counts = Counter()
    identical = 0
    for name in sorted(first_files):
        first = load_trace(first_files[name])
        second = load_trace(second_files[name])
        errors = validate_scenario(first) + validate_scenario(second)
        errors += validate_pair(first, second)
        if errors:
            raise ValueError(f"{name}: " + "; ".join(errors))
        divergence = first_divergence(first, second)
        if divergence is None:
            identical += 1
            status = "identical"
        else:
            status = "divergent"
            reason_counts[divergence["reason"]] += 1
            frame = divergence.get("frame_index_first")
            if frame is None:
                frame = divergence.get("frame_index_second")
            if frame is not None:
                frame_counts[str(frame)] += 1
            actor = divergence.get("actor_id_first")
            if actor is None:
                actor = divergence.get("actor_id_second")
            if actor is not None:
                actor_counts[str(actor)] += 1
            field_counts.update(divergence.get("differing_fields", []))
        pairs.append({
            "file": name,
            "scenario_id": first["scenario_id"],
            "seed": first["seed"],
            "mode_first": first["mode"],
            "mode_second": second["mode"],
            "status": status,
            "first_divergence": divergence,
        })

    total = len(pairs)
    return {
        "schema_version": 1,
        "diagnostic_only": True,
        "interpretation": (
            "Divergence is descriptive only; it does not indicate which "
            "decision is better or whether either trace is more realistic."
        ),
        "pair_count": total,
        "identical_pair_count": identical,
        "divergent_pair_count": total - identical,
        "divergence_reason_counts": dict(sorted(reason_counts.items())),
        "first_divergence_frame_counts": dict(sorted(frame_counts.items())),
        "first_divergence_actor_counts": dict(sorted(actor_counts.items())),
        "differing_field_counts": dict(sorted(field_counts.items())),
        "pairs": pairs,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("first_directory", type=Path)
    parser.add_argument("second_directory", type=Path)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    try:
        report = compare_trace_directories(args.first_directory, args.second_directory)
        rendered = json.dumps(report, sort_keys=True, indent=2, allow_nan=False) + "\n"
        if args.output:
            args.output.write_text(rendered, encoding="utf-8")
        else:
            print(rendered, end="")
    except (OSError, json.JSONDecodeError, ValueError) as exc:
        parser.error(str(exc))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
