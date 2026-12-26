"""Check position classification directly and through the effect record updater."""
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

BASE, STOP, SP = 0x15000000, 0x15001000, 0x180000
TARGETS = {
    "build/src/game/generated_185560.c.o": [
        ("func_15159230", 136, 0), ("func_15158D2C", 632, 11)
    ]
}


def guest(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    read, write = cpu.reg_read, cpu.reg_write

    record, owner = 0x110000, 0x120000
    position = record + 32

    def stub(cpu, pc, size, context):
        assert read(reg.UC_MIPS_REG_A0) == owner
        write(reg.UC_MIPS_REG_V0, 0)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for address in (0x15159084, 0x15159120, 0x15159184, 0x151592B8):
        cpu.hook_add(UC_HOOK_CODE, stub, begin=address, end=address)

    def invoke(pc, arg, mode):
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, arg)
        write(reg.UC_MIPS_REG_A1, position)
        write(reg.UC_MIPS_REG_A2, 0xDEADBE00 | mode)
        cpu.emu_start(pc, STOP, count=500)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        return read(reg.UC_MIPS_REG_V0)

    old = struct.pack(">3f", -0.0, 2, -3)
    for mask in range(8):
        current = struct.pack(">3f", 1 if mask & 1 else 0, 4 if mask & 2 else 2,
                              -5 if mask & 4 else -3)
        cpu.mem_write(owner + 20, current)
        for mode in range(256):
            cpu.mem_write(record, bytes(88))
            cpu.mem_write(record + 24, struct.pack(">I", owner))
            cpu.mem_write(position, old)
            cpu.mem_write(record + 47, bytes([mode]))
            expected = 0 if mask == 0 else 2 if mode in (1, 2) else 1
            assert invoke(0x15159230, owner, mode) == expected
            assert cpu.mem_read(position, 12) == old
            invoke(0x15158D2C, record, mode)
            assert cpu.mem_read(record + 47, 1)[0] == expected
            assert cpu.mem_read(position, 12) == current
            assert cpu.mem_read(owner + 20, 12) == current


def native():
    unit = (GAME / "src/game/generated_185560.c").read_text()
    source = '#include <ultra64.h>\n#include "cbfd_function_names.h"\n'
    source += re.search(r"^s32 func_15159230\([^;{}]*\) \{.*?^}", unit, re.M | re.S)[0] + "\n"
    source += r"""
static int run(void) {
    for (int mask = 0; mask < 8; mask++) {
        f32 previous[] = {-0.0f, 2, -3};
        f32 owner[] = {0, 0, 0, 0, 0, mask & 1, mask & 2 ? 4 : 2, mask & 4 ? -5 : -3};
        for (int mode = 0; mode < 256; mode++) {
            int expected = !mask ? 0 : mode == 1 || mode == 2 ? 2 : 1;
            if (classifyOwnerPositionChange((u8 *)owner, previous, mode) != expected) return 1;
        }
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "check"

        def run(opt, code):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe],
                           cwd=GAME.parent, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new in [("owner + 0x1C", "owner + 0x18"),
                         ("previousClass == 2", "previousClass == 3"),
                         ("result = 0;", "result = 2;")]:
            assert source.count(old) == 1
            assert run("-O2", source.replace(old, new)) == 1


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
    print("2048 direct and 2048 connected cases per image, 2048 per native profile, three controls")
