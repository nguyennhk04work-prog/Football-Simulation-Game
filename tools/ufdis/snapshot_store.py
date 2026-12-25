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

    def __init__(self, root: str | Path) -> None:
        self.root = Path(root).resolve()
        self.root.mkdir(parents=True, exist_ok=True)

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

        return SnapshotDescriptor(
            snapshot_id=f"sha256:{digest}",
            source_id=source_id,
            run_id=run_id,
            content_sha256=digest,
            byte_length=len(content),
            content_type=content_type,
            locator=locator,
            storage_path=str(target),
        )
