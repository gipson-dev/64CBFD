"""Verify the two IDO profiles, caller bindings and narrowed SDK32 arguments."""

import itertools
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOUND = 0x1509F6B0
CHECK = 0x151002BC
AUDIO = 0x10010F30
UNITS = {SOUND: ("CBDB0", 56, 1, ".compact"), CHECK: ("12D630", 104, 2, ".nodebug.compact")}


def images():
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    code = {}
    for addr, (owner, size, count, suffix) in UNITS.items():
        obj = f"build/src/game/generated_{owner}.c.o"
        name = f"func_{addr:08X}"
        check_compiler({obj: [(name, size, count)]}, suffix=suffix)
        words = bound_blob(*payload(GAME / obj, name), symbols)
        code[addr] = struct.pack(f">{size // 4}I", *words)
        pos = addr - 0x15000000 + 0x2D4B0
        at = elf_slot_offset(elf, addr, size)
        assert code[addr] == rom[pos:pos+size] == elf[at:at+size]
    for pc in (0x1509F020, 0x1509F07C):
        pos = pc - 0x15000000 + 0x2D4B0
        at = elf_slot_offset(elf, pc, 4)
        assert rom[pos:pos+4] == elf[at:at+4] == struct.pack(">I", 0x0C000000 | ((SOUND >> 2) & 0x03FFFFFF))
    at = elf_slot_offset(elf, 0x8008A620, 4)
    assert elf[at:at+4] == rom[0x22F0E0:0x22F0E4] == struct.pack(">I", CHECK)
    return code


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(AUDIO & ~4095, 4096)
    for addr, body in code.items():
        cpu.mem_map(addr & ~4095, 4096)
        cpu.mem_write(addr, body)
    trace = []

    def audio(machine, pc, size, user):
        args = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        sp = machine.reg_read(reg.UC_MIPS_REG_SP)
        trace.append(args + [int.from_bytes(machine.mem_read(sp+16, 4), "big")])
        machine.reg_write(reg.UC_MIPS_REG_V0, 0xA51C)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, audio, begin=AUDIO, end=AUDIO)

    def call(addr, *args):
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x30000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x40000)
        cpu.emu_start(addr, 0x40000, count=64)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x40000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x30000

    for pitch in (0, 1, 32767, 32768, 65535, 0xDEAD8123):
        for v in range(256):
            trace.clear()
            volume = 0xABCD0000 | v * 257
            call(SOUND, 0x80000012, volume, pitch, 0x12340000 | v)
            signed = ((pitch & 65535) ^ 32768) - 32768
            assert trace == [[0x80000012, volume & 65535, v, signed & 0xFFFFFFFF, 0]]
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == 0xA51C
    for mask, timer, tick in itertools.product(range(16), (0, 1, 32767, 32768, 65535), (-2, 0, 1, 5)):
        record = bytearray([0x5A] * 48)
        entry = bytearray(0x31C)
        struct.pack_into(">IBxH", record, 40, 0x20000, 77, timer)
        struct.pack_into(">I", entry, 0, mask & 1)
        entry[4] = 255 if mask & 2 else 2
        entry[59] = 77 if mask & 4 else 78
        struct.pack_into(">I", entry, 0x318, mask & 8)
        cpu.mem_write(0x10000, bytes(record))
        cpu.mem_write(0x20000, bytes(entry))
        cpu.mem_write(0xBE9E4, struct.pack(">i", tick))
        call(CHECK, 0x10000)
        if mask & 7 != 5:
            record[14:16] = b"\xff\xff"
        elif mask & 8:
            struct.pack_into(">H", record, 46, (timer - tick) & 65535)
        assert cpu.mem_read(0x10000, 48) == record
        assert cpu.mem_read(0x20000, len(entry)) == entry
    print("1536 sound and 320 linked record guest cases passed")


DRIVER = r"""
#include <ultra64.h>
static s32 D_800BE9E4;
static int calls, error;
static u32 index;
static u16 func_10010F30(s32 sound, u16 volume, u8 pan, s16 pitch, u8 flags) {
    if (sound != 19 || volume != (u16)(65535-index) || pan != (u8)index ||
        pitch != (s32)index-32768 || flags != 0) error = 1;
    calls++;
    return 0xA51C;
}
@functions
struct Entry {
    s32 active;
    u8 type, pad[54], id, gap[732];
    s32 child;
};
struct Record {
    u8 pad[14];
    s16 status;
    u8 gap[24];
    u8 *link;
    u8 id, reserved;
    s16 timer;
};
static int run(void) {
    struct Entry entry = {0};
    struct Record record = {0};
    int mask, tick, i;
    s16 times[] = {0, 1, 32767, -32768, -1};
    s32 ticks[] = {-2, 0, 1, 5};
    for (index = 0; index < 65536; ++index) {
        if (func_1509F6B0(19, 0x12340000 | (65535-index), 0x45670000 | (index^32768),
                          0x12340000 | index) != 0xA51C) return 1;
    }
    if (calls != 65536 || error) return 1;
    record.link = (u8 *)&entry;
    record.id = 77;
    for (mask = 0; mask < 16; mask++) {
        entry.active = mask & 1;
        entry.type = mask & 2 ? 255 : 2;
        entry.id = mask & 4 ? 77 : 78;
        entry.child = mask & 8;
        for (tick = 0; tick < 4; tick++) for (i = 0; i < 5; i++) {
            s16 valid = (mask & 7) == 5;
            D_800BE9E4 = ticks[tick];
            record.status = 12;
            record.timer = times[i];
            func_151002BC((u8 *)&record);
            if (record.status != (valid ? 12 : -1)) return 2;
            if (record.timer != (s16)(times[i] - (valid && entry.child ? ticks[tick] : 0))) return 2;
        }
    }
    return 0;
}
"""


def native():
    bodies = []
    for addr, (owner, _, _, _) in UNITS.items():
        src = (GAME / f"src/game/generated_{owner}.c").read_text()
        start = src.index("u16 func_1509F6B0(arg0" if addr == SOUND else "void func_151002BC(")
        bodies.append(src[start:src.index("\n}", start)+2])
    body = "\n".join(bodies)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path, exe = Path(tmp) / "test.c", Path(tmp) / "test"
        for result, variant in enumerate((body, body.replace("arg1, arg3, (s16)pitch", "arg1, (s16)pitch, arg3"),
                                          body.replace("entry[0x3B]", "entry[4]"))):
            path.write_text(DRIVER.replace("@functions", variant) + START)
            for opt in ("-O0", "-O2", "-O3"):
                subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                               cwd=GAME.parent, check=True)
                assert subprocess.run([exe], timeout=5).returncode == result
    print("65536 sound and 320 linked record native cases plus both controls passed at O0/O2/O3")


if __name__ == "__main__":
    guest(images())
    native()
