"""Local content-addressed snapshot store for the first executable slice."""
from __future__ import annotations

import hashlib
import os
import tempfile
from pathlib import Path

from .models import SnapshotDescriptor


class ImmutableSnapshotStore:
    """Stores exact source bytes under a SHA-256-derived path.

    The content path is derived only from the digest, preventing source-controlled
    path traversal. Existing objects are re-hashed before being reused.
    """

    def __init__(self, root: str | Path, descriptor_catalog=None) -> None:
        self.root = Path(root).resolve()
        self.root.mkdir(parents=True, exist_ok=True)
        self.descriptor_catalog = descriptor_catalog

    def inspect_publication(self, storage_path: str, snapshot_id: str) -> str:
        """Return valid, absent, or corrupt for a recorded immutable object."""
        if not snapshot_id.startswith("sha256:"):
            return "corrupt"
        digest = snapshot_id.removeprefix("sha256:")
        if len(digest) != 64 or any(ch not in "0123456789abcdef" for ch in digest):
            return "corrupt"
        expected = (self.root / digest[:2] / digest[2:]).resolve()
        supplied = Path(storage_path).resolve()
        if supplied != expected or supplied.parent.parent != self.root:
            return "corrupt"
        if not supplied.exists():
            return "absent"
        if not supplied.is_file():
            return "corrupt"
        try:
            content = supplied.read_bytes()
        except OSError:
            return "corrupt"
        return "valid" if hashlib.sha256(content).hexdigest() == digest else "corrupt"

    async def reconcile_pending_publications(self, ledger, run_id: str | None = None) -> dict[str, int]:
        """Resolve stale intents; active leases are deliberately left untouched."""
        pending = await ledger.list_pending_snapshot_publications(run_id)
        counts = {"recovered": 0, "retry_required": 0, "corrupt": 0, "deferred_active_lease": 0}
        for item in pending:
            inspection = self.inspect_publication(item["storage_path"], item["snapshot_id"])
            resolution = {"valid": "recovered", "absent": "retry_required",
                          "corrupt": "corrupt"}[inspection]
            resolved = await ledger.resolve_snapshot_publication(
                item["publication_id"], resolution)
            if resolved:
                counts[resolution] += 1
            else:
                counts["deferred_active_lease"] += 1
        return counts

    def put(
        self,
        *,
        source_id: str,
        run_id: str,
        content: bytes,
        content_type: str,
        locator: str | None = None,
    ) -> SnapshotDescriptor:
        digest = hashlib.sha256(content).hexdigest()
        directory = self.root / digest[:2]
        directory.mkdir(parents=True, exist_ok=True)
        target = directory / digest[2:]

        if target.exists():
            existing = target.read_bytes()
            if hashlib.sha256(existing).hexdigest() != digest or existing != content:
                raise RuntimeError("snapshot_store_integrity_violation")
        else:
            # A unique temporary file avoids stale-temp collisions after crashes.
            fd, temporary_name = tempfile.mkstemp(prefix="ufdis-", suffix=".tmp", dir=directory)
            temporary = Path(temporary_name)
            try:
                with os.fdopen(fd, "wb") as handle:
                    handle.write(content)
                    handle.flush()
                    os.fsync(handle.fileno())
                # Hard-link publication is atomic and never overwrites an object.
                try:
                    os.link(temporary, target)
                except FileExistsError:
                    existing = target.read_bytes()
                    if hashlib.sha256(existing).hexdigest() != digest or existing != content:
                        raise RuntimeError("snapshot_store_integrity_violation")
            finally:
                temporary.unlink(missing_ok=True)

        descriptor = SnapshotDescriptor(
            snapshot_id=f"sha256:{digest}",
            source_id=source_id,
            run_id=run_id,
            content_sha256=digest,
            byte_length=len(content),
            content_type=content_type,
            locator=locator,
            storage_path=str(target),
        )
        # Register metadata only after the immutable bytes have been published.
        # A catalog failure leaves the content-addressed object intact for retry.
        if self.descriptor_catalog is not None:
            self.descriptor_catalog.register(descriptor)
        return descriptor
