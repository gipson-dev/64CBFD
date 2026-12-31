#!/usr/bin/env python3
"""Exercise actor script command 0xC0 and its reused stack destination in MIPS."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ENTRY, LOOP, NEXT = 0x15079B30, 0x1507BCD0, 0x1507BD74
SP, SCRIPT, SCRATCH = 0x801E0000, 0x80110000, 0x80120000
TABLE, FIELDS, OPS = 0x80086A30, 0x8009A19C, 0x8009A1C8
PLAYERS, STRIDE = 0x800CC2D0, 812
ACTOR, OTHER = PLAYERS + STRIDE, PLAYERS + 2 * STRIDE
CURRENT, INDEX = 0x800D154C, 0x800C3E78
RESOLVE, LOOKUP, HEADING = 0x15083FB0, 0x1507BB28, 0x15079A98
COUNTERS = (0x2E4, 0x2E8, 0x2EC)


def pack(fmt, *values):
    return struct.pack(">" + fmt, *values)


def execute(image):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])

    def read(p, size):
        return bytes(cpu.mem_read(p & 0x1FFFFFFF, size))

    def write(p, data):
        cpu.mem_write(p & 0x1FFFFFFF, data)

    def word(p):
        return int.from_bytes(read(p, 4), "big")

    assert word(TABLE) == ENTRY
    seen = set()
    calls = []
    results = []

    def trace(uc, pc, size, user):
        if pc == NEXT:
            if word(ACTOR + 0x218) == SCRIPT + length:
                uc.emu_stop()
            return
        if pc == ENTRY:
            assert uc.reg_read(reg.UC_MIPS_REG_RA) == 0x1507BD68
            assert uc.reg_read(reg.UC_MIPS_REG_SP) == SP
            return
        if ENTRY < pc < ENTRY + 1012:
            seen.add(pc)
            return
        arg = uc.reg_read(reg.UC_MIPS_REG_A0)
        calls.append(pc)
        if pc == RESOLVE:
            assert arg == selector - 2
            value = 2 if selector == 2 else 0xFFFFFFFF
        elif pc == LOOKUP:
            assert arg == 0 and uc.reg_read(reg.UC_MIPS_REG_A1) == 0xFE
            assert word(CURRENT) == OTHER and read(INDEX, 1) == bytes([2])
            value = SCRIPT + 32
        else:
            assert pc == HEADING and arg == (3 if calls.count(HEADING) == 1 else 1)
            value = 10 if arg == 3 else heading
        uc.reg_write(reg.UC_MIPS_REG_V0, value)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    targets = {word(FIELDS + 4*i) for i in range(11)} | {word(OPS + 4*i) for i in range(7)}
    for address in (*targets, ENTRY, NEXT, RESOLVE, LOOKUP, HEADING):
        cpu.hook_add(UC_HOOK_CODE, trace, begin=address, end=address)

    def run(commands, seed=SCRATCH):
        nonlocal length
        calls.clear()
        length = len(commands)
        write(SCRIPT, commands)
        write(SP-8, pack("I", seed))
        write(SCRATCH, pack("I", 40))
        write(SCRATCH+4, pack("I", 90))
        write(ACTOR, bytes(2*STRIDE))
        write(ACTOR+0x218, pack("I", SCRIPT))
        write(ACTOR+0x222, bytes([3]))
        write(ACTOR+0x23D, bytes([7]))
        write(OTHER+0xB8, pack("f", 1.))
        write(OTHER+0x21C, pack("H", 123))
        write(CURRENT, pack("I", ACTOR))
        write(INDEX, bytes([1]))
        write(0x800BE9E4, pack("I", 5))
        write(0x800CC264, pack("h", -9))
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_S0, ACTOR)
        cpu.emu_start(LOOP, 0x15000000, count=900)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == NEXT
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(reg.UC_MIPS_REG_S0) == ACTOR
        assert word(CURRENT) == ACTOR and read(INDEX, 1) == bytes([1])
        assert word(ACTOR+0x218) == SCRIPT + length
        results.append((tuple(calls), read(ACTOR, STRIDE*2), read(SCRATCH, 8), word(SP-8)))

    def command(field, op, source=0, value=0xFE):
        return bytes([0xC0, value, source, field, op])

    length = 0
    changes = (254, -1, 5, 1, -5, 9, -9, 0)
    for selector, field, op in itertools.product((0, 1, 2, 255), (1, 2, 3), range(8)):
        run(command(field, op, selector))
        assert calls == ([RESOLVE] if selector >= 2 else [])
        for player in (ACTOR, OTHER):
            for i, off in enumerate(COUNTERS, 1):
                selected = selector != 255 and player == (OTHER if selector == 2 else ACTOR)
                expected = changes[op] if selected and field == i else 0
                assert word(player+off) == expected & 0xFFFFFFFF

    selector = 2
    for heading, field in itertools.product((9, 10, 11), range(4, 12)):
        run(command(field, 3, selector))
        if field in (4, 5):
            assert calls == [RESOLVE, LOOKUP]
            assert read(OTHER+0x232, 1) == bytes([254])
            assert word(OTHER+0x218) == SCRIPT+32 and read(OTHER+0x21C, 2) == bytes(2)
        elif field == 6:
            assert read(OTHER+0xC8, 4) == pack("f", 254.)
        elif field == 7:
            assert word(OTHER+0xB8) == 0
        elif field == 8:
            assert calls == [RESOLVE, HEADING, HEADING]
            assert read(ACTOR+0x221, 1) == bytes([254 if heading < 10 else 0])
        elif field == 9:
            assert read(ACTOR+0x244, 2) == pack("H", 0x3FE)
        elif field == 10:
            assert read(ACTOR+0x236, 1) == bytes([5])
        else:
            assert read(ACTOR+0x22A, 1) == bytes([254])

    # Synthetic out-of-range fields demonstrate the dependence on the previous frame.
    for field, op in itertools.product((0, 12, 255), range(8)):
        for seed in (SCRATCH, SCRATCH+4):
            run(command(field, op), seed)
            for p, initial in ((SCRATCH, 40), (SCRATCH+4, 90)):
                expected = initial if p != seed else (254 if op == 0 else initial + changes[op])
                assert word(p) == expected
        for prior, off in enumerate(COUNTERS, 1):
            run(command(prior, 0, value=40) + command(field, op))
            assert word(SP-8) == ACTOR+off and word(SCRATCH) == 40
            assert word(ACTOR+off) == (254 if op == 0 else 40 + changes[op])
    assert seen == targets and len(seen) == 17
    return results


def compiler_image(retail, linked):
    """Relocate IDO output without the word guards and check both switch tables."""
    from tools.pad_generated_object import parse_object
    from tools.experiments.game_actor_state_tick_integration import symbol_rows, elf_slot_offset
    from tools.experiments.game_path_heading_turn_roles import bound_blob

    name = "func_15079B30"
    obj = "build/src/game_A28B0.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and f" -o {obj}.compact " in line]

    def slot(path):
        text, functions, refs = parse_object(path)
        start = functions[name]["value"]
        assert functions[name]["size"] == 1012
        end = start + 1012
        return text[start:end], {i-start: rows for i, rows in refs.items() if start <= i < end}, start

    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "script.o"
        data = Path(folder) / "switches.bin"
        subprocess.run([*command[:-2], raw, command[-1]], cwd=GAME, check=True)
        code, refs, start = slot(raw)
        subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", raw, data],
                       check=True)
        relocations = subprocess.check_output(
            ["mips-linux-gnu-objdump", "-rj", ".rodata", raw], text=True)
        text_refs = {int(parts[0], 16) for parts in map(str.split, relocations.splitlines())
                     if parts[1:] == ["R_MIPS_32", ".text"]}
        # IDO's field and operation tables are contiguous in this owner.
        assert OPS - FIELDS == 11 * 4
        first = 0x70
        assert set(range(first, first + 18 * 4, 4)) <= text_refs
        entries = struct.unpack_from(">18I", data.read_bytes(), first)
        table = pack("18I", *(ENTRY + i - start for i in entries))
        table_offset = 0x2275E0 + FIELDS - 0x80082B20
        assert retail[table_offset:table_offset+72] == linked[table_offset:table_offset+72] == table

    fitted, bindings, _ = slot(GAME / obj)
    assert len(refs) == len(bindings) == 72
    differences = [i for i in range(0, 1012, 4)
                   if code[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert differences == [4*i for i in (4, 5, 6, 27, 29, 52, 54)]
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guards = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert sorted(int(row["offset"], 0) for row in guards) == differences
    for row in guards:
        offset = int(row["offset"], 0)
        for key, text, reloc in (("expected", code, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", text, offset)[0]
            label = "|".join(f"{kind}:{symbol}" for kind, symbol in reloc.get(offset, []))
            assert row[key + "_relocations"] == (label or "-")

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    symbols[".rodata"] = FIELDS - first
    original = pack("253I", *bound_blob(fitted, bindings, symbols))
    compiler = pack("253I", *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, ENTRY, len(original))
    offset = 0x2D4B0 + ENTRY - 0x15000000
    assert original == elf[pos:pos+1012] == linked[offset:offset+1012] == retail[offset:offset+1012]
    # Only the selector constant, zero branch and delay slot still move.
    assert struct.unpack_from(">3I", compiler, 16) == (0x24010001, 0x10600002, 0x00601025)
    assert struct.unpack_from(">3I", original, 16) == (0x10600003, 0x00601025, 0x24010001)
    assert compiler[:16] == original[:16] and compiler[28:] == original[28:]
    return retail[:offset] + compiler + retail[offset+1012:]


def native(source):
    start = source.index("void func_15079B30(void) {")
    body = source[start:source.index("\n}", start)+2]
    harness = r"""
