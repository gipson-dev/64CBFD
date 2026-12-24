#!/usr/bin/env python3
"""Compare the US surface quad builder against an unpatched IDO candidate."""
from pathlib import Path
import argparse
import subprocess
import tempfile
import struct
import sys

from unicorn import Uc, UC_ARCH_MIPS, UC_HOOK_CODE, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object

BASE = 0x1513E2AC
OFFSET = 0x16B75C
SIZE = 1084
NAME = "func_1513E2AC"
CALLS = [0x151423D8, 0x151423D8, 0x15144E80, 0x15145128, 0x15145128, 0x1510E388]
RECORD = 0x80110000
TRIANGLE = 0x80111000
POINTERS = 0x80112000
STACK = 0x801F0000
END = 0x151FFF00


def pack(fmt, *args):
    return struct.pack(">" + fmt, *args)


def bind(path):
    text, functions, refs = parse_object(path)
    fn = functions[NAME]
    start = fn["value"]
    code = bytearray(text[start:start + fn["size"]])
    calls = []
    for off in range(0, len(code), 4):
        if refs[start + off]:
            ((kind, symbol),) = refs[start + off]
            assert kind == "R_MIPS_26" and symbol.startswith("func_")
            assert code[off:off + 4] == pack("I", 0x0C000000)
            target = int(symbol[5:], 16)
            calls.append(target)
            code[off:off + 4] = pack("I", 0x0C000000 | ((target >> 2) & 0x3FFFFFF))
    assert calls == CALLS
    return bytes(code)


def exercise_wrappers(cpu, flat, duplicate):
    # Stub only allocation and release. Execute the real wrappers and geometry helpers.
    allocate, release = 0x1513C350, 0x1516972C
    trace = []
    for pc in (allocate, release):
        cpu.mem_write(pc, pack("2I", 0x03E00008, 0))  # jr ra; nop

    def observe(machine, pc, size, user):
        trace.append(pc)
        if pc == allocate:
            machine.reg_write(reg.UC_MIPS_REG_V0, allocated)
        else:
            assert machine.reg_read(reg.UC_MIPS_REG_A0) == RECORD
        if pc == BASE:
            assert machine.reg_read(reg.UC_MIPS_REG_A1) == 0
            assert machine.reg_read(reg.UC_MIPS_REG_A2) == packed
            assert machine.reg_read(reg.UC_MIPS_REG_A3) == 0x41A40000
            sp = machine.reg_read(reg.UC_MIPS_REG_SP) & 0x1FFFFFFF
            assert machine.mem_read(sp + 16, 20) == pack("4fI", -12.75, 6.5, 7.5, 13.25, angle)

    for pc in (BASE, allocate, release):
        cpu.hook_add(UC_HOOK_CODE, observe, begin=pc, end=pc)

    cpu.ctl_remove_cache(BASE, BASE + SIZE)
    results = []
    for caller in (0x1513C650, 0x1513C73C, 0x1513C804):
        for allocated, packed, coords, success in [
            (0, TRIANGLE, flat, False), (RECORD, 0, flat, False),
            (RECORD, TRIANGLE, duplicate, False), (RECORD, TRIANGLE, flat, True),
        ]:
            for angle in (0, 1, 64, 127, 192, 255):
                trace.clear()
                cpu.mem_write(TRIANGLE & 0x1FFFFFFF, pack("9h", *coords))
                cpu.mem_write(RECORD & 0x1FFFFFFF, bytes([0xCD]) * 160)
                stack = pack("5fI", 20.5, -12.75, 6.5, 7.5, 13.25, angle)
                if caller == 0x1513C804:
                    stack = pack("I", packed) + stack
                cpu.mem_write((STACK & 0x1FFFFFFF) + 16, stack + bytes(40))
                for i in range(4):
                    cpu.reg_write(reg.UC_MIPS_REG_A0 + i, 0)
                if caller != 0x1513C804:
                    cpu.reg_write(reg.UC_MIPS_REG_A3, packed)
                cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
                cpu.reg_write(reg.UC_MIPS_REG_RA, END)
                cpu.emu_start(caller, END, count=5500)
                assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END
                assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
                assert cpu.reg_read(reg.UC_MIPS_REG_V0) == (RECORD if success else 0)
                expected = [allocate]
                if allocated:
                    expected.append(BASE)
                    if not success:
                        expected.append(release)
                assert trace == expected, (caller, trace)
                out = bytes(cpu.mem_read(RECORD & 0x1FFFFFFF, 160))
                if not success:
                    assert out == bytes([0xCD]) * 160
                results.append(out)
    return results


