"""Exercise the delayed actor sound callback on retail, linked MIPS and SDK32."""
import itertools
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

ENTRY = 0x1000EDA0
DISPATCH = 0x10010630


def cases():
    return itertools.product((0, 1, 0x7FFF, 0x8000, 0xFFFF),
                             (0, 1, 0x8000, 0xFFFF),
                             (-32768, -1, 0, 1, 2, 32767),
                             (-2147483648, -1, 0, 1, 2, 32767, 65536, 2147483647))


def guest(init):
    # func_10010720 materializes the callback and passes it as argument eight.
    for offset, word in [(0x10748, 0x3C091001), (0x1074C, 0x2529EDA0),
                         (0x107CC, 0xAFA9001C), (0x107DC, 0x0C003E99)]:
        assert struct.unpack_from(">I", init, offset-0x1000)[0] == word
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(0x10001000, init)
    stack, stop = 0x80180000, 0x10001000
    record, output, owner = 0x100000, 0x110000, 0x120000
    calls = []

    def get(addr, fmt):
        return struct.unpack(">" + fmt, cpu.mem_read(addr, struct.calcsize(">" + fmt)))[0]

    def dispatch(machine, pc, size, arg):
        sp = machine.reg_read(reg.UC_MIPS_REG_SP)
        assert sp == stack-40
        assert get(output, "H") == get(record, "H") == pending
        args = [machine.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(4)]
        assert args == [pending, owner, 0x81234567, 0xFFFF8001]
        assert get((sp & 0x1FFFFFFF)+16, "I") == 0xFF80
        calls.append(pending)
        machine.reg_write(reg.UC_MIPS_REG_V0, 0xFFFFFFFF)
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, dispatch, begin=DISPATCH, end=DISPATCH)
    rows = []
    for original, update, timer, elapsed in cases():
        pending = update or original
        remaining = ((timer-elapsed+32768) & 65535)-32768
        expired = int(remaining <= 0)
        calls.clear()
        data = bytearray(48)
        struct.pack_into(">H", data, 0, 0x3210)
        struct.pack_into(">HHI", data, 8, 0xFF80, 0x8001, 0x81234567)
        struct.pack_into(">HhI", data, 24, original, timer, owner)
        cpu.mem_write(record, bytes(data))
        cpu.mem_write(output, struct.pack(">H", update))
        cpu.mem_write(0xBE9E4, struct.pack(">i", elapsed))
        cpu.mem_write((stack & 0x1FFFFFFF)+24, struct.pack(">I", output))
        cpu.reg_write(reg.UC_MIPS_REG_A0, record)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.emu_start(ENTRY, stop, count=128)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert cpu.reg_read(reg.UC_MIPS_REG_V0) == expired
        assert calls == ([pending] if expired else [])
        assert get(output, "H") == (pending if expired else 0)
        struct.pack_into(">H", data, 0, pending if expired else 0 if update else 0x3210)
        struct.pack_into(">Hh", data, 24, pending, timer if expired else remaining)
        assert cpu.mem_read(record, 48) == data
        rows.append((original, update, timer, elapsed, expired, get(output, "H"),
                     get(record, "H"), get(record+24, "I")))
    return rows


def native(rows):
    source = (GAME / "src/init_EB00.c").read_text()
    start = source.index("s32 func_1000EDA0(")
    body = source[start:source.index("\n}", start)+2]
    program = """
#include <ultra64.h>
#include "structs.h"
#include "cbfd_function_names.h"
s32 D_800BE9E4;
static struct15 record;
static struct127 owner;
static u16 id;
static s32 calls, error;

void func_10010630(u16 sound, struct127 *actor, s32 parameter, s16 a, u16 b) {
    calls++;
    if (actor != &owner || (u32)parameter != 0x81234567U || a != -32767 || b != 0xFF80) error = 1;
    if (sound != id || sound != *(u16 *)&record) error = 1;
}
static const u32 cases[][8] = {
""" + ",\n".join("{" + ",".join(str(x & 0xFFFFFFFF)+"U" for x in row) + "}" for row in rows) + """
};
""" + body + """
static int run(void) {
    unsigned i;
    for (i=0; i<sizeof cases/sizeof *cases; i++) {
        const u32 *c = cases[i];
        calls = 0;
        id = c[1];
        D_800BE9E4 = c[3];
        *(u16 *)&record = 0x3210;
        *(u16 *)((u8 *)&record + 8) = 0xFF80;
        *(s16 *)((u8 *)&record + 10) = -32767;
        record.unkC = 0x81234567U;
        record.unk18 = (c[0]<<16) | (u16)c[2];
        record.unk1C = (s32)&owner;
        if ((u32)updateDelayedActorSound(&record,0,0,0,0,0,&id) != c[4]) return 1;
        if (error || (u32)calls != c[4] || id != c[5]) return 2;
        if (*(u16 *)&record != c[6] || (u32)record.unk18 != c[7]) return 3;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "timer"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing", "-xc", "-", "-o", exe],
                           cwd=GAME.parent, input=program.encode(), check=True)
            subprocess.run([exe], check=True)
            print(opt, len(rows), "timer cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/init_EB00.c.o": [("func_1000EDA0", 208, 3)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()[0x1000:0x1000+164048]
    linked = sections[".init"][1]
    assert retail == linked
    rows = guest(retail)
    assert rows == guest(linked)
    native(rows)
