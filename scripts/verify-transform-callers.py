#!/usr/bin/env python3
"""Verify direct IDO matches and the shared trigonometry and matrix paths."""
import csv
import itertools
import math
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE.parent))
from tools.experiments.game_paired_ground_constructor_match import payload

TARGETS = {
    "build/src/game_83300.c.o": ("func_1505A184", 8),
    "build/src/game/generated_142560.c.o": ("func_1511F31C", 5),
}


def compiler():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = {r["function"] for r in csv.DictReader(stream)}
    plan = subprocess.check_output(["make", "-Bn", *TARGETS], cwd=GAME, text=True).splitlines()
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        for obj, (name, count) in TARGETS.items():
            assert name not in guards
            command = next(l for l in plan if "/cc -c " in l and f" -o {obj}.compact " in l)
            args = shlex.split(command)
            source = args[-1]
            if source.startswith("build/"):
                recipe = next(l for l in plan if l.endswith(" > " + source))
                source = Path(tmp) / "processed.c"
                with source.open("wb") as stream:
                    subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
            raw = Path(tmp) / "raw.o"
            subprocess.run([*args[:-2], raw, source], cwd=GAME, check=True)
            code, refs = payload(raw, name)
            assert len(code) == 204 and len(refs) == count
            assert (code, refs) == payload(GAME / obj, name)


def exercise(code, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, data)
    stack = 0x80180000
    stop = 0x15001000
    trace = []
    matrix = struct.pack(">16f", 1, 0, 0, 2, 0, 1, 0, 3, 0, 0, 1, 4, 1.5, -2.5, 3.5, 5)

    def hook(uc, pc, size, user):
        trace.append(pc)
        if pc == stop:
            uc.emu_stop()
        elif pc == 0x151149AC:
            assert uc.reg_read(reg.UC_MIPS_REG_A0) == 0xAB
            uc.reg_write(reg.UC_MIPS_REG_V0, actor)
            uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))
        elif pc == 0x1511490C:
            assert uc.reg_read(reg.UC_MIPS_REG_A1) == actor
            address = uc.reg_read(reg.UC_MIPS_REG_A0)
            assert address == stack - 0x90 + 0x48
            uc.mem_write(address & 0x1FFFFFFF, matrix)
            uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, hook)

    def call(pc, *args):
        trace.clear()
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
        cpu.emu_start(pc, 0, count=1000)
        assert trace[-1] == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack

    def bits(v):
        return struct.unpack(">I", struct.pack(">f", v))[0]

    for yaw, distance, pitch in itertools.product(
            (0, 1, 16384, 32768, 49152, 65535), (-10, 0, 2000), (-90, -15, 0, 30, 90)):
        cpu.mem_write(0x180010, struct.pack(">II", 0x80100004, 0x80100008))
        cpu.mem_write(0x100000, bytes([255])*12)
        call(0x1505A184, yaw, bits(distance), bits(pitch), 0x80100000)
        assert trace.count(0x150AD780) == 2 and trace.count(0x150AD78C) == 4
        x, z, y = struct.unpack(">fff", cpu.mem_read(0x100000, 12))
        angle = yaw * math.tau / 65536
        radius = distance * 0.5 * math.cos(math.radians(pitch))
        expected = radius*math.cos(angle), -radius*math.sin(angle), -distance*0.5*math.sin(math.radians(pitch))
        assert all(abs(a-b) < 0.002 for a, b in zip((x, z, y), expected))

    # Stub only actor lookup and matrix construction. Execute the real transform.
    for kind, category, actor in itertools.product((0, 0x8005), (0, 0x35), (0, 0x80110000)):
        cpu.mem_write(0x100010, bytes([255])*6)
        cpu.mem_write(0x10003E, bytes.fromhex("CDAB"))
        cpu.mem_write(0x100054, struct.pack(">H", kind))
        cpu.mem_write(0xBE9F0, struct.pack(">I", category))
        call(0x1511F31C, 0x80100000)
        eligible = kind == 0x8005 and category == 0x35
        assert trace.count(0x151149AC) == int(eligible)
        assert trace.count(0x150A7960) == int(eligible and bool(actor))
        result = struct.unpack(">hhh", cpu.mem_read(0x100010, 6))
        assert result == ((-1, 220, 552) if eligible and actor else (-1, -1, -1))

    # The four-output entry returns via t9 after the XYZ helper returns to 150A7A14.
    cpu.mem_write(0x110000, matrix)
    cpu.mem_write(0x180010, struct.pack(">4I", *(0x80100000 + 4*i for i in range(4))))
    call(0x150A7A00, 0x80110000, bits(1), bits(2), bits(3))
    assert trace.index(0x150A7960) < trace.index(0x150A7A14) < trace.index(0x150A7A40)
    assert struct.unpack(">4f", cpu.mem_read(0x100000, 16)) == (2.5, -0.5, 6.5, 25)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    compiler()
    read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    for pair in (reference, linked):
        exercise(*pair)
    print("102 raw words, 13 relocations, 99 guest cases per image")
