#!/usr/bin/env python3
"""Verify the byte-pinned upstream documents against upstream/documents.json."""
import hashlib
import json
from pathlib import Path


def main():
    root = Path(__file__).resolve().parents[1]
    record = json.loads((root / "upstream/documents.json").read_text())["upstream"]
    failures = []
    for document in record["documents"]:
        path = root / document["path"]
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        status = "ok" if digest == document["sha256"] else "MISMATCH"
        print(f"{status:8} {document['path']} {digest}")
        if digest != document["sha256"]:
            failures.append(document["path"])
    if record["tag"] != "v3.1.0" or record["version"] != "3.1.0":
        failures.append("upstream identity")
    return failures


if __name__ == "__main__":
    raise SystemExit(1 if main() else 0)
