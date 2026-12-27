"""Verify the cached resource lookup against the US image and SDK layout."""
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_MEM_WRITE, UC_HOOK_MEM_READ, UC_MEM_READ
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_AEB40.c"
ENTRY, STOP = 0x15084CB0, 0x151FFF00
COUNT, TABLE = 0xBE590, 0xBE598


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    off = elf_slot_offset(elf, ENTRY, 80)
    body = elf[off:off+80]
    assert body == rom[0xB2160:0xB21B0]
    assert body[-12:] == bytes.fromhex("03e00008 00000000 00000000")
    assert rom[0xB054C:0xB0558] == bytes.fromhex("0d42132c 8fa40064 a2020288")
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, body)
    cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
    accesses = []

    def watch(cpu, access, address, size, value, data):
        accesses.append((access, address & 0x1FFFFFFF, size))

    cpu.hook_add(UC_HOOK_MEM_READ | UC_HOOK_MEM_WRITE, watch)
    cases = 0
    # The adjacent handle array starts eight halfwords later. Larger synthetic
    # counts exercise unsigned count loads without relying on live cache sizes.
    for count in (*range(9), 127, 128, 255):
        values = [0xFFFF, 0, 0x8000, 0xFFFF] + list(range(4, 255))
        cpu.mem_write(COUNT, bytes([count]))
        cpu.mem_write(TABLE, struct.pack(">255H", *values))
        for key in [-1, 65536, 0x18000, 65535, 0, 32768, 3, *range(4, 255)]:
            accesses.clear()
            cpu.reg_write(reg.UC_MIPS_REG_A0, key & 0xFFFFFFFF)
            cpu.reg_write(reg.UC_MIPS_REG_V0, 0xBAD)
            cpu.emu_start(ENTRY, STOP, count=3000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
            active = values[:count]
            hit = active.index(key) if key in active else None
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == (hit or 0)
            reads = count if hit is None else hit + 1
            assert accesses == [(UC_MEM_READ, COUNT, 1)] + [
                (UC_MEM_READ, TABLE + 2*i, 2) for i in range(reads)]
            cases += 1
    print(cases, "MIPS cases with complete data access traces")


def native():
    source = (GAME / OWNER).read_text()
    start = source.index("s32 func_15084CB0(s32 resourceId) {")
    body = source[start:source.index("\n}", start)+2]
    code = """
typedef signed int s32;
unsigned char D_800BE590;
unsigned short D_800BE598[255];
""" + body + """
int run(void) {
    for (int i = 0; i < 255; i++) D_800BE598[i] = 65535 - i;
    D_800BE598[3] = D_800BE598[1];
    for (int n = 0; n <= 255; n++) {
        D_800BE590 = n;
        for (int i = 0; i < 255; i++) {
            int first = i == 3 ? 1 : i;
            int expected = first < n ? first : 0;
            if (func_15084CB0(D_800BE598[i]) != expected) return 1;
        }
        if (func_15084CB0(-2) || func_15084CB0(131070)) return 1;
    }
    return 0;
}
""" + START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        path, exe = Path(folder)/"test.c", Path(folder)/"test"

        def run(text, opt):
            path.write_text(text)
            subprocess.run(native_command(opt) + [path, "-o", exe], check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(code, opt) == 0
        for old, new in [("<= count - 1", "< count - 1"), ("break;", ""),
                         ("resourceId ==", "(unsigned short)resourceId ==")]:
            assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("65792 native cases per profile, three negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_15084CB0", 76, 4)]})
    guest()
    native()
