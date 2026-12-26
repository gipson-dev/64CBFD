"""Verify the attachment count draw through the lifecycle and emitter."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, LIFECYCLE, BEGIN, DRAW, EMIT = 0x15000000, 0x151D2F90, 0x1518F89C, 0x150ADA68, 0x1518F8E0
OWNER, ACTOR, SP = 0x110000, 0x120000, 0x180000


def guest(text, data):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0, 0x200000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    assert cpu.mem_read(0x8FC50, 4) == struct.pack(">I", BEGIN)
    cpu.mem_write(ACTOR, struct.pack(">IB", 1, 1))
    cpu.mem_write(ACTOR + 0x3B, bytes([42]))
    read, write = cpu.reg_read, cpu.reg_write
    calls = []

    def observe(machine, pc, size, user):
        calls.append(pc)
        if pc == DRAW:
            write(reg.UC_MIPS_REG_A0, 0xBAD00000)
            write(reg.UC_MIPS_REG_F0, int.from_bytes(struct.pack(">f", sample), "big"))
            write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))
        else:
            assert read(reg.UC_MIPS_REG_A0) == OWNER
            if pc == EMIT:
                assert cpu.mem_read(OWNER + 0x30, 4) == struct.pack(">f", count)

    for target in (BEGIN, DRAW, EMIT):
        cpu.hook_add(UC_HOOK_CODE, observe, begin=target, end=target)
    cases = 0
    for entry, attached, previous, sample, scale, base in itertools.product(
            (BEGIN, LIFECYCLE), (0, 1), (0, 1), (0, 0.25, 0.5, 0.75), (-4, 0, 2, 8), (-2, 0, 1, 3)):
        if entry == LIFECYCLE and previous and not attached:
            continue  # Detachment invokes a different callback.
        calls.clear()
        cpu.mem_write(ACTOR + 0x1D4, struct.pack(">I", attached * 0x123400))
        block = bytearray(0x90)
        struct.pack_into(">IB", block, 0x10, ACTOR, 42)
        block[0x18:0x1A] = bytes([previous * 2, 255])
        struct.pack_into(">f8xff", block, 0x30, 99, base, scale)
        cpu.mem_write(OWNER, bytes(block))
        count = sample * scale + base
        write(reg.UC_MIPS_REG_A0, OWNER)
        write(reg.UC_MIPS_REG_RA, BASE)
        write(reg.UC_MIPS_REG_SP, SP)
        cpu.emu_start(entry, BASE, count=1500)
        assert read(reg.UC_MIPS_REG_PC) == BASE and read(reg.UC_MIPS_REG_SP) == SP
        if entry == LIFECYCLE:
            block[0x18] = attached * 2
        if entry == BEGIN or (attached and not previous):
            assert calls == [BEGIN, DRAW, EMIT]
            # Zero emission limit permits the real countdown without allocating children.
            while count > 1:
                count -= 1
            struct.pack_into(">f", block, 0x30, count)
        else:
            assert not calls
        assert cpu.mem_read(OWNER, len(block)) == block
        cases += 1
    return cases


def native():
    src = (GAME / "src/game/generated_1BA1D0.c").read_text()
    end = src.index("} AttachmentCountRange;") + len("} AttachmentCountRange;")
    record = src[src.rindex("typedef struct", 0, end):end]
    body = re.search(r"^void func_1518F89C\(.*?^}", src, re.M | re.S)[0]
    head = '#include <ultra64.h>\n#include "cbfd_function_names.h"\n' + record + r"""
static struct { u8 pad[0x30]; AttachmentCountRange range; } owner;
static int calls, bad;
static float sample, expected;
static f32 func_150ADA68(void) { calls++; return sample; }
static void func_1518F8E0(u8 *p) {
    if (calls++ != 1 || p != (u8 *)&owner || owner.range.count != expected) bad = 1;
    owner.range.count = -100;
}
"""
    tail = r"""
static int run(void) {
    for (int i=0; i<8; i++) for (int s=-4; s<=4; s++) for (int b=-2; b<=3; b++) {
        calls = 0;
        sample = i * 0.125f;
        owner.range.base = b;
        owner.range.scale = s;
        expected = sample*s + b;
        initializeAttachmentEmitter((u8 *)&owner);
        if (bad || calls != 2 || owner.range.count != -100 ||
            owner.range.scale != s || owner.range.base != b) return 1;
    }
    return 0;
}
"""
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, variant):
            subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=(head + variant + tail + START).encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, body) == 0
        assert run("-O2", body.replace("+ range->base", "- range->base")) == 1
        assert run("-O2", body.replace("* range->scale", "* range->base")) == 1


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_1BA1D0.c.o": [("func_1518F89C", 68, 2)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == retail
    assert guest(*retail) == guest(*linked) == 448
    native()
    print("448 cases per image, 432 native cases per profile, two negative controls")
