"""Verify the three-slot fade reset against the US image and SDK layout."""
from pathlib import Path
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_MEM_WRITE
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game_3D9A0.c"
ENTRY, LOOKUP, STOP = 0x150104F0, 0x151149AC, 0x151FFF00
FADES, FLAG = 0xD9950, 0x88980


def guest():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    off = elf_slot_offset(elf, ENTRY, 72)
    body = elf[off:off+72]
    assert body == rom[0x3D9A0:0x3D9E8]
    assert rom[0x22788C:0x227890] == struct.pack(">I", ENTRY)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(ENTRY, body)
    writes = []

    def watch(cpu, access, address, size, value, data):
        writes.append((address & 0x1FFFFFFF, size, value & ((1 << (8*size))-1)))

    cpu.hook_add(UC_HOOK_MEM_WRITE, watch)
    for seed in range(256):
        obj = 0x100000 + seed * 256
        cpu.mem_write(FADES, bytes((seed, seed ^ 0xFF, seed ^ 0x55)))
        cpu.mem_write(FLAG, bytes([seed]))
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x801F0000)
        writes.clear()
        cpu.emu_start(ENTRY, LOOKUP, count=30)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == LOOKUP
        assert cpu.reg_read(reg.UC_MIPS_REG_A0) == 0xF6
        assert writes == [(0x1EFFFC, 4, STOP), (FADES+1, 1, 0),
                          (FADES, 1, 0), (FADES+2, 1, 0)]
        resume = cpu.reg_read(reg.UC_MIPS_REG_RA)
        assert resume == ENTRY + 40
        cpu.reg_write(reg.UC_MIPS_REG_V0, 0x80000000 + obj)
        cpu.emu_start(resume, STOP, count=30)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x801F0000
        assert writes[4:] == [(obj+0x7C, 4, 0x40000000), (FLAG, 1, 0)]
    print("256 MIPS cases with modeled lookup and ordered stores")


def native():
    source = (GAME / OWNER).read_text()
    start = source.index("void func_150104F0(void) {")
    body = source[start:source.index("\n}", start)+2]
    code = """
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
u8 D_800D9950[4], D_80088980;
static f32 objects[2][33];
static int calls, errors, seed;
static u8 *func_151149AC(u32 id) {
    calls++;
    if (id != 0xF6 || D_80088980 != seed || D_800D9950[0] ||
        D_800D9950[1] || D_800D9950[2]) errors++;
    D_800D9950[1] = 42;
    D_80088980 = 99;
    return (u8 *)&objects[seed & 1];
}
""" + body + """
int run(void) {
    for (seed = 0; seed < 256; seed++) {
        for (int j = 0; j < 2; j++)
            for (int i = 0; i < 33; i++) objects[j][i] = -1.0f;
        calls = 0;
        D_80088980 = seed;
        for (int i = 0; i < 4; i++) D_800D9950[i] = seed + i;
        func_150104F0();
        if (errors || calls != 1 || D_80088980 || D_800D9950[0] ||
            D_800D9950[1] != 42 || D_800D9950[2] ||
            D_800D9950[3] != (u8)(seed + 3)) return 1;
        for (int j = 0; j < 2; j++)
            for (int i = 0; i < 33; i++)
                if (objects[j][i] != ((j == (seed & 1) && i == 31) ? 2.0f : -1.0f)) return 1;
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
        for old, new in [("0xF6", "0xF5"), ("0x7C", "0x78"),
                         ("D_800D9950[2] = ", ""), ("D_80088980 = 0;", "")]:
            assert old in body and run(code.replace(body, body.replace(old, new)), "-O2") == 1
    print("256 native cases per profile, four negative controls")


if __name__ == "__main__":
    check_compiler({f"build/{OWNER}.o": [("func_150104F0", 72, 5)]})
    guest()
    native()