def evaluate(image, code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x200000)
    cpu.mem_map(0x15000000, 0x200000)
    cpu.mem_write(0x15000000, image[0x2D4B0:0x2275E0])
    cpu.mem_write(0x82B20, image[0x2275E0:0x255880])
    assert 0 < len(code) <= SIZE and len(code) % 4 == 0
    # Trap fall-through into any leftover retail instructions.
    cpu.mem_write(BASE, code + pack("I", 0x0000000D) * ((SIZE - len(code)) // 4))
    cpu.mem_write(POINTERS & 0x1FFFFFFF, pack("3I", TRIANGLE, TRIANGLE + 6, TRIANGLE + 12))
    flat = (0, 0, 0, 64, 0, 0, 0, 0, 48)
    sloped = (-5, 3, 2, 26, 16, 17, 10, -8, 50)
    duplicate = flat[:3] + flat[:3] + flat[6:]
    cases = [
        (0, TRIANGLE, flat, 1), (0, TRIANGLE, sloped, 1),
        (0, TRIANGLE, duplicate, 0), (0, 0, flat, 0),
        (POINTERS, 0, flat, 1), (POINTERS, 0, sloped, 1),
    ]
    results = []
    for indirect, packed, coords, success in cases:
        cpu.mem_write(TRIANGLE & 0x1FFFFFFF, pack("9h", *coords))
        for angle in range(256):
            fill = bytes([0xA5 if angle % 2 else 0x5A])
            cpu.mem_write(RECORD & 0x1FFFFFFF, fill * 160)
            cpu.mem_write((STACK & 0x1FFFFFFF) - 2048, fill * 2048)
            width = (0, 7.5, -16, 42)[angle % 4]
            depth = (0, 2, 13.25, -31)[angle // 4 % 4]
            cpu.mem_write((STACK & 0x1FFFFFFF) + 16, pack("4fI", -12.75, 6.5, width, depth, angle))
            for i, value in enumerate((RECORD, indirect, packed, 0x41A40000)):
                cpu.reg_write(reg.UC_MIPS_REG_A0 + i, value)
            cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
            cpu.reg_write(reg.UC_MIPS_REG_RA, END)
            cpu.emu_start(BASE, END, count=5000)
            assert cpu.reg_read(reg.UC_MIPS_REG_PC) == END
            assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
            assert cpu.reg_read(reg.UC_MIPS_REG_V0) == success, (indirect, packed, coords, angle)
            out = bytes(cpu.mem_read(RECORD & 0x1FFFFFFF, 160))
            for i, value in enumerate(out):
                if not success or i < 64 or i >= 128 or i % 16 >= 6:
                    assert value == fill[0], (i, angle)
            results.append(out)
    results.extend(exercise_wrappers(cpu, flat, duplicate))
    return results


def compile_candidate():
    """Build only the compact object, leaving the production tree untouched."""
    game = ROOT / "conker"
    source = (game / "src/game_169510.c").read_text()
    pragma = '#pragma GLOBAL_ASM("asm/nonmatchings/game_169510/func_1513E2AC.s")'
    candidate = ROOT / "scripts/fixtures/surface_quad_1513e2ac.c"
    if source.count(pragma) != 1:
        raise RuntimeError("Expected one assembly provider in game_169510.c")
    processor = [sys.executable, "-B", "../tools/asm-processor/asm_processor.py", "-O2", "-g3"]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    assembler = "mips-linux-gnu-as -EB -mtune=vr4300 -march=vr4300 -mabi=32 -I include"
    with tempfile.TemporaryDirectory(dir=game / "build") as temp:
        work = Path(temp).relative_to(game)
        src = work / "quad.c"
        pre = work / "pre.c"
        obj = work / "quad.o"
        (game / src).write_text(source.replace(pragma, candidate.read_text()))
        with (game / pre).open("wb") as output:
            subprocess.run([*processor, src], cwd=game, stdout=output, check=True)
        compiler = subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, pre],
                                  cwd=game, stderr=subprocess.PIPE, text=True)
        if compiler.returncode:
            sys.stderr.write(compiler.stderr)
            compiler.check_returncode()
        if compiler.stderr:
            print("IDO diagnostics for the full owner:", file=sys.stderr)
            sys.stderr.write(compiler.stderr)
        subprocess.run([*processor, src, "--post-process", obj, "--assembler", assembler,
                        "--asm-prelude", "include/asm_processor_prelude.inc"], cwd=game, check=True)
        return bind(game / obj)


def main():
    if not __debug__:
        raise SystemExit("Checks require Python assertions enabled")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("object", nargs="?", type=Path, help="Override the bundled candidate with a compact IDO object")
    args = parser.parse_args()
    game = ROOT / "conker"
    image = (game / "conker.us.bin").read_bytes()
    retail = image[OFFSET:OFFSET + SIZE]
    sites = [0x15000000 + i - 0x2D4B0 for i in range(0x2D4B0, 0x2275E0, 4)
             if image[i:i + 4] == pack("I", 0x0C000000 | ((BASE >> 2) & 0x3FFFFFF))]
    assert sites == [0x1513C708, 0x1513C7D0, 0x1513C8A0]
    assert pack("I", BASE) not in image
    baseline = (game / "build/conker.us.bin").read_bytes()
    assert baseline[OFFSET:OFFSET + SIZE] == retail
    code = bind(args.object) if args.object else compile_candidate()
    equal = sum(code[i:i + 4] == retail[i:i + 4] for i in range(0, SIZE, 4))
    print(equal, "of", SIZE // 4, "retail words match at the same offset after binding")
    expected = evaluate(image, retail)
    actual = evaluate(image, code)
    assert len(expected) == len(actual) == 1608
    for i, (a, b) in enumerate(zip(expected, actual)):
        assert a == b, (i, a.hex(), b.hex())
    print(len(actual), "cases passed,", len(code), "candidate bytes,", SIZE, "retail bytes")


if __name__ == "__main__":
    main()
