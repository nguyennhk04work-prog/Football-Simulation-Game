"""Cross-record invariants for AUD-002 W1 fixture packages.

These checks enforce declared structure and state separation only. They do not
adjudicate domain truth, measurement validity, or statistical estimands.
"""
from __future__ import annotations
from datetime import datetime
from typing import Any


def _parse_utc_timestamp(value: Any) -> datetime | None:
    """Parse an ISO-8601 timestamp only when it explicitly identifies UTC."""
    if not isinstance(value, str):
        return None
    try:
        parsed = datetime.fromisoformat(value.replace("Z", "+00:00"))
    except ValueError:
        return None
    if parsed.tzinfo is None or parsed.utcoffset() is None or parsed.utcoffset().total_seconds() != 0:
        return None
    return parsed


def _unique(items: list[dict[str, Any]], key: str, namespace: str, errors: list[str]) -> set[str]:
    seen: set[str] = set()
    for index, item in enumerate(items):
        value = item.get(key)
        if not isinstance(value, str) or not value.strip():
            errors.append(f"SEM_EMPTY_ID:{namespace}[{index}].{key}")
        elif value in seen:
            errors.append(f"SEM_DUPLICATE_ID:{namespace}:{value}")
        else:
            seen.add(value)
    return seen


def validate_semantics(doc: dict[str, Any]) -> list[str]:
    errors: list[str] = []
    opportunities = doc.get("opportunities", [])
    events = doc.get("events", [])
    observations = doc.get("observations", [])
    annotations = doc.get("annotations", [])
    event_ids = _unique(events, "event_id", "events", errors)
    opportunity_ids = _unique(opportunities, "opportunity_id", "opportunities", errors)
    observation_ids = _unique(observations, "observation_id", "observations", errors)
    annotation_ids = _unique(annotations, "annotation_id", "annotations", errors)

    vocabulary_refs = {f"{x.get('vocabulary_id')}@{x.get('version')}" for x in doc.get("controlled_vocabulary_refs", [])}
    dictionary_refs = {f"{x.get('dictionary_id')}@{x.get('version')}" for x in doc.get("measurement_dictionary_refs", [])}
    actor_id = doc.get("actor", {}).get("actor_id")
    episode_id = doc.get("scenario", {}).get("episode_id")

    event_times: dict[str, datetime] = {}
    for event in events:
        eid = event.get("event_id", "<missing>")
        if event.get("actor_id") is not None and event.get("actor_id") != actor_id:
            errors.append(f"SEM_EVENT_ACTOR_MISMATCH:{eid}")
        ref = event.get("event_type_vocabulary_ref")
        if ref not in vocabulary_refs:
            errors.append(f"SEM_UNKNOWN_EVENT_VOCABULARY_REF:{eid}:{ref}")
        parsed_event_time = _parse_utc_timestamp(event.get("timestamp"))
        if parsed_event_time is None:
            errors.append(f"SEM_EVENT_TIMESTAMP_MUST_BE_EXPLICIT_UTC:{eid}")
        else:
            event_times[eid] = parsed_event_time
        for parent in event.get("parent_event_refs", []):
            if parent not in event_ids:
                errors.append(f"SEM_DANGLING_PARENT_EVENT:{eid}:{parent}")
            if parent == eid:
                errors.append(f"SEM_SELF_PARENT_EVENT:{eid}")

    for event in events:
        eid = event.get("event_id", "<missing>")
        for parent in event.get("parent_event_refs", []):
            if parent in event_times and eid in event_times and event_times[parent] > event_times[eid]:
                errors.append(f"SEM_EVENT_PARENT_AFTER_CHILD:{eid}:{parent}")

    # Parent links must form an acyclic event graph.
    parent_graph = {event.get("event_id"): event.get("parent_event_refs", []) for event in events}
    visiting: set[str] = set()
    visited: set[str] = set()

    def visit_event(event_id: str) -> None:
        if event_id in visiting:
            errors.append(f"SEM_EVENT_PARENT_CYCLE:{event_id}")
            return
        if event_id in visited:
            return
        visiting.add(event_id)
        for parent_id in parent_graph.get(event_id, []):
            if parent_id in parent_graph:
                visit_event(parent_id)
        visiting.remove(event_id)
        visited.add(event_id)

    for event_id in parent_graph:
        visit_event(event_id)

    for obs in observations:
        oid = obs.get("observation_id", "<missing>")
        if obs.get("event_id") not in event_ids:
            errors.append(f"SEM_DANGLING_OBSERVATION_EVENT:{oid}:{obs.get('event_id')}")
        if obs.get("opportunity_id") not in opportunity_ids:
            errors.append(f"SEM_DANGLING_OBSERVATION_OPPORTUNITY:{oid}:{obs.get('opportunity_id')}")
        ref = obs.get("variable_dictionary_ref")
        if ref not in dictionary_refs:
            errors.append(f"SEM_UNKNOWN_DICTIONARY_REF:{oid}:{ref}")
        if _parse_utc_timestamp(obs.get("observed_at")) is None:
            errors.append(f"SEM_OBSERVATION_TIMESTAMP_MUST_BE_EXPLICIT_UTC:{oid}")
        value = obs.get("value")
        if isinstance(value, float) and (value != value or value in (float("inf"), float("-inf"))):
            errors.append(f"SEM_NONFINITE_OBSERVATION:{oid}")

    for opportunity in opportunities:
        opid = opportunity.get("opportunity_id", "<missing>")
        if opportunity.get("episode_id") != episode_id:
            errors.append(f"SEM_EPISODE_MISMATCH:{opid}")
        if opportunity.get("attribute_id") not in doc.get("attribute_ids", []):
            errors.append(f"SEM_ATTRIBUTE_NOT_DECLARED:{opid}")
        adjudication = opportunity.get("adjudication", {})
        if isinstance(adjudication, dict):
            evidence_ids = event_ids | observation_ids | annotation_ids
            for evidence_ref in adjudication.get("evidence_refs", []):
                if evidence_ref not in evidence_ids:
                    errors.append(f"SEM_DANGLING_OPPORTUNITY_ADJUDICATION_EVIDENCE:{opid}:{evidence_ref}")
        memberships = opportunity.get("denominator_memberships", [])
        membership_keys: set[tuple[str, str, str | None]] = set()
        for membership in memberships:
            scope = membership.get("denominator_scope")
            endpoint_key = membership.get("endpoint_id") if scope == "ENDPOINT_ASSESSABLE" else None
            key = (membership.get("denominator_id"), scope, endpoint_key)
            if key in membership_keys:
                errors.append(f"SEM_DUPLICATE_DENOMINATOR_MEMBERSHIP:{opid}:{key[0]}:{scope}")
            membership_keys.add(key)
            included = membership.get("included")
            if scope == "ELIGIBLE_OPPORTUNITY_COHORT":
                expected = opportunity.get("eligibility_state") == "ELIGIBLE"
                if included != expected:
                    errors.append(f"SEM_ELIGIBILITY_DENOMINATOR_CONFLICT:{opid}:{membership.get('denominator_id')}")
            if scope == "ENDPOINT_ASSESSABLE":
                endpoint_key = membership.get("endpoint_id")
                endpoint_record = next((x for x in opportunity.get("endpoint_assessments", []) if x.get("endpoint_id") == endpoint_key), None)
                if endpoint_record is None:
                    errors.append(f"SEM_UNKNOWN_DENOMINATOR_ENDPOINT:{opid}:{endpoint_key}")
                if opportunity.get("eligibility_state") != "ELIGIBLE" and included:
                    errors.append(f"SEM_INELIGIBLE_IN_ENDPOINT_DENOMINATOR:{opid}:{membership.get('denominator_id')}")

        endpoint_ids: set[str] = set()
        for endpoint in opportunity.get("endpoint_assessments", []):
            endpoint_id = endpoint.get("endpoint_id", "<missing>")
            if endpoint_id in endpoint_ids:
                errors.append(f"SEM_DUPLICATE_ENDPOINT_ASSESSMENT:{opid}:{endpoint_id}")
            endpoint_ids.add(endpoint_id)
            obs_id = endpoint.get("observation_id")
            state = endpoint.get("assessment_state")
            if obs_id is not None and obs_id not in observation_ids:
                errors.append(f"SEM_DANGLING_ENDPOINT_OBSERVATION:{opid}:{endpoint_id}:{obs_id}")
            if state == "ASSESSED" and obs_id is None:
                errors.append(f"SEM_ASSESSED_WITHOUT_OBSERVATION:{opid}:{endpoint_id}")
            if state == "CENSORED" and obs_id is not None:
                errors.append(f"SEM_CENSORED_WITH_OBSERVATION:{opid}:{endpoint_id}")
            if state == "CENSORED" and endpoint.get("expected_absent_observation") is not True:
                errors.append(f"SEM_CENSORING_MUST_DECLARE_ABSENCE:{opid}:{endpoint_id}")
            if state == "CENSORED":
                for membership in memberships:
                    if (membership.get("denominator_scope") == "ENDPOINT_ASSESSABLE"
                            and membership.get("endpoint_id") == endpoint_id
                            and membership.get("included") is True):
                        errors.append(f"SEM_CENSORED_ENDPOINT_INCLUDED:{opid}:{membership.get('denominator_id')}")
            if obs_id:
                matching = next((x for x in observations if x.get("observation_id") == obs_id), None)
                if matching and matching.get("opportunity_id") != opid:
                    errors.append(f"SEM_ENDPOINT_OBSERVATION_WRONG_OPPORTUNITY:{opid}:{endpoint_id}:{obs_id}")
                if matching and matching.get("assessment_state") != state:
                    errors.append(f"SEM_ENDPOINT_OBSERVATION_STATE_MISMATCH:{opid}:{endpoint_id}:{obs_id}:{state}:{matching.get('assessment_state')}")
            for evidence in endpoint.get("evidence_refs", []):
                if evidence not in event_ids:
                    errors.append(f"SEM_DANGLING_ENDPOINT_EVIDENCE:{opid}:{endpoint_id}:{evidence}")

    for annotation in annotations:
        aid = annotation.get("annotation_id", "<missing>")
        if (annotation.get("construct") == "CATCHABILITY"
                and annotation.get("ground_truth_basis") == "EVENTUAL_CATCH_RESULT"):
            errors.append(f"SEM_CIRCULAR_CATCHABILITY_GROUND_TRUTH:{aid}")
        target = annotation.get("target_id")
        if target not in opportunity_ids and target not in event_ids and target not in observation_ids:
            errors.append(f"SEM_DANGLING_ANNOTATION_TARGET:{aid}:{target}")
        window = annotation.get("evidence_window", {})
        for key in ("start_event_id", "end_event_id"):
            if window.get(key) not in event_ids:
                errors.append(f"SEM_DANGLING_ANNOTATION_EVIDENCE:{aid}:{window.get(key)}")
        start_id, end_id = window.get("start_event_id"), window.get("end_event_id")
        if start_id in event_times and end_id in event_times and event_times[start_id] > event_times[end_id]:
            errors.append(f"SEM_ANNOTATION_EVIDENCE_WINDOW_REVERSED:{aid}")

    for source in doc.get("source_refs", []):
        if source.get("availability_state") == "UNAVAILABLE" and not source.get("reason", "").strip():
            errors.append(f"SEM_UNAVAILABLE_SOURCE_REQUIRES_REASON:{source.get('registry_id')}")

    # Expected assessment is a separate namespace from fixture execution.
    for expected in doc.get("expected_assessment", {}).get("opportunity_expectations", []):
        opid = expected.get("opportunity_id")
        actual = next((x for x in opportunities if x.get("opportunity_id") == opid), None)
        if actual is None:
            errors.append(f"SEM_DANGLING_EXPECTED_OPPORTUNITY:{opid}")
            continue
        if expected.get("eligibility_state") != actual.get("eligibility_state"):
            errors.append(f"SEM_EXPECTED_ELIGIBILITY_MISMATCH:{opid}")
        if expected.get("assessment_state") != actual.get("observation_state"):
            errors.append(f"SEM_EXPECTED_ASSESSMENT_MISMATCH:{opid}")
        for em in expected.get("denominator_memberships", []):
            key = (em.get("denominator_id"), em.get("denominator_scope"), em.get("endpoint_id"))
            am = next((m for m in actual.get("denominator_memberships", []) if
                       (m.get("denominator_id"), m.get("denominator_scope"), m.get("endpoint_id")) == key), None)
            if am is None or any(am.get(field) != em.get(field) for field in ("included", "reason_code", "rule_id", "rule_version")):
                errors.append(f"SEM_EXPECTED_DENOMINATOR_MISMATCH:{opid}:{key[0]}:{key[1]}:{key[2]}")
        for ee in expected.get("endpoint_assessments", []):
            actual_endpoint = next((x for x in actual.get("endpoint_assessments", []) if x.get("endpoint_id") == ee.get("endpoint_id")), None)
            if actual_endpoint is None or any(actual_endpoint.get(field) != ee.get(field) for field in ("observation_id", "assessment_state", "reason_code")):
                errors.append(f"SEM_EXPECTED_ENDPOINT_MISMATCH:{opid}:{ee.get('endpoint_id')}")

    # Assertions have their own namespaces and may cite only records in this fixture.
    assertion_reference_ids = event_ids | opportunity_ids | observation_ids | annotation_ids
    for namespace in ("expected_execution", "expected_assessment"):
        seen_assertions: set[str] = set()
        for index, assertion in enumerate(doc.get(namespace, {}).get("assertions", [])):
            assertion_id = assertion.get("assertion_id")
            if not isinstance(assertion_id, str) or not assertion_id.strip():
                errors.append(f"SEM_EMPTY_ASSERTION_ID:{namespace}[{index}]")
            elif assertion_id in seen_assertions:
                errors.append(f"SEM_DUPLICATE_ASSERTION_ID:{namespace}:{assertion_id}")
            else:
                seen_assertions.add(assertion_id)
            mode = assertion.get("comparison_mode")
            if mode not in {"EXACT", "SET_MEMBERSHIP", "REFERENCE_EQUALITY", "MUST_BE_ABSENT"}:
                errors.append(f"SEM_UNKNOWN_ASSERTION_COMPARISON_MODE:{namespace}:{assertion_id}:{mode}")
            for evidence_ref in assertion.get("evidence_refs", []):
                if evidence_ref not in assertion_reference_ids:
                    errors.append(f"SEM_DANGLING_ASSERTION_EVIDENCE:{namespace}:{assertion_id}:{evidence_ref}")
            adjudication_ref = assertion.get("adjudication_ref")
            if adjudication_ref is not None and adjudication_ref not in assertion_reference_ids:
                errors.append(f"SEM_DANGLING_ASSERTION_ADJUDICATION:{namespace}:{assertion_id}:{adjudication_ref}")

    return errors
