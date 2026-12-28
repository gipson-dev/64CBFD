#!/usr/bin/env python3
"""Check the wrapped angle smoother against the US image and aliasing cases."""
import csv
import io
from contextlib import redirect_stdout
from unittest.mock import patch
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_angular_smoother_15049688_oracle as guest
from tools.tests import game_angular_smoother_15049688_reference as reference
from tools.tests import game_angular_smoother_15049688_aliases as aliases
from tools.tests import game_angular_smoother_15049688_edge as edge
from tools.tests import game_angular_smoother_15049688_caller as caller
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

GAME = ROOT / "conker"
ENTRY = 0x15049688
NAME = "func_15049688"
SOURCE = "src/game/generated_76A60.c"


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 340)
    linked(caller.CALLER, 100)
    linked(guest.DELTA, 96)
    linked(guest.NORMALIZE, 128)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)
    assert len(raw) == 340 and len(refs) == 3 and len(guards) == 18
    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert refs == bindings
    checked = bytearray(raw)
    for row in guards:
        offset = int(row["offset"], 0)
        assert not row["insert_after"] and row["omit"] == "false" and offset not in refs
        assert struct.unpack_from(">I", raw, offset)[0] == int(row["expected"], 0)
        struct.pack_into(">I", checked, offset, int(row["replacement"], 0))
    assert checked == fitted
    programs = [struct.unpack_from(">85I", rom, 0x76B38),
                bound_blob(raw, refs, guest.SYMS), bound_blob(fitted, refs, guest.SYMS),
                struct.unpack(">85I", slot)]
    assert tuple(programs[2]) == programs[0] == programs[3]
    with patch.object(guest, "programs", return_value=programs):
        reference.run()
        caller.run()
        edge.faults()
        report = io.StringIO()
        with redirect_stdout(report):
            edge.edges()
            aliases.run()
        print(report.getvalue())
        assert "complete 192 incomplete 0" in report.getvalue()
        assert "complete 112 incomplete 4 mismatches [0, 0, 0]" in report.getvalue()
    native()


def native():
    rows = []
    for row in guest.corpus():
        for alias in (False, True):
            initial, args = guest.fixture(row, alias)
            expected, calls = reference.reference(initial, args)
            words = [guest.read(initial, 0x20000 + 4*j) for j in range(4)]
            words += [args[1], *args[3:]]
            words += [guest.read(expected, 0x20000 + 4*j) for j in range(4)]
            words += [int(alias), len(calls) - 1]
            rows.append("{" + ",".join(hex(w) for w in words) + "}")
    source = (GAME / SOURCE).read_text()
    source += "\nstatic const u32 cases[][14] = {\n" + ",\n".join(rows) + "};\n"
    source += r"""
typedef union { u32 bits; f32 f; } Word;
static u32 deltas, normalizations;
f32 fabsf(f32 x) { return __builtin_fabsf(x); }
f32 func_15048A70(f32 a, f32 b) {
    f32 d = a - b;
    ++deltas;
    if (d > 180.0f) a -= 360.0f;
    else if (d <= -180.0f) b -= 360.0f;
    return b - a;
}
void func_15048758(f32 *angle) {
    ++normalizations;
    while (*angle < 0.0f) *angle += 360.0f;
    while (*angle >= 360.0f) *angle -= 360.0f;
}
static int run(void) {
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        const u32 *row = cases[i];
        f32 values[8];
        for (int j = 0; j < 8; j++) values[j] = ((Word){.bits=row[j]}).f;
        deltas = normalizations = 0;
        func_15049688(values+1, values[4], values+(row[12] ? 1 : 2),
                      values[5], values[6], values[7]);
        for (int j = 0; j < 4; j++)
            if (((Word){.f=values[j]}).bits != row[8+j]) return 1;
        if (deltas != row[13] || normalizations != 1) return 2;
    }
    return 0;
}
""" + START.replace("void _start(void)", "__attribute__((force_align_arg_pointer)) void _start(void)")
    mutant = source.replace("*angle = snapTarget;\n    *velocity = 0.0f;",
                            "*velocity = 0.0f;\n    *angle = snapTarget;")
    assert source != mutant
    with tempfile.TemporaryDirectory() as temp:
        exe = Path(temp) / "check"
        for opt in ("-O0", "-O2", "-O3"):
            for body, result in ((source, 0), (mutant, 1)):
                subprocess.run(native_command(opt) + ["-fno-builtin-fabsf", "-x", "c", "-", "-o", exe],
                               cwd=ROOT, input=body.encode(), check=True)
                assert subprocess.run([exe], timeout=10).returncode == result
            print(opt, len(rows), "cases passed and reversed snap stores rejected")


if __name__ == "__main__":
    verify()
