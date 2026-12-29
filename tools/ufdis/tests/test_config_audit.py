"""Audit, immutability, optimistic concurrency and rollback tests."""
import sqlite3
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.circuit_breaker import CircuitBreakerPolicy
from tools.ufdis.provider_quota import ProviderQuotaPolicy
from tools.ufdis.provider_registry import ProviderPolicy, ProviderRegistry
from tools.ufdis.config_audit import SQLiteProviderConfigurationStore

class ConfigurationAuditTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.store = SQLiteProviderConfigurationStore(Path(self.tmp.name) / "config.sqlite")
        self.registry = ProviderRegistry([ProviderPolicy(
            "fixture.search", priority=1, quota_profile_id="q1", circuit_policy_id="c1")])
        self.quota = {"q1": ProviderQuotaPolicy(requests_per_minute=20)}
        self.circuit = {"c1": CircuitBreakerPolicy(failure_threshold=3, recovery_timeout_seconds=30)}

    def tearDown(self):
        self.tmp.cleanup()

    def publish(self, actor="operator", reason="approved policy change", expected_revision=None):
        return self.store.publish_runtime(self.registry, self.quota, self.circuit,
            actor=actor, reason=reason, expected_revision=expected_revision)

    def test_publish_is_content_addressed_and_audited(self):
        result = self.publish()
        current = self.store.current()
        self.assertEqual(current["snapshotId"], result["snapshotId"])
        self.assertEqual(len(current["payloadSha256"]), 64)
        self.assertEqual(self.store.history()[0]["actor"], "operator")
        self.assertEqual(self.store.history()[0]["action"], "publish")

    def test_snapshot_payload_is_immutable_and_retrievable(self):
        result = self.publish()
        original = self.store.get_snapshot(result["snapshotId"])
        original["payload"]["registry"]["providers"].clear()
        self.assertEqual(len(self.store.get_snapshot(result["snapshotId"])["payload"]["registry"]["providers"]), 1)

    def test_optimistic_revision_prevents_lost_updates(self):
        self.publish(expected_revision=0)
        with self.assertRaisesRegex(ValueError, "revision_conflict"):
            self.publish(expected_revision=0)

    def test_run_binding_is_stable_and_idempotent_only_for_same_snapshot(self):
        first = self.publish()
        self.assertEqual(self.store.bind_run("run-1")["snapshotId"], first["snapshotId"])
        self.assertEqual(self.store.bind_run("run-1")["snapshotId"], first["snapshotId"])
        changed = ProviderRegistry([ProviderPolicy(
            "fixture.search", priority=2, quota_profile_id="q1", circuit_policy_id="c1")])
        self.store.publish_runtime(changed, self.quota, self.circuit,
            actor="operator", reason="priority change")
        with self.assertRaisesRegex(ValueError, "already_bound"):
            self.store.bind_run("run-1")

    def test_rollback_moves_pointer_without_mutating_snapshots(self):
        first = self.publish()
        second_registry = ProviderRegistry([ProviderPolicy(
            "fixture.search", priority=9, quota_profile_id="q1", circuit_policy_id="c1")])
        second = self.store.publish_runtime(second_registry, self.quota, self.circuit,
            actor="operator", reason="test change")
        rolled = self.store.rollback(first["snapshotId"], actor="operator",
            reason="restore reviewed configuration", expected_revision=2)
        self.assertEqual(rolled["snapshotId"], first["snapshotId"])
        self.assertEqual(self.store.get_snapshot(second["snapshotId"])["payload"]["registry"]["providers"][0]["priority"], 9)
        self.assertEqual(self.store.history()[-1]["action"], "rollback")
        self.assertEqual(self.store.current()["revision"], 3)

    def test_database_rejects_snapshot_mutation(self):
        result = self.publish()
        with self.store._session() as db:
            with self.assertRaisesRegex(sqlite3.IntegrityError, "immutable"):
                db.execute("UPDATE ufdis_provider_config_snapshots SET payload_json='{}' WHERE snapshot_id=?",
                           (result["snapshotId"],))
            with self.assertRaisesRegex(sqlite3.IntegrityError, "immutable"):
                db.execute("DELETE FROM ufdis_provider_config_snapshots WHERE snapshot_id=?",
                           (result["snapshotId"],))

    def test_missing_snapshot_rejected(self):
        with self.assertRaisesRegex(KeyError, "unknown_configuration_snapshot"):
            self.store.rollback("missing", actor="operator", reason="test")

if __name__ == "__main__":
    unittest.main()
