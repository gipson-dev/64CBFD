"""Compare Init float formatting against the complete retail routine and helpers."""
from pathlib import Path
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x10001550
NAME = "func_10001550"
SOURCE = "src/init_1420.c"
OBJ = "build/" + SOURCE + ".o"
ROM = (GAME / "conker.us.bin").read_bytes()


def cases():
    numbers = (0., -0., 1., -1., 0.125, 1.5, 9.99999, 99.5, -1234.125,
               1e-5, 1e-4, 1e10, 1e30, 1e-30, float("inf"), -float("inf"), float("nan"))
    return itertools.product(numbers, b"feEgG", (-1, 0, 1, 4, 6, 12), (0, 8, 16, 20))


def replay(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_map(0, 0x90000)
    cpu.mem_write(0x10001000, ROM[0x1000:0x290D0])
    cpu.mem_write(0x2BF20, ROM[0x2BF20:0x2C080])
    cpu.mem_write(ENTRY, code)
    desc, dest, sp, stop = 0x41000, 0x42000, 0x70000, 0x80000
    rows = []
    for number, mode, precision, flags in cases():
        cpu.mem_write(desc, struct.pack(">d11I", number, dest, *([0]*6), precision & 0xffffffff, 20, 0, flags))
        cpu.mem_write(dest, b"X"*64)
        cpu.mem_write(sp-1024, bytes(1104))
        for register, value in ((reg.UC_MIPS_REG_SP, sp), (reg.UC_MIPS_REG_RA, stop),
                                (reg.UC_MIPS_REG_A0, desc), (reg.UC_MIPS_REG_A1, mode)):
            cpu.reg_write(register, value)
        cpu.emu_start(ENTRY, stop, count=10000)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop and cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
        rows.append(bytes(cpu.mem_read(desc, 52) + cpu.mem_read(dest, 64)))
    return rows

DRIVER = r"""
#include <ultra64.h>
#include "structs.h"
#include <stdlib.h>
#include <string.h>

static const f64 D_8002BF20[] = {@powers};
static const f64 D_8002BF78 = 100000000.;
static u8 D_8002BF68[] = "NaN", D_8002BF6C[] = "Inf", D_8002BF70[] = "0";
void *memcpy(void *dst, const void *src, size_t n) {
    for (size_t i=0; i<n; i++) ((u8 *)dst)[i] = ((const u8 *)src)[i];
    return dst;
}
ldiv_t ldiv(long n, long d) {
    ldiv_t result;
    result.quot = n / d;
    result.rem = n % d;
    return result;
}
/* Adapt the N64 classifier's big-endian halfword accesses to little endian. */
static s16 func_100019F0(s16 *exp, struct05 *input) {
    u16 bits[4];
    memcpy(bits, input, 8);
    int field = (bits[3] >> 4) & 2047;
    *exp = 0;
    if (field == 2047) return ((bits[3] & 15) || bits[2] || bits[1] || bits[0]) ? 2 : 1;
    if (field == 0) return 0;
    bits[3] = (bits[3] & 0x800f) | 0x3ff0;
    memcpy(input, bits, 8);
    *exp = field - 1022;
    return -1;
}
@layout
@body
static const struct {
    unsigned long long bits;
    int mode, precision, flags;
    u8 expected[116];
} vectors[] = {
@rows
};
static int run(void) {
    for (unsigned i=0; i<sizeof(vectors)/sizeof(*vectors); i++) {
        struct246 desc = {0};
        u8 output[64];
        for (unsigned j=0;j<64;j++) output[j]='X';
        memcpy(&desc.unk0,&vectors[i].bits,8);
        desc.unk8=output;
        desc.unk24=vectors[i].precision;
        desc.unk28=20;
        desc.unk30=vectors[i].flags;
        func_10001550(&desc,vectors[i].mode);
        const u8 *want=vectors[i].expected;
        for(unsigned j=0;j<8;j++) if (((u8 *)&desc)[j]!=want[7-j]) return 1;
        if(desc.unk8!=output) return 2;
        for(unsigned j=12;j<52;j++) if (((u8 *)&desc)[j]!=want[j^3]) return 3;
        for(unsigned j=0;j<64;j++) if(output[j]!=want[52+j]) return 4;
    }
    return 0;
}
"""


def native(tmp, source, rows):
    start = source.index("void " + NAME + "(")
    body = source[start:source.index("\n}", start)+2]
    start = source.index("s32 func_10001AA8(arg0,")
    layout = "static void func_10001AA8(struct246 *arg0, u8 arg1, u8 *arg2, s16 arg3, s16 arg4)\n"
    layout += source[source.index("{", start):source.index("\n}", start)+2]
    layout = layout.replace("scientific_format:", "")
    vectors = []
    for (number, mode, precision, flags), expected in zip(cases(), rows, strict=True):
        bits, = struct.unpack(">Q", struct.pack(">d", number))
        data = ",".join(map(str, expected))
        vectors.append(f"{{0x{bits:X}ULL,{mode},{precision},{flags},{{{data}}}}}")
    powers = ",".join(x.hex() for x in struct.unpack_from(">9d", ROM, 0x2BF20))
    driver = DRIVER.replace("@layout", layout).replace("@powers", powers).replace("@rows", ",\n".join(vectors))
    path, exe = tmp / "native.c", tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        path.write_text(driver.replace("@body", body) + START)
        subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=15)
        print(opt, len(rows), "formatter cases passed")

def verify(tmp, raw, fitted, ledger, source):
    code, refs = payload(raw, NAME)
    target, bindings = payload(fitted, NAME)
    assert code[:4] == target[:4] == bytes.fromhex("27bdff28")
    assert len(code) == len(target) == 1184 and len(refs) == len(bindings) == 14
    with ledger.open() as stream:
        guards = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, 1184, 4)
               if code[i:i+4] != target[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(guards) == 75 and changed == [int(r["offset"], 0) for r in guards]
    for i, row in zip(changed, guards):
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        for field, data, links in (("expected", code, refs), ("replacement", target, bindings)):
            assert int(row[field], 0) == struct.unpack_from(">I", data, i)[0]
            sites = "|".join(f"{kind}:{name}" for kind, name in links.get(i, [])) or "-"
            assert sites == row[field + "_relocations"]
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == ENTRY
    call = elf_slot_offset(elf, 0x10002BF0, 8)
    assert elf[call:call+8] == ROM[0x2BF0:0x2BF8] and ROM[0x2BF0:0x2BF4] == bytes.fromhex("0c000554")
    pos = elf_slot_offset(elf, ENTRY, 1184)
    retail = ROM[0x1550:0x19F0]
    assert elf[pos:pos+1184] == retail == struct.pack(">296I", *bound_blob(target, bindings, symbols))
    rows = replay(retail)
    direct = struct.pack(">296I", *bound_blob(code, refs, symbols))
    assert replay(direct) == rows
    print(len(rows), "raw IDO and retail cases matched")
    native(tmp, source.read_text(), rows)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OBJ}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        raw = tmp / "formatter.o"
        subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
        verify(tmp, raw, GAME / OBJ, GAME / "retail_word_patches.us.csv", GAME / SOURCE)
