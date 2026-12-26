"""Check the number renderer directly from IDO through the linked image."""

import csv
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_16001044"
BASE = 0x16000000
ENTRY = BASE + 0x1044
SOURCE = "src/debugger/debugger.c"


def bind(code, refs):
    # This slot uses zero addends and address-named symbols only.
    words = list(struct.unpack(">155I", code))
    for off, items in refs.items():
        ((kind, name),) = items
        target = int(name.split("_")[1], 16)
        assert BASE <= target < BASE + 0x4D58
        value = {
            "R_MIPS_HI16": target >> 16,
            "R_MIPS_LO16": target & 65535,
            "R_MIPS_26": (target >> 2) & 0x3FFFFFF,
        }[kind]
        assert words[off // 4] & (0x3FFFFFF if kind == "R_MIPS_26" else 65535) == 0
        words[off // 4] |= value
    return struct.pack(">155I", *words)


def images(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = shlex.split(
        next(
            l
            for l in plan.splitlines()
            if "/cc -c " in l and " -o " + obj + ".compact " in l
        )
    )
    raw = tmp / "display.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(refs) == len(bindings) == 19
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert not rows
    assert code == fitted and refs == bindings
    sections, _ = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]((GAME / "build/conker.us.elf").read_bytes())
    linked = sections[".debugger"][1]
    rom = (GAME / "conker.us.bin").read_bytes()[0x255880 : 0x255880 + len(linked)]
    assert linked == rom and bind(fitted, bindings) == rom[0x1044:0x12B0]
    return linked, bind(code, refs)


def cases():
    for row in (-1, 63, 64, 832, 833):
        for mode in (-1, 0, 1, 2, 3):
            yield row, mode, 0x41200000
    for n in (0, 1, 9, 10, 1010, 0xABCDEF, 0x7FFFFFFF, 0x80000000, 0x80000001, 0xFFFFFFFF):
        for mode in (0, 1):
            yield 75, mode, n
    for sign in (0, 1 << 31):
        for exponent in range(256):
            for fraction in (0, 0x7FFFFF):
                yield 200, 2, sign | exponent << 23 | fraction


def expected(row, mode, n):
    if not 64 <= row <= 832:
        return []
    events = [(1, row, 0)]
    if mode == 0:
        for i, c in enumerate(reversed(f"{n:08X}")):
            events.append((2, 4096 + 16 * (7 - i), ord(c)))
    elif mode == 1:
        # INT_MIN wraps on negation. Only the negative units digit survives.
        text = "-(" if n == 0x80000000 else str(n if n < 2**31 else n - 2**32)
        for i, c in enumerate(text):
            events.append((2, 4096 + 8 * i, ord(c)))
    elif mode == 2:
        mag = n & 0x7FFFFFFF
        invalid = 0 < mag < 0x800000 or mag >= 0x7F800000
        if not invalid:
            value = struct.unpack(">f", struct.pack(">I", n))[0]
            events.append((3, *struct.unpack(">II", struct.pack(">d", value))))
        events.append((4, row, int(invalid)))
    return events


def guest(image, body):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(BASE, 0x10000)
    cpu.mem_map(0x10000, 0x20000)
    cpu.mem_write(BASE, image)
    cpu.mem_write(ENTRY, body)
    cpu.mem_write(BASE + 0x38A0, struct.pack(">I", 2))
    status = reg.UC_MIPS_REG_CP0_STATUS
    cpu.reg_write(status, cpu.reg_read(status) | 0x20000000)
    sp = 0x2FF00
    buf = sp - 184 + 72
    trace = []

    def hook(cpu, pc, size, user):
        a, b, c, d = [cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        result = 0
        if pc == BASE + 0x160C:
            trace.append((1, a, 0))
            result = 4096
        elif pc == BASE + 0x14F0:
            trace.append((2, a, b))
            result = a + 8
        elif pc == BASE + 0x1B34:
            assert (a,b,c,d) == (buf, BASE+0x47E8, BASE+0x47F0, BASE+0x47F4)
            trace.append((3, *struct.unpack(">II", cpu.mem_read(sp-184+16, 8))))
        else:
            assert b in (buf, BASE + 0x47E4)
            trace.append((4, a, int(b != buf)))
        for i in [3, *range(4, 16), 24, 25]:
            cpu.reg_write(reg.UC_MIPS_REG_0 + i, 0xDEAD0000 + i)
        cpu.reg_write(reg.UC_MIPS_REG_V0, result)
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for off in (0x160C, 0x14F0, 0x1B34, 0x12B0):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=BASE+off, end=BASE+off)
    for args in cases():
        trace.clear()
        for i, value in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0+i, value & 0xFFFFFFFF)
        for i in range(8):
            cpu.reg_write(reg.UC_MIPS_REG_S0+i, 0x12340000+i)
        cpu.reg_write(reg.UC_MIPS_REG_SP, sp)
        cpu.reg_write(reg.UC_MIPS_REG_RA, 0x20000)
        cpu.emu_start(ENTRY, 0x20000, count=1500)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        assert all(cpu.reg_read(reg.UC_MIPS_REG_S0+i) == 0x12340000+i for i in range(8))
        assert trace == expected(*args), (args, trace, expected(*args))
    print(len(list(cases())), "guest number cases passed")


DRIVER = r"""
#include <ultra64.h>
@type
static DebugDecimalDivisors D_16003B50 = {{1,10,100,1000,10000,100000,1000000,10000000,100000000,1000000000}};
static s32 D_160038A0 = 2;
static u8 D_160047E4[4], D_160047E8[8], D_160047F0[4], D_160047F4[4], *output;
static const u32 vectors[][5] = {@vectors};
static const u32 events[][3] = {@events};
static u32 pos, failed;
static void emit(u32 tag, u32 a, u32 b) {
    if (pos >= sizeof(events)/sizeof(events[0]) ||
        events[pos][0]!=tag || events[pos][1]!=a || events[pos][2]!=b) failed=1;
    ++pos;
}
static s32 func_1600160C(s32 row) { emit(1,row,0); return 4096; }
static s32 func_160014F0(s32 cursor,u8 glyph) { emit(2,cursor,glyph); return cursor+8; }
static void func_16001B34(u8 *buf,u8 *fmt,u8 *a,u8 *b,f64 val) {
    union { f64 value; u32 words[2]; } bits;
    bits.value=val;
    if (fmt!=D_160047E8 || a!=D_160047F0 || b!=D_160047F4) failed=1;
    emit(3,bits.words[1],bits.words[0]);
    output=buf;
    buf[47]=0;
}
static void func_160012B0(s32 row,u8 *text) {
    if (text!=D_160047E4 && text!=output) failed=1;
    emit(4,row,text==D_160047E4);
}
@body
static int run(void) {
    u32 i;
    for (i=0;i<sizeof(vectors)/sizeof(vectors[0]);++i) {
        const u32 *v=vectors[i];
        output=0;
        pos=v[3];
        func_16001044(v[0],v[1],v[2]);
        if (failed || pos!=v[4]) return 6;
    }
    return 0;
}
"""


def native(tmp):
    src = (GAME / SOURCE).read_text()
    start = src.index("void " + NAME)
    body = src[start:src.index("\n}", start)+2]
    header = (GAME / "include/variables.h").read_text()
    end = header.index("} DebugDecimalDivisors;") + len("} DebugDecimalDivisors;")
    decl = header[header.rindex("typedef struct {", 0, end):end]
    vectors, events = [], []
    for args in cases():
        start = len(events)
        events.extend(expected(*args))
        vectors.append((*args, start, len(events)))

    def table(rows):
        return ",\n".join("{" + ",".join(map(str, r)) + "}" for r in rows)

    driver = DRIVER.replace("@type", decl).replace("@vectors", table(vectors)).replace("@events", table(events))
    path, exe = tmp/"number.c", tmp/"number"
    for wrong in (False, True):
        variant = body.replace("cursor -= 0x10;", "cursor -= 8;") if wrong else body
        path.write_text(driver.replace("@body", variant) + START)
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            assert subprocess.run([exe], timeout=5).returncode == (6 if wrong else 0)
    print(len(vectors), "SDK32 cases and wrong-stride controls passed at O0/O2/O3")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        guest(*images(tmp))
        native(tmp)
