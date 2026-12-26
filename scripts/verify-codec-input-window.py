"""Exercise the codec refill and early exits of its granule decoder."""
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
TARGETS = {"build/src/game_221290.c.o": [("func_151F7F60", 296, 2)]}
ENTRY, CALLER, OWNER, READ = 0x151F7F60, 0x151F78B4, 0x110000, 0x15002000


def guest(text, init):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(BASE, text)
    cpu.mem_write(0x10001000, init)
    read, write = cpu.reg_read, cpu.reg_write

    def callback(machine, pc, size, unused):
        calls.append(tuple(read(r) for r in (reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1,
                                             reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3)))
        if count:
            machine.mem_write(calls[-1][1], bytes([0x49])*count)
        write(reg.UC_MIPS_REG_V0, count)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, callback, begin=READ, end=READ)
    template = bytes((i*13 + (i >> 12)) & 255 for i in range(0x4700))
    for entry, request, case, fraction in product(
            (ENTRY, CALLER), (1, 4, 17, 100, 511, 1024), range(6), (0, 1, 2)):
        position = (0, 1, 4096, 8187-request, 8188-request, 8189-request)[case]
        count = request*fraction//2
        state = bytearray(template)
        for offset, value in [(0, 123), (4, READ), (24, 700), (0x201C, position),
                              (0x2020, 40000), (0x3BA0, 0), (0x3BF4, 8192), (0x3F88, request)]:
            struct.pack_into(">I", state, offset, value)
        cpu.mem_write(OWNER, bytes(state))
        calls = []
        write(reg.UC_MIPS_REG_SP, SP)
        write(reg.UC_MIPS_REG_RA, STOP)
        write(reg.UC_MIPS_REG_A0, OWNER)
        cpu.emu_start(entry, STOP, count=15000)
        assert read(reg.UC_MIPS_REG_PC) == STOP and read(reg.UC_MIPS_REG_SP) == SP
        if case >= 4:
            state[28:4124] = state[4124:8220]
            position -= 4096
            struct.pack_into(">I", state, 0x2020, 40000-32768)
        assert calls == [(123, OWNER+28+position, request, 0xFFFFFFFF)]
        state[28+position:28+position+count] = bytes([0x49])*count
        state[28+count:28+request] = bytes(request-count)
        struct.pack_into(">I", state, 24, 700+request)
        struct.pack_into(">I", state, 0x201C, position+request)
        if entry == CALLER and position:
            struct.pack_into(">i", state, 0x2020, (position-8192)*8)
        assert read(reg.UC_MIPS_REG_V0) == (position if entry == ENTRY else int(position != 0))
        assert cpu.mem_read(OWNER, len(state)) == state
    print("108 direct and 108 caller cases with linked bcopy and bzero")


HARNESS = r"""
static struct CodecInputWindow input;
static int offset, returned, failed;
void bcopy(const void *src, void *dest, int n) {
    for (int i=0; i<n; i++) ((u8 *)dest)[i] = ((const u8 *)src)[i];
}
void bzero(void *dest, int n) {
    for (int i=0; i<n; i++) ((u8 *)dest)[i] = 0;
}
static s32 reader(s32 handle, void *dest, s32 n, s32 mode) {
    if (handle != 123 || dest != input.buffer+offset || n != 64 || mode != -1) failed = 1;
    for (int i=0; i<returned; i++) ((u8 *)dest)[i] = 73;
    return returned;
}
static int run(void) {
    input.read = reader;
    input.handle = 123;
    input.requestedBytes = 64;
    for (int pos=0; pos<=8188; pos++)
    for (returned=0; returned<=64; returned+=32) {
        int compact = pos >= 8124;
        offset = pos - compact*4096;
        input.bufferedBytes = pos;
        input.bitPosition = 40000;
        input.streamPosition = 700;
        for (int i=0; i<8192; i++) input.buffer[i] = i<4096 ? 10 : 20;
        if (func_151F7F60(&input) != offset || failed || input.bufferedBytes != offset+64 ||
            input.streamPosition != 764 || input.bitPosition != 40000-compact*32768) return 1;
        for (int i=0; i<8192; i++) {
            int expected = compact || i>=4096 ? 20 : 10;
            if (i>=offset && i<offset+returned) expected = 73;
            if (i>=returned && i<64) expected = 0;
            if (input.buffer[i] != expected) return 1;
        }
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game_221290.c").read_text()
    start = source.index("struct CodecInputWindow {")
    body = source[start:source.index("\n}", source.index("s32 func_151F7F60(", start))+2]
    header = '#include <ultra64.h>\n'
    header += next(line for line in source.splitlines() if line.startswith("typedef s32 (*func_151F6FD0_ReadFunc")) + "\n"

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=15).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [(">= 0x1FFC", "> 0x1FFC"), ("<< 3", "<< 2"),
                     ("buffer[bytesRead]", "buffer[input->bufferedBytes + bytesRead]"),
                     ("streamPosition += input->requestedBytes", "streamPosition += bytesRead")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("24567 native cases per profile, four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS, suffix=".codec.compact")
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    text, init = sections[".game"][1], sections[".init"][1]
    assert (text, init) == (rom[0x2D4B0:0x2275E0], rom[0x1000:0x1000+164048])
    guest(text, init)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
