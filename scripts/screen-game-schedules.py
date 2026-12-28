"""Screen guarded Game functions for instruction permutations using fresh IDO objects.

Run from the project WSL environment. A positive result identifies a candidate
for source work. It does not prove the orders are interchangeable or safe.
"""
import csv
import re
import shlex
import struct
import subprocess
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def signatures(body, relocations):
    return [(word, tuple(relocations.get(i * 4, ())))
            for i, (word,) in enumerate(struct.iter_unpack(">I", body))]


def candidates():
    with (GAME / "progress.csv").open(newline="") as stream:
        game = {(r["filename"], r["function"]): r for r in csv.DictReader(stream)
                if r["section"] == "game" and r["language"] == "c"}
    groups = defaultdict(list)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            key = row["filename"], row["function"]
            if key in game:
                groups[key].append(row)
    for key, rows in groups.items():
        if any(r["insert_after"] or r["omit"] == "true" for r in rows):
            continue
        if Counter(int(r["expected"], 0) for r in rows) == Counter(
                int(r["replacement"], 0) for r in rows):
            yield game[key], rows


def inspect(tmp):
    plan = subprocess.check_output(["make", "-Bn", "build/conker.us.bin"],
                                   cwd=GAME, text=True)
    commands = {}
    sources = dict(re.findall(r"--function-object (\w+)=([^\s]+\.compact)", plan))
    for line in plan.splitlines():
        if "/cc -c " in line and ".compact " in line:
            cmd = shlex.split(line)
            if cmd[-3] == "-o" and cmd[-2].endswith(".compact"):
                commands[cmd[-2]] = cmd
                if cmd[-2].endswith(".c.o.compact"):
                    commands[Path(cmd[-1]).stem] = cmd
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for entry, rows in candidates():
        owner, name = entry["filename"], entry["function"]
        cmd = commands[sources.get(name, owner)]
        assert cmd[-3] == "-o" and cmd[-2].endswith(".compact")
        obj = tmp / Path(cmd[-2]).name
        if not obj.exists():
            source = cmd[-1]
            if source.startswith("build/"):
                recipe, = [line for line in plan.splitlines() if line.endswith(" > " + source)]
                source = tmp / Path(source).name
                args = shlex.split(recipe.split(" > ")[0])
                assert args[1].endswith("/asm_processor.py")
                with source.open("wb") as output:
                    subprocess.run(args, cwd=GAME, stdout=output, check=True)
            subprocess.run(cmd[:-2] + [obj, source], cwd=GAME, check=True)
        raw = signatures(*payload(obj, name))
        fitted = signatures(*payload(GAME / commands[owner][-2][:-8], name))
        va, size = int(entry["offset"]), int(entry["length"])
        at = elf_slot_offset(elf, va, size)
        pos = va - 0x14FD2B50
        assert elf[at:at+size] == rom[pos:pos+size], name
        assert size > 0 and len(rom[pos:pos+size]) == size, name
        assert len(raw) == len(fitted) <= size // 4, name
        for row in rows:
            i = int(row["offset"], 0) // 4
            assert raw[i][0] == int(row["expected"], 0), name
            assert fitted[i][0] == int(row["replacement"], 0), name
        changes = [4*i for i, (x, y) in enumerate(zip(raw, fitted)) if x != y]
        sites = {int(row["offset"], 0) for row in rows}
        assert len(sites) == len(rows) and all(i % 4 == 0 for i in sites), name
        if Counter(raw) != Counter(fitted):
            status = "other object differences"
        elif set(changes) != sites:
            status = "check extra or unchanged sites"
        else:
            status = "permutation"
        yield status, len(rows), len(raw), name, owner


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Run without -O so all validation checks are enabled")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        results = sorted(inspect(Path(directory)))
    for status, guards, words, name, owner in results:
        print(f"{name} {guards:3} guards {words:4} words {owner} {status}")
    print(dict(Counter(row[0] for row in results)))
