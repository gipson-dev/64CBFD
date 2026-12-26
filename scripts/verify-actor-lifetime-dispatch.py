"""Check the installed actor lifetime dispatcher against both MIPS images."""
from pathlib import Path
import itertools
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

ENTRY = 0x151321D0
PREDICATE, REMOVE = 0x1514672C, 0x1516972C


def guest(text, data):
    literal = struct.pack(">I", ENTRY)
    assert [m.start()+0x2275E0 for m in re.finditer(re.escape(literal), data)
            if m.start() % 4 == 0] == [0x23047C, 0x230E08]
    for index in (25, 72):
        assert struct.unpack_from(">I", data, 0x8B4A8-0x82B20+52*index)[0] == ENTRY
    assert struct.unpack_from(">5I", text, 0x167164) == (
        0x8E590000, 0x8E0D0008, 0x02002025, 0x0320F809, 0xAE2D0000)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, text)
    cpu.mem_write(0x82B20, data)
    actor, stack, stop = 0x100000, 0x80180000, 0x15001000
    services = (0x15002000, 0x15002010, 0x15002020, 0x15002030, PREDICATE, REMOVE)
    calls = []

    def put(address, fmt, value):
        cpu.mem_write(address, struct.pack(">"+fmt, value))

    def callback(machine, pc, size, arg):
        number = services.index(pc)+1
        assert machine.reg_read(reg.UC_MIPS_REG_A0) == actor + (56 if pc == PREDICATE else 0)
        assert not (struct.unpack(">I", machine.mem_read(actor+96, 4))[0] & 0x200000)
        calls.append(number)
        if mutate and number in (1, 3):
            put(actor+0x72, "B", 1)
            put(actor+0x76, "B", 1)
            put(0xBE9E4, "I", 2)
        machine.reg_write(reg.UC_MIPS_REG_V0, int(number != fail))
        machine.reg_write(reg.UC_MIPS_REG_PC, machine.reg_read(reg.UC_MIPS_REG_RA))

    for pc in services:
        cpu.hook_add(UC_HOOK_CODE, callback, begin=pc, end=pc)
    for slot, pc in zip((0x898B4, 0x89918, 0x89988, 0x89980), services):
        put(slot, "I", pc)

    rows = []
    for flags, mode, timer, scale, fail, mutate in itertools.product(
            (0, 0x10, 0x80, 0x2000, 0x2090, 0x82080), range(8),
            (-32768, -1, 0, 1, 2, 9, 10, 32767), (-32768, -2, 0, 3, 32767),
            (0, 1, 2, 3, 5), (0, 1)):
        calls.clear()
        buf = bytearray(0x200)
        struct.pack_into(">IH", buf, 0x60, flags | 0x200000, timer & 65535)
        struct.pack_into(">hh", buf, 0x82, 10, scale)
        buf[0x70], buf[0x71], buf[0x72] = 100, mode & 1, mode >> 1 & 1
        buf[0x76], buf[0x148] = mode >> 2, (mode & 1)*8
        cpu.mem_write(actor, bytes(buf))
        put(0xBE9E4, "I", 1)
        cpu.reg_write(reg.UC_MIPS_REG_SP, stack)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.reg_write(reg.UC_MIPS_REG_A0, actor)
        cpu.emu_start(ENTRY, stop, count=256)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        result = cpu.mem_read(actor, len(buf))
        assert struct.unpack_from(">I", result, 96)[0] == flags
        remaining = struct.unpack_from(">h", result, 100)[0]
        trace = 0
        for event in calls:
            trace = trace*10 + event
        if flags == 0x2000 and mode == 0:
            assert result[0x70] == (min(100, timer*scale) & 255 if timer < 10 else 100)
        rows.append((flags, mode, timer, scale, fail, mutate, remaining, result[0x70],
                     result[0x72], result[0x76], trace))
    return rows


