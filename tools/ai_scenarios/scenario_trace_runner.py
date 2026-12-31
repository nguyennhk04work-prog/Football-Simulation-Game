#!/usr/bin/env python3
"""Validate deterministic AI scenario traces for both control modes.

This runner validates recorded decisions; it does not simulate football or
claim behavioral quality. Ground-truth fields are forbidden in actor inputs.
Optional sequential fields validate frame ordering and persistent belief
revision/age continuity when producers provide them.
"""
from __future__ import annotations
import argparse, hashlib, json, math, sys
from pathlib import Path

MODES = {"autonomous_ai_vs_ai", "human_controlled_actor"}
REQUIRED = {"scenario_id", "seed", "mode", "difficulty_level", "actor_inputs", "events"}
FORBIDDEN_INPUT_KEYS = {"world_truth", "hidden_entities", "referee_truth", "full_match_state"}


def find_forbidden_input_keys(value: object, path: str = "actor_inputs") -> list[str]:
    """Find forbidden ground-truth fields at any nesting depth in actor inputs."""
    found: list[str] = []
    if isinstance(value, dict):
        for key, child in value.items():
            child_path = f"{path}.{key}"
            if key in FORBIDDEN_INPUT_KEYS:
                found.append(child_path)
            found.extend(find_forbidden_input_keys(child, child_path))
    elif isinstance(value, list):
        for index, child in enumerate(value):
            found.extend(find_forbidden_input_keys(child, f"{path}[{index}]"))
    return found


def canonical_hash(value: object) -> str:
    payload = json.dumps(value, sort_keys=True, separators=(",", ":"), allow_nan=False)
    return hashlib.sha256(payload.encode("utf-8")).hexdigest()


def validate_scenario(data: dict) -> list[str]:
    errors = []
    missing = REQUIRED - data.keys()
    if missing:
        return [f"missing required fields: {sorted(missing)}"]
    if data["mode"] not in MODES:
        errors.append("unsupported control mode")
    if not isinstance(data["seed"], int) or isinstance(data["seed"], bool) or data["seed"] < 0:
        errors.append("seed must be a non-negative integer")
    if data["difficulty_level"] not in range(1, 9):
        errors.append("difficulty_level must be 1..8")
    if not isinstance(data["actor_inputs"], list) or not isinstance(data["events"], list):
        return errors + ["actor_inputs and events must be arrays"]
    for index, actor in enumerate(data["actor_inputs"]):
        if not isinstance(actor, dict):
            errors.append(f"actor_inputs[{index}] must be an object")
            continue
        forbidden_paths = find_forbidden_input_keys(actor, f"actor_inputs[{index}]")
        for forbidden_path in forbidden_paths:
            errors.append(f"{forbidden_path} leaks hidden state")

    # Exclusive press ownership is a per-frame, per-team invariant. A target
    # may legitimately be pressed again in a later frame after the previous
    # assignment has been reevaluated or released.
    seen_press_targets = set()
    last_frame = -1
    # Per (actor, entity) memory continuity. Older traces without these optional
    # fields remain valid and retain their existing validation behavior.
    last_revision: dict[tuple[object, object], int] = {}
    last_age: dict[tuple[object, object], float] = {}
    for index, event in enumerate(data["events"]):
        if not isinstance(event, dict):
            errors.append(f"events[{index}] must be an object")
            continue
        if event.get("command_accepted") is False and event.get("command_applied") is True:
            errors.append(f"events[{index}] applies a rejected command")
        if event.get("confidence") is not None:
            confidence = event["confidence"]
            if not isinstance(confidence, (int, float)) or isinstance(confidence, bool) or not math.isfinite(confidence) or not 0 <= confidence <= 1:
                errors.append(f"events[{index}] confidence must be finite in [0,1]")
        if event.get("intent") == "PRESS":
            target = event.get("target_entity_id")
            team_id = event.get("team_id")
            raw_frame_id = event.get("frame_index", 0)
            # Invalid frame values are reported by the frame validator above;
            # keep them out of the hash key so malformed input cannot crash validation.
            frame_id = (
                raw_frame_id
                if isinstance(raw_frame_id, int) and not isinstance(raw_frame_id, bool)
                and raw_frame_id >= 0
                else ("invalid-frame", index)
            )
            if target is None:
                errors.append(f"events[{index}] PRESS has no target")
            elif team_id is not None and (
                not isinstance(team_id, int) or isinstance(team_id, bool) or team_id not in (0, 1)
            ):
                errors.append(f"events[{index}] PRESS has invalid team_id")
            else:
                # Older traces omit frame_index/team_id; they retain the
                # original single-frame, single-team duplicate check.
                assignment_key = (frame_id, team_id, target)
                if assignment_key in seen_press_targets:
                    errors.append(
                        f"events[{index}] duplicates exclusive PRESS target {target} "
                        f"for team {team_id} at frame {frame_id}"
                    )
                else:
                    seen_press_targets.add(assignment_key)
        if data["mode"] == "human_controlled_actor" and event.get("actor_control") == "human" and event.get("command_source") == "ai":
            errors.append(f"events[{index}] AI overrides human-owned actor")

        if "frame_index" in event:
            frame = event["frame_index"]
            if not isinstance(frame, int) or isinstance(frame, bool) or frame < 0:
                errors.append(f"events[{index}] frame_index must be a non-negative integer")
            elif frame < last_frame:
                errors.append(f"events[{index}] frame_index moves backwards")
            else:
                last_frame = frame

        has_memory_field = any(k in event for k in ("belief_revision", "belief_age_seconds", "belief_observed_now"))
        if has_memory_field:
            actor_id = event.get("actor_id")
            entity_id = event.get("entity_id")
            if actor_id is None or entity_id is None:
                errors.append(f"events[{index}] belief metadata requires actor_id and entity_id")
                continue
            key = (actor_id, entity_id)
            revision = event.get("belief_revision")
            if revision is not None:
                if not isinstance(revision, int) or isinstance(revision, bool) or revision < 0:
                    errors.append(f"events[{index}] belief_revision must be a non-negative integer")
                elif key in last_revision and revision < last_revision[key]:
                    errors.append(f"events[{index}] belief_revision regresses for actor/entity {key}")
                else:
                    last_revision[key] = revision
            age = event.get("belief_age_seconds")
            observed_now = event.get("belief_observed_now", False)
            if not isinstance(observed_now, bool):
                errors.append(f"events[{index}] belief_observed_now must be boolean")
            if age is not None:
                if not isinstance(age, (int, float)) or isinstance(age, bool) or not math.isfinite(age) or age < 0:
                    errors.append(f"events[{index}] belief_age_seconds must be finite and non-negative")
                else:
                    if observed_now and age > 1e-9:
                        errors.append(f"events[{index}] currently observed belief must have zero age")
                    if key in last_age and not observed_now and age + 1e-9 < last_age[key]:
                        errors.append(f"events[{index}] unobserved belief age decreases for actor/entity {key}")
                    last_age[key] = age

    if data["mode"] == "human_controlled_actor" and data.get("ai_teammates_active") is not True:
        errors.append("AI teammates must remain active in human-controlled mode")
    return errors



