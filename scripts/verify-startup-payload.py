"""Compare startup payload DMA, allocation, stack spills and page writes with retail."""
import csv
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
ENTRY, STOP, STACK = 0x10001194, 0x10030000, 0x80180000
NAME = "func_10001194"


def payload(path):
    text, functions, refs = parse_object(path)
    start = functions[NAME]["value"]
    assert functions[NAME]["size"] == 652
    return text[start:start+652], {i-start: r for i, r in refs.items() if start <= i < start+652}


def exercise(code, calls, warm, offset):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0, 0x400000)
    cpu.mem_map(0x10000000, 0x40000)
    cpu.mem_map(0x15007000, 0x1000)
    cpu.mem_write(ENTRY, code)
    cpu.reg_write(reg.UC_MIPS_REG_SP, STACK)
    cpu.reg_write(reg.UC_MIPS_REG_RA, STOP)
    cpu.reg_write(reg.UC_MIPS_REG_S0, 0x12345678)

    def put(addr, value):
        cpu.mem_write(addr & 0x1fffffff, struct.pack(">I", value))

    def get(addr):
        return struct.unpack(">I", cpu.mem_read(addr & 0x1fffffff, 4))[0]

    put(0x8000030C, warm)
    put(0x8003809C, 0x12340000)
    trace = []
    allocations = iter([0x80200000, 0x80220000])
    source = 0x42450 + offset
    size = 0x19EA88 - source

    def hook(uc, pc, length, data):
        name, count = calls[pc]
        args = [uc.reg_read(reg.UC_MIPS_REG_A0+i) for i in range(min(count, 4))]
        if count == 5:
            args.append(get(uc.reg_read(reg.UC_MIPS_REG_SP)+16))
        trace.append((name, args))
        result = 0
        if name == "func_10003C6C":
            result = next(allocations)
        elif name == "allocate_memory":
            assert args == [size, 1, 2, 0]
            spills = (0x28, 0x44) if code == retail else (0x2C, 0x48)
            assert [get(STACK-80+i) for i in spills] == [size, source]
            result = 0x80240000
        elif name == "func_10004514":
            if args[0] == 0x42450:
                put(args[1], offset)
            elif args[0] == 0x42454:
                for j in range(0, args[2], 4):
                    put(args[1]+j, 0x8039CCCA ^ j)
            else:
                assert args == [source, 0x80240000, size, 1]
        uc.reg_write(reg.UC_MIPS_REG_V0, result)
        uc.reg_write(reg.UC_MIPS_REG_PC, uc.reg_read(reg.UC_MIPS_REG_RA))

    for addr in calls:
        cpu.hook_add(UC_HOOK_CODE, hook, begin=addr, end=addr)
    cpu.emu_start(ENTRY, STOP, count=20000)
    assert cpu.reg_read(reg.UC_MIPS_REG_PC) == STOP
    assert cpu.reg_read(reg.UC_MIPS_REG_SP) == STACK
    assert cpu.reg_read(reg.UC_MIPS_REG_S0) == 0x12345678
    assert [get(0x8002AAE8+i) for i in (0, 4)] == [0x80200000, 0x80220000]
    assert len(trace) == 21 and trace[1][1][0] == (0x800E9D10 if warm else 0x80043B40)
    table = get(0x800354FC)
    pages = ((0x1FA130 + 0xFFF) >> 12) + 1
    assert [get(table+4*i) for i in range(pages)] == [0x42450+4*i for i in range(pages)]
    assert get(table+4*pages) == (0x8039CCCA ^ (4*pages))
    return trace, cpu.mem_read(0, 0x110000)


if __name__ == "__main__":
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: x[1] for _, n, x, _ in symbol_rows(elf) if n}
    retail = (GAME / "conker.us.bin").read_bytes()[0x1194:0x1420]
    unit = "src/init_1050.c"
    obj = "build/" + unit + ".o"
    plan = subprocess.check_output(["make", "-n", "-W", unit, obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if " -o " + obj + ".compact " in line]
    with tempfile.TemporaryDirectory() as tmp:
        output = Path(tmp) / "startup.o"
        subprocess.run(cmd[:-2]+[output, unit], cwd=GAME, check=True)
        raw, refs = payload(output)
    fitted, bindings = payload(GAME / obj)
    assert struct.pack(">163I", *bound_blob(fitted, bindings, symbols, elf_order=True)) == retail
    code = struct.pack(">163I", *bound_blob(raw, refs, symbols, elf_order=True))
    changed = [i for i in range(0, 652, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    with (GAME / "retail_word_patches.us.csv").open() as f:
        rows = [r for r in csv.DictReader(f) if r["function"] == NAME]
    assert len(rows) == 75 and [int(r["offset"], 0) for r in rows] == changed
    for row, i in zip(rows, changed):
        for buf, rel, key in [(raw, refs, "expected"), (fitted, bindings, "replacement")]:
            assert struct.unpack_from(">I", buf, i)[0] == int(row[key], 0)
            assert row[key+"_relocations"] == ("|".join(":".join(pair) for pair in rel.get(i, [])) or "-")
    argc = {"bzero": 2, "osInvalICache": 2, "osInvalDCache": 2, "func_10003C6C": 5,
            "osCreateViManager": 1, "func_10004514": 4, "allocate_memory": 4,
            "func_10006240": 3, "func_10004074": 1, "func_10005B04": 1}
    calls = {symbols[n]: (n, argc.get(n, 0)) for items in bindings.values()
             for kind, n in items if kind == "R_MIPS_26"}
    for warm in (0, 1):
        for offset in (0x1000, 0x10000, 0x50000, 0x140000):
            assert exercise(code, calls, warm, offset) == exercise(retail, calls, warm, offset)
    print("8 cold/warm comparisons, 21 modeled calls per run, spills, page table and 75 guards verified")
