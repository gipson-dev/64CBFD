#!/usr/bin/env python3
"""Rebuild committed US sources and pinned tools in a fresh Linux directory.

Run from the decomp checkout under WSL with the normal build dependencies.
Only the private baserom.us.z64 is copied from the worktree. Output is a
JSON receipt on stdout. Build logs go to stderr.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess as sp
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
ROM_SHA1 = "4cbadd3c4e0729dec46af64ad018050eada4f47a"
STREAMS = ("header.us", "boot.us", "init.us", "game.us.rzip", "debugger.us")


def require(ok, message):
    if not ok:
        raise RuntimeError(message)


def digest(path, algorithm="sha256"):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, algorithm).hexdigest()


def git(path, *args):
    return sp.check_output(["git", *args], cwd=path, text=True).strip()


def export(work, path, rev, files):
    dest = work / path
    dest.mkdir(exist_ok=True, parents=True)
    with sp.Popen(["git", "archive", rev, "--", *files], cwd=ROOT / path,
                  stdout=sp.PIPE) as proc:
        sp.run(["tar", "-x", "-C", dest], stdin=proc.stdout, check=True)
        require(proc.wait() == 0, f"Cannot export {path} at {rev}")


def stage(work):
    revisions = {".": git(ROOT, "rev-parse", "HEAD")}
    export(work, ".", revisions["."], ["Makefile", "conker.us.yaml", "game.us.rzip.yaml",
                                     "conker.us.sha1", "config", "conker", "scripts", "ido"])
    for path in ("tools", "tools/n64splat", "tools/asm-processor", "tools/CBFD_rabbitizer"):
        parent = Path(path).parent
        entry = git(ROOT / parent, "ls-tree", revisions[str(parent)], Path(path).name).split()
        require(entry[:2] == ["160000", "commit"], f"Missing gitlink for {path}")
        revisions[path] = entry[2]
        export(work, path, entry[2], ["."])
    for name in ("build", "assets", "conker/build", "conker/conker.us.bin", "conker/progress.csv"):
        require(not (work / name).exists(), f"Unexpected staged input {name}")
    rom = work / "baserom.us.z64"
    shutil.copyfile(ROOT / rom.name, rom)
    require(rom.stat().st_size == 2**26 and digest(rom, "sha1") == ROM_SHA1,
            "Private US ROM size or SHA-1 mismatch")
    return revisions


def audit(work, jobs):
    revisions = stage(work)
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE="1", TMPDIR=str(work))
    for var in ("MAKEFLAGS", "MFLAGS", "GNUMAKEFLAGS", "MAKEFILES", "MAKEOVERRIDES"):
        env.pop(var, None)

    def make(*args, capture=False):
        return sp.run(["make", "--no-print-directory", *args], cwd=work,
                      stdout=sp.PIPE if capture else sys.stderr, env=env,
                      check=True, text=True).stdout

    game = work / "conker"
    build = game / "build"
    make("extract")
    make("-C", "conker", "extract")
    require(not any(build.rglob("*.o")), "Extraction supplied compiled objects")
    make("-C", "conker", f"-j{jobs}", "all")
    code = build / "conker.us.bin"
    sp.run(["cmp", code, game / "conker.us.bin"], check=True)
    elf = build / "conker.us.elf"
    elf_hash = digest(elf)
    link_map = (build / "conker.us.map").read_text()
    objects = set(re.findall(r"^LOAD (\S+\.o)$", link_map, re.M))
    require(objects and objects == {str(p.relative_to(game)) for p in build.rglob("*.o")},
            "Clean object set differs from the linker map")

    # Remove the five extracted streams from the outer build's input directory.
    saved = work / "extracted-streams"
    saved.mkdir()
    for section in STREAMS:
        path = work / "assets" / (section + ".bin")
        path.rename(saved / path.name)
    make("-C", "conker", "replace")
    for original in saved.iterdir():
        sp.run(["cmp", original, work / "assets" / original.name], check=True)
    make(f"-j{jobs}", "all")
    image = work / "build/conker.us.z64"
    sp.run(["cmp", image, work / "baserom.us.z64"], check=True)
    require(digest(image, "sha1") == ROM_SHA1, "Unexpected ROM digest")

    make("-C", "conker", "progress.csv")
    result = make("-C", "conker", "match-progress", capture=True)
    print(result, file=sys.stderr)
    counts = {}
    for section, exact, total in re.findall(
            r"^\| (total|init|game|debugger) \| (\d+) / (\d+) \(100\.00%\) \| 0 \| 0 \|$", result, re.M):
        require(int(exact) == int(total) > 0, f"Incomplete {section} match")
        counts[section] = int(total)
    require(set(counts) == {"total", "init", "game", "debugger"} and
            counts["total"] == sum(counts.values()) - counts["total"],
            "Incomplete linked match report")
    require(digest(elf) == elf_hash, "Linked ELF changed during verification")
    return dict(revisions=revisions, linked_objects=len(objects), matched=counts,
                linked_elf_sha256=elf_hash, code_sha256=digest(code), code_bytes=code.stat().st_size,
                progress_sha256=digest(game / "progress.csv"), rebuilt_streams=list(STREAMS),
                rom_bytes=image.stat().st_size, rom_sha1=digest(image, "sha1"), rom_sha256=digest(image))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("-j", type=int, default=6)
    args = parser.parse_args()
    require(args.j > 0, "Specify a positive job count")
    with tempfile.TemporaryDirectory(prefix="cbfd-clean-", dir="/tmp") as directory:
        receipt = audit(Path(directory), args.j)
    print(json.dumps(receipt, indent=2))
