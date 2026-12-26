"""Compare the linked integer clamp and identity callback with independent cases."""

import itertools
import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, check_compiler

from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

CLAMP = 0x15143DA8
FILTER = 0x151640C0
DISPATCH = 0x15163FEC
SERVICE = 0x1516972C
VALUES = (-2147483648, -2147483647, -257, -1, 0, 1, 257, 2147483646, 2147483647)


def clamps():
    for v, a, b in itertools.product(VALUES, repeat=3):
        lo, hi = sorted((a, b))
        yield v, a, b, min(hi, max(lo, v)), int(v < lo) + 2 * int(v > hi)


def events():
    for kind, tag, flags in itertools.product(
        (1, 0x28, 0x29, 0x2A, 0xFF), (0, 1, 127, 128, 255), range(8)
    ):
        yield kind, tag, flags, int(kind == 0x29 and flags != 0)


def guest():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    code, data = sections[".game"][1], sections[".game_data"][1]
    assert (code, data) == (rom[0x2D4B0:0x2275E0], rom[0x2275E0:0x255880])
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000, 0x1F0000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, code)
    cpu.mem_write(0x82B20, data)
    assert cpu.mem_read(0x8B378, 4) == struct.pack(">I", FILTER)
    stop = 0x151FFFF0
    calls = []

    def hook(cpu, pc, size, ctx):
        calls.append(cpu.reg_read(reg.UC_MIPS_REG_A0))
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    cpu.hook_add(UC_HOOK_CODE, hook, begin=SERVICE, end=SERVICE)

    def run(pc, *args):
        calls.clear()
        for i, v in enumerate(args):
            cpu.reg_write(reg.UC_MIPS_REG_A0 + i, v & 0xFFFFFFFF)
        cpu.reg_write(reg.UC_MIPS_REG_SP, 0x1FF000)
        cpu.reg_write(reg.UC_MIPS_REG_RA, stop)
        cpu.emu_start(pc, stop, count=250)
        assert (
            cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
            and cpu.reg_read(reg.UC_MIPS_REG_SP) == 0x1FF000
        )
        return cpu.reg_read(reg.UC_MIPS_REG_V0)

    obj = 0x40000
    for v, a, b, want, status in clamps():
        cpu.mem_write(obj, struct.pack(">iii", -27, v, 37))
        assert run(CLAMP, obj + 4, a, b) == status
        assert cpu.mem_read(obj, 12) == struct.pack(">iii", -27, want, 37)
    for kind, tag, flags, expected in events():
        buf = bytearray(256)
        owner = obj + 0x80
        struct.pack_into(">IB", buf, 0x18, owner, tag if flags & 2 else tag ^ 1)
        buf[0x2D] = 1
        struct.pack_into(">I", buf, 0x44, obj + 0x60)
        struct.pack_into(">IB", buf, 0x60, owner if flags & 1 else obj + 0xC0, tag)
        buf[0xBB] = tag if flags & 4 else tag ^ 2
        cpu.mem_write(obj, bytes(buf))
        for pc in (FILTER, DISPATCH):
            run(pc, obj, obj + 0x40, kind)
            assert calls == [obj] * expected, (pc, kind, tag, flags, calls)
            assert cpu.mem_read(obj, 256) == buf
    # The first two matches must bypass the owner tag dereference.
    for key, target in [(0, 0), (1, 7)]:
        cpu.mem_write(obj + 0x18, struct.pack(">IB", 0, target))
        cpu.mem_write(obj + 0x60, struct.pack(">IB", key, 7))
        run(FILTER, obj, obj + 0x40, 0x29)
        assert calls == [obj]


def native():
    def body(file, name):
        text = (GAME / "src" / file).read_text()
        start = text.index(name + "(")
        return text[text.rfind("\n", 0, start) + 1 : text.index("\n}", start) + 2]

    src = (GAME / "src/game_18D770.c").read_text()
    end = src.index("} OwnerIdentityState;") + len("} OwnerIdentityState;")
    state = src[src.rindex("typedef struct {", 0, end) : end]
    program = (
        "#include <ultra64.h>\n"
        + state
        + """
static int calls;
static void *last;
void func_1516972C(void *p){calls++;last=p;}
"""
        + body("game_16EE20.c", "func_15143DA8")
        + "\n"
        + body("game_18D770.c", "func_151640C0")
        + """
static struct {s32 v,a,b,out,status;} ranges[]={
"""
        + ",\n".join("{" + ",".join(str(v) for v in row) + "}" for row in clamps())
        + """
};
static struct {u8 kind,tag,flags,expected;} tests[]={
"""
        + ",\n".join("{%d,%d,%d,%d}" % r for r in events())
        + """
};
static int run(void) {
    struct {u8 pad[24]; OwnerIdentityState current;} obj;
    struct {u32 pad; OwnerIdentityState *identity;} event;
    OwnerIdentityState source;
    u8 owner[64];
    for(unsigned i=0;i<sizeof(ranges)/sizeof(ranges[0]);i++){
        s32 v=ranges[i].v;
        if(func_15143DA8(&v,ranges[i].a,ranges[i].b)!=ranges[i].status || v!=ranges[i].out)return 1;
    }
    for(unsigned i=0;i<sizeof(tests)/sizeof(tests[0]);i++){
        u8 mask=tests[i].flags,tag=tests[i].tag;
        obj.current.key=(u32)owner;
        obj.current.tag=mask&2?tag:tag^1;
        owner[59]=mask&4?tag:tag^2;
        source.key=mask&1?(u32)owner:0;
        source.tag=tag;
        event.identity=&source;
        calls=0;last=0;
        func_151640C0(&obj,&event,tests[i].kind);
        if(calls!=tests[i].expected || (calls && last!=&obj))return 2;
    }
    return 0;
}
"""
        + START
    )
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "test"
        for opt in ("-O0", "-O2", "-O3"):
            subprocess.run(
                native_command(opt) + ["-x", "c", "-", "-o", exe],
                input=program,
                text=True,
                cwd=GAME.parent,
                check=True,
            )
            subprocess.run([exe], check=True)


if __name__ == "__main__":
    check_compiler(
        {
            "build/src/game_16EE20.c.o": [("func_15143DA8", 96, 0)],
            "build/src/game_18D770.c.o": [("func_151640C0", 116, 1)],
        }
    )
    guest()
    native()
    print(
        "729 clamp and 200 identity cases per profile, 200 dispatcher cases and two short-circuit checks"
    )
