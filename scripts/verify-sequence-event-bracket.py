"""Replay the twelve-argument sequence search on MIPS and native SDK32."""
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

ENTRY = 0x15023DE0
# The first four records form the header. Include a readable tail after the limit.
EVENTS = [(0, 0, -2, 0)] * 4 + [
    (5, 0, 7, -3), (5, 2, 9, 1), (0, 0, 12, 0), (-1, 7, 7, -3),
    (5, 0, 7, -3), (5, 0, 9, 1), (5, 4, 7, -3), (5, 255, -9, 1),
    (0, 0, 100, 0)]


def guest(text):
    jal = struct.pack(">I", 0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
    assert [m.start()+0x2D4B0 for m in re.finditer(re.escape(jal), text)
            if m.start() % 4 == 0] == [0x578F0]
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    stack, stop, data, counts, out = 0x80180000, 0x15001000, 0x100000, 0x110000, 0x120000
    records = b"".join(struct.pack(">bBhbxxx", *record) for record in EVENTS)
    cpu.mem_write(data, records)
    fixtures = []
    for slot, limit, now, inner, tag, flags, omit in itertools.product(
            (0, 1), (-1, 4, 5, 8, 10, 12), (-3, -2, 12, 19, 30),
            (-5, 22), (5, -1, 0), ((0, 0), (1, 0), (0, 1), (1, 1), (2, 0), (0, -1)), range(4)):
        index = slot * 29
        check, check4 = flags
        cpu.mem_write(0xC3688+slot*120+4*index, struct.pack(">I", data if limit >= 0 else 0))
        cpu.mem_write(0xC35D8+slot*4, struct.pack(">I", counts))
        cpu.mem_write(counts+index*2, struct.pack(">H", max(limit, 0)))
        cpu.mem_write(0xC3640+slot*4, struct.pack(">i", -100-slot))
        cpu.mem_write(0xC35B0+slot*4, struct.pack(">i", inner))
        cpu.mem_write(out, bytes(16))
        cpu.mem_write((stack & 0x1FFFFFFF)+16,
                      struct.pack(">8i", index, tag, check, 7, check4, -3, now, slot))
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        for i, ptr in enumerate((0 if omit & 1 else out, out+4, 0 if omit & 2 else out+8, out+12)):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, ptr)
        cpu.emu_start(ENTRY, stop, count=5000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.mem_read(data, len(records)) == records
        a, b, t, u = struct.unpack(">IIii", cpu.mem_read(out, 16))
        assert all(not p or data+32 <= p < data+8*limit and (p-data) % 8 == 0 for p in (a, b))
        fixtures.append((slot, limit, now, inner, tag, check, check4, omit,
                         (a-data)//8 if a else -1, (b-data)//8 if b else -1, t, u))
    return fixtures


def native(rows):
    source = (GAME / "src/game/generated_50D80.c").read_text()
    record = re.search(r"typedef struct \{[^}]*\} SequenceSearchRecord50D80;", source)[0]
    start = source.index("void func_15023DE0(")
    body = source[start:source.index("\n}", start)+2]
    program = """
#include <ultra64.h>
#include "cbfd_function_names.h"
""" + record + """
typedef SequenceSearchRecord50D80 Event;
Event *D_800C3688[2][30];
u16 *D_800C35D8[2];
s32 D_800C3640[2] = {-100,-101}, D_800C35B0[2];
static u16 counts[30];
static Event records[] = {
""" + ",\n".join("{%d,%d,%d,%d,0,0}" % e for e in EVENTS) + """
};
static const s32 cases[][12] = {
""" + ",\n".join("{" + ",".join(map(str, row)) + "}" for row in rows) + """
};
""" + body + """
static int run(void) {
    unsigned i;
    for (i=0; i<sizeof cases/sizeof *cases; i++) {
        const s32 *c = cases[i];
        s32 slot = c[0], index = 29*slot, t = 0, u = 0;
        Event *a = 0, *b = 0;
        D_800C3688[slot][index] = c[1]<0 ? 0 : records;
        counts[index] = c[1]<0 ? 0 : c[1];
        D_800C35D8[slot] = counts;
        D_800C35B0[slot] = c[3];
        findSequenceEventBracket(c[7]&1 ? 0 : &a, &b, c[7]&2 ? 0 : &t, &u,
                                 index, c[4], c[5], 7, c[6], -3, c[2], slot);
        if (a != (c[8]<0 ? 0 : records+c[8]) || b != (c[9]<0 ? 0 : records+c[9])) return 1;
        if (t != c[10] || u != c[11]) return 2;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "bracket"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-xc", "-", "-o", exe],
                           cwd=GAME.parent, input=program.encode(), check=True)
            subprocess.run([exe], check=True)
            print(opt, len(rows), "bracket cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_50D80.c.o": [("func_15023DE0", 848, 8)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    linked = sections[".game"][1]
    assert retail == linked
    rows = guest(retail)
    assert rows == guest(linked)
    native(rows)
