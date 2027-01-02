"""Compare live IDO, fitted and US actor sound creation, including handle consumers."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command

ENTRY, DIRECT, RETIRE, POSITIONAL = 0x10010154, 0x10010BE8, 0x1000FD38, 0x1000FA64
ACTOR, SP, RETURN = 0x80060000, 0x80080000, 0x10020000
CALLBACK, POISON = 0x1000EE70, 0x1234ABCD
NAME = "func_10010154"
SOURCE = "src/init_EB00.c"


def images(folder):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = folder / "actor.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 500 and len(fitted) == 496 and refs == bindings and len(refs) == 7
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [64, 92, 104, 148, 476]
    words = list(struct.unpack(">125I", code))
    assert words[19] == 0x97A6005A and words[90] == 0x8FAB0058
    for row in rows:
        i = int(row["offset"], 0) // 4
        assert words[i] == int(row["expected"], 0)
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert (row["omit"] == "true") == (i == 119)
        if i == 119:
            assert words.pop(i) == 0x01001025  # move v0,t0
        else:
            words[i] = int(row["replacement"], 0)
    assert struct.pack(">124I", *words) == fitted
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    at = elf_slot_offset(elf, ENTRY, 496)
    retail = (GAME / "conker.us.bin").read_bytes()[0x10154:0x10344]
    assert retail == elf[at:at+496] == struct.pack(">124I", *bound_blob(fitted, bindings, symbols))
    return retail, struct.pack(">125I", *bound_blob(code, refs, symbols))


def guest(code, raw, volume_word=0xF123):
    # Direct playback takes the low half. Positional playback uses the whole word.
    direct_volume = volume_word & 0xFFFF
    positional_volume = volume_word
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(0x41FD9, bytes([37]))
    actor = ACTOR & 0x1FFFFFFF

    def hook(machine, pc, size, data):
        args = [machine.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        sp = machine.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == SP - 80
        args.extend(struct.unpack(">8I", machine.mem_read((sp & 0x1FFFFFFF) + 16, 32)))
        calls.append((pc, args[:{DIRECT: 7, RETIRE: 3, POSITIONAL: 12}[pc]]))
        if pc == RETIRE and deactivate:
            machine.mem_write(actor, bytes(4))
        machine.reg_write(reg.UC_MIPS_REG_V0, POISON if pc == RETIRE else handle)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for address in (DIRECT, RETIRE, POSITIONAL):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)
    count = 0
    for state, kind, extra, mode, handle, minimum in itertools.product(
            (0, 1, 5), (1, 5, 0x16, 0x4F, 0x83, 0x8A, 0x23), (0, 1),
            ("direct", "position", "retired"), (0, 0xA521), (80, 600)):
        deactivate = mode == "retired"
        camera = mode == "direct"
        calls = []
        record = bytearray(812)
        struct.pack_into(">I", record, 0, state)
        record[4], record[0x3B], record[0x13C] = kind, 0xFE, extra
        struct.pack_into(">fff", record, 0x14, 12.75, -8.5, 42.25)
        struct.pack_into(">H", record, 0x8E, 0xF124)
        struct.pack_into(">I", record, 0x184, 0x180)
        struct.pack_into(">I", record, 0x318, int(camera))
        cpu.mem_write(actor, bytes(record))
        cpu.mem_write((SP & 0x1FFFFFFF) + 16, struct.pack(">I", 1000))
        for i, arg in enumerate((0x628, ACTOR, volume_word, minimum)):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, arg)
        cpu.reg_write(reg.UC_MIPS_REG_RA, RETURN)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.emu_start(ENTRY, RETURN, count=250)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == RETURN
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        result = 0
        want = []
        if state == 1:
            result = handle
            if camera:
                want.append((DIRECT, [0xF124, 0x628, direct_volume, 64, 0, 96, 37]))
            else:
                want.append((RETIRE, [CALLBACK, ACTOR, 0x100FE]))
                if deactivate:
                    # A synthetic mutation exposes the unassigned retail return register.
                    record[:4] = bytes(4)
                    result = 0 if raw else POISON
                else:
                    flags = 4 if kind in (5, 0x4F, 0x83) else 0
                    if kind in (0x8A, 0x23) and extra:
                        flags = 0x100
                    distance = minimum
                    if kind == 0x16:
                        distance = 800 if minimum * 2 > 1000 else minimum * 2
                    want.append((POSITIONAL, [0x628, 12, 0xFFFFFFF8, 42, positional_volume, 1000,
                                              distance, CALLBACK, ACTOR, 0x100FE, flags, 0]))
            struct.pack_into(">H", record, 0x8E, 0 if deactivate else handle)
        assert calls == want, (calls, want)
        assert cpu.mem_read(actor, len(record)) == record
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == result
        count += 1
    return count


def native(folder, source):
    start = source.index("s32 func_10010154(")
    body = source[start:source.index("\n}", start)+2]
    harness = r"""
