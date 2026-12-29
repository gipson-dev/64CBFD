"""Compare the actor buoyancy response against the retail caller and function."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

NAME = "func_15058F24"
ENTRY = 0x15058F24
CALL = 0x15059248
BASE = 0x14FD2B50
SIZE = 135 * 4
ROWS = list(itertools.product(
    (0, 1, 99, 100, 101, 255),
    (0, 0.125, 0.25, 0.375, 0.499, 0.5, 0.625, 1),
    (-100, -51, -50, -49, -20, -1, 0, 1, 100, 101),
    (-80, -2, -1, 0, 1, 2, 80),
))


def compile_raw(tmp):
    obj = "build/src/game_83300.c.o"
    recipe = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    args = shlex.split(next(line for line in recipe.splitlines()
                            if "/cc -c " in line and obj + ".compact " in line))
    prep = next(line for line in recipe.splitlines() if line.endswith(" > " + args[-1]))
    processed = tmp / "owner.c"
    with processed.open("wb") as stream:
        subprocess.run(shlex.split(prep.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, processed], cwd=GAME, check=True)
    return payload(raw, NAME), payload(GAME / obj, NAME)


def verify_words(tmp, rom):
    (raw, refs), (fitted, bindings) = compile_raw(tmp)
    assert len(raw) == len(fitted) == SIZE and refs == bindings and len(refs) == 2
    assert raw[:4] == bytes.fromhex("27bdfff0")
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, SIZE, 4) if raw[i:i+4] != fitted[i:i+4]]
    assert len(changed) == 19 and changed == [int(g["offset"], 0) for g in guards]
    # Only floating register fields may differ, starting at the settle path.
    for pos, row in zip(changed, guards):
        old, new = (int(row[field], 0) for field in ("expected", "replacement"))
        assert pos >= 85 * 4 and pos not in refs
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert old == struct.unpack_from(">I", raw, pos)[0]
        assert new == struct.unpack_from(">I", fitted, pos)[0]
        mask = {17: {4: 0xF800, 16: 0x1FFFC0}, 57: {4: 0x1F0000}}[old >> 26][old >> 21 & 31]
        assert not (old ^ new) & ~mask
    gold = rom[ENTRY-BASE:ENTRY-BASE+SIZE]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, SIZE)
    assert struct.pack(">135I", *bound_blob(fitted, bindings)) == gold == elf[pos:pos+SIZE]
    jal = struct.pack(">I", 0x0C000000 | (ENTRY >> 2 & 0x3FFFFFF))
    assert [p for p in range(0x2D4B0, 0x2275E0, 4) if rom[p:p+4] == jal] == [CALL-BASE]
    return gold, struct.pack(">135I", *bound_blob(raw, refs))


def replay(code, rom):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(CALL, rom[CALL-BASE:CALL-BASE+8])
    cpu.mem_write(0x994A4, rom[0x23DF64:0x23DF68])
    output = bytearray()
    actor = 0x110000
    for water, blend, height, speed in ROWS:
        initial = bytearray(812)
        initial[0xAD] = water
        struct.pack_into(">f", initial, 0x118, 23.0)
        struct.pack_into(">f", initial, 0x18, 32.0 + height)
        struct.pack_into(">ff", initial, 0x20, speed, -3.5)
        cpu.mem_write(actor, bytes(initial))
        cpu.reg_write(reg.UC_MIPS_REG_A0, 0x80000000 + actor)
        cpu.reg_write(reg.UC_MIPS_REG_A1, struct.unpack(">I", struct.pack(">f", blend))[0])
        cpu.reg_write(reg.UC_MIPS_REG_A2, 0x3F800000)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x80180000)
        cpu.emu_start(CALL, CALL+8, count=180)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == CALL+8
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x80180000
        result = cpu.mem_read(actor, len(initial))
        for offset in (0x18, 0x20, 0x24):
            output.extend(result[offset:offset+4][::-1])
            initial[offset:offset+4] = result[offset:offset+4]
        output.extend(struct.pack("<I", result[0xAD]))
        initial[0xAD] = result[0xAD]
        assert initial == result
    return output



def verify_native(tmp, body, expected):
    rows = ",\n".join("{%d, %.9g, %d, %d}" % r for r in ROWS)
    harness = '''#include <ultra64.h>
#include "structs.h"
#define fabsf __builtin_fabsf
f32 D_800994A4 = 0.6f;
''' + body + '''
static struct { u32 water; f32 blend, height, speed; } rows[] = {
''' + rows + '''
};
static struct127 actor;
static struct { f32 height, speed, gravity; u32 water; } results[sizeof(rows)/sizeof(*rows)];

__attribute__((force_align_arg_pointer)) void _start(void) {
    int sent;
    for (unsigned i = 0; i < sizeof(rows)/sizeof(*rows); i++) {
        actor.unk118 = 23.0f;
        actor.y_position = 32.0f + rows[i].height;
        actor.y_velocity = rows[i].speed;
        actor.gravity = -3.5f;
        actor.in_water = rows[i].water;
        func_15058F24(&actor, rows[i].blend, 1.0f);
        results[i].height = actor.y_position;
        results[i].speed = actor.y_velocity;
        results[i].gravity = actor.gravity;
        results[i].water = actor.in_water;
    }
    __asm__ volatile("int $0x80":"=a"(sent):"0"(4),"b"(1),"c"(results),"d"(sizeof(results)):"memory");
    __asm__ volatile("int $0x80"::"a"(1),"b"(sent != sizeof(results)):"memory");
    __builtin_unreachable();
}
'''
    def run(source, opt):
        c, exe = tmp / "native.c", tmp / "native"
        c.write_text(source)
        subprocess.run([*native_command(opt), c, "-o", exe], cwd=GAME.parent, check=True)
        return subprocess.check_output([exe])

    for opt in ("-O0", "-O2", "-O3"):
        assert run(harness, opt) == expected
    for old, new in (("entryScale = blend", "entryScale = 0.5f"), ("80.0f", "40.0f"),
                     (">= 100", "> 100"), ("-100.0f * blend", "-80.0f * blend")):
        assert harness.count(old) == 1
        assert run(harness.replace(old, new), "-O2") != expected


def main():
    rom = (GAME / "conker.us.bin").read_bytes()
    assert rom[0x23DF64:0x23DF68] == struct.pack(">f", 0.6)
    src = (GAME / "src/game_83300.c").read_text()
    start = src.rindex("void func_15058F24(")
    body = src[start:src.index("\n}", start)+2]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        gold, raw = verify_words(tmp, rom)
        expected = replay(gold, rom)
        assert replay(raw, rom) == expected
        verify_native(tmp, body, expected)
    print(f"{NAME}: 116/135 raw, 19 FP guards, {len(ROWS)} retail/raw/native cases, 4 controls")


if __name__ == "__main__":
    main()
