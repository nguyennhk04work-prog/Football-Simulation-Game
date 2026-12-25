"""Synthetic tests for durable processing lease fencing."""
import tempfile
import unittest
from pathlib import Path

from tools.ufdis.processing_lease import (
    ProcessingLeaseError,
    SQLiteProcessingLeaseStore,
)


class FakeClock:
    def __init__(self):
        self.value = 1000.0

    def __call__(self):
        return self.value

    def advance(self, seconds):
        self.value += seconds


class ProcessingLeaseTests(unittest.IsolatedAsyncioTestCase):
    async def test_active_lease_rejects_second_worker_and_owner_can_renew(self):
        with tempfile.TemporaryDirectory() as root:
            clock = FakeClock()
            store = SQLiteProcessingLeaseStore(Path(root) / "leases.sqlite", clock=clock)
            first = await store.acquire("RUN-1", "worker-A", ttl_seconds=10)
            with self.assertRaisesRegex(ProcessingLeaseError, "already_held"):
                await store.acquire("RUN-1", "worker-B", ttl_seconds=10)
            renewed = await store.renew(first, ttl_seconds=20)
            await store.assert_owner(renewed)
            self.assertEqual(renewed.generation, first.generation)
            self.assertEqual(renewed.expires_at, 1020.0)

    async def test_expired_lease_reclaim_increments_generation_and_fences_stale_worker(self):
        with tempfile.TemporaryDirectory() as root:
            clock = FakeClock()
            store = SQLiteProcessingLeaseStore(Path(root) / "leases.sqlite", clock=clock)
            stale = await store.acquire("RUN-2", "worker-A", ttl_seconds=5)
            clock.advance(6)
            current = await store.acquire("RUN-2", "worker-B", ttl_seconds=10)
            self.assertEqual(current.generation, stale.generation + 1)
            await store.assert_owner(current)
            with self.assertRaisesRegex(ProcessingLeaseError, "fence_rejected"):
                await store.assert_owner(stale)
            with self.assertRaisesRegex(ProcessingLeaseError, "lost_or_expired"):
                await store.renew(stale, ttl_seconds=10)
            with self.assertRaisesRegex(ProcessingLeaseError, "lost_or_expired"):
                await store.release(stale)

    async def test_release_preserves_generation_tombstone(self):
        with tempfile.TemporaryDirectory() as root:
            clock = FakeClock()
            store = SQLiteProcessingLeaseStore(Path(root) / "leases.sqlite", clock=clock)
            first = await store.acquire("RUN-3", "worker-A", ttl_seconds=10)
            await store.release(first)
            second = await store.acquire("RUN-3", "worker-B", ttl_seconds=10)
            self.assertEqual(second.generation, first.generation + 1)

    async def test_expired_owner_cannot_renew_even_before_reclaim(self):
        with tempfile.TemporaryDirectory() as root:
            clock = FakeClock()
            store = SQLiteProcessingLeaseStore(Path(root) / "leases.sqlite", clock=clock)
            lease = await store.acquire("RUN-4", "worker-A", ttl_seconds=2)
            clock.advance(2)
            with self.assertRaisesRegex(ProcessingLeaseError, "lost_or_expired"):
                await store.renew(lease, ttl_seconds=10)
            with self.assertRaisesRegex(ProcessingLeaseError, "fence_rejected"):
                await store.assert_owner(lease)


if __name__ == "__main__":
    unittest.main()


    async def test_fenced_transaction_rejects_stale_worker_before_write(self):
        with tempfile.TemporaryDirectory() as root:
            clock = FakeClock()
            database = Path(root) / "leases.sqlite"
            store = SQLiteProcessingLeaseStore(database, clock=clock)
            stale = await store.acquire("RUN-5", "worker-A", ttl_seconds=5)
            clock.advance(6)
            current = await store.acquire("RUN-5", "worker-B", ttl_seconds=10)

            def initialize(db):
                db.execute("CREATE TABLE protected_values (value TEXT NOT NULL)")
            store.run_fenced_transaction(current, initialize)

            with self.assertRaisesRegex(ProcessingLeaseError, "fence_rejected"):
                store.run_fenced_transaction(
                    stale, lambda db: db.execute(
                        "INSERT INTO protected_values(value) VALUES('stale')"))

            store.run_fenced_transaction(
                current, lambda db: db.execute(
                    "INSERT INTO protected_values(value) VALUES('current')"))
            with store._connect() as db:
                values = [row["value"] for row in db.execute(
                    "SELECT value FROM protected_values").fetchall()]
            self.assertEqual(values, ["current"])

    async def test_heartbeat_renews_lease_and_surfaces_lost_ownership(self):
        from tools.ufdis.processing_lease import ProcessingLeaseHeartbeat
        with tempfile.TemporaryDirectory() as root:
            clock = FakeClock()
            store = SQLiteProcessingLeaseStore(Path(root) / "leases.sqlite", clock=clock)
            lease = await store.acquire("RUN-6", "worker-A", ttl_seconds=30)
            heartbeat = ProcessingLeaseHeartbeat(
                store, lease, ttl_seconds=30, interval_seconds=0.1)
            await heartbeat.start()
            renewed = await heartbeat.assert_healthy()
            self.assertEqual(renewed.generation, lease.generation)
            await heartbeat.stop()
            await store.assert_owner(heartbeat.lease)
