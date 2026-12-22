"""Draft validator for six AUD-002 measurement contracts.

Standard-library only. This is a logical contract validator, not a production
database validator or a clinically valid injury-risk model.
"""
from __future__ import annotations

from datetime import datetime, timezone
import math
from typing import Any

ALLOWED_STATUS = {
    "OBSERVED", "ESTIMATED", "IMPUTED", "MISSING", "UNKNOWN",
    "NOT_ASSESSED", "NOT_APPLICABLE", "SUPPRESSED", "STALE",
}
MISSING_STATUSES = {
    "MISSING", "UNKNOWN", "NOT_ASSESSED", "NOT_APPLICABLE",
    "SUPPRESSED", "STALE",
}
BASELINE = {"ATTR_TECH_01", "ATTR_PHY_01", "ATTR_MENTAL_03", "ATTR_GK_02"}
RISK = {"ATTR_COND_03"}
STATE = {"ATTR_COND_04"}

# Unit is checked per scalar component. Compound/vector measures must be split.
ALLOWED_MEASURES_BY_ATTRIBUTE = {
    "ATTR_TECH_01": {"TECH01_CONTROL_RETAIN_RATE", "TECH01_UNFORCED_LOSS_RATE", "TECH01_BALL_DEVIATION"},
    "ATTR_PHY_01": {"PHY01_SPLIT_TIME_0_5M", "PHY01_SPLIT_TIME_0_10M", "PHY01_VELOCITY_CURVE"},
    "ATTR_MENTAL_03": {"MENTAL03_DECISION_REGRET", "MENTAL03_FEASIBLE_ACTION_RATE", "MENTAL03_DECISION_LATENCY"},
    "ATTR_GK_02": {"GK02_REACH_MARGIN", "GK02_CONTACT_SUCCESS_RATE", "GK02_LANDING_CONTROL"},
    "ATTR_COND_03": {"COND03_INJURY_EVENT_COUNT", "COND03_EXPOSURE_HOURS", "COND03_INJURY_RATE", "COND03_RISK_PROBABILITY"},
    "ATTR_COND_04": {"COND04_MATCH_RHYTHM_EVIDENCE", "COND04_EXECUTION_DEVIATION", "COND04_INTENSITY_MAINTENANCE", "COND04_STATE_ESTIMATE"},
}

EXPECTED_UNITS = {
    "TECH01_CONTROL_RETAIN_RATE": "%",
    "TECH01_UNFORCED_LOSS_RATE": "events/100_opportunities",
    "TECH01_BALL_DEVIATION": "m",
    "PHY01_SPLIT_TIME_0_5M": "s",
    "PHY01_SPLIT_TIME_0_10M": "s",
    "PHY01_VELOCITY_CURVE": "m/s",
    "MENTAL03_DECISION_REGRET": "utility_point",
    "MENTAL03_FEASIBLE_ACTION_RATE": "%",
    "MENTAL03_DECISION_LATENCY": "ms",
    "GK02_REACH_MARGIN": "m",
    "GK02_CONTACT_SUCCESS_RATE": "%",
    "GK02_LANDING_CONTROL": "ms",
    "COND03_INJURY_EVENT_COUNT": "events",
    "COND03_EXPOSURE_HOURS": "player_hours",
    "COND03_INJURY_RATE": "events/1000_player_hours",
    "COND03_RISK_PROBABILITY": "probability",
    "COND04_MATCH_RHYTHM_EVIDENCE": "minutes",
    "COND04_EXECUTION_DEVIATION": "m",
    "COND04_INTENSITY_MAINTENANCE": "events",
    "COND04_STATE_ESTIMATE": "internal_state_unit",
}
EXPECTED_RAW_DIRECTION = {
    "TECH01_CONTROL_RETAIN_RATE": "HIGHER_IS_BETTER",
    "TECH01_UNFORCED_LOSS_RATE": "LOWER_IS_BETTER",
    "TECH01_BALL_DEVIATION": "LOWER_IS_BETTER",
    "PHY01_SPLIT_TIME_0_5M": "LOWER_IS_BETTER",
    "PHY01_SPLIT_TIME_0_10M": "LOWER_IS_BETTER",
    "PHY01_VELOCITY_CURVE": "DESCRIPTIVE",
    "MENTAL03_DECISION_REGRET": "LOWER_IS_BETTER",
    "MENTAL03_FEASIBLE_ACTION_RATE": "HIGHER_IS_BETTER",
    "MENTAL03_DECISION_LATENCY": "LOWER_IS_BETTER",
    "GK02_REACH_MARGIN": "HIGHER_IS_BETTER",
    "GK02_CONTACT_SUCCESS_RATE": "HIGHER_IS_BETTER",
    "GK02_LANDING_CONTROL": "LOWER_IS_BETTER",
    "COND03_INJURY_EVENT_COUNT": "LOWER_IS_BETTER",
    "COND03_EXPOSURE_HOURS": "DESCRIPTIVE",
    "COND03_INJURY_RATE": "LOWER_IS_BETTER",
    "COND03_RISK_PROBABILITY": "LOWER_IS_BETTER",
    "COND04_MATCH_RHYTHM_EVIDENCE": "DESCRIPTIVE",
    "COND04_EXECUTION_DEVIATION": "LOWER_IS_BETTER",
    "COND04_INTENSITY_MAINTENANCE": "HIGHER_IS_BETTER",
    "COND04_STATE_ESTIMATE": "DESCRIPTIVE",
}
EXPECTED_CLASS = {
    **{key: "BASELINE_ABILITY" for key in BASELINE},
    "ATTR_COND_03": "RISK_PROFILE",
    "ATTR_COND_04": "STATE_VALUE",
}
REQUIRED_VERSION_FIELDS = (
    "definition_version", "protocol_version", "method_version",
    "source_version",
)
REQUIRED_PROVENANCE_FIELDS = ("source_id", "measured_at", "pipeline_version")


