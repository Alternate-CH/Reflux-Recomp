#!/usr/bin/env python3
"""BYOA gatekeeper: verifies the user supplied their own Drunken Goddess Reflux files."""

import argparse
import hashlib
import json
import sys
from pathlib import Path
from unittest import result

REPO_ROOT = Path(__file__).resolve().parent.parent
MANIFEST_PATH = REPO_ROOT / "manifests" / "byoa_manifest.json"
LOCKFILE_PATH = REPO_ROOT / ".byoa_verified.json"


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def verify_game_dir(game_dir: Path) -> dict:
    if not game_dir.exists() or not game_dir.is_dir():
        raise FileNotFoundError(f"Game directory not found: {game_dir}")

    manifest = json.loads(MANIFEST_PATH.read_text(encoding="utf-8"))

    for rel in manifest.get("required_paths", []):
        target = game_dir / rel
        if not target.exists():
            raise FileNotFoundError(f"Missing required path: {target}")

    found_archives = []
    for ext in manifest.get("required_extensions", []):
        found_archives.extend(str(p.relative_to(game_dir)) for p in game_dir.rglob(f"*{ext}"))

    if not found_archives:
        raise FileNotFoundError(
            "No UE5 archive files (.pak/.utoc/.ucas) found in the provided directory."
        )

    for rel_file, expected_hash in manifest.get("optional_sha256", {}).items():
        file_path = game_dir / rel_file
        if not file_path.exists():
            raise FileNotFoundError(f"Missing checksummed file: {file_path}")
        actual_hash = sha256_file(file_path)
        if actual_hash.lower() != expected_hash.lower():
            raise ValueError(
                f"Checksum mismatch for {rel_file}: expected {expected_hash}, got {actual_hash}"
            )

    return {
        "verified": True,
        "game_dir": str(game_dir.resolve()),
        "archives_found": sorted(found_archives),
    }


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Verify local Drunken Goddess Reflux game files (BYOA)."
    )
    parser.add_argument(
        "--game-dir",
        type=Path,
        default=REPO_ROOT / "game_files",
        help="Path to your legally owned Drunken Goddess Reflux / PUKEY_GODDESS_SHOT_TRICK folder.",
    )
    args = parser.parse_args()

    try:
        result = verify_game_dir(args.game_dir)
    except (FileNotFoundError, ValueError) as exc:
        print(f"BYOA CHECK FAILED: {exc}", file=sys.stderr)
        print(
            "Provide your own game files via --game-dir or inside game_files/ to continue.",
            file=sys.stderr,
        )
        return 1

    LOCKFILE_PATH.write_text(
        json.dumps(result, indent=2) + "\n", encoding="utf-8"
    )
    print(f"BYOA check passed. Found {len(result['archives_found'])} archive(s).")
    print(f"Wrote lockfile: {LOCKFILE_PATH}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
