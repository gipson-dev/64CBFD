"""Exercise both attachment traces through the actor action dispatcher."""
from itertools import product
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, STOP, SP = 0x15000000, 0x15001000, 0x180000
TARGETS = {"build/src/game/generated_200930.c.o": [("func_151D57F8", 544, 13)]}
ENTRY, CALLER, STATE = 0x151D57F8, 0x150636F0, 0x110000
ORIENT, PROJECT, TRACE, CLEAN = 0x151D5A18, 0x151D5174, 0x15081690, 0x150636A4


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    read, write = cpu.reg_read, cpu.reg_write

    def put(address, value):
        cpu.mem_write(address & 0x1FFFFFFF, struct.pack(">I", value))

    def callback(machine, pc, size, unused):
        a, b, c, d = [read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                                       reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3)]
        args = struct.unpack(">11I", cpu.mem_read(read(reg.UC_MIPS_REG_SP)+16, 44))
        assert a == actor
        calls.append(pc)
        if pc == ENTRY:
            assert b == side
            return
        if pc == ORIENT:
            assert args[1:3] == (STATE+0x300+side*12, 43+side)
            cpu.mem_write(b, struct.pack(">fff", 1, 2, 3))
            cpu.mem_write(c, struct.pack(">fff", 0 if zero else 1, 0, 0))
        elif pc == PROJECT:
            cpu.mem_write(args[1], struct.pack(">fff", 5, 2, 3))
            cpu.mem_write(args[2], struct.pack(">fff", -1, 0, 0))
            put(args[3], args[1] if alternate_start else 0)
            put(args[4], args[2] if alternate_axis else 0)
        elif pc == TRACE:
            assert struct.pack(">III", b, c, d) == struct.pack(">fff", 1, 2, 3)
            direction = struct.unpack(">fff", struct.pack(">III", *args[:3]))
            assert abs(direction[0] - (1 if dx > 0 else -1)) < 1e-5 and direction[1:] == (0, 0)
            assert args[3] == STATE+0xB0
            distance, = struct.unpack(">f", struct.pack(">I", args[4]))
            assert abs(distance - abs(dx)*1.01) < 0.005
            assert args[5:] == (0, 0, 0, 0xFFFFFFFF, 0, 0)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for pc in (ENTRY, ORIENT, PROJECT, TRACE, CLEAN):
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for side in (0, 1):
        put(0x8FC8C+side*4, STATE+0x300+side*12)
        put(0x8FC94+side*4, STATE+0x340+side)
    cpu.mem_write(STATE+0x340, bytes([43, 44]))
    for slot, side, alternate_start, alternate_axis, zero in product(range(25), *([range(2)]*4)):
        actor = 0x800CC2D0+slot*0x32C
        put(actor, 1)
        put(actor+0x31C, STATE)
        cpu.mem_write(STATE, bytes(0x300))
        cpu.mem_write(STATE+0x1B4, bytes([4 << side]))
        dx = 4*alternate_start + 9999*(-1 if alternate_axis else 1-zero)
        calls = []
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        cpu.emu_start(CALLER, STOP, count=4000)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        assert calls == [ENTRY, ORIENT, PROJECT] + ([TRACE] if dx else []) + [CLEAN]
        assert cpu.mem_read(STATE+0xB8, 12) == struct.pack(">fff", dx+1, 2, 3)
        assert cpu.mem_read(STATE+0x1B4, 1) == b"\0"
        put(actor, 0)
    print("400 dispatched traces with linked normalization")


HARNESS = """
const f32 D_800AB238 = 9999, D_800AB23C = 1.01f;
static struct127 actor;
static AttachmentTrace200930 state;
static struct17 offsets[2];
static u8 joints[] = {43, 44};
struct17 *D_8008FC8C[2] = {offsets, offsets+1};
u8 *D_8008FC94[2] = {joints, joints+1};
static int side, mode, dx, failed, traces, clean;

void func_151D5A18(struct127 *a, vertex *p, struct17 *axis, struct17 *u, struct17 *r, struct17 *o, u8 joint) {
    if (a != &actor || joint != 43+side || o != offsets+side) failed = 1;
    p->x = 1; p->y = 2; p->z = 3;
    axis->unk0 = mode & 4 ? 0 : 1;
    axis->unk4 = axis->unk8 = 0;
}
void func_151D5174(struct127 *a, struct17 *p, struct17 *axis, struct17 *u, struct17 *r,
                   struct17 *h, struct17 *n, struct17 **start, struct17 **dir, struct17 *other) {
    *h = *p; h->unk0 += 4;
    *n = *axis; n->unk0 = -1;
    *start = mode & 1 ? h : 0;
    *dir = mode & 2 ? n : 0;
}
s32 func_15145128(struct17 *d, struct17 *out, f32 *len, f32 *unused) {
    if (d->unk0 != dx || d->unk4 || d->unk8) failed = 1;
    *len = dx < 0 ? -dx : dx;
    out->unk0 = dx < 0 ? -1 : 1;
    return dx != 0;
}
void func_15081690(u8 *a, f32 x, f32 y, f32 z, f32 i, f32 j, f32 k, void *target,
                   f32 length, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g) {
    if (x != 1 || y != 2 || z != 3 || i != (dx < 0 ? -1 : 1) || j || k || e != -1 ||
        target != &state.target || length != (dx < 0 ? -dx : dx)*1.01f) failed = 1;
    traces++;
}
void func_150636A4(u8 *a) { clean++; }
static int run(void) {
    actor.unk31C = (void *)&state;
    for (side = 0; side < 2; side++) for (mode = 0; mode < 8; mode++) {
        traces = clean = state.collided = 0;
        dx = (mode & 1 ? 4 : 0) + 9999*(mode & 2 ? -1 : mode & 4 ? 0 : 1);
        func_151D57F8(&actor, side);
        if (failed || clean != 1 || traces != (dx != 0) || state.end.unk0 != 1+dx || !state.collided) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game/generated_200930.c").read_text()
    start = source.index("extern struct17 *D_8008FC8C")
    body = source[start:source.index("\n}", source.index("void func_151D57F8(", start))+2]
    header = '#include <ultra64.h>\n#include "structs.h"\n'
    header += 'void func_151D5174(struct127 *, struct17 *, struct17 *, struct17 *, struct17 *, struct17 *, struct17 *, struct17 **, struct17 **, struct17 *);\n'

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=15).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("length * D_800AB23C", "length + D_800AB23C"), ("start = &origin.point", "start = &direction"),
                     ("TRACE->collided = 1", "TRACE->collided = 0")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("16 native cases per profile, three controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, data = sections[".game"][1], sections[".game_data"][1]
    assert (text, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    guest(text, data)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
