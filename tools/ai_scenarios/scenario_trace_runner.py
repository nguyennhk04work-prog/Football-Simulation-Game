#!/usr/bin/env python3
"""Validate deterministic AI scenario traces for both control modes.

This runner validates recorded decisions; it does not simulate football or
claim behavioral quality. Ground-truth fields are forbidden in actor inputs.
"""
from __future__ import annotations
import argparse, hashlib, json, math, sys
from pathlib import Path

MODES = {"autonomous_ai_vs_ai", "human_controlled_actor"}
REQUIRED = {"scenario_id", "seed", "mode", "difficulty_level", "actor_inputs", "events"}
FORBIDDEN_INPUT_KEYS = {"world_truth", "hidden_entities", "referee_truth", "full_match_state"}

def canonical_hash(value: object) -> str:
    payload = json.dumps(value, sort_keys=True, separators=(",", ":"), allow_nan=False)
    return hashlib.sha256(payload.encode("utf-8")).hexdigest()

def validate_scenario(data: dict) -> list[str]:
    errors=[]
    missing=REQUIRED-data.keys()
    if missing: return [f"missing required fields: {sorted(missing)}"]
    if data["mode"] not in MODES: errors.append("unsupported control mode")
    if not isinstance(data["seed"], int) or data["seed"] < 0: errors.append("seed must be a non-negative integer")
    if data["difficulty_level"] not in range(1,9): errors.append("difficulty_level must be 1..8")
    if not isinstance(data["actor_inputs"], list) or not isinstance(data["events"], list):
        return errors+["actor_inputs and events must be arrays"]
    for index, actor in enumerate(data["actor_inputs"]):
        if not isinstance(actor,dict): errors.append(f"actor_inputs[{index}] must be an object"); continue
        forbidden=FORBIDDEN_INPUT_KEYS & actor.keys()
        if forbidden: errors.append(f"actor_inputs[{index}] leaks hidden state: {sorted(forbidden)}")
    seen_press_targets=set()
    for index,event in enumerate(data["events"]):
        if not isinstance(event,dict): errors.append(f"events[{index}] must be an object"); continue
        if event.get("command_accepted") is False and event.get("command_applied") is True:
            errors.append(f"events[{index}] applies a rejected command")
        if event.get("confidence") is not None:
            confidence=event["confidence"]
            if not isinstance(confidence,(int,float)) or not math.isfinite(confidence) or not 0 <= confidence <= 1:
                errors.append(f"events[{index}] confidence must be finite in [0,1]")
        if event.get("intent") == "PRESS":
            target=event.get("target_entity_id")
            if target is None: errors.append(f"events[{index}] PRESS has no target")
            elif target in seen_press_targets: errors.append(f"events[{index}] duplicates exclusive PRESS target {target}")
            else: seen_press_targets.add(target)
        if data["mode"] == "human_controlled_actor" and event.get("actor_control") == "human" and event.get("command_source") == "ai":
            errors.append(f"events[{index}] AI overrides human-owned actor")
    if data["mode"] == "human_controlled_actor" and data.get("ai_teammates_active") is not True:
        errors.append("AI teammates must remain active in human-controlled mode")
    return errors

def replay_digest(data: dict) -> str:
    # Only deterministic authored inputs and event trace participate.
    return canonical_hash({k:data[k] for k in ("scenario_id","seed","mode","difficulty_level","actor_inputs","events")})

def validate_pair(first: dict, second: dict) -> list[str]:
    errors=[]
    for key in ("scenario_id","seed","difficulty_level","actor_inputs"):
        if first.get(key)!=second.get(key): errors.append(f"paired runs differ in {key}")
    if first.get("mode")==second.get("mode"): errors.append("paired runs must use different control modes")
    return errors

def main() -> int:
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trace",type=Path)
    parser.add_argument("--paired",type=Path)
    args=parser.parse_args()
    try: data=json.loads(args.trace.read_text(encoding="utf-8"))
    except (OSError,json.JSONDecodeError) as exc: print(exc,file=sys.stderr); return 2
    errors=validate_scenario(data)
    if args.paired:
        try: paired=json.loads(args.paired.read_text(encoding="utf-8"))
        except (OSError,json.JSONDecodeError) as exc: print(exc,file=sys.stderr); return 2
        errors.extend(validate_scenario(paired)); errors.extend(validate_pair(data,paired))
    if errors: print("\n".join(errors),file=sys.stderr); return 1
    print(f"scenario trace PASS sha256={replay_digest(data)}")
    return 0
if __name__=="__main__": raise SystemExit(main())
