# Drunken Goddess Reflux — BYOA Project

**Bring Your Own Assets (BYOA):** This repository contains zero copyrighted game assets, binaries, or media. You **must** supply your own legally owned copy of *Drunken Goddess Reflux* (*Pukey Goddess Shot Trick*) to verify, extract, and run the project.

Work in progress. Planned platforms: Linux, Android, and Nintendo Switch.

## Directory Layout

- `game_files/` — Place or symlink your Steam installation here (gitignored).
- `extracted/` — Target directory for locally unpacked assets (gitignored).
- `tools/` — BYOA verification and local UE5 asset-extraction scripts.
- `manifests/` — Expected file structure and optional SHA-256 checksums.
- `src/` — Clean-room game logic and runtime BYOA gate.
- `docs/` — Reverse-engineering notes, data schemas, and format specs.

## Quick Start

1. Run the BYOA verifier against your Steam game folder:
   ```bash
   python3 tools/verify_byoa.py --game-dir "/path/to/Drunken Goddess Reflux"
   ```
2. If your game files are missing or invalid, the verifier and runtime will refuse to proceed.
