#!/usr/bin/env python3
"""Check script operand packing, callback slots and actor writes on US MIPS and SDK32."""
import csv
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn.mips_const import UC_MIPS_REG_RA, UC_MIPS_REG_PC, UC_MIPS_REG_V0

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
SOURCE = "src/game_A28B0.c"
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

# Entry, table index (None for the reader), instruction count and guards.
CASES = [
    (0x15076624, 0x41, 21, 0),
    (0x15076678, 0x64, 22, 0),
    (0x1507A3E8, None, 16, 13),
    (0x1507A428, 0xCE, 21, 16),
    (0x1507A47C, 0xCF, 22, 18),
    (0x1507A4D4, 0xD0, 21, 16),
]


def native(temp):
    src = (GAME / SOURCE).read_text()
    macro = src[src.index("#define SCRIPT_MASK_WORD"):].split("\n\n", 1)[0]
    functions = []
    for entry, opcode, _, _ in CASES:
        result = "s32" if opcode is None else "void"
        functions.append(re.search(rf"^{result} func_{entry:X}\(void\) \{{.*?^}}", src, re.S | re.M)[0])
    fixture = """#include <ultra64.h>
#include "structs.h"
struct127 actor, *D_800D154C = &actor;
u8 D_800D1890, D_800D1891, D_800D1892, D_800D1893;
""" + macro + "\n" + "\n".join(functions) + r"""
static int run(void) {
    for (u32 i = 0; i < 4096; i++) {
        u32 word = i * 0x01030507U;
        u32 seed = ~i * 0x371569A1U;
        D_800D1890 = word >> 24;
        D_800D1891 = word >> 16;
        D_800D1892 = word >> 8;
        D_800D1893 = word;
        if ((u32)func_1507A3E8() != word) return 1;
        actor.unkF8 = seed;
        func_15076624();
        if ((u32)actor.unkF8 != (seed | word)) return 2;
        actor.unkF8 = seed;
        func_15076678();
        if ((u32)actor.unkF8 != (seed & ~word)) return 3;
        func_1507A428();
        if ((u32)actor.unk94 != ~(word | 1U)) return 4;
        actor.unk94 = seed;
        func_1507A47C();
        if ((u32)actor.unk94 != (seed & ~word)) return 5;
        actor.unk94 = seed;
        func_1507A4D4();
        if ((u32)actor.unk94 != (seed | word)) return 6;
    }
    return 0;
}
void _start(void) {
    int status = run();
    asm volatile("int $0x80"::"a"(1),"b"(status));
    __builtin_unreachable();
}
"""
    flags = """
        -m32 -nostdlib -static -fno-builtin -fno-stack-protector -fno-pie -no-pie
        -fsanitize=undefined -fsanitize-undefined-trap-on-error
        -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -Iinclude -Iinclude/2.0L -Iinclude/2.0L/PR -Iinclude/libc
        -Isrc/libultra/os -Isrc/libultra/audio -Isrc/libultra/io
    """.split()
    binary = temp / "test"
    for opt in ("-O0", "-O2", "-O3"):
        for text, expected in [(fixture, 0), (fixture.replace("<< 24", "<< 23"), 1)]:
            subprocess.run(["gcc", *flags, opt, "-x", "c", "-", "-o", binary],
                           cwd=GAME, input=text.encode(), check=True)
            assert subprocess.run([binary], timeout=10).returncode == expected
    print("SDK32 passed 4096 cases per function and rejected the shifted-byte control at O0/O2/O3")


def guest(obj):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["filename"] == "game_A28B0"]
    u = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    u.mem_map(0, 0x200000)
    u.mem_map(0x15000000, 0x100000)
    u.mem_write(0xD154C, struct.pack(">I", 0x80100000))
    stop = 0x15090000
    for entry, opcode, words, guards in CASES:
        if opcode is not None:
            slot = elf_slot_offset(elf, 0x80086730 + opcode * 4, 4)
            assert struct.unpack_from(">I", elf, slot)[0] == entry
        name = f"func_{entry:X}"
        manifest = [r for r in rows if r["function"] == name]
        assert len(manifest) == guards
        offset = elf_slot_offset(elf, entry, words * 4)
        retail = rom[entry - 0x15000000 + 0x2D4B0:][:words * 4]
        assert elf[offset:offset + words * 4] == retail
        for path in (obj, GAME / "build" / (SOURCE + ".o")):
            code, refs = payload(path, name)
            schedule = [(word, "+".join(f"{kind}:{symbol}" for kind, symbol in refs.get(4*i, ())) or "-")
                        for i, (word,) in enumerate(struct.iter_unpack(">I", code))]
            if path == obj:
                original = schedule
            else:
                changed = {i for i in range(words) if original[i] != schedule[i]}
                for row in manifest:
                    index, remainder = divmod(int(row["offset"], 0), 4)
                    assert not remainder and not row["insert_after"] and row["omit"] in (None, "", "false")
                    changed.remove(index)
                    assert original[index] == (int(row["expected"], 0), row["expected_relocations"])
                    assert schedule[index] == (int(row["replacement"], 0), row["replacement_relocations"])
                assert not changed
            symbols = {sym: int(sym[2:], 16) for items in refs.values() for _, sym in items}
            assert len(refs) == (8 if opcode is None else 10)
            data = struct.pack(f">{words}I", *bound_blob(code, refs, symbols))
            if not guards or path != obj:
                assert data == retail
            u.mem_write(entry, data)
            u.ctl_remove_cache(entry, entry + len(data))
            for i in range(1024):
                word = (i * 0x01030507) & 0xFFFFFFFF
                seed = (~i * 0x371569A1) & 0xFFFFFFFF
                actor = bytearray(struct.pack(">I", seed) * 203)
                u.mem_write(0x100000, bytes(actor))
                u.mem_write(0xD1890, struct.pack(">I", word))
                u.reg_write(UC_MIPS_REG_RA, stop)
                u.reg_write(UC_MIPS_REG_V0, ~word & 0xFFFFFFFF)
                u.emu_start(entry, stop, count=30)
                assert u.reg_read(UC_MIPS_REG_PC) == stop
                if opcode is None:
                    assert u.reg_read(UC_MIPS_REG_V0) == word
                else:
                    value = {0x41: seed | word, 0x64: seed & ~word, 0xCE: ~(word | 1),
                             0xCF: seed & ~word, 0xD0: seed | word}[opcode]
                    struct.pack_into(">I", actor, 0xF8 if opcode < 0xCE else 0x94, value & 0xFFFFFFFF)
                assert u.mem_read(0x100000, len(actor)) == actor
        print(f"{name} passed 1024 raw and 1024 fitted cases")


if __name__ == "__main__":
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "raw.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", raw, SOURCE],
                       cwd=GAME, check=True, capture_output=True)
        guest(raw)
        native(Path(folder))
