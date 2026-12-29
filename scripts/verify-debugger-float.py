"""Check raw and fitted debugger float display, including signed zero and NaNs."""
import csv
import re
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg
from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

NAME = "func_16000F8C"
SOURCE = "src/debugger/debugger.c"
BASE = 0x16000000
ENTRY = BASE + 0xF8C


def images(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "raw.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 184 and refs == bindings and len(refs) == 13
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in guards] == [84, 88]
    # Raw IDO doubles v1 in place. Retail shifts v1 into v0. Each branch
    # must read the register written by the preceding instruction.
    assert struct.unpack_from(">4I", code, 56) == (0x8FA30054, 0x3C017F80, 0x00611024, 0x0002CDC2)
    assert struct.unpack_from(">2I", code, 84) == (0x00631821, 0x10600006)
    assert struct.unpack_from(">2I", fitted, 84) == (0x00031040, 0x10400006)
    patched = bytearray(code)
    for row in guards:
        offset = int(row["offset"], 0)
        assert offset not in refs and row["omit"] == "false" and not row["insert_after"]
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert struct.unpack_from(">I", code, offset)[0] == int(row["expected"], 0)
        struct.pack_into(">I", patched, offset, int(row["replacement"], 0))
    assert patched == fitted
    scripts = Path(__file__).parent
    sections, _ = runpy.run_path(str(scripts / "verify-assembly-inventory.py"))["read_elf"](
        (GAME / "build/conker.us.elf").read_bytes())
    image = sections[".debugger"][1]
    assert image == (GAME / "conker.us.bin").read_bytes()[0x255880:0x255880+len(image)]
    retail = image[0xF8C:0x1044]
    assert image[0x47D0:0x47D4] == b"NaN\0"
    symbols = {name: int(name.split("_")[1], 16) for items in refs.values() for _, name in items}
    assert struct.pack(">46I", *bound_blob(fitted, bindings, symbols)) == retail
    direct = struct.pack(">46I", *bound_blob(code, refs, symbols))
    return image, direct, retail


def guest(image, body, *, rejected_bits=None):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(BASE, 0x10000)
    cpu.mem_map(0x10000, 0x20000)
    cpu.mem_write(BASE, image)
    cpu.mem_write(ENTRY, body)
    calls = []

    def hook(cpu, pc, size, user):
        args = tuple(cpu.reg_read(reg.UC_MIPS_REG_A0 + i) for i in range(4))
        if pc == BASE + 0x1B34:
            assert args == (sp - 48, BASE + 0x47D4, BASE + 0x47DC, BASE + 0x47E0)
            assert cpu.mem_read(sp - 72, 8) == struct.pack(">d", struct.unpack(">f", data)[0])
            calls.append("format")
        else:
            assert args[0] == row
            assert args[1] in (sp - 48, BASE + 0x47D0)
            calls.append("number" if args[1] == sp - 48 else "NaN")
        cpu.reg_write(reg.UC_MIPS_REG_PC, cpu.reg_read(reg.UC_MIPS_REG_RA))

    for pc in (BASE + 0x12B0, BASE + 0x1B34):
        cpu.hook_add(UC_HOOK_CODE, hook, begin=pc, end=pc)
    cpu.mem_write(BASE + 0x38A0, struct.pack(">I", 1))
    count = 0
    for row in (31, 32, 832, 833):
        for sign in (0, 0x80000000):
            for exponent in range(256):
                for fraction in (0, 1, 0x7FFFFF):
                    bits = sign | (exponent << 23) | fraction
                    if rejected_bits is not None and (row != 32 or bits != rejected_bits):
                        continue
                    data = struct.pack(">I", bits)
                    calls.clear()
                    sp = 0x2FF00 + (count % 2) * 8
                    for register, value in [(reg.UC_MIPS_REG_A0, row), (reg.UC_MIPS_REG_A1, bits),
                                            (reg.UC_MIPS_REG_SP, sp), (reg.UC_MIPS_REG_RA, 0x20000)]:
                        cpu.reg_write(register, value)
                    cpu.emu_start(ENTRY, 0x20000, count=80)
                    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == 0x20000
                    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == sp
                    special = exponent == 255 or (exponent == 0 and fraction != 0)
                    expected = ["NaN"] if special else ["format", "number"]
                    if rejected_bits is None:
                        assert calls == (expected if 32 <= row <= 832 else [])
                    else:
                        assert calls == (["format", "number"] if special else ["NaN"])
                    count += 1
    if rejected_bits is not None:
        assert count == 1
        print("Rejected partial guard pair for", hex(rejected_bits))
    else:
        assert count == 6144
        print("Guest cases", count)


DRIVER = r"""
#include <ultra64.h>
static s32 D_160038A0 = 1;
static u8 D_160047D0[4], D_160047D4[8], D_160047DC[4], D_160047E0[4];
static u32 formatted, printed;
static void func_16001B34(u8 *dst, u8 *fmt, u8 *a, u8 *b, f64 value) {
    formatted++;
    dst[0] = 42;
}
static void func_160012B0(s32 row, u8 *text) {
    printed += text == D_160047D0 ? 1 : text[0];
}
@body
static int run(void) {
    union { u32 bits; f32 value; } input;
    u32 sign, exp, j;
    static const u32 mantissa[] = {0, 1, 0x400000, 0x7FFFFF};
    for (sign = 0; sign < 2; ++sign) for (exp = 0; exp < 256; ++exp) for (j = 0; j < 4; ++j) {
        input.bits = (sign << 31) | (exp << 23) | mantissa[j];
        formatted = printed = 0;
        func_16000F8C(32, input.value);
        if (exp == 255 || (!exp && j)) {
            if (formatted || printed != 1) return 1;
        } else if (formatted != 1 || printed != 42) return 2;
    }
    return 0;
}
"""


def native(tmp):
    body = re.search(r"^void func_16000F8C\([^;]*?\) \{.*?^}", (GAME / SOURCE).read_text(), re.M | re.S)[0]
    path, exe = tmp / "float.c", tmp / "float"
    doubling = "bits = (bits / 1U) + (bits / 1U);"
    assert body.count(doubling) == 1
    for opt in ("-O0", "-O2", "-O3"):
        for variant, expected in [(body, 0), (body.replace(doubling, ""), 2)]:
            path.write_text(DRIVER.replace("@body", variant) + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", str(path), "-o", str(exe)],
                           cwd=GAME.parent, check=True)
            actual = subprocess.run([exe]).returncode
            assert actual == expected, (opt, actual, expected)
    print("Native profiles and negative zero controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        image, direct, retail = images(tmp)
        guest(image, direct)
        guest(image, retail)
        # Omitting the shift tests the exponent mask on a subnormal.
        # Omitting the branch change tests the sign bit of negative zero.
        for offset, bits in ((84, 1), (88, 0x80000000)):
            partial = retail[:offset] + direct[offset:offset+4] + retail[offset+4:]
            guest(image, partial, rejected_bits=bits)
        native(tmp)