def native(rows):
    source = (GAME / "src/game/generated_15F680.c").read_text()
    start = source.index("void func_151321D0(")
    body = source[start:source.index("\n}", start)+2]
    declarations = source[source.index("typedef s32 (*ActorLifetimeCallback15F680)"):start]
    program = """
#include <ultra64.h>
#include "cbfd_function_names.h"
void func_1516972C(u8 *);
""" + declarations + body + """
static union {u32 alignment; u8 bytes[512];} storage;
static u8 *actor = storage.bytes;
s32 D_800BE9E4;
static s32 trace, fail, mutate, error;
static s32 service(u8 *p, s32 code) {
    if (p != actor+(code==5 ? 56 : 0) || (*(u32 *)(actor+96) & 0x200000)) error = 1;
    trace = trace*10 + code;
    if (mutate && (code==1 || code==3)) {
        actor[0x72] = actor[0x76] = 1;
        D_800BE9E4 = 2;
    }
    return fail != code;
}
static s32 first(u8 *p) { return service(p,1); }
static s32 second(u8 *p) { return service(p,2); }
static s32 special(u8 *p) { return service(p,3); }
static void retire(u8 *p) { service(p,4); }
s32 func_1514672C(u8 *p) { return service(p,5); }
void func_1516972C(u8 *p) { service(p,6); }
ActorLifetimeCallback15F680 D_800898B0[25] = {0,first};
ActorLifetimeCallback15F680 D_80089914[26] = {0,second};
ActorLifetimeCallback15F680 D_80089988[1] = {special};
ActorRemovalCallback15F680 D_8008997C[3] = {0,retire};
extern const s32 fixtures[][11];
static int run(void) {
    unsigned i;
    for (i=0; i<CASE_COUNT; i++) {
        const s32 *r = fixtures[i];
        *(s32 *)(actor+96) = r[0] | 0x200000;
        actor[0x71] = r[1]&1;
        actor[0x72] = (r[1]>>1)&1;
        actor[0x76] = r[1]>>2;
        actor[0x148] = (r[1]&1)*8;
        actor[0x70] = 100;
        *(s16 *)(actor+100) = r[2];
        *(s16 *)(actor+0x82) = 10;
        *(s16 *)(actor+0x84) = r[3];
        fail = r[4];
        mutate = r[5];
        trace = 0;
        D_800BE9E4 = 1;
        updateActorLifetime(actor);
        if (error || trace != r[10] || *(s32 *)(actor+96) != r[0]) return 1;
        if (*(s16 *)(actor+100) != r[6] || actor[0x70] != r[7]) return 2;
        if (actor[0x72] != r[8] || actor[0x76] != r[9]) return 3;
    }
    return 0;
}
""" + START
    with tempfile.TemporaryDirectory() as tmp:
        data = Path(tmp) / "fixtures.bin"
        data.write_bytes(b"".join(struct.pack("<11i", *row) for row in rows))
        asm = Path(tmp) / "fixtures.s"
        asm.write_text('.section .rodata\n.balign 4\n.globl fixtures\nfixtures:\n.incbin "'
                       + str(data) + '"\n.section .note.GNU-stack,"",@progbits\n')
        exe = Path(tmp) / "lifetime"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", "-fno-strict-aliasing",
                           "-DCASE_COUNT="+str(len(rows)), str(asm), "-xc", "-", "-o", exe],
                           cwd=GAME.parent, input=program.encode(), check=True)
            subprocess.run([exe], check=True)
            print(opt, len(rows), "actor lifetime cases")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_15F680.c.o": [("func_151321D0", 476, 12)]})
    read = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    retail = (GAME / "conker.us.bin").read_bytes()
    reference = retail[0x2D4B0:0x2275E0], retail[0x2275E0:0x255880]
    linked = sections[".game"][1], sections[".game_data"][1]
    assert linked == reference
    rows = guest(*reference)
    assert rows == guest(*linked)
    native(rows)
