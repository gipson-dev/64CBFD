"""Check script opcode 0x4A with the retail dispatcher and controlled angle results."""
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
TARGETS = {"build/src/game_A28B0.c.o": [("func_150767F4", 232, 14)]}


def guest(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    actor, script, objects = 0x110000, 0x120000, 0xCC2D0
    angle, branch = 0x1505A630, 0x15075400
    read, write = cpu.reg_read, cpu.reg_write

    def word(address):
        return int.from_bytes(cpu.mem_read(address, 4), "big")

    assert word(0x86730 + 4*0x4A) == 0x150767F4
    cpu.mem_write(0xD154C, struct.pack(">I", actor))
    cpu.mem_write(actor + 0x14, struct.pack(">fff", 2, 0, -4))

    def service(cpu, pc, size, context):
        calls.append(pc)
        if pc == angle:
            assert read(reg.UC_MIPS_REG_A2) == 0
            assert read(reg.UC_MIPS_REG_F12) == 0x41000000
            assert read(reg.UC_MIPS_REG_F14) == 0xC1400000
            cpu.mem_write(actor + 0x222, bytes([after]))
            write(reg.UC_MIPS_REG_V0, bearing * 256 + 231)
            write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))
        else:
            assert read(reg.UC_MIPS_REG_A0) == jump

    for pc in (angle, branch):
        cpu.hook_add(UC_HOOK_CODE, service, begin=pc, end=pc)
    cpu.hook_add(UC_HOOK_CODE, lambda uc, *args: uc.emu_stop(), begin=0x1507BD74, end=0x1507BD74)
    for i in range(2048):
        calls = []
        before, after = i % 26, (i + 1) % 26
        delta, tolerance = i % 256, [0, 1, 2, 63, 127, 128, 129, 255][i//256]
        facing, jump = (i * 37) % 256, (247 + i % 9) if i % 5 == 0 else i % 247
        bearing = (facing + delta) % 256
        cpu.mem_write(objects + before*0x32C + 0x14, struct.pack(">fff", 10, 0, 8))
        cpu.mem_write(objects + after*0x32C + 0x7A, bytes([facing, 179]))
        cpu.mem_write(actor + 0x218, struct.pack(">I", script))
        cpu.mem_write(actor + 0x222, bytes([before]))
        cpu.mem_write(script, bytes([0x4A, jump, tolerance, 0, 0, jump]))
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, actor)
        cpu.emu_start(0x1507BC14, STOP, count=240)
        assert read(reg.UC_MIPS_REG_PC) == 0x1507BD74, (i, hex(read(reg.UC_MIPS_REG_PC)), calls)
        hit = delta < tolerance or delta >= 256 - tolerance
        assert calls == ([angle, branch] if hit else [angle])
        assert word(actor + 0x218) == script + 5 + ((jump*5 if jump < 247 else 1) if hit else 0)


def native():
    unit = (GAME / "src/game_A28B0.c").read_text()
    start = unit.index("void func_150767F4(void) {")
    body = unit[start:unit.index("\n}", start)+2]
    source = r"""
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
static struct127 actor, D_800CC2D0[26], *D_800D154C = &actor;
static u16 D_800CC34A[26 * 0x196];
static u8 D_800D1890, D_800D1891, after;
static int calls, bad, bearingResult;
_Static_assert(sizeof(struct127) == 0x32C, "actor stride");
_Static_assert(__builtin_offsetof(struct127, unk7A) == 0x7A, "facing");
static u16 func_1505A630(f32 x, f32 z, s32 mode) {
    if (calls++ || x != 8 || z != -12 || mode) bad = 1;
    actor.unk222 = after;
    return bearingResult;
}
static void func_15075400(s32 jump) {
    if (calls++ != 1 || jump != D_800D1890) bad = 1;
}
""" + body + r"""
static int run(void) {
    void (*dispatch)(void) = branchIfTargetFacingActor;
    actor.x_position = 2;
    actor.z_position = -4;
    for (int i = 0; i < 65536; i++) {
        int delta = i & 255, tolerance = i >> 8, facing = i * 37 & 255;
        int before = i % 26;
        actor.unk222 = before;
        after = (before + 1) % 26;
        D_800CC2D0[before].x_position = 10;
        D_800CC2D0[before].z_position = 8;
        D_800CC34A[after * 0x196] = facing * 256 + 179;
        D_800D1891 = tolerance;
        D_800D1890 = i;
        bearingResult = ((facing + delta) & 255) * 256 + 231;
        calls = 0;
        dispatch();
        if (bad || calls != 1 + (delta < tolerance || delta >= 256 - tolerance)) return 1;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, code):
            subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new, code in [("< D_800D1891", "<= D_800D1891", 1), ("& 0xFF", "& 0x7F", 1),
                               ("* sizeof(struct127)", "* 2", 1)]:
            assert old in source.split("static int run(void)")[0]
            assert run("-O2", source.replace(old, new, 1)) == code, old


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880], rom[0x1000:0x1000+164048]
    linked = sections[".game"][1], sections[".game_data"][1], sections[".init"][1]
    assert linked == retail
    guest(*retail)
    guest(*linked)
    native()
    print("2048 dispatcher cases per image, 65536 cases per native profile, three controls")
