"""Unit tests for the AUD-002 draft Measurement Contract validator."""
import unittest
from validator import validate_observation, validate_batch


def valid_obs(**overrides):
    row = {
        "attribute_id": "ATTR_PHY_01",
        "data_class": "BASELINE_ABILITY",
        "measure_id": "PHY01_SPLIT_TIME_0_5M",
        "value_status": "OBSERVED",
        "value_raw": 1.2,
        "unit_code": "s",
        "raw_direction": "LOWER_IS_BETTER",
        "definition_version": "0.1",
        "protocol_version": "0.1",
        "method_version": "0.1",
        "source_version": "telemetry-v1",
        "source_id": "sim-test-01",
        "measured_at": "2026-12-22T10:00:00Z",
        "pipeline_version": "pipeline-v1",
    }
    row.update(overrides)
    return row


class ContractValidatorTests(unittest.TestCase):
    def codes(self, row):
        return {e["code"] for e in validate_observation(row)}

    def test_valid_acceleration_trial_passes(self):
        self.assertEqual([], validate_observation(valid_obs()))

    def test_unit_mismatch_rejected(self):
        self.assertIn("UNIT_MISMATCH", self.codes(valid_obs(unit_code="m/s")))

    def test_missing_direction_rejected(self):
        self.assertIn("INVALID_RAW_DIRECTION", self.codes(valid_obs(raw_direction=None)))

    def test_missing_provenance_rejected(self):
        self.assertIn("MISSING_PROVENANCE", self.codes(valid_obs(source_id=None)))

    def test_data_class_leakage_rejected(self):
        self.assertIn("DATA_CLASS_MISMATCH", self.codes(valid_obs(data_class="STATE_VALUE")))

    def test_missing_status_cannot_be_zero_filled(self):
        row = valid_obs(value_status="NOT_ASSESSED", value_raw=0)
        self.assertIn("MISSINGNESS_HAS_VALUE", self.codes(row))

    def test_rate_zero_denominator_rejected(self):
        row = valid_obs(
            attribute_id="ATTR_TECH_01", data_class="BASELINE_ABILITY",
            measure_id="TECH01_CONTROL_RETAIN_RATE", value_raw=75,
            unit_code="%", numerator=3, denominator=0,
            raw_direction="HIGHER_IS_BETTER",
        )
        self.assertIn("INVALID_DENOMINATOR", self.codes(row))

    def test_rate_numerator_over_denominator_rejected(self):
        row = valid_obs(
            attribute_id="ATTR_GK_02", data_class="BASELINE_ABILITY",
            measure_id="GK02_CONTACT_SUCCESS_RATE", value_raw=120,
            unit_code="%", numerator=12, denominator=10,
            raw_direction="HIGHER_IS_BETTER",
        )
        self.assertIn("NUMERATOR_EXCEEDS_DENOMINATOR", self.codes(row))
        self.assertIn("RATE_OUT_OF_RANGE", self.codes(row))

    def test_decision_hindsight_rejected(self):
        row = valid_obs(
            attribute_id="ATTR_MENTAL_03", data_class="BASELINE_ABILITY",
            measure_id="MENTAL03_DECISION_REGRET", unit_code="utility_point",
            raw_direction="LOWER_IS_BETTER", uses_future_outcome_for_label=True,
        )
        self.assertIn("DECISION_HINDSIGHT_LEAKAGE", self.codes(row))

    def test_goalkeeper_perception_execution_mixing_rejected(self):
        row = valid_obs(
            attribute_id="ATTR_GK_02", data_class="BASELINE_ABILITY",
            measure_id="GK02_REACH_MARGIN", unit_code="m",
            raw_direction="HIGHER_IS_BETTER", perception_uncontrolled=True,
        )
        self.assertIn("GK_PERCEPTION_EXECUTION_LEAKAGE", self.codes(row))

    def test_risk_probability_requires_horizon_and_model(self):
        row = valid_obs(
            attribute_id="ATTR_COND_03", data_class="RISK_PROFILE",
            measure_id="COND03_RISK_PROBABILITY", value_raw=0.12,
            unit_code="probability", raw_direction="LOWER_IS_BETTER",
            model_version=None, risk_horizon=None,
        )
        self.assertIn("MISSING_RISK_HORIZON", self.codes(row))
        self.assertIn("MISSING_RISK_MODEL", self.codes(row))

    def test_probability_out_of_range_rejected(self):
        row = valid_obs(
            attribute_id="ATTR_COND_03", data_class="RISK_PROFILE",
            measure_id="COND03_RISK_PROBABILITY", value_raw=1.4,
            unit_code="probability", raw_direction="LOWER_IS_BETTER",
            model_version="risk-v1", risk_horizon="90d",
        )
        self.assertIn("PROBABILITY_OUT_OF_RANGE", self.codes(row))

    def test_risk_rate_requires_player_hours(self):
        row = valid_obs(
            attribute_id="ATTR_COND_03", data_class="RISK_PROFILE",
            measure_id="COND03_INJURY_RATE", value_raw=2,
            unit_code="events/1000_player_hours", raw_direction="LOWER_IS_BETTER",
            numerator=2, denominator=100, exposure_unit="matches",
        )
        self.assertIn("EXPOSURE_UNIT_MISMATCH", self.codes(row))

    def test_state_requires_validity_interval(self):
        row = valid_obs(
            attribute_id="ATTR_COND_04", data_class="STATE_VALUE",
            measure_id="COND04_STATE_ESTIMATE", value_raw=0.7,
            unit_code="internal_state_unit", raw_direction="DESCRIPTIVE",
        )
        self.assertIn("STATE_VALIDITY_MISSING", self.codes(row))

    def test_state_cannot_fallback_to_baseline(self):
        row = valid_obs(
            attribute_id="ATTR_COND_04", data_class="STATE_VALUE",
            measure_id="COND04_STATE_ESTIMATE", value_raw=0.7,
            unit_code="internal_state_unit", raw_direction="DESCRIPTIVE",
            valid_from="2026-12-22T10:00:00Z", valid_to="2026-12-22T10:15:00Z",
            fallback_to_baseline=True,
        )
        self.assertIn("STATE_BASELINE_FALLBACK", self.codes(row))

    def test_expired_state_rejected(self):
        row = valid_obs(
            attribute_id="ATTR_COND_04", data_class="STATE_VALUE",
            measure_id="COND04_STATE_ESTIMATE", value_raw=0.7,
            unit_code="internal_state_unit", raw_direction="DESCRIPTIVE",
            valid_from="2026-12-22T10:00:00Z", valid_to="2026-12-22T10:15:00Z",
            is_expired=True,
        )
        self.assertIn("STATE_EXPIRED", self.codes(row))

    def test_estimate_requires_uncertainty(self):
        row = valid_obs(value_status="ESTIMATED", uncertainty=None)
        self.assertIn("ESTIMATE_WITHOUT_UNCERTAINTY", self.codes(row))


    def test_measure_id_must_belong_to_attribute(self):
        row = valid_obs(measure_id="TECH01_CONTROL_RETAIN_RATE")
        self.assertIn("MEASURE_ATTRIBUTE_MISMATCH", self.codes(row))

    def test_measure_id_outside_pilot_contract_rejected(self):
        row = valid_obs(measure_id="UNREGISTERED_MEASURE")
        self.assertIn("MEASURE_ATTRIBUTE_MISMATCH", self.codes(row))

    def test_measured_at_requires_timezone(self):
        row = valid_obs(measured_at="2026-12-22T10:00:00")
        self.assertIn("INVALID_MEASURED_AT", self.codes(row))

    def test_non_finite_raw_value_rejected(self):
        row = valid_obs(value_raw=float("nan"))
        self.assertIn("RAW_VALUE_NOT_FINITE", self.codes(row))

    def test_batch_duplicate_rejected(self):
        row = valid_obs()
        errors = validate_batch([row, row.copy()])
        self.assertIn("DUPLICATE_OBSERVATION", {e["code"] for e in errors})


    def test_raw_direction_inversion_rejected(self):
        row = valid_obs(raw_direction="HIGHER_IS_BETTER")
        self.assertIn("RAW_DIRECTION_MISMATCH", self.codes(row))

    def test_expected_protocol_version_mismatch_rejected(self):
        row = valid_obs(protocol_version="0.1", expected_protocol_version="0.2")
        self.assertIn("PROTOCOL_VERSION_MISMATCH", self.codes(row))


if __name__ == "__main__":
    unittest.main(verbosity=2)
