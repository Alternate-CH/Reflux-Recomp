#!/usr/bin/env python3
"""
BYOA Asset Packager for Drunken Goddess Reflux (Pukey Goddess Shot Trick).

Converts a user's legally owned Windows installation into a portable
`byoa_assets.zip` ready for import into the Godot 4 Android/Desktop port.

Zero third-party dependencies (Python 3.8+ standard library only).
"""

import argparse
import hashlib
import json
import sys
import zipfile
from datetime import datetime, timezone
from pathlib import Path

REQUIRED_PAKS_DIR = Path("PUKEY_GODDESS_SHOT_TRICK") / "Content" / "Paks"
REQUIRED_EXTS = (".pak", ".utoc", ".ucas")


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def verify_game_dir(game_dir: Path) -> list[Path]:
    if not game_dir.exists() or not game_dir.is_dir():
        raise FileNotFoundError(f"Game directory not found: {game_dir}")

    paks_dir = game_dir / REQUIRED_PAKS_DIR
    if not paks_dir.is_dir():
        raise FileNotFoundError(
            f"Missing required UE5 Paks directory: {paks_dir}\n"
            "Make sure --game-dir points to your Drunken Goddess Reflux folder."
        )

    archives = sorted(
        p for p in paks_dir.iterdir()
        if p.is_file() and p.suffix.lower() in REQUIRED_EXTS
    )
    if not archives:
        raise FileNotFoundError(
            f"No .pak / .utoc / .ucas archives found in {paks_dir}"
        )
    return archives


def build_byoa_zip(
    game_dir: Path,
    output_zip: Path,
    audio_format: str = "mp3",
    include_gifs: bool = True,
    include_illust: bool = True,
    include_checksums: bool = False,
) -> dict:
    archives = verify_game_dir(game_dir)

    manifest = {
        "game": "Drunken Goddess Reflux (Pukey Goddess Shot Trick)",
        "format_version": 1,
        "created_at": datetime.now(timezone.utc).isoformat(),
        "source_archives": [
            {
                "name": p.name,
                "size": p.stat().st_size,
                **({"sha256": sha256_file(p)} if include_checksums else {}),
            }
            for p in archives
        ],
        "counts": {"gifs": 0, "illust": 0, "audio": 0},
        "files": [],
    }

    output_zip.parent.mkdir(parents=True, exist_ok=True)
    added_test_png = False

    with zipfile.ZipFile(output_zip, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as zf:
        # 1. Loose GIF animations from _Bonus/DigitalArtbook/GIF/
        gif_dir = game_dir / "_Bonus" / "DigitalArtbook" / "GIF"
        if include_gifs and gif_dir.is_dir():
            for src in sorted(gif_dir.rglob("*.gif")):
                rel = src.relative_to(gif_dir).as_posix()
                arc = f"gifs/{rel}"
                zf.write(src, arcname=arc)
                manifest["files"].append(arc)
                manifest["counts"]["gifs"] += 1

        # 2. Loose PNG illustrations from _Bonus/DigitalArtbook/Illust/
        illust_dir = game_dir / "_Bonus" / "DigitalArtbook" / "Illust"
        if include_illust and illust_dir.is_dir():
            for src in sorted(illust_dir.rglob("*.png")):
                rel = src.relative_to(illust_dir).as_posix()
                arc = f"illust/{rel}"
                zf.write(src, arcname=arc)
                manifest["files"].append(arc)
                manifest["counts"]["illust"] += 1

                # Provide a root test.png for the Godot 4 BYOA preview screen
                if not added_test_png and src.name == "Still_CounterFam.png":
                    zf.write(src, arcname="test.png")
                    manifest["files"].append("test.png")
                    added_test_png = True

            if not added_test_png:
                first_png = next(iter(sorted(illust_dir.rglob("*.png"))), None)
                if first_png is not None:
                    zf.write(first_png, arcname="test.png")
                    manifest["files"].append("test.png")

        # 3. Soundtrack audio from _Bonus/_OST/<format>/
        if audio_format != "none":
            ost_dir = game_dir / "_Bonus" / "_OST" / audio_format
            if ost_dir.is_dir():
                for src in sorted(ost_dir.iterdir()):
                    if src.is_file() and src.suffix.lower() == f".{audio_format}":
                        arc = f"audio/{src.name}"
                        zf.write(src, arcname=arc)
                        manifest["files"].append(arc)
                        manifest["counts"]["audio"] += 1

        # 4. Write manifest.json at archive root (required by ByoaGate)
        zf.writestr("manifest.json", json.dumps(manifest, indent=2) + "\n")

    return manifest


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Package your own Drunken Goddess Reflux files into byoa_assets.zip."
    )
    parser.add_argument(
        "--game-dir",
        type=Path,
        required=True,
        help='Path to your "Drunken Goddess Reflux" game folder.',
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=Path("byoa_assets.zip"),
        help="Output zip path (default: byoa_assets.zip).",
    )
    parser.add_argument(
        "--audio-format",
        choices=("mp3", "flac", "wav", "none"),
        default="mp3",
        help="OST format to include (default: mp3; use 'none' for smallest zip).",
    )
    parser.add_argument(
        "--no-gifs",
        action="store_true",
        help="Skip packing _Bonus/DigitalArtbook/GIF files.",
    )
    parser.add_argument(
        "--no-illust",
        action="store_true",
        help="Skip packing _Bonus/DigitalArtbook/Illust PNG files.",
    )
    parser.add_argument(
        "--checksums",
        action="store_true",
        help="Compute SHA-256 hashes of the UE5 archive files (slower on large files).",
    )
    args = parser.parse_args()

    try:
        manifest = build_byoa_zip(
            game_dir=args.game_dir,
            output_zip=args.output,
            audio_format=args.audio_format,
            include_gifs=not args.no_gifs,
            include_illust=not args.no_illust,
            include_checksums=args.checksums,
        )
    except (FileNotFoundError, ValueError) as exc:
        print(f"BYOA CONVERSION FAILED: {exc}", file=sys.stderr)
        return 1

    size_mb = args.output.stat().st_size / (1024 * 1024)
    c = manifest["counts"]
    print(f"Created: {args.output.resolve()} ({size_mb:.1f} MB)")
    print(f"Packed:  {c['gifs']} GIFs, {c['illust']} PNGs, {c['audio']} audio tracks")
    print("Note: UE5 IoStore (.pak/.ucas/.utoc) extraction requires FModel or retoc.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())