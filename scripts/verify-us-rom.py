#!/usr/bin/env python3
"""Verify a linked US ELF using the two project Makefiles and private assets."""

import hashlib
from pathlib import Path
import re
import shutil
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
US_RANGES = {
    "assets/header.us.bin": (0, 0x40),
    "assets/boot.us.bin": (0x40, 0x1000),
    "assets/init.us.bin": (0x1000, 0x2D4B0),
    "assets/game.us.rzip.bin": (0x42450, 0x19EA88),
    "assets/debugger.us.bin": (0x19EA88, 0x1A37E0),
}


def check_segments(work, reference, fresh):
    """Read the US input streams directly, without linking the outer ROM."""
    layout = (work / "conker.ld").read_text()
    paths = re.findall(r"^\s*build/(assets/[^()\s]+)\.o\(\.data\);", layout, re.M)
    if fresh.keys() != US_RANGES.keys():
        raise ValueError("Expected all five rebuilt US inputs")
    if len(paths) != 63 or len(set(paths)) != 63 or not fresh.keys() <= set(paths):
        raise ValueError("Unexpected US layout or missing rebuilt section")
    digest = hashlib.sha256()
    with reference.open("rb") as rom:
        for name in paths:
            start = rom.tell()
            source = fresh.get(name, work / name)
            with source.open("rb") as stream:
                while chunk := stream.read(1024 * 1024):
                    offset = rom.tell()
                    retail = rom.read(len(chunk))
                    if chunk != retail:
                        first = next((i for i, (x, y) in enumerate(zip(chunk, retail))
                                      if x != y), len(retail))
                        raise ValueError(f"{name} differs at ROM offset {offset + first:#x}")
                    digest.update(chunk)
            if rom.tell() == start:
                raise ValueError(f"Empty ROM input {name}")
            if name in fresh:
                if (start, rom.tell()) != US_RANGES[name]:
                    raise ValueError(f"Wrong ROM boundaries for {name}")
                print(f"{name} [{start:#010x}, {rom.tell():#010x})", flush=True)
        if rom.tell() != 0x4000000 or rom.read(1):
            raise ValueError(f"US streams do not cover exactly 64 MiB at {rom.tell():#x}")
    print("Direct US streams", len(paths), "SHA-256", digest.hexdigest(), flush=True)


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
        fresh = {}
        for name in sections:
            output = "game.us.rzip" if name == "game.rzip" else f"{name}.us"
            source = work / f"conker.us.{name}.bin"
            fresh[f"assets/{output}.bin"] = source
            (assets / f"{output}.bin").symlink_to(source)
        for source in (ROOT / "assets").glob("*.bin"):
            dest = assets / source.name
            if source.name != "game.us.bin" and not dest.is_symlink():
                dest.symlink_to(source)
        (assets / "rzip").symlink_to(ROOT / "assets/rzip", target_is_directory=True)
        for name in ("Makefile", "conker.ld", "conker.us.sha1"):
            (work / name).symlink_to(ROOT / name)
        check_segments(work, ROOT / "baserom.us.z64", fresh)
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