def first_divergence(first: dict, second: dict) -> dict | None:
    """Return the earliest event-level difference between paired scenario traces.

    Event order is authoritative: this reports the first index at which the
    recorded decisions differ. It diagnoses traces; it does not score which
    decision is better or infer football quality.
    """
    first_events = first.get("events", [])
    second_events = second.get("events", [])
    common_length = min(len(first_events), len(second_events))
    for index in range(common_length):
        left = first_events[index]
        right = second_events[index]
        if left == right:
            continue
        left_keys = set(left) if isinstance(left, dict) else set()
        right_keys = set(right) if isinstance(right, dict) else set()
        differing_fields = sorted(
            key for key in left_keys | right_keys
            if key not in left_keys or key not in right_keys or left[key] != right[key]
        )
        return {
            "event_index": index,
            "frame_index_first": left.get("frame_index") if isinstance(left, dict) else None,
            "frame_index_second": right.get("frame_index") if isinstance(right, dict) else None,
            "actor_id_first": left.get("actor_id") if isinstance(left, dict) else None,
            "actor_id_second": right.get("actor_id") if isinstance(right, dict) else None,
            "differing_fields": differing_fields,
            "first_event": left,
            "second_event": right,
            "reason": "event_payload_differs",
        }
    if len(first_events) != len(second_events):
        return {
            "event_index": common_length,
            "frame_index_first": None,
            "frame_index_second": None,
            "actor_id_first": None,
            "actor_id_second": None,
            "differing_fields": [],
            "first_event": first_events[common_length] if common_length < len(first_events) else None,
            "second_event": second_events[common_length] if common_length < len(second_events) else None,
            "reason": "event_count_differs",
        }
    return None


def replay_digest(data: dict) -> str:
    # Only deterministic authored inputs and event trace participate.
    return canonical_hash({k: data[k] for k in ("scenario_id", "seed", "mode", "difficulty_level", "actor_inputs", "events")})


def validate_pair(first: dict, second: dict) -> list[str]:
    errors = []
    for key in ("scenario_id", "seed", "difficulty_level", "actor_inputs"):
        if first.get(key) != second.get(key):
            errors.append(f"paired runs differ in {key}")
    if first.get("mode") == second.get("mode"):
        errors.append("paired runs must use different control modes")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace", type=Path)
    parser.add_argument("--paired", type=Path)
    args = parser.parse_args()
    try:
        data = json.loads(args.trace.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(exc, file=sys.stderr)
        return 2
    errors = validate_scenario(data)
    paired = None
    if args.paired:
        try:
            paired = json.loads(args.paired.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError) as exc:
            print(exc, file=sys.stderr)
            return 2
        errors.extend(validate_scenario(paired))
        errors.extend(validate_pair(data, paired))
    if errors:
        print("\\n".join(errors), file=sys.stderr)
        return 1
    print(f"scenario trace PASS sha256={replay_digest(data)}")
    if paired is not None:
        divergence = first_divergence(data, paired)
        if divergence is None:
            print("paired trace: no event-level divergence")
        else:
            print("paired trace first divergence: " + json.dumps(
                divergence, sort_keys=True, separators=(",", ":"), allow_nan=False
            ))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
