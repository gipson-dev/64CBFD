"""Replay sphere-mode IDO candidates against the US sampler's draw and helper ABI."""
import argparse
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
from unicorn import mips_const as reg

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
ENTRY, DRAW, SPHERE = 0x1514470C, 0x150ADA68, 0x151436B4
PERIOD = 0x800A56A0


def compile_owner(obj):
    source = "src/game_16EE20.c"
    target = "build/" + source + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if line.endswith(" -o " + target + ".compact " + source)]
    subprocess.run(args[:-2] + [obj, source], cwd=GAME, check=True)


def bind(obj):
    code, functions, refs = parse_object(obj)
    info = functions["func_1514470C"]
    start = info["value"]
    assert info["size"] == 218 * 4
    end = start + info["size"]
    sites = {i-start: rows for i, rows in refs.items() if start <= i < end}
    assert len(sites) == 14
    return struct.pack(">218I", *bound_blob(code[start:end], sites))


def replay(code):
    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    for base in (0x10000, PERIOD & 0x1FFF0000, 0x150A0000, 0x15140000):
        cpu.mem_map(base, 0x10000)
    cpu.mem_write(ENTRY, code)
    # Return a supplied float in f0. Expose the two float arguments in t0/t1.
    cpu.mem_write(DRAW, struct.pack(">3I", 0x44820000, 0x03E00008, 0))
    cpu.mem_write(SPHERE, struct.pack(">4I", 0x44086000, 0x44097000, 0x03E00008, 0))
    desc, out, stack, stop = 0x11000, 0x12000, 0x1F000, 0x1514F000
    events = []

    def draw(uc, address, size, data):
        n = len(events)
        assert n < 3
        events.append("draw")
        uc.reg_write(reg.UC_MIPS_REG_V0, bits(samples[n]))
        uc.mem_write(PERIOD & 0x1FFFFFFF, struct.pack(">f", (2, 4, 8)[n]))
        uc.mem_write(desc+6, struct.pack(">h", 99))

    def sphere(uc, address, size, data):
        assert events == ["draw"] * 3
        actual = tuple(uc.reg_read(r) for r in
                       (reg.UC_MIPS_REG_T0, reg.UC_MIPS_REG_T1, reg.UC_MIPS_REG_A2))
        assert actual == (bits(samples[0]*8), bits(samples[1]*8), bits(samples[2]*width)), "sphere arguments"
        point = uc.reg_read(reg.UC_MIPS_REG_A3)
        assert point == stack-0x98+0x38
        uc.mem_write(point, struct.pack(">fff", 0.25, -1.5, 4))
        uc.mem_write(desc, struct.pack(">hhh", 7, -3, 12))
        events.append("sphere")

    cpu.hook_add(UC_HOOK_CODE, draw, begin=DRAW, end=DRAW)
    cpu.hook_add(UC_HOOK_CODE, sphere, begin=SPHERE+8, end=SPHERE+8)
    for i in range(256):
        events.clear()
        width = i-128
        samples = ((i+1)/256, (512-i)/256, (i+3)/128)
        cpu.mem_write(PERIOD & 0x1FFFFFFF, struct.pack(">f", 1))
        cpu.mem_write(desc, bytes(64))
        cpu.mem_write(desc+6, struct.pack(">h", width))
        cpu.mem_write(desc+0x15, bytes([(i & 0xFC) | 1]))
        cpu.mem_write(out-4, b"X"*20)
        for r, value in ((reg.UC_MIPS_REG_A0, desc), (reg.UC_MIPS_REG_A1, out),
                         (reg.UC_MIPS_REG_SP, stack), (reg.UC_MIPS_REG_RA, stop)):
            cpu.reg_write(r, value)
        cpu.emu_start(ENTRY, stop, count=160)
        assert cpu.reg_read(reg.UC_MIPS_REG_PC) == stop
        assert cpu.reg_read(reg.UC_MIPS_REG_SP) == stack
        assert events == ["draw"]*3 + ["sphere"]
        assert cpu.mem_read(out-4, 20) == b"XXXX" + struct.pack(">fff", 7.25, -4.5, 16) + b"XXXX"


def bits(value):
    return struct.unpack(">I", struct.pack(">f", value))[0]


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--object", type=Path, help="Test a private compact IDO object")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        obj = args.object or Path(temp) / "descriptor.o"
        if not args.object:
            compile_owner(obj)
        raw = bind(obj)
    retail = (GAME / "conker.us.bin").read_bytes()[0x171BBC:0x171F24]
    assert (GAME / "build/conker.us.bin").read_bytes()[0x171BBC:0x171F24] == retail
    replay(retail)
    replay(raw)
    # Redirect the first reload to the second angle. This must change f12.
    assert struct.unpack_from(">I", retail, 181*4)[0] == 0xC7A80028
    swapped = retail[:181*4] + struct.pack(">I", 0xC7A8002C) + retail[182*4:]
    try:
        replay(swapped)
    except AssertionError as error:
        assert error.args == ("sphere arguments",)
    else:
        raise AssertionError("Duplicated angle escaped detection")
    print("256 retail and 256 raw sphere cases passed, duplicate-angle control rejected")
