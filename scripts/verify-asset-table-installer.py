"""Check the asset table installer against the US build and alias tests."""
import csv
import ctypes
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_1502AB04"
SOURCE = "src/game_57FA0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(tmp, source, raw, fitted, table):
    with table.open() as stream:
        assert all(row["function"] != NAME for row in csv.DictReader(stream))
    code, refs = payload(raw, NAME)
    assert len(code) == 388 and len(refs) == 9
    assert (code, refs) == payload(fitted, NAME)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x1502AB04
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    words = tuple(bound_blob(code, refs, symbols))
    assert words == struct.unpack_from(">97I", rom, 0x57FB4)
    assert words == struct.unpack_from(">97I", elf, pos)
    check_overlap(tmp, source.read_text(), words)


def check_overlap(tmp, source, words):
    from tools.tests.test_game_cache_installer_candidates import (
        CACHE, INPUT, CacheInstallerOracle, memory_case,
    )

    layout = source[source.index("typedef struct AssetTableCache57FA0"):
                    source.index("extern u32 D_800C3D60")]
    start = source.index("void " + NAME, source.index(layout))
    body = source[start:source.index("\n}", start)+2]
    fixture = tmp / "cache.c"
    fixture.write_text("""
#include <strings.h>
typedef unsigned int u32;
typedef int s32;
""" + layout + "AssetTableCache57FA0 D_800C3D68[16];\n" + body)
    builds = []
    word = ctypes.c_uint32
    for opt in ("-O0", "-O2", "-O3"):
        path = tmp / (opt + ".so")
        subprocess.run(["cc", opt, "-shared", "-fPIC", fixture, "-o", path], check=True)
        lib = ctypes.CDLL(str(path))
        install = getattr(lib, NAME)
        install.argtypes = [ctypes.c_int32, ctypes.c_void_p, word, word]
        install.restype = None
        builds.append((install, (word * 64).in_dll(lib, "D_800C3D68")))

    def read(memory, base, size):
        return struct.unpack(f">{size}I", bytes(memory[base+i] for i in range(size*4)))

    visits = set()
    cases = 0
    for phase in range(3):
        memory = memory_case(phase)
        initial = read(memory, CACHE, 64)
        external = (word * 32)(*read(memory, INPUT, 32))
        for count in range(17):
            pointers = [CACHE+i*4 for i in range(65-2*count)]
            pointers.append(INPUT if count else 0)
            for ptr in pointers:
                args = (count, ptr, 0xFFFFFFFF-phase, 0xFFFFFFF8+phase)
                guest = CacheInstallerOracle(list(words), memory, args).run()
                visits.update(guest.visits)
                expected = read(guest.memory, CACHE, 64)
                for install, cache in builds:
                    cache[:] = initial
                    address = ctypes.addressof(external) if ptr == INPUT else (
                        ctypes.addressof(cache) + ptr - CACHE if ptr else None)
                    install(count, address, *args[2:])
                    assert tuple(cache) == expected, (args, install)
                cases += 1
    assert cases == 2550 and len(visits) == 97
    print(f"{cases} guest cases, {cases * len(builds)} native comparisons, 97 words covered")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    recipe, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "raw.o"
        subprocess.run([*shlex.split(recipe)[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(folder, GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
