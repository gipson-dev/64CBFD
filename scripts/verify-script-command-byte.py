"""Check the script command byte bridge and its callback context."""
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

ENTRY = 0x1507B884


def guest(text, data):
    assert struct.unpack_from(">I", data, 0x86A84-0x82B20)[0] == ENTRY
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    stack, stop, hook = 0x80180000, 0x15001000, 0x15002000
    actor, page, selector = 0xD154C, 0xC3E78, 0xD1890
    table = 0x86150
    calls = []

    def callback(machine, pc, size, arg):
        calls.append(machine.reg_read(reg.UC_MIPS_REG_A0))
        assert machine.reg_read(reg.UC_MIPS_REG_RA) == ENTRY + 0x48
        assert machine.mem_read(actor, 4) == original
        assert machine.mem_read(page, 1) == bytes([saved])
        machine.mem_write(actor, bytes(4))
        machine.mem_write(page, bytes([saved ^ 255]))
        machine.mem_write(selector, bytes([command ^ 255]))
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, callback, begin=hook, end=hook)
    cpu.mem_write(table, bytes(256*4))
    for command in range(256):
        saved = (command + 37) % 256
        original = struct.pack(">I", 0x80100000 + command*4)
        for present in (False, True):
            cpu.mem_write(table+command*4, struct.pack(">I", hook if present else 0))
            for opcode in (0, 589, 0xFFFFFFFF, 0x80000000):
                calls.clear()
                cpu.mem_write(actor, original)
                cpu.mem_write(page, bytes([saved]))
                cpu.mem_write(selector, bytes([command]))
                cpu.mem_write(stack & 0x1FFFFFFF, b"home")
                cpu.reg_write(reg.UC_MIPS_REG_A0, opcode)
                cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
                cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
                cpu.emu_start(ENTRY, stop, count=100)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
                assert cpu.mem_read(stack & 0x1FFFFFFF, 4) == b"home"
                assert calls == ([command] if present else [])
                assert cpu.mem_read(actor, 4) == original and cpu.mem_read(page, 1) == bytes([saved])
                assert cpu.mem_read(selector, 1) == bytes([command ^ (255 if present else 0)])
        cpu.mem_write(table+command*4, bytes(4))


def native():
    source = (GAME / "src/game_A28B0.c").read_text()
    start = source.index("void func_1507B884(")
    body = source[start:source.index("\n}", start)+2]
    program = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
struct127 *D_800D154C;
u8 D_800C3E78, D_800D1890;
void (*D_80086150[256])(s32);
static struct127 original;
static s32 calls, error, command;
static void callback(s32 arg) {
    calls++;
    if (arg != command || D_800D154C != &original || D_800C3E78 != (u8)(command+37)) error = 1;
    D_800D154C = 0;
    D_800C3E78 ^= 255;
    D_800D1890 ^= 255;
}
""" + body + """
static int run(void) {
    static const s32 opcodes[] = {0, 589, -1, -2147483647-1};
    void (*bridge)(s32) = dispatchScriptCommandByte;
    s32 present, i;
    for (command=0; command<256; command++) {
        for (present=0; present<2; present++) {
            D_80086150[command] = present ? callback : 0;
            for (i=0; i<4; i++) {
                calls = 0;
                D_800D154C = &original;
                D_800C3E78 = command+37;
                D_800D1890 = command;
                bridge(opcodes[i]);
                if (calls != present || error || D_800D154C != &original) return 1;
                if (D_800C3E78 != (u8)(command+37)) return 2;
                if (D_800D1890 != (command ^ (present ? 255 : 0))) return 3;
            }
        }
        D_80086150[command] = 0;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "dispatch"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-xc", "-", "-o", exe],
                           cwd=GAME.parent, input=program.encode(), check=True)
            subprocess.run([exe], check=True)
            print(opt, "2048 callback cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game_A28B0.c.o": [("func_1507B884", 112, 12)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert reference == linked
    guest(*reference)
    guest(*linked)
    native()