def _error(code: str, message: str) -> dict[str, str]:
    return {"code": code, "message": message}


def validate_observation(obs: dict[str, Any], *, now: datetime | None = None) -> list[dict[str, str]]:
    """Return all contract violations. Empty list means logical checks passed."""
    errors: list[dict[str, str]] = []
    attr = obs.get("attribute_id")
    measure = obs.get("measure_id")
    status = obs.get("value_status")

    if attr not in EXPECTED_CLASS:
        return [_error("UNKNOWN_ATTRIBUTE", "attribute_id is outside the six-contract pilot.")]
    if obs.get("data_class") != EXPECTED_CLASS[attr]:
        errors.append(_error("DATA_CLASS_MISMATCH", "data_class does not match the attribute registry."))
    if measure not in ALLOWED_MEASURES_BY_ATTRIBUTE[attr]:
        errors.append(_error("MEASURE_ATTRIBUTE_MISMATCH", "measure_id is not registered for this attribute."))

    if status not in ALLOWED_STATUS:
        errors.append(_error("INVALID_STATUS", "value_status is not in the draft status vocabulary."))

    for field in REQUIRED_VERSION_FIELDS:
        if not obs.get(field):
            errors.append(_error("MISSING_VERSION", f"{field} is required for traceability."))

    if status in MISSING_STATUSES:
        if obs.get("value_raw") is not None or obs.get("value_normalized") is not None:
            errors.append(_error("MISSINGNESS_HAS_VALUE", "Missing/non-assessed status cannot carry raw or normalized value."))
        return errors

    for field in REQUIRED_PROVENANCE_FIELDS:
        if not obs.get(field):
            errors.append(_error("MISSING_PROVENANCE", f"{field} is required for an assessed observation."))

    measured_at = obs.get("measured_at")
    if measured_at:
        try:
            parsed_time = datetime.fromisoformat(str(measured_at).replace("Z", "+00:00"))
            if parsed_time.tzinfo is None or parsed_time.utcoffset() is None:
                raise ValueError("timezone required")
        except (TypeError, ValueError):
            errors.append(_error("INVALID_MEASURED_AT", "measured_at must be an ISO-8601 timestamp with timezone."))

    if status in {"ESTIMATED", "IMPUTED"}:
        if not obs.get("model_version") and not obs.get("method_version"):
            errors.append(_error("ESTIMATE_WITHOUT_METHOD", "Estimated/imputed value needs a method or model version."))
        if obs.get("uncertainty") is None:
            errors.append(_error("ESTIMATE_WITHOUT_UNCERTAINTY", "Estimated/imputed value needs uncertainty or an approved exception."))

    expected_unit = EXPECTED_UNITS.get(measure)
    if expected_unit and obs.get("unit_code") != expected_unit:
        errors.append(_error("UNIT_MISMATCH", f"{measure} expects unit {expected_unit}."))

    value = obs.get("value_raw")
    if value is None:
        errors.append(_error("OBSERVED_WITHOUT_RAW", "Assessed observation requires value_raw."))
    elif not isinstance(value, (int, float)) or isinstance(value, bool):
        errors.append(_error("RAW_TYPE_INVALID", "This pilot scalar measure requires a numeric raw value."))
    elif not math.isfinite(value):
        errors.append(_error("RAW_VALUE_NOT_FINITE", "Raw value must be finite; NaN and infinity are not valid observations."))
    elif attr == "ATTR_COND_03" and measure == "COND03_RISK_PROBABILITY" and not 0 <= value <= 1:
        errors.append(_error("PROBABILITY_OUT_OF_RANGE", "Risk probability must be in [0, 1]."))
    elif measure in {"TECH01_CONTROL_RETAIN_RATE", "MENTAL03_FEASIBLE_ACTION_RATE", "GK02_CONTACT_SUCCESS_RATE"} and not 0 <= value <= 100:
        errors.append(_error("RATE_OUT_OF_RANGE", "Percentage must be in [0, 100]."))
    elif measure in {"PHY01_SPLIT_TIME_0_5M", "PHY01_SPLIT_TIME_0_10M", "MENTAL03_DECISION_LATENCY", "COND03_EXPOSURE_HOURS"} and value < 0:
        errors.append(_error("NEGATIVE_MEASURE", "This measure cannot be negative."))

    # Rates must carry a valid opportunity/exposure denominator.
    if measure in {
        "TECH01_CONTROL_RETAIN_RATE", "TECH01_UNFORCED_LOSS_RATE",
        "MENTAL03_FEASIBLE_ACTION_RATE", "GK02_CONTACT_SUCCESS_RATE",
        "COND03_INJURY_RATE",
    }:
        denominator = obs.get("denominator")
        numerator = obs.get("numerator")
        if not isinstance(denominator, (int, float)) or isinstance(denominator, bool) or not math.isfinite(denominator) or denominator <= 0:
            errors.append(_error("INVALID_DENOMINATOR", "Rate requires a finite positive eligible-opportunity/exposure denominator."))
        if not isinstance(numerator, (int, float)) or isinstance(numerator, bool) or not math.isfinite(numerator) or numerator < 0:
            errors.append(_error("INVALID_NUMERATOR", "Rate requires a finite non-negative numerator."))
        if isinstance(denominator, (int, float)) and isinstance(numerator, (int, float)) and denominator > 0:
            if measure in {"TECH01_CONTROL_RETAIN_RATE", "MENTAL03_FEASIBLE_ACTION_RATE", "GK02_CONTACT_SUCCESS_RATE"} and numerator > denominator:
                errors.append(_error("NUMERATOR_EXCEEDS_DENOMINATOR", "Success numerator cannot exceed eligible denominator."))

    # Raw direction is measure-specific and never inferred from score direction.
    raw_direction = obs.get("raw_direction")
    if raw_direction not in {"HIGHER_IS_BETTER", "LOWER_IS_BETTER", "NON_MONOTONIC", "DESCRIPTIVE"}:
        errors.append(_error("INVALID_RAW_DIRECTION", "raw_direction must be explicit and measure-specific."))
    expected_direction = EXPECTED_RAW_DIRECTION.get(measure)
    if expected_direction and raw_direction != expected_direction:
        errors.append(_error("RAW_DIRECTION_MISMATCH", f"{measure} expects raw_direction {expected_direction}; do not substitute score direction."))
    expected_protocol = obs.get("expected_protocol_version")
    if expected_protocol and obs.get("protocol_version") != expected_protocol:
        errors.append(_error("PROTOCOL_VERSION_MISMATCH", "Observation protocol_version does not match expected_protocol_version."))

    if attr == "ATTR_MENTAL_03" and obs.get("uses_future_outcome_for_label") is True:
        errors.append(_error("DECISION_HINDSIGHT_LEAKAGE", "Decision quality cannot be labeled using future outcome hindsight."))

    if attr == "ATTR_GK_02" and obs.get("perception_uncontrolled") is True:
        errors.append(_error("GK_PERCEPTION_EXECUTION_LEAKAGE", "Dive execution protocol must control or separate perception."))

    if attr == "ATTR_COND_03":
        if measure == "COND03_RISK_PROBABILITY":
            if not obs.get("risk_horizon"):
                errors.append(_error("MISSING_RISK_HORIZON", "Individual risk probability requires a fixed prediction horizon."))
            if not obs.get("model_version"):
                errors.append(_error("MISSING_RISK_MODEL", "Risk probability requires a versioned model."))
        if measure == "COND03_INJURY_RATE" and obs.get("exposure_unit") != "player_hours":
            errors.append(_error("EXPOSURE_UNIT_MISMATCH", "Injury rate denominator must be player-hours."))

    if attr == "ATTR_COND_04":
        if not obs.get("valid_from") or not obs.get("valid_to"):
            errors.append(_error("STATE_VALIDITY_MISSING", "State value requires a validity interval."))
        if obs.get("fallback_to_baseline") is True:
            errors.append(_error("STATE_BASELINE_FALLBACK", "STATE_VALUE cannot fall back to baseline ability."))
        if obs.get("is_expired") is True:
            errors.append(_error("STATE_EXPIRED", "Expired state cannot be accepted as current state."))

    return errors


def validate_batch(observations: list[dict[str, Any]]) -> list[dict[str, Any]]:
    """Check duplicate observation identities and validate each row."""
    results: list[dict[str, Any]] = []
    seen: set[tuple[Any, Any, Any]] = set()
    for index, obs in enumerate(observations):
        key = (obs.get("attribute_id"), obs.get("measure_id"), obs.get("measured_at"))
        if key in seen:
            results.append({"index": str(index), **_error("DUPLICATE_OBSERVATION", "Duplicate attribute/measure/timestamp.")})
        seen.add(key)
        for err in validate_observation(obs):
            results.append({"index": str(index), **err})
    return results
