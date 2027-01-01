"""Compare integer formatting in IDO, retail and native C with a digit oracle."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from unicorn import UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, Uc
from unicorn import mips_const as reg

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

ENTRY = 0x100230F0
SOURCE = "src/libultra/libc/xlitob.c"
OBJ = "build/" + SOURCE + ".o"
MASK = (1 << 64) - 1


def images(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if " -o " + OBJ + ".compact " in line]
    raw = tmp / "formatter.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, "_Litob")
    fitted, bindings = payload(GAME / OBJ, "_Litob")
    assert len(code) == 660 and len(fitted) == 664 and len(refs) == 8
    assert {i + (4 if i >= 64 else 0): v for i, v in refs.items()} == bindings
    assert code[64:] == fitted[68:] and fitted[64:68].hex() == "2401006f"
    delta = [i for i in range(0, 64, 4) if code[i:i+4] != fitted[i:i+4]]
    assert delta == [8, 12, 16, 20, 24, 28, 32, 40]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == "_Litob"]
    assert [int(r["offset"], 0) for r in rows] == delta + [60]
    for row, i in zip(rows, delta + [60]):
        assert int(row["expected"], 0) == struct.unpack_from(">I", code, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]
        assert row["omit"] == "false"
        assert row["insert_after"] == ("0x2401006F" if i == 60 else "")
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    syms = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    assert syms["_Litob"] == ENTRY
    at = elf_slot_offset(elf, ENTRY, 672)
    retail = rom[0x230F0:0x23390]
    assert elf[at:at+672] == retail == struct.pack(">166I", *bound_blob(fitted, bindings, syms)) + bytes(8)
    for site in (0x2934, 0x2A88, 0x2D08):
        at = elf_slot_offset(elf, 0x10000000 + site, 8)
        assert elf[at:at+8] == rom[site:site+8]
        assert struct.unpack_from(">I", rom, site)[0] == 0x0C008C3C
    return (struct.pack(">165I", *bound_blob(code, refs, syms)), retail), syms, rom


def cases():
    for spec, high, value, prec, flags in itertools.product(
            "diuoxX", (0, 0x1200), (0, 1, 9, 16, 255, 2**32 + 7, 2**63 - 1,
                                    2**63, MASK - 41, MASK), (-1, 0, 5, 24), (0, 16, 20)):
        magnitude = -value & MASK if spec in "di" and value >= 2**63 else value
        digits = format(magnitude, "d" if spec in "diu" else spec).encode()
        if not magnitude and prec == 0:
            digits = b""
        zeros = max(0, (25 if prec < 0 and flags == 16 else prec) - len(digits))
        yield ord(spec) | high, value, prec, flags, digits, zeros


def guest(code, symbols, rom):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x10000000, 0x30000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_write(0x2BD30, rom[0x2BD30:0x2BD58])
    sp, px, buf, stop = 0x80000, 0x40000, 0x50000, 0x1002F000
    read, write = cpu.reg_read, cpu.reg_write

    def helper(machine, pc, size, name):
        a, b, c, d = [read(reg.UC_MIPS_REG_A0 + i) for i in range(4)]
        if name == "memcpy":
            assert a == buf and c <= 24
            cpu.mem_write(a, bytes(cpu.mem_read(b, c)))
            write(reg.UC_MIPS_REG_V0, a)
        elif name == "lldiv":
            divisor, = struct.unpack(">Q", cpu.mem_read(read(reg.UC_MIPS_REG_SP) + 16, 8))
            cpu.mem_write(a, struct.pack(">QQ", *divmod(c << 32 | d, divisor)))
            write(reg.UC_MIPS_REG_V0, a)
        else:
            result = divmod(a << 32 | b, c << 32 | d)[name == "__ull_rem"]
            write(reg.UC_MIPS_REG_V0, result >> 32)
            write(reg.UC_MIPS_REG_V1, result & 0xFFFFFFFF)
        write(reg.UC_MIPS_REG_PC, read(reg.UC_MIPS_REG_RA))

    for name in ("__ull_rem", "__ull_div", "lldiv", "memcpy"):
        cpu.hook_add(UC_HOOK_CODE, helper, name, symbols[name], symbols[name])
    for spec, value, prec, flags, digits, zeros in cases():
        cpu.mem_write(px, struct.pack(">QII5IiiII", value, buf, 1, *([0]*5), prec, 26, 0, flags))
        cpu.mem_write(buf, b"!" * 25)
        for r, v in ((reg.UC_MIPS_REG_A0, px), (reg.UC_MIPS_REG_A1, spec),
                     (reg.UC_MIPS_REG_SP, sp), (reg.UC_MIPS_REG_RA, stop)):
            write(r, v)
        cpu.emu_start(ENTRY, stop, count=4000)
        assert read(reg.UC_MIPS_REG_PC) == stop and read(reg.UC_MIPS_REG_SP) == sp
        assert cpu.mem_read(buf, 25) == digits.ljust(25, b"!"), (spec, value, digits)
        assert struct.unpack(">II", cpu.mem_read(px + 16, 8)) == (zeros, len(digits))
        assert not any(cpu.mem_read(px, 8))


DRIVER = r"""
#include <stdio.h>
unsigned char D_8002BD30[] = "0123456789abcdef";
unsigned char D_8002BD44[] = "0123456789ABCDEF";

int main(void) {
    int code, precision, flags;
    unsigned long long value;
    while (scanf("%d %llu %d %d", &code, &value, &precision, &flags) == 4) {
        unsigned char output[25];
        _Pft state = {0};
        memset(output, '!', sizeof(output));
        state.s = output;
        state.v.ll = (long long)value;
        state.n0 = 1;
        state.width = 26;
        state.prec = precision;
        state.flags = flags;
        _Litob(&state, code);
        if (state.v.ll || state.n1 < 0 || state.n1 > 24) return 1;
        printf("%d %d ", state.nz0, state.n1);
        fwrite(output, 1, sizeof(output), stdout);
        putchar('\n');
    }
    return 0;
}
"""


def native(tmp):
    source = (GAME / SOURCE).read_text()
    data = "".join(f"{c} {v} {p} {f}\n" for c, v, p, f, _, _ in cases()).encode()
    expected = b"".join(f"{z} {len(d)} ".encode() + d.ljust(25, b"!") + b"\n"
                        for _, _, _, _, d, z in cases())
    path, exe = tmp / "native.c", tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        for negative in (False, True):
            variant = source.replace("FLAGS_ZERO 16", "FLAGS_ZERO 8") if negative else source
            assert not negative or source != variant
            path.write_text(variant + DRIVER)
            subprocess.run(["cc", opt, str(path), "-o", str(exe)], check=True)
            output = subprocess.check_output([exe], input=data)
            assert (output != expected) == negative


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as directory:
        tmp = Path(directory)
        streams, symbols, rom = images(tmp)
        for stream in streams:
            guest(stream, symbols, rom)
        native(tmp)
        print(len(list(cases())), "cases per guest and native profile, negative controls passed")
