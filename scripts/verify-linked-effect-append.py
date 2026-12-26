"""Exercise effect list insertion directly and through its initializer."""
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
TARGETS = {"build/src/game/generated_18A8F0.c.o": [("func_1515D520", 140, 4)]}
ENTRY, INIT, HEAD = 0x1515D520, 0x1515D5F8, 0xDCD78
ALLOC, CLEAR = 0x10003C40, 0x100226F0


def guest(text):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(BASE, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(BASE, text)
    start, fresh = 0x110000, 0x111000
    args = [reg.UC_MIPS_REG_A0, reg.UC_MIPS_REG_A1, reg.UC_MIPS_REG_A2, reg.UC_MIPS_REG_A3]
    visited = set()

    def step(machine, pc, size, data):
        visited.add(pc)
        if pc not in (ALLOC, CLEAR):
            return
        values = [machine.reg_read(r) for r in args]
        calls.append(pc)
        if pc == ALLOC:
            assert values == [52, 1, 2, 2]
            machine.reg_write(reg.UC_MIPS_REG_V0, result)
        else:
            assert values[:2] == [fresh, 52] and result
            machine.mem_write(fresh, bytes(52))
            machine.reg_write(reg.UC_MIPS_REG_V0, 0xDEADBEEF)
        for r in args:
            machine.reg_write(r, 0xA5A5A5A5)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, step)
    for entry, n, result, seed in product((ENTRY, INIT), range(33), (0, fresh), range(8)):
        calls = []
        nodes = bytearray([0xA5] * 0x1080)
        head = start if n else 0
        for i in range(n):
            struct.pack_into(">I", nodes, i*64, start+(i+1)*64 if i+1 < n else 0)
        cpu.mem_write(start, bytes(nodes))
        cpu.mem_write(HEAD, struct.pack(">I", head))
        params = [(seed * 0x10203041 + i * 0xA134567 + 0x8000) & 0xFFFFFFFF for i in range(10)]
        cpu.mem_write(SP, struct.pack(">10I", *params))
        for r, value in zip(args, params):
            cpu.reg_write(r, value)
        cpu.reg_write(reg.UC_MIPS_REG_SP, SP)
        cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
        cpu.emu_start(entry, STOP, count=1000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP and cpu.reg_read(reg.UC_MIPS_REG_SP) == SP
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == result
        assert calls == ([ALLOC, CLEAR] if result else [ALLOC])
        if result:
            if n:
                struct.pack_into(">I", nodes, (n-1)*64, fresh)
            else:
                head = fresh
            record = bytearray(52)
            if entry == INIT:
                record[5:10] = bytes(x & 255 for x in params[4:9])
                record[11] = params[9] & 255
                struct.pack_into(">3H", record, 14, *(x & 65535 for x in params[:3]))
                record[44], record[47] = 127, params[3] & 255
            nodes[4096:4148] = record
        assert cpu.mem_read(HEAD, 4) == struct.pack(">I", head)
        assert cpu.mem_read(start, len(nodes)) == nodes
    # The unconditional branch skips a duplicate of the empty-list delay store.
    assert struct.unpack_from(">3I", text, ENTRY-BASE+0x68) == (0x10000002, 0xAC640000, 0xAC440000)
    assert set(range(ENTRY, ENTRY+140, 4)) - visited == {ENTRY+0x70}
    print("1056 guest cases including 528 initializer calls, 34 reachable words executed")


HARNESS = r"""
static int run(void) {
    for (int n = 0; n <= 64; n++) for (int ok = 0; ok <= 1; ok++) {
        for (unsigned i = 0; i < sizeof(nodes); i++)
            ((u8 *)nodes)[i] = ((u8 *)expected)[i] = 0xA5;
        for (int i = 0; i < n; i++)
            nodes[i].next = expected[i].next = i+1 == n ? NULL : &nodes[i+1];
        D_800DCD78 = n ? (u8 *)nodes : NULL;
        result = ok ? (u8 *)&nodes[64] : NULL;
        clears = allocations = 0;
        if (ok) {
            if (n) expected[n-1].next = &nodes[64];
            for (int j = 0; j < 52; j++) ((u8 *)&expected[64])[j] = 0;
        }
        if (func_1515D520() != result || allocations != 1 || clears != ok || error) return 1;
        if (D_800DCD78 != (n ? (u8 *)nodes : result)) return 1;
        for (unsigned i = 0; i < sizeof(nodes); i++)
            if (((u8 *)nodes)[i] != ((u8 *)expected)[i]) return 1;
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / "src/game/generated_18A8F0.c").read_text()
    start = source.index("u8 *func_1515D520(")
    body = source[start:source.index("\n}", start)+2]
    header = "#include <ultra64.h>\n" + source[
        source.index("typedef struct LinkedNode"):source.index("extern LinkedNode *D_800DCD84")] + r"""
static LinkedNode nodes[66], expected[66];
static u8 *D_800DCD78, *result;
static int allocations, clears, error;
s32 allocate_memory(s32 size, s32 a, s32 b, s32 c) {
    allocations++;
    if (size != 52 || a != 1 || b != 2 || c != 2) error = 1;
    return (s32)result;
}
void bzero(void *p, int length) {
    clears++;
    if (p != result || length != 52) { error = 1; return; }
    for (int i = 0; i < length; i++) ((u8 *)p)[i] = 0;
}
"""

    def run(opt, code):
        exe = tmp / "native"
        args = native_command(opt) + ["-mstackrealign", "-x", "c", "-", "-o", exe]
        subprocess.run(args, input=(header + code + HARNESS + START).encode(),
                       cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=10).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, body) == 0
    for old, new in [("1, 2, 2", "1, 2, 1"), ("tail->next = node", "tail->next = NULL"),
                     ("D_800DCD78 = (u8 *)node", "D_800DCD78 = NULL"),
                     ("bzero(node, sizeof(LinkedNode))", "bzero(node, 48)")]:
        assert run("-O2", body.replace(old, new)) == 1
    print("390 native cases and four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    text = sections[".game"][1]
    assert text == (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    guest(text)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
