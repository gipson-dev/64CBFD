"""Verify publication and transition clearing for both side-effect modes."""
import itertools
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, PAIR, CREATE = 0x15000000, 0x1519F3B8, 0x1519F1C8
CALLERS = (0x151AA17C, 0x151AA210)
OWNER = 0x110000


def guest(text):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x100000, 0x20000)
    cpu.mem_write(BASE, text)
    read, write = cpu.reg_read, cpu.reg_write
    results = (0, OWNER, OWNER + 0x58, 0x80101234)
    count = 0
    for entry, phase, first, third, mutate in itertools.product(
            (PAIR, *CALLERS), (0, 8), results, results, range(4)):
        stack = 0x108000 + phase
        expected = bytearray((x * 17 + count) & 255 for x in range(112))
        cpu.mem_write(OWNER, bytes(expected))
        cpu.mem_write(stack - 80, b"\xA5" * 96)
        write(reg.UC_MIPS_REG_A0, OWNER)
        write(reg.UC_MIPS_REG_RA, BASE)
        write(reg.UC_MIPS_REG_SP, stack)

        def reach(pc, target, frame):
            # The same block alternates between an entry and a stop address.
            cpu.ctl_flush_tb()
            cpu.emu_start(pc, target, count=40)
            assert read(reg.UC_MIPS_REG_PC) == target
            assert read(reg.UC_MIPS_REG_SP) == stack - frame
            assert cpu.mem_read(OWNER, len(expected)) == expected
            return read(reg.UC_MIPS_REG_RA)

        def clobber(value):
            for index in range(14):
                write(reg.UC_MIPS_REG_V0 + index, 0xBAD00000 + index)
            write(reg.UC_MIPS_REG_V0, value)

        pc = entry
        frame = 0 if entry == PAIR else 40
        if frame:
            for offset, receiver in ((40, 0x15147D64), (52, 0x151494E0)):
                pc = reach(pc, receiver, frame)
                assert pc == entry + offset + 8
                assert read(reg.UC_MIPS_REG_A0) == stack - 12
                assert read(reg.UC_MIPS_REG_A1) == 10
                assert cpu.mem_read(stack - 12, 5) == expected[24:29]
                clobber(0)
            assert reach(pc, PAIR, frame) == entry + 68
            pc = PAIR
        for i, result in enumerate((first, third)):
            pc = reach(pc, CREATE, frame + 32)
            assert pc == PAIR + (20 if not i else 48)
            assert read(reg.UC_MIPS_REG_A0) == OWNER
            assert read(reg.UC_MIPS_REG_A1) == 6 + i
            if mutate & (1 << i):
                # The second call may edit the already published first pair.
                expected[0x58:0x68] = bytes([0xCC + i]) * 16
                cpu.mem_write(OWNER + 0x58, bytes(expected[0x58:0x68]))
            clobber(result)
            struct.pack_into(">II", expected, 0x58 + 8 * i, result, 0)
        assert reach(pc, BASE, 0) == BASE
        count += 1
    return count


def native():
    src = (GAME / "src/game/generated_1CC440.c").read_text()
    end = src.index("} FourWord1CC440;") + len("} FourWord1CC440;")
    record = src[src.rindex("typedef struct", 0, end):end]
    body = re.search(r"^void func_1519F3B8\(.*?^}", src, re.M | re.S)[0]
    head = '#include <ultra64.h>\n#include "cbfd_function_names.h"\n' + record + r"""
static struct { u8 pad[0x58]; FourWord1CC440 out; u32 fence; } owner;
static u8 tokens[5], *a, *b;
static int step, bad, change;
static u8 *func_1519F1C8(u8 *p, u8 mode) {
    if (p != (u8 *)&owner || mode != 6 + step) bad = 1;
    if (step && (owner.out.first != a || owner.out.second)) bad = 1;
    if (change & (1 << step))
        owner.out = (FourWord1CC440){tokens, tokens, tokens, tokens};
    return step++ ? b : a;
}
"""
    tail = r"""
static int run(void) {
    u8 *options[] = {NULL, tokens+1, tokens+2, (u8 *)&owner, (u8 *)&owner.out};
    for (int i=0; i<5; i++) for (int j=0; j<5; j++) for (change=0; change<4; change++) {
        step = 0;
        a = options[i]; b = options[j];
        owner.fence = 0x12345678;
        owner.out = (FourWord1CC440){tokens+3, tokens+3, tokens+4, tokens+4};
        initializeSideEffectPair((u8 *)&owner);
        if (bad || step != 2 || owner.fence != 0x12345678 || owner.out.fourth ||
            owner.out.third != b || owner.out.first != ((change & 2) ? tokens : a) ||
            owner.out.second != ((change & 2) ? tokens : NULL)) return 1;
    }
    return 0;
}
"""
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, variant):
            subprocess.run(native_command(opt) + ["-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=(head + variant + tail + START).encode(),
                           check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, body) == 0
        for old, new in (("state, 6", "state, 7"), ("second = NULL", "second = state"),
                         ("fourth = NULL", "fourth = state")):
            assert old in body and run("-O2", body.replace(old, new)) == 1


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_1CC440.c.o": [("func_1519F3B8", 72, 2)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = rom[0x2D4B0:0x2275E0]
    linked = sections[".game"][1]
    assert linked == retail
    jal = struct.pack(">I", 0x0C000000 | ((PAIR >> 2) & 0x3FFFFFF))
    assert [BASE + m.start() for m in re.finditer(re.escape(jal), retail)
            if m.start() % 4 == 0] == [pc + 60 for pc in CALLERS]
    assert guest(retail) == guest(linked) == 384
    native()
    print("384 cases per image, 100 native cases per profile, three negative controls")