#include <ultra64.h>
#include "variables.h"

struct127 D_800CC2D0[26], *D_800D154C;
u8 D_800C3E78, D_800D1890, D_800D1891, D_800D1892, D_800D1893;
s16 D_800CC264 = -9;
s32 D_800BE9E4 = 5;
static int lookups, heading;
#define CHECK(expr) do { if (!(expr)) __builtin_trap(); } while (0)
s32 func_15083FB0(u8 id) { return id == 0 ? 2 : -1; }
s32 func_1507BB28(s32 unused, s32 id) {
    CHECK(unused == 0 && id == 254 && D_800C3E78 == 2 && D_800D154C == &D_800CC2D0[2]);
    lookups++;
    return 0x12345678;
}
u16 func_15079A98(s32 id) { return id == 3 ? 10 : heading; }
""" + body + r"""
void _start(void) {
    struct127 *actor = &D_800CC2D0[1], *other = &D_800CC2D0[2];
    const u32 change[] = {254, -1, 5, 1, -5, 9, -9, 0};
    int source, field, op, i;
    CHECK(sizeof(struct127) == 812);
    D_800D154C = actor;
    D_800C3E78 = 1;
    D_800D1890 = 254;
    for (source = 0; source <= 3; ++source) {
        D_800D1891 = source;
        for (field = 0; field < 256; ++field) {
            if (field >= 4 && field <= 11) continue;
            D_800D1892 = field;
            for (op = 0; op < 8; ++op) {
                D_800D1893 = op;
                for (i = 1; i <= 2; ++i) {
                    struct127 *p = &D_800CC2D0[i];
                    p->unk2E4 = p->unk2E8 = p->unk2EC = 0;
                }
                func_15079B30();
                for (i = 1; i <= 2; ++i) {
                    struct127 *p = &D_800CC2D0[i];
                    u32 result = (source < 2 ? i == 1 : source == 2 && i == 2) ? change[op] : 0;
                    CHECK((u32)p->unk2E4 == (field == 1 ? result : 0));
                    CHECK((u32)p->unk2E8 == (field == 2 ? result : 0));
                    CHECK((u32)p->unk2EC == (field == 3 ? result : 0));
                }
            }
        }
    }
    D_800D1891 = 2;
    D_800D1893 = 3;
    actor->unk222 = 3;
    actor->unk23D = 7;
    for (heading = 9; heading <= 11; ++heading) {
        other->unk232 = 0;
        other->unk21C = 123;
        other->unkB8 = 1;
        actor->unk221 = 0;
        for (field = 4; field <= 11; ++field) {
            D_800D1892 = field;
            func_15079B30();
            CHECK(D_800D154C == actor && D_800C3E78 == 1);
        }
        CHECK(lookups == heading-8 && other->unk232 == 254);
        CHECK((u32)other->unk218 == 0x12345678 && other->unk21C == 0);
        CHECK(other->padC8 == 0x437E0000 && other->unkB8 == 0);
        CHECK(actor->unk221 == (heading < 10 ? -2 : 0));
        CHECK(actor->unk244 == 0x3FE && actor->unk236 == 5 && actor->pad22A == 254);
    }
    __asm__ volatile("int $0x80" :: "a"(1), "b"(0));
}
"""
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        src, exe = Path(tmp)/"native.c", Path(tmp)/"native"
        src.write_text(harness)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(["gcc", "-m32", opt, "-ffreestanding", "-nostdlib", "-static",
                            "-fno-pie", "-fno-stack-protector", "-Iinclude", "-Iinclude/2.0L",
                            "-Iinclude/2.0L/PR", "-Iinclude/libc", "-D_LANGUAGE_C",
                            "-D_MIPS_SZLONG=32", "-fsanitize=undefined",
                            "-fsanitize-undefined-trap-on-error", src, "-o", exe], cwd=GAME, check=True)
            subprocess.run([exe], check=True)
    print("SDK32 counter, invalid selector and special-field checks passed at O0/O2/O3")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    original = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    retail = execute(original)
    assert len(retail) == 240
    assert execute(linked) == retail
    assert execute(compiler_image(original, linked)) == retail
    print("240 cases each for retail, linked and raw IDO, 18 table entries and stack reuse verified")
    native((GAME / "src/game_A28B0.c").read_text())
