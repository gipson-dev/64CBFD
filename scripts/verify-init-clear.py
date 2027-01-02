"""Check the unpatched Init clear leaf against the US image and its write range."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn.mips_const import UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_A1

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/init_1420.c"
OBJECT = "build/" + SOURCE + ".o"
ENTRY = 0x10001420
BASE = 0x80043B40
SIZE = 0xFE0


def compile_leaf():
    plan = subprocess.check_output(
        ["make", "-Bn", OBJECT], cwd=GAME, text=True
    ).replace("\\\n", " ")
    commands = [shlex.split(line) for line in plan.splitlines()
                if line.startswith("../ido/") and line.endswith(" " + SOURCE)]
    pad, = [line for line in plan.splitlines() if "pad_c_object.py " + OBJECT in line]
    pair = OBJECT + ".paired.compact"
    assert "--function-object func_10001420=" + pair in pad
    args, = [cmd for cmd in commands if cmd[-3:-1] == ["-o", pair]]
    with tempfile.TemporaryDirectory() as temp:
        obj = Path(temp) / "clear.o"
        subprocess.run(args[:-3] + ["-o", obj, SOURCE], cwd=GAME, check=True)
        code, functions, refs = parse_object(obj)
    fn = functions["func_10001420"]
    assert fn["size"] == 36
    start = fn["value"]
    relocs = {p-start: r for p, r in refs.items() if start <= p < start+36}
    assert sorted(relocs) == [0, 4]
    words = bound_blob(code[start:start+36], relocs, {"D_80043B40": BASE})
    return struct.pack(">9I", *words)


def verify():
    if not __debug__:
        raise RuntimeError("Assertions required")
    code = compile_leaf()
    assert code == (GAME / "conker.us.bin").read_bytes()[0x1420:0x1444]
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(",func_10001420," in row for row in stream)
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_MIPS32 | UC_MODE_BIG_ENDIAN)
    cpu.mem_map(0x10001000, 0x1000)
    cpu.mem_write(ENTRY, code)
    cpu.mem_map(0x43000, 0x2000)
    writes = []
    # The delay slot stores zero at -4(a1) on every iteration.
    assert code[24:28] == bytes.fromhex("aca0fffc")
    def record_store(uc, address, size, data):
        writes.append(uc.reg_read(UC_MIPS_REG_A1) - 4)

    cpu.hook_add(UC_HOOK_CODE, record_store, begin=ENTRY+24, end=ENTRY+24)
    physical = BASE & 0x1FFFFFFF
    expected = list(range(BASE, BASE+SIZE, 4))
    for pattern in (0, 0xA5, 0xFF):
        sentinel = bytes([pattern]) * 16
        cpu.mem_write(physical-16, bytes([pattern]) * (SIZE+32))
        for _ in range(2):
            writes.clear()
            cpu.reg_write(UC_MIPS_REG_RA, ENTRY+36)
            cpu.emu_start(ENTRY, ENTRY+36, count=5000)
            assert cpu.reg_read(UC_MIPS_REG_PC) == ENTRY+36
            assert writes == expected
            assert cpu.mem_read(physical-16, SIZE+32) == sentinel + bytes(SIZE) + sentinel
    print("Nine raw words match retail after linking. Six runs of 1,016 stores passed.")


if __name__ == "__main__":
    verify()
