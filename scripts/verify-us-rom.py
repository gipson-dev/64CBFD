#!/usr/bin/env python3
"""Verify a linked US ELF using the two project Makefiles and private assets."""

import hashlib
from pathlib import Path
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"


def check_image(path, reference, checksum):
    expected = checksum.read_text().strip()
    actual = hashlib.sha1(path.read_bytes()).hexdigest()
    if actual != expected:
        raise SystemExit(f"{path.name} SHA-1 {actual}, expected {expected}")
    subprocess.run(["cmp", path, reference], check=True)
    print(f"{path.name}  {path.stat().st_size:,} bytes  SHA-1 {actual}", flush=True)


def verify():
    elf = GAME / "build/conker.us.elf"
    # GNU Make and the original split rule require a path without spaces.
    with tempfile.TemporaryDirectory(prefix="cbfd-us-", dir="/tmp") as directory:
        work = Path(directory)
        assets = work / "assets"
        assets.mkdir()
        target = work / "conker.us"
        snapshot = work / "conker.us.elf"
        shutil.copyfile(elf, snapshot)
        digest = hashlib.sha256(snapshot.read_bytes()).hexdigest()
        print("Linked ELF SHA-256", digest, flush=True)
        sections = ["header", "boot", "init", "game.rzip", "debugger"]
        subprocess.run([
            "make", "--no-print-directory", "VERSION=us", f"BUILD_DIR={work}",
            "-o", f"{target}.elf", *(f"{target}.{name}.bin" for name in sections)
        ], cwd=GAME, check=True)

        extracted = work / "extracted.bin"
        with extracted.open("wb") as output:
            for part in ("header", "boot", "init", "game.code", "game.data", "debugger"):
                output.write((work / f"conker.us.{part}.bin").read_bytes())
        check_image(extracted, GAME / "conker.us.bin", GAME / "conker.us.sha1")

        # Never substitute an existing compressed Game or stale code asset.
        for name in sections:
            output = "game.us.rzip" if name == "game.rzip" else f"{name}.us"
            (assets / f"{output}.bin").symlink_to(work / f"conker.us.{name}.bin")
        for source in (ROOT / "assets").glob("*.bin"):
            dest = assets / source.name
            if source.name != "game.us.bin" and not dest.is_symlink():
                dest.symlink_to(source)
        (assets / "rzip").symlink_to(ROOT / "assets/rzip", target_is_directory=True)
        for name in ("Makefile", "conker.ld", "conker.us.sha1"):
            (work / name).symlink_to(ROOT / name)
        # The top-level extraction rule must never replace our new RZIP.
        subprocess.run([
            "make", "--no-print-directory", "VERSION=us",
            "-o", "assets/game.us.rzip.bin", "all"
        ], cwd=work, check=True)
        check_image(work / "build/conker.us.z64", ROOT / "baserom.us.z64",
                    ROOT / "conker.us.sha1")
        if hashlib.sha256(elf.read_bytes()).hexdigest() != digest:
            raise SystemExit("Linked ELF changed during verification")


if __name__ == "__main__":
    verify()
