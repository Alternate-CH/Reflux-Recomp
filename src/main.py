#!/usr/bin/env python3
"""Runtime entry point with mandatory BYOA gate."""

import json
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
LOCKFILE_PATH = REPO_ROOT / ".byoa_verified.json"
EXTRACTED_DIR = REPO_ROOT / "extracted"


def check_byoa_gate() -> None:
    if not LOCKFILE_PATH.exists():
        print(
            "ERROR: Game files not verified. Run `python3 tools/verify_byoa.py --game-dir <path>` first.",
            file=sys.stderr,
        )
        raise SystemExit(1)

    data = json.loads(LOCKFILE_PATH.read_text(encoding="utf-8"))
    if not data.get("verified"):
        print("ERROR: Invalid BYOA verification lockfile.", file=sys.stderr)
        raise SystemExit(1)

    if not any(p.name != ".gitkeep" for p in EXTRACTED_DIR.iterdir()):
        print(
            "ERROR: extracted/ is empty. Extract your own game assets before launching.",
            file=sys.stderr,
        )
        raise SystemExit(1)


def main() -> int:
    check_byoa_gate()
    print("BYOA gate passed. Ready to initialize game runtime.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
