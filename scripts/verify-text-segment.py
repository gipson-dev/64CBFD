"""Exercise text advance through command 0x51 and both alternating buffers."""
from itertools import product
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

from verify_ido_slots import GAME, check_compiler
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

BASE, STOP, SP = 0x15000000, 0x15001000, 0x180000
TARGETS = {"build/src/game/generated_FC5F0.c.o": [("func_150CFE98", 120, 2)]}


def guest(text, data, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x82B20, data)
    owner, event, cursor, buffers = 0x110000, 0x120000, 0x130000, 0x140000
    for length, index, end, mode in product(range(258), (0, 1), (0, 0xBD), range(3)):
        state = bytearray([0xA6] * 96)
        state[0x28] = 7
        state[0x30] = length & 255
        state[0x3D] = index
        struct.pack_into(">I", state, 0x38, cursor)
        struct.pack_into(">II", state, 0x40, buffers, buffers + 256)
        expected = bytearray([0xCC] * 512)
        source = bytes([0 if mode == 1 else 0xBD]) + b"A"*length + bytes([end, 0])
        cpu.mem_write(cursor, source)
        cpu.mem_write(owner, bytes(state))
        cpu.mem_write(event, bytes([8 if mode == 2 else 7]))
        cpu.mem_write(buffers, bytes(expected))
        for r, value in [(reg.UC_MIPS_REG_SP, SP), (reg.UC_MIPS_REG_RA, STOP),
                         (reg.UC_MIPS_REG_A0, owner), (reg.UC_MIPS_REG_A1, event),
                         (reg.UC_MIPS_REG_A2, 0x51)]:
            cpu.reg_write(r, value)
        cpu.emu_start(0x150D00C0, STOP, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        if mode == 0:
            count = length & 255
            state[0x30] |= 1
            struct.pack_into(">IIBB", state, 0x34, cursor+1, cursor+1+length, count, index ^ 1)
            start = 256 * (index ^ 1)
            expected[start:start+count+1] = b"A"*count + bytes(1)
        assert cpu.mem_read(owner, 96) == state
        assert cpu.mem_read(buffers, 512) == expected
        assert cpu.mem_read(cursor, len(source)) == source


def native():
    unit = (GAME / "src/game/generated_FC5F0.c").read_text()
    end = unit.index("} TextDescriptorFC5F0;") + len("} TextDescriptorFC5F0;")
    layout = unit[unit.rindex("typedef struct {", 0, end):end]
    source = '#include <ultra64.h>\n#include "cbfd_function_names.h"\n' + layout + r"""
static int calls, error;
static u8 *expectedStart;
static u8 **expectedCursor;
static s32 func_150CFD84(u8 *start, u8 **next) {
    if (calls++ || start != expectedStart || next != expectedCursor) error = 1;
    *next = start;
    while (**next && **next != 0xBD) (*next)++;
    return *next - start;
}
static void func_150CFE3C(u8 *p) {
    TextDescriptorFC5F0 *d = (TextDescriptorFC5F0 *)(p + 0x28);
    if (calls++ != 1) error = 1;
    d->active = 0xAC;
}
""" + unit[unit.index("void func_150CFE98("):unit.index("\n}", unit.index("void func_150CFE98("))+2] + r"""
static int run(void) {
    struct { u8 prefix[0x28]; TextDescriptorFC5F0 d; } owner;
    u8 line[260];
    TextDescriptorFC5F0 *d = &owner.d;
    for (int n=0; n<258; n++) for (int i=0; i<2; i++) for (int end=0; end<2; end++) {
        for (int j=0; j<=n; j++) line[j] = 'A';
        line[0] = 0xBD;
        line[n+1] = end ? 0xBD : 0;
        line[n+2] = 0;
        calls = error = 0;
        d->active = 0x80;
        d->index = i;
        d->next = line;
        expectedStart = line+1;
        expectedCursor = &d->next;
        advanceTextSegment((u8 *)&owner);
        if (error || calls != 2 || d->active != 0xAD || d->index != (i^1) ||
            d->length != (u8)n || d->next != line+n+1 || d->start != line+1) return 1;
        d->next = line+n+2;
        advanceTextSegment((u8 *)&owner);
        if (calls != 2 || d->next != line+n+2) return 1;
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
        for old, new, code in [("index ^= 1", "index ^= 0", 1), ("active |= 1", "active = 1", 1),
                               ("state->next + 1", "state->next + 0", 1)]:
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
    print("3096 dispatcher cases per image, 1032 cases per native profile, three controls")
