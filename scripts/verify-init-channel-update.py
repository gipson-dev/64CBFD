"""Compare the audio channel update against US code with modeled helper calls."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import Uc, UC_HOOK_CODE, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x1000D2F8
NAME = "func_1000D2F8"
SOURCE = "src/init_B1B0.c"
OBJ = "build/" + SOURCE + ".o"



CALLBACK = 0x1002F000
ARG_COUNTS = {
    0x1000853C: 1, 0x1000CDA0: 2, 0x10008C6C: 2, 0x1000CC54: 1,
    0x1000B294: 1, 0x10008CE8: 2, 0x1000B3D4: 2, 0x10008C04: 3,
    0x100084D8: 1, 0x100088F0: 3, 0x10008660: 4, 0x10008F24: 1,
    0x1000CD40: 3, CALLBACK: 5,
}


def replay(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_map(0x20000, 0x70000)
    parent, child, other = 0x50000, 0x50100, 0x50200
    sp, stop = 0x70000, 0x80000
    calls = []

    def put(addr, value):
        cpu.mem_write(addr, struct.pack(">I", value & 0xFFFFFFFF))

    def hook(cpu, pc, size, data):
        args = [cpu.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(min(4, ARG_COUNTS[pc]))]
        if pc == CALLBACK:
            args.append(struct.unpack(">I", cpu.mem_read(cpu.reg_read(reg.UC_MIPS_REG_SP)+16, 4))[0])
        calls.append((pc, tuple(args)))
        result = 0
        if pc == 0x1000853C:
            result = state
        elif pc == 0x1000CDA0:
            result = (gates >> args[0]) & 1
        elif pc == 0x10008CE8:
            result = -1 if failed else 0
        elif pc == 0x10008660 and swap and args[1] == 0:
            put(slot, other)
        elif pc == CALLBACK:
            result = 0x12345678
        elif pc == 0x1000CD40:
            result = args[0] + args[2]
        for i in (*range(2, 16), 24, 25):
            cpu.reg_write(reg.UC_MIPS_REG_0+i, 0xBAD00000+i)
        cpu.reg_write(reg.UC_MIPS_REG_V0, result & 0xFFFFFFFF)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in ARG_COUNTS:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    fixtures = itertools.product(range(3), range(5), range(2), range(8), range(2), range(4))
    for channel, kind, state, gates, failed, pattern in fixtures:
        slot = 0x417B0 + channel*4
        swap = pattern == 3
        calls.clear()
        cpu.mem_write(0x417B0, bytes(256))
        cpu.mem_write(0x41880, b"Z"*48)
        cpu.mem_write(parent, bytes(768))
        cpu.mem_write(sp-128, bytes(160))
        put(slot, parent if kind else 0)
        put(parent+96, child if kind >= 2 else 0)
        for record, sound in ((parent, 1), (child, kind-3), (other, 2)):
            put(record, channel)
            put(record+4, sound)
            put(record+16, record)
            put(record+24, 1)
            put(record+28, 2)
            put(record+32, 0)
            put(record+36, 3 if pattern else 0)
            put(record+40, 7 if pattern & 1 else 0)
            put(record+56, 9 if pattern else 0)
            cpu.mem_write(record+20, bytes([pattern & 1, 1]))
            cpu.mem_write(record+76, struct.pack(">9H", *range(1, 10)))
        mask = (0, 0x8001, 0xAAAA, 0xFFFF)[pattern]
        cpu.mem_write(child+60, bytes(i+1 if mask >> i & 1 else 0 for i in range(16)))
        cpu.mem_write(other+60, bytes(range(33, 49)))
        for index in (1, 2):
            put(0x2B07C + 16*index, CALLBACK if pattern else 0)
            cpu.mem_write(0x2B080 + 16*index, bytes([pattern]))
        saved = [(reg.UC_MIPS_REG_S0+i, 0x12340000+i) for i in range(8)]
        for register, value in saved + [(reg.UC_MIPS_REG_SP, sp), (reg.UC_MIPS_REG_RA, stop),
                                         (reg.UC_MIPS_REG_A0, channel), (reg.UC_MIPS_REG_A1, 0x3F800000),
                                         (reg.UC_MIPS_REG_A2, 0x40000000), (reg.UC_MIPS_REG_A3, 0x40400000)]:
            cpu.reg_write(register, value)
        cpu.emu_start(ENTRY, stop, count=1200)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert all(cpu.reg_read(r) == v for r, v in saved)
        promoted = kind == 4 and not state and (gates & 2) and not failed
        events = [args for pc, args in calls if pc == 0x10008660]
        expected = [(channel, i, (33 if swap and i else 1)+i, 1)
                    for i in range(16) if promoted and mask >> i & 1]
        assert events == expected, (events, expected)
        if promoted:
            active = other if swap else child
            assert cpu.mem_read(active+60, 16) == bytes(16)
            if swap:
                assert cpu.mem_read(child+60, 1) == b"\x01"
        yield tuple(calls), bytes(cpu.mem_read(parent, 768)), bytes(cpu.mem_read(0x417B0, 256))


DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
@types
static struct151 parent, child, replacement, *D_800417B0[3];
static s32 D_80041880[3], D_80041890[3], D_800418A0[3];
AudioChannelUpdateEntry D_8002B07C[3];
AudioChannelByteEntry D_8002B080[3];
static int count, bad, swap, index, current;
static s32 func_1000853C(u8 channel) {return 0;}
static s32 func_1000CDA0(u8 mask, struct137 *record) {return 1;}
static void func_10008C6C(u8 channel, u8 value) {}
static void func_1000CC54(s32 channel) {}
static void func_1000B294(s32 *owner) {}
static s32 func_10008CE8(u8 channel, s32 id) {return 0;}
static void func_1000B3D4(struct00 *incoming, struct151 *volatile channel) {bad=1;}
static void func_10008C04(u8 channel, u8 value, s32 volume) {}
static void func_100084D8(u8 channel) {}
static void func_100088F0(u8 channel, s32 value, s32 flag) {}
static void func_10008F24(u8 channel) {bad=1;}
static s32 func_1000CD40(s32 value, s32 target, s32 step) {return value;}
static void func_10008660(u8 channel, u8 i, u8 value, s32 flag) {
    if (channel!=current || flag!=1 || i!=index+count ||
        value!=i+((swap && count) ? 33 : 1)) bad=1;
    if (swap && count==0) D_800417B0[current]=&replacement;
    count++;
}
@body
static int run(void) {
    int i;
    for (current=0; current<3; current++) for (index=0; index<=16; index++) {
        for (swap=0; swap<2; swap++) {
            count=0;
            parent.unk4=1;
            parent.unk60=(struct00 *)&child;
            D_800417B0[current]=&parent;
            child.unk4=1;
            replacement.unk4=2;
            for (i=0;i<16;i++) {
                child.unk3C[i]=i>=index ? i+1 : 0;
                replacement.unk3C[i]=i+33;
            }
            func_1000D2F8(current,1,2,0);
            if (bad || count!=16-index) return 1;
            for (i=0;i<16;i++) {
                if (child.unk3C[i]!=(swap && i>=index ? i+1 : 0)) return 2;
                if (replacement.unk3C[i]!=(swap && i>=index ? 0 : i+33)) return 3;
            }
        }
    }
    return 0;
}
"""


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OBJ}.compact " in line]
    raw = tmp / "channel.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    target, bindings = payload(GAME / OBJ, NAME)
    assert len(code) == len(target) == 1120 and refs == bindings and len(refs) == 34
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == NAME]
    delta = [i for i in range(0, 1120, 4) if code[i:i+4] != target[i:i+4]]
    assert delta == [*range(0x94, 0xB4, 4), 0x414] and delta == [int(r["offset"], 0) for r in rows]
    for row, i in zip(rows, delta):
        assert i not in refs and not row["insert_after"] and row["omit"] == "false"
        assert int(row["expected"], 0) == struct.unpack_from(">I", code, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", target, i)[0]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    rom = (GAME / "conker.us.bin").read_bytes()
    pos = elf_slot_offset(elf, ENTRY, 1120)
    retail = rom[0xD2F8:0xD758]
    assert elf[pos:pos+1120] == retail == struct.pack(">280I", *bound_blob(target, bindings, symbols))
    # The caller passes a full word index, always in the range 0..2.
    site = elf_slot_offset(elf, 0x1000D930, 36)
    assert elf[site:site+36] == rom[0xD930:0xD954]
    assert struct.unpack_from(">I", rom, 0xD940)[0] == 0x0C0034BE
    direct = struct.pack(">280I", *bound_blob(code, refs, symbols))
    seen = set()
    for i, (expected, actual) in enumerate(zip(replay(retail), replay(direct), strict=True)):
        assert expected == actual, i
        seen.update(pc for pc, args in actual[0])
    assert i+1 == 1920 and seen == set(ARG_COUNTS)
    print("1920 channel fixtures passed with all helper targets reached")

    text = (GAME / SOURCE).read_text()
    types = text[text.index("typedef s32 (*AudioChannelUpdate)"):text.index("#define slot ")]
    body = text[text.index("#define slot "):text.index("#undef slot")+len("#undef slot")]
    path, exe = tmp / "driver.c", tmp / "driver"
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in ((body, 0), (body.replace("i != 16", "i != 15"), 1),
                                  (body.replace("(*slot)->unk3C[i] = 0", "entry->unk3C[i] = 0"), 2)):
            assert not expected or variant != body
            path.write_text(DRIVER.replace("@body", variant).replace("@types", types) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing",
                                                  str(path), "-o", str(exe)], cwd=GAME.parent, check=True)
            assert subprocess.run([exe]).returncode == expected
    print("102 native cases and two negative controls passed per profile")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
