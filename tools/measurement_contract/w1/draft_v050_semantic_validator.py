"""Draft-only semantic guards for AUD-002 W1 schema v0.5.0.

Intentionally not imported by the production v0.4.0 CLI/validator.
Checks only unambiguous identity, reference, actor-consistency and event-time rules.
Does not decide visibility eligibility, cue taxonomy, response timeout, reachability,
reception lifecycle, outcome scoring or denominator semantics.
"""
from __future__ import annotations

from datetime import datetime
from typing import Any


def _parse_time(value: Any):
    if not isinstance(value, str):
        return None
    try:
        parsed = datetime.fromisoformat(value.replace("Z", "+00:00"))
    except ValueError:
        return None
    # RFC 3339 timestamps must identify an offset. Treating a naive timestamp
    # as local time would make cross-source chronology dependent on machine locale.
    return parsed if parsed.tzinfo is not None and parsed.utcoffset() is not None else None


def validate_v050_extensions(doc: dict[str, Any]) -> list[str]:
    """Return stable error codes for typed v0.5 draft extension integrity."""
    errors: list[str] = []
    extensions = doc.get("extensions", {})

    def duplicate_ids(records: Any, key: str, code: str, namespace: str):
        seen: set[str] = set()
        for record in records or []:
            value = record.get(key) if isinstance(record, dict) else None
            if not isinstance(value, str) or not value.strip():
                errors.append(f"V050_EMPTY_PRIMARY_ID:{namespace}.{key}")
            elif value in seen:
                errors.append(f"{code}:{namespace}:{value}")
            else:
                seen.add(value)

    event_records = [x for x in doc.get("events", []) if isinstance(x, dict)]
    observation_records = [x for x in doc.get("observations", []) if isinstance(x, dict)]
    opportunity_records = [x for x in doc.get("opportunities", []) if isinstance(x, dict)]
    annotation_records = [x for x in doc.get("annotations", []) if isinstance(x, dict)]

    # Lookup maps below must never silently collapse duplicate primary IDs.
    duplicate_ids(event_records, "event_id", "V050_DUPLICATE_EVENT_ID", "events")
    duplicate_ids(observation_records, "observation_id", "V050_DUPLICATE_OBSERVATION_ID", "observations")
    duplicate_ids(opportunity_records, "opportunity_id", "V050_DUPLICATE_OPPORTUNITY_ID", "opportunities")
    duplicate_ids(annotation_records, "annotation_id", "V050_DUPLICATE_ANNOTATION_ID", "annotations")

    # Envelope identity checks are independent of whether optional draft
    # extensions are present or structurally valid.
    if not isinstance(extensions, dict):
        return errors

    events = {x.get("event_id"): x for x in event_records if x.get("event_id")}
    observations = {x.get("observation_id"): x for x in observation_records if x.get("observation_id")}
    opportunities = {x.get("opportunity_id"): x for x in opportunity_records if x.get("opportunity_id")}
    annotations = {x.get("annotation_id"): x for x in annotation_records if x.get("annotation_id")}
    actor_id = doc.get("actor", {}).get("actor_id")
    event_times = {key: _parse_time(value.get("timestamp")) for key, value in events.items()}
    for event_id, event in events.items():
        if event.get("timestamp") is not None and event_times[event_id] is None:
            errors.append(f"V050_INVALID_EVENT_TIMESTAMP:{event_id}")

    # Source event identity is namespaced: identical source_event_id values
    # from different producers are not assumed to describe the same event.
    seen_source_keys: set[tuple[str, str]] = set()
    for event in event_records:
        source_system_id = event.get("source_system_id")
        source_event_id = event.get("source_event_id")
        if (source_system_id is None) != (source_event_id is None):
            errors.append(
                f"V050_INCOMPLETE_SOURCE_EVENT_IDENTITY:{event.get('event_id')}:"
                f"{source_system_id}:{source_event_id}"
            )
            continue
        if source_system_id is not None:
            if not isinstance(source_system_id, str) or not source_system_id.strip() or not isinstance(source_event_id, str) or not source_event_id.strip():
                errors.append(f"V050_INVALID_SOURCE_EVENT_IDENTITY:{event.get('event_id')}")
                continue
            source_key = (source_system_id, source_event_id)
            if source_key in seen_source_keys:
                errors.append(f"V050_DUPLICATE_SOURCE_EVENT_IDENTITY:{source_system_id}:{source_event_id}")
            seen_source_keys.add(source_key)

    def event_ref(ref: Any, code: str, owner: str):
        if ref not in events:
            errors.append(f"{code}:{owner}:{ref}")
            return None
        return events[ref]

    def evidence_refs(refs: Any, anchor_event_id: Any, code: str, owner: str):
        anchor = event_times.get(anchor_event_id)
        for ref in refs or []:
            if ref not in events and ref not in observations:
                errors.append(f"{code}:{owner}:{ref}")
                continue
            evidence_event_id = ref if ref in events else observations[ref].get("event_id")
            evidence_time = event_times.get(evidence_event_id)
            if evidence_time is None:
                errors.append(f"V050_EVIDENCE_EVENT_UNRESOLVED:{owner}:{ref}:{evidence_event_id}")
            elif anchor is not None and evidence_time > anchor:
                errors.append(f"V050_HINDSIGHT_EVIDENCE:{owner}:{ref}:{anchor_event_id}")

    for namespace in ("ATTR_ATTACK_05", "ATTR_DEF_01"):
        ext = extensions.get(namespace)
        if not isinstance(ext, dict):
            continue
        duplicate_ids(ext.get("actor_view"), "actor_view_id", "V050_DUPLICATE_ACTOR_VIEW_ID", namespace)
        duplicate_ids(ext.get("cue_windows"), "cue_id", "V050_DUPLICATE_CUE_ID", namespace)
        duplicate_ids(ext.get("detection_responses"), "response_id", "V050_DUPLICATE_DETECTION_RESPONSE_ID", namespace)
        duplicate_ids(ext.get("decision_responses"), "decision_id", "V050_DUPLICATE_DECISION_ID", namespace)
        duplicate_ids(ext.get("non_cue_opportunities"), "non_cue_opportunity_id", "V050_DUPLICATE_NON_CUE_ID", namespace)
        views = {x.get("actor_view_id"): x for x in ext.get("actor_view", []) if x.get("actor_view_id")}
        cues = {x.get("cue_id"): x for x in ext.get("cue_windows", []) if x.get("cue_id")}
        non_cues = {x.get("non_cue_opportunity_id"): x for x in ext.get("non_cue_opportunities", []) if x.get("non_cue_opportunity_id")}

        for view in ext.get("actor_view", []):
            vid = view.get("actor_view_id", "<missing>")
            if view.get("actor_id") != actor_id:
                errors.append(f"V050_ACTOR_VIEW_ACTOR_MISMATCH:{namespace}:{vid}")
            event_ref(view.get("event_id"), "V050_DANGLING_ACTOR_VIEW_EVENT", f"{namespace}:{vid}")
            evidence_refs(view.get("evidence_refs"), view.get("event_id"), "V050_DANGLING_ACTOR_VIEW_EVIDENCE", f"{namespace}:{vid}")

        for cue in ext.get("cue_windows", []):
            cid = cue.get("cue_id", "<missing>")
            if cue.get("actor_id") != actor_id:
                errors.append(f"V050_CUE_ACTOR_MISMATCH:{namespace}:{cid}")
            event_ref(cue.get("onset_event_id"), "V050_DANGLING_CUE_ONSET", f"{namespace}:{cid}")
            if cue.get("closure_event_id"):
                event_ref(cue.get("closure_event_id"), "V050_DANGLING_CUE_CLOSURE", f"{namespace}:{cid}")
                onset_time = event_times.get(cue.get("onset_event_id"))
                closure_time = event_times.get(cue.get("closure_event_id"))
                if onset_time is not None and closure_time is not None and closure_time < onset_time:
                    errors.append(f"V050_CUE_CLOSURE_PRECEDES_ONSET:{namespace}:{cid}")
            view = views.get(cue.get("actor_view_ref"))
            if view is None:
                errors.append(f"V050_DANGLING_CUE_ACTOR_VIEW:{namespace}:{cid}:{cue.get('actor_view_ref')}")
            elif view.get("actor_id") != cue.get("actor_id"):
                errors.append(f"V050_CUE_VIEW_ACTOR_MISMATCH:{namespace}:{cid}")
            evidence_refs(cue.get("evidence_refs"), cue.get("onset_event_id"), "V050_DANGLING_CUE_EVIDENCE", f"{namespace}:{cid}")

        for item in ext.get("non_cue_opportunities", []):
            nid = item.get("non_cue_opportunity_id", "<missing>")
            if item.get("actor_id") != actor_id:
                errors.append(f"V050_NON_CUE_ACTOR_MISMATCH:{namespace}:{nid}")
            event_ref(item.get("event_id"), "V050_DANGLING_NON_CUE_EVENT", f"{namespace}:{nid}")
            evidence_refs(item.get("evidence_refs"), item.get("event_id"), "V050_DANGLING_NON_CUE_EVIDENCE", f"{namespace}:{nid}")

        for response in ext.get("detection_responses", []):
            rid = response.get("response_id", "<missing>")
            if response.get("actor_id") != actor_id:
                errors.append(f"V050_DETECTION_ACTOR_MISMATCH:{namespace}:{rid}")
            cue_id, non_cue_id = response.get("cue_id"), response.get("non_cue_opportunity_id")
            if cue_id:
                cue = cues.get(cue_id)
                if cue is None:
                    errors.append(f"V050_DANGLING_DETECTION_CUE:{namespace}:{rid}:{cue_id}")
                elif cue.get("actor_id") != response.get("actor_id"):
                    errors.append(f"V050_DETECTION_CUE_ACTOR_MISMATCH:{namespace}:{rid}")
                anchor_id = response.get("detection_event_id")
                if anchor_id:
                    event_ref(anchor_id, "V050_DANGLING_DETECTION_EVENT", f"{namespace}:{rid}")
                    onset_time = event_times.get(cue.get("onset_event_id")) if cue else None
                    detection_time = event_times.get(anchor_id)
                    if onset_time is not None and detection_time is not None and detection_time < onset_time:
                        errors.append(f"V050_DETECTION_PRECEDES_CUE:{namespace}:{rid}")
                    closure_time = event_times.get(cue.get("closure_event_id")) if cue else None
                    if closure_time is not None and detection_time is not None and detection_time > closure_time:
                        errors.append(f"V050_DETECTION_AFTER_CUE_CLOSURE:{namespace}:{rid}")
            elif non_cue_id:
                non_cue = non_cues.get(non_cue_id)
                if non_cue is None:
                    errors.append(f"V050_DANGLING_DETECTION_NON_CUE:{namespace}:{rid}:{non_cue_id}")
                elif non_cue.get("actor_id") != response.get("actor_id"):
                    errors.append(f"V050_DETECTION_NON_CUE_ACTOR_MISMATCH:{namespace}:{rid}")
                if response.get("detection_event_id"):
                    event_ref(response.get("detection_event_id"), "V050_DANGLING_DETECTION_EVENT", f"{namespace}:{rid}")
                    opportunity_time = event_times.get(non_cue.get("event_id")) if non_cue else None
                    detection_time = event_times.get(response.get("detection_event_id"))
                    if opportunity_time is not None and detection_time is not None and detection_time < opportunity_time:
                        errors.append(f"V050_DETECTION_PRECEDES_NON_CUE_OPPORTUNITY:{namespace}:{rid}")
            evidence_refs(response.get("evidence_refs"), response.get("detection_event_id"), "V050_DANGLING_DETECTION_EVIDENCE", f"{namespace}:{rid}")

        for decision in ext.get("decision_responses", []):
            did = decision.get("decision_id", "<missing>")
            if decision.get("actor_id") != actor_id:
                errors.append(f"V050_DECISION_ACTOR_MISMATCH:{namespace}:{did}")
            cue = cues.get(decision.get("cue_id"))
            if cue is None:
                errors.append(f"V050_DANGLING_DECISION_CUE:{namespace}:{did}:{decision.get('cue_id')}")
            elif cue.get("actor_id") != decision.get("actor_id"):
                errors.append(f"V050_DECISION_CUE_ACTOR_MISMATCH:{namespace}:{did}")
            event_ref(decision.get("decision_event_id"), "V050_DANGLING_DECISION_EVENT", f"{namespace}:{did}")
            if cue and decision.get("decision_event_id"):
                onset_time = event_times.get(cue.get("onset_event_id"))
                decision_time = event_times.get(decision.get("decision_event_id"))
                if onset_time is not None and decision_time is not None and decision_time < onset_time:
                    errors.append(f"V050_DECISION_PRECEDES_CUE:{namespace}:{did}")
                closure_time = event_times.get(cue.get("closure_event_id")) if cue else None
                if closure_time is not None and decision_time is not None and decision_time > closure_time:
                    errors.append(f"V050_DECISION_AFTER_CUE_CLOSURE:{namespace}:{did}")
            evidence_refs(decision.get("evidence_refs"), decision.get("decision_event_id"), "V050_DANGLING_DECISION_EVIDENCE", f"{namespace}:{did}")

    shared = extensions.get("shared_first_touch")
    if isinstance(shared, dict):
        track = shared.get("reception_track_id", "<missing>")
        opid = shared.get("opportunity_id")
        contact_state = shared.get("contact_state")
        terminal_id = shared.get("reception_terminal_event_id")
        terminal = event_ref(terminal_id, "V050_DANGLING_RECEPTION_TERMINAL_EVENT", track)

        reachability_ref = shared.get("reachability_adjudication_ref")
        reachability = annotations.get(reachability_ref)
        if reachability is None:
            errors.append(f"V050_DANGLING_REACHABILITY_ADJUDICATION:{track}:{reachability_ref}")
        elif reachability.get("target_id") != opid:
            errors.append(f"V050_REACHABILITY_ADJUDICATION_WRONG_OPPORTUNITY:{track}:{reachability_ref}")
        else:
            window = reachability.get("evidence_window", {})
            start_event_id, end_event_id = window.get("start_event_id"), window.get("end_event_id")
            start_event = event_ref(start_event_id, "V050_DANGLING_REACHABILITY_EVIDENCE_START", track)
            end_event = event_ref(end_event_id, "V050_DANGLING_REACHABILITY_EVIDENCE_END", track)
            start_time, end_time = event_times.get(start_event_id), event_times.get(end_event_id)
            if start_event and end_event and start_time is not None and end_time is not None and end_time < start_time:
                errors.append(f"V050_REACHABILITY_EVIDENCE_WINDOW_REVERSED:{track}:{reachability_ref}")

        if opid not in opportunities:
            errors.append(f"V050_DANGLING_RECEPTION_OPPORTUNITY:{track}:{opid}")
        elif sum(1 for item in opportunity_records if item.get("opportunity_id") == opid) != 1:
            errors.append(f"V050_NON_UNIQUE_RECEPTION_OPPORTUNITY:{track}:{opid}")
        else:
            canonical_opportunity = opportunities[opid]
            seen_memberships: set[tuple[Any, ...]] = set()
            for membership in canonical_opportunity.get("denominator_memberships", []):
                if not isinstance(membership, dict):
                    continue
                signature = (membership.get("denominator_id"), membership.get("denominator_scope"),
                             membership.get("endpoint_id"), membership.get("estimand_id"))
                if signature in seen_memberships:
                    errors.append(f"V050_DUPLICATE_RECEPTION_DENOMINATOR_MEMBERSHIP:{track}:{signature[0]}:{signature[1]}")
                seen_memberships.add(signature)

        first_contact_id = shared.get("first_contact_event_id")
        first_contact = None
        if contact_state == "CONTACTED":
            first_contact = event_ref(first_contact_id, "V050_DANGLING_FIRST_CONTACT_EVENT", track)
            if terminal_id != first_contact_id:
                errors.append(f"V050_TERMINAL_EVENT_NOT_FIRST_CONTACT:{track}:{terminal_id}:{first_contact_id}")
            if first_contact and first_contact.get("actor_id") not in (None, actor_id):
                errors.append(f"V050_FIRST_CONTACT_ACTOR_MISMATCH:{track}")
        elif contact_state in ("NO_PLAYER_CONTACT", "UNRESOLVED"):
            if first_contact_id is not None:
                errors.append(f"V050_NON_CONTACT_STATE_HAS_FIRST_CONTACT:{track}:{contact_state}")
            if shared.get("contact_observation_refs"):
                errors.append(f"V050_NON_CONTACT_STATE_HAS_CONTACT_OBSERVATIONS:{track}:{contact_state}")
            if shared.get("post_contact_observation_refs"):
                errors.append(f"V050_NON_CONTACT_STATE_HAS_POST_CONTACT_OBSERVATIONS:{track}:{contact_state}")
            if contact_state == "NO_PLAYER_CONTACT" and terminal and terminal.get("actor_id") == actor_id:
                errors.append(f"V050_NO_PLAYER_CONTACT_TERMINAL_ATTRIBUTED_TO_EVALUATED_ACTOR:{track}")
        else:
            errors.append(f"V050_INVALID_CONTACT_STATE:{track}:{contact_state}")

        dedup_ref = shared.get("deduplication_assertion_ref")
        dedup_assertion = annotations.get(dedup_ref)
        if dedup_assertion is None:
            errors.append(f"V050_DANGLING_DEDUPLICATION_ASSERTION:{track}:{dedup_ref}")
        elif dedup_assertion.get("target_id") != terminal_id:
            errors.append(f"V050_DEDUPLICATION_ASSERTION_WRONG_EVENT:{track}:{dedup_ref}")
        else:
            dedup_window = dedup_assertion.get("evidence_window", {})
            dedup_start_id, dedup_end_id = dedup_window.get("start_event_id"), dedup_window.get("end_event_id")
            dedup_start = event_ref(dedup_start_id, "V050_DANGLING_DEDUPLICATION_EVIDENCE_START", track)
            dedup_end = event_ref(dedup_end_id, "V050_DANGLING_DEDUPLICATION_EVIDENCE_END", track)
            dedup_start_time, dedup_end_time = event_times.get(dedup_start_id), event_times.get(dedup_end_id)
            if dedup_start and dedup_end and dedup_start_time is not None and dedup_end_time is not None and dedup_end_time < dedup_start_time:
                errors.append(f"V050_DEDUPLICATION_EVIDENCE_WINDOW_REVERSED:{track}:{dedup_ref}")

        phase_groups = ("incoming_state_observation_refs", "contact_observation_refs", "post_contact_observation_refs")
        phase_owner: dict[str, str] = {}
        for group in phase_groups:
            for obs_id in shared.get(group, []):
                previous_group = phase_owner.get(obs_id)
                if previous_group is not None:
                    if previous_group == group:
                        errors.append(f"V050_DUPLICATE_RECEPTION_PHASE_OBSERVATION_REF:{track}:{obs_id}:{group}")
                    else:
                        errors.append(f"V050_RECEPTION_OBSERVATION_PHASE_OVERLAP:{track}:{obs_id}:{previous_group}:{group}")
                else:
                    phase_owner[obs_id] = group

        for obs_id in shared.get("incoming_state_observation_refs", []):
            obs = observations.get(obs_id)
            if obs is None:
                errors.append(f"V050_DANGLING_RECEPTION_OBSERVATION:{track}:incoming_state_observation_refs:{obs_id}")
                continue
            if obs.get("opportunity_id") != opid:
                errors.append(f"V050_RECEPTION_OBSERVATION_WRONG_OPPORTUNITY:{track}:{obs_id}")
            obs_event_id = obs.get("event_id")
            if obs_event_id not in events:
                errors.append(f"V050_RECEPTION_OBSERVATION_EVENT_UNRESOLVED:{track}:{obs_id}:{obs_event_id}")
                continue
            obs_time, terminal_time = event_times.get(obs_event_id), event_times.get(terminal_id)
            if obs_time is not None and terminal_time is not None and not obs_time < terminal_time:
                errors.append(f"V050_INCOMING_OBSERVATION_NOT_BEFORE_TERMINAL:{track}:{obs_id}")

        if contact_state == "CONTACTED":
            for group, relation in (("contact_observation_refs", "AT_OR_BEFORE"),
                                    ("post_contact_observation_refs", "AFTER")):
                for obs_id in shared.get(group, []):
                    obs = observations.get(obs_id)
                    if obs is None:
                        errors.append(f"V050_DANGLING_RECEPTION_OBSERVATION:{track}:{group}:{obs_id}")
                        continue
                    if obs.get("opportunity_id") != opid:
                        errors.append(f"V050_RECEPTION_OBSERVATION_WRONG_OPPORTUNITY:{track}:{obs_id}")
                    obs_event_id = obs.get("event_id")
                    if obs_event_id not in events:
                        errors.append(f"V050_RECEPTION_OBSERVATION_EVENT_UNRESOLVED:{track}:{obs_id}:{obs_event_id}")
                        continue
                    obs_time, contact_time = event_times.get(obs_event_id), event_times.get(first_contact_id)
                    if obs_time is not None and contact_time is not None:
                        if relation == "AFTER" and not obs_time > contact_time:
                            errors.append(f"V050_POST_CONTACT_OBSERVATION_NOT_AFTER_CONTACT:{track}:{obs_id}")
                        elif relation == "AT_OR_BEFORE" and obs_time > contact_time:
                            errors.append(f"V050_CONTACT_OBSERVATION_AFTER_CONTACT:{track}:{obs_id}")

    return errors
