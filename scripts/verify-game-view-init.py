"""Check projection initialization against IDO, the US image and modeled callbacks."""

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

ENTRY = 0x1501A220
ALLOC, CATEGORY, VIEW, MODE = 0x10003C40, 0x150006E0, 0x1501A8C0, 0x1510B070


def images():
    obj = "build/src/game_476D0.c.o"
    name = "func_1501A220"
    check_compiler({obj: [(name, 380, 26)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    code = struct.pack(">95I", *bound_blob(*payload(GAME / obj, name), symbols))
    call = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF))
    for pc, data in ((ENTRY, code), (0x15007D98, call)):
        at = elf_slot_offset(elf, pc, len(data))
        pos = pc - 0x15000000 + 0x2D4B0
        assert elf[at:at+len(data)] == data == rom[pos:pos+len(data)]
    at = elf_slot_offset(elf, 0x800968E0, 4)
    assert elf[at:at+4] == struct.pack(">f", 0.8)
    return code


def guest(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    for page in {pc & ~4095 for pc in (ENTRY, ALLOC, CATEGORY, VIEW, MODE)}:
        cpu.mem_map(page, 4096)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(0x968E0, struct.pack(">f", 0.8))
    cpu.mem_write(0xBE9F0, struct.pack(">I", 41))

    def callback(machine, pc, size, user):
        args = tuple(machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4))
        trace.append((pc, args if pc in (ALLOC, VIEW) else args[:1]))
        if pc == ALLOC:
            machine.reg_write(reg.UC_MIPS_REG_V0, len(trace)*0x10000)
        if pc == VIEW and args[0] == 0 and change:
            machine.mem_write(0x82FA0, bytes(4))
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (ALLOC, CATEGORY, VIEW, MODE):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for count, height, change in itertools.product(range(5), (240, 241, 480, 481), (False, True)):
        trace = []
        cpu.mem_write(0xBE63C, struct.pack(">i", height))
        cpu.mem_write(0xBE6B8, bytes(4))
        cpu.mem_write(0xBE635, b"X")
        cpu.mem_write(0xBE614, bytes(4))
        cpu.reg_write(reg.UC_MIPS_REG_A0, count)
        cpu.reg_write(reg.UC_MIPS_REG_A1, 17)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x30000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x40000)
        cpu.emu_start(ENTRY, 0x40000, count=300)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x40000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x30000
        slots = count+2 if count else 1
        expected = [(ALLOC, (slots*n, 1, 1, 0)) for n in (384, 16)] + [(CATEGORY, (41,))]
        expected += [(VIEW, (i, count, 1023, 0)) for i in range(1 if change else count+1)]
        if count and not change:
            expected.append((VIEW, (count+1, 0, 1023, 0)))
        assert trace == expected + [(MODE, (17,))]
        assert cpu.mem_read(0xBE628, 8) == struct.pack(">II", 65536, 131072)
        ratio = ((height-2)//5*4)/(height-2) if count == 1 else 0
        assert cpu.mem_read(0xBE6B8, 4) == struct.pack(">f", ratio)
        assert [cpu.mem_read(i, 1)[0] for i in (0xBE614, 0xBE617, 0xBE635)] == [1, 1, 0]
    print("40 projection guest cases passed")


DRIVER = r"""
#include <ultra64.h>
@type
static s32 D_80082FA0, D_800BE628, D_800BE62C, D_800BE63C[1], D_800BE9F0 = 41;
static u8 D_800BE617, D_800BE614, D_800BE635;
static const f32 D_800968E0 = 0.8f;
static f32 D_800BE6B8;
static int calls, views, change, error, count;
static s32 allocate_memory(s32 size, s32 tag, s32 pool, s32 flags) {
    if (size != (count ? count+2 : 1)*(calls ? 16 : 384) ||
        tag != 1 || pool != 1 || flags) error = 1;
    return ++calls * 65536;
}
static void func_150006E0(s32 category) {
    if (category != 41 || calls++ != 2) error = 1;
}
static void func_1501A8C0(s32 index, s32 layout, s32 depth, s16 transfer) {
    if (calls != 3 || index != views++ || layout != (index > count ? 0 : count) ||
        depth != 1023 || transfer) error = 1;
    if (change) D_80082FA0 = 0;
}
static void func_1510B070(s32 mode) {
    if (mode != 17 || calls++ != 3) error = 1;
}
@body
static int run(void) {
    int h;
    for (count = 0; count <= 4; count++) for (change = 0; change <= 1; change++)
    for (h = 200; h <= 500; h++) {
        calls = views = 0;
        D_800BE63C[0] = h;
        D_800BE6B8 = 0;
        func_1501A220(count, 17);
        if (error || calls != 4 || D_800BE628 != 65536 || D_800BE62C != 131072 ||
            views != (change || !count ? 1 : count+2)) return 1;
        if (D_800BE6B8 != (count == 1 ? (f32)((h-2)/5*4)/(h-2) : 0)) return 1;
    }
    return 0;
}
"""


def native():
    src = (GAME / "src/game_476D0.c").read_text()
    layout = src[src.index("typedef struct"):src.index("} ViewProjection476D0;")+len("} ViewProjection476D0;")]
    start = src.index("void func_1501A220(s32 viewCount, s32 projectionMode) {")
    body = src[start:src.index("\n}", start)+2]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        path, exe = Path(tmp) / "test.c", Path(tmp) / "test"
        for variant in (body, body.replace("index <= D_80082FA0", "index <= viewCount"),
                        body.replace("slots * 16", "slots * 12")):
            path.write_text(DRIVER.replace("@type", layout).replace("@body", variant) + START)
            for opt in ("-O0", "-O2", "-O3"):
                subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                               cwd=GAME.parent, check=True)
                assert subprocess.run([exe], timeout=5).returncode == int(variant != body)
    print("3010 native cases and two negative controls passed at O0/O2/O3")


if __name__ == "__main__":
    guest(images())
    native()