#include <ultra64.h>
#include "functions.h"
#include "variables.h"
#define CHECK(expr) do { if (!(expr)) __builtin_trap(); } while (0)
static struct127 actor;
static int calls, retire, volumeIn, expectedFlags, distance;
u8 D_80041FD9 = 37;

s32 func_1000EE70(struct15 *x, s32 a, s32 *b, s32 c, s32 d, s32 *e) { return 0; }
void func_1000FD38(s32 cb, s32 owner, s32 key) {
    CHECK(!calls && cb == (s32)func_1000EE70 && owner == (s32)&actor && key == 0x100FE);
    calls++;
    if (retire) actor.interaction_state = 0;
}
u16 func_10010BE8(u16 old, s32 sound, u16 volume, u8 pan, s16 pitch, u8 mix, u8 priority) {
    CHECK(!calls && old == 0xF124 && sound == 0x628 && volume == (u16)volumeIn);
    CHECK(pan == 64 && !pitch && mix == 96 && priority == 37);
    calls++;
    return 0xA521;
}
u16 func_1000FA64(u16 sound, s16 x, s16 y, s16 z, s32 volume, u16 max, s16 min,
                 s32 cb, void *owner, s32 key, s32 flags, s32 last) {
    CHECK(calls == 1 && x == 12 && y == -8 && z == 42 && volume == volumeIn);
    CHECK(sound == 0x628 && max == 1000 && min == distance && !last);
    CHECK(cb == (s32)func_1000EE70 && owner == &actor && key == 0x100FE);
    CHECK(flags == expectedFlags);
    calls++;
    return 0xA521;
}
""" + body + r"""
void _start(void) {
    int mode, kind, extra, result;
    actor.unique_id = 0xFE;
    actor.unk184 = 0x180;
    actor.x_position = 12.75f;
    actor.y_position = -8.5f;
    actor.z_position = 42.25f;
    for (kind = 0; kind < 256; ++kind) {
        for (extra = 0; extra < 2; ++extra) {
            for (mode = 0; mode < 5; ++mode) {
                actor.interaction_state = mode == 0 ? 0 : mode == 1 ? 5 : 1;
                actor.camera = mode == 2 ? (void *)&actor : NULL;
                retire = mode == 3;
                calls = 0;
                actor.unk8E = 0xF124;
                actor.id = kind;
                actor.unk13C = extra;
                volumeIn = extra ? 0x1234F123 : ((kind & 1) ? -3805 : 0x36B0);
                expectedFlags = (kind == 5 || kind == 0x4F || kind == 0x83) ? 4 :
                                (extra && (kind == 0x8A || kind == 0x23)) ? 256 : 0;
                distance = kind == 0x16 ? 800 : 600;
                result = func_10010154(0x628, &actor, volumeIn, 600, 1000);
                CHECK(calls == (mode < 2 ? 0 : mode == 4 ? 2 : 1));
                CHECK(result == (mode == 2 || mode == 4 ? 0xA521 : 0));
                CHECK(actor.unk8E == (mode < 2 ? 0xF124 : result));
            }
        }
    }
    __asm__ volatile("int $0x80" :: "a"(1), "b"(0));
}
"""
    path, exe = folder / "sound.c", folder / "sound"
    path.write_text(harness)
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run([*native_command(opt), path, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print("2,560 SDK32 cases per profile passed at O0/O2/O3")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        folder = Path(tmp)
        retail, raw = images(folder)
        assert guest(retail, False) == guest(raw, True) == 504
        print("504 cases per guest stream passed, including the retirement return distinction")
        for word in (0x00010000, 0x1234F123, 0xFFFFF123):
            assert guest(retail, False, word) == guest(raw, True, word) == 504
        print("1,512 additional upper-bit probes per stream passed with full positional volume")
        native(folder, (GAME / SOURCE).read_text())
