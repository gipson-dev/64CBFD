"""Check the conversion mask and quarter-turn immediates in three guarded Game slots."""

import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob


# Owner, function address, raw and fitted byte lengths, remaining guards,
# raw offsets, fitted offsets, raw and fitted quarter-turn instructions.
CASES = [
    ("200930", 0x151D40D4, 532, 532, 2, (0xA4, 0xDC), (0xA4, 0xDC), 0x25E2C000, 0x25E2C000),
    ("105FC0", 0x150D942C, 2120, 2128, 47, (0x504, 0x52C), (0x508, 0x530), 0x25A6C000, 0x25A6C000),
    ("49D30", 0x1502178C, 1580, 1580, 263, (0x474, 0x498), (0x474, 0x498), 0x2582C000, 0x244CC000),
]


def literals(image, offsets, quarter):
    code, refs = image
    for offset, word in zip(offsets, (0x3C018000, quarter)):
        assert offset not in refs
        assert struct.unpack_from(">I", code, offset)[0] == word


def check():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = list(csv.DictReader(stream))
    objects = ["build/src/game/generated_" + row[0] + ".c.o" for row in CASES]
    plan = subprocess.check_output(["make", "-Bn", *objects], cwd=GAME, text=True)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        for obj, case in zip(objects, CASES):
            _, addr, before, after, count, src, dst, raw_add, fitted_add = case
            name = f"func_{addr:08X}"
            rows = [row for row in guards if row["function"] == name]
            assert len(rows) == count
            assert all("D_7FFFC000" not in row["replacement_relocations"] for row in rows)
            cmd = shlex.split(next(line for line in plan.splitlines()
                                   if "/cc -c " in line and f" -o {obj}.compact " in line))
            out = Path(tmp) / "raw.o"
            subprocess.run([*cmd[:-2], out, cmd[-1]], cwd=GAME, check=True)
            raw = payload(out, name)
            fitted = payload(GAME / obj, name)
            assert (len(raw[0]), len(fitted[0])) == (before, after)
            literals(raw, src, raw_add)
            literals(fitted, dst, fitted_add)
            if addr == 0x151D40D4:
                assert raw[1] == fitted[1]
                diffs = [i for i in range(0, before, 4)
                         if raw[0][i:i+4] != fitted[0][i:i+4]]
                assert diffs == [0x44, 0x4C]
                assert raw[0][0x44:0x48] == fitted[0][0x4C:0x50]
                assert raw[0][0x4C:0x50] == fitted[0][0x44:0x48]
            words = bound_blob(*fitted, symbols)
            linked = struct.pack(f">{after // 4}I", *words)
            start = elf_slot_offset(elf, addr, after)
            pos = addr - 0x15000000 + 0x2D4B0
            assert linked == elf[start:start + after] == rom[pos:pos + after]
            print(name, after, "retail bytes verified,", count, "guards remain")


if __name__ == "__main__":
    check()
