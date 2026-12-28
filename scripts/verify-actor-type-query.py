#!/usr/bin/env python3
"""Check the actor type query against the retail slot, guest model and native harness."""
import csv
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
from tools.tests import test_game_actor_type_query_match as checks
from tools.tests import game_actor_type_query_native as harness
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
ENTRY = 0x15081574
NAME = "func_15081574"
SOURCE = "src/game/generated_AE1D0.c"


def native(body, folder):
    controls = [
        ("slot = 0", "slot = 1"),
        ("actor[4] == actorType", "(s8)actor[4] == actorType"),
        ("part != -1", "part > 0"),
        ("part * 4 + 2", "part * 4 + 3"),
        ("forwardOffset, radius, queryMode", "radius, forwardOffset, queryMode"),
        ("return value;", "return 1;"),
    ]
    exe = folder / "lookup"
    for opt in ("-O0", "-O2", "-O3"):
        variants = [body]
        for old, new in controls:
            assert body.count(old) == 1
            variants.append(body.replace(old, new))
        for i, variant in enumerate(variants):
            subprocess.run([*native_command(opt), "-mstackrealign", "-x", "c", "-", "-o", exe],
                           cwd=ROOT, input=harness.program(variant), text=True, check=True)
            status = subprocess.run([exe]).returncode
            assert status == (42 if i else 0), (opt, i, status)


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 284)
    assert slot[272:] == bytes(12)
    linked(0x1508108C, 192)
    linked(0x150553B4, 36)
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

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == 272 and len(refs) == len(bindings) == 8
    sites = [i for i in range(0, 272, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert sites == [68, 76, 80, 92, 100, 148, 160, 212]
    assert sites == [int(row["offset"], 0) for row in guards]
    for offset, row in zip(sites, guards):
        for key, code, relocs in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", code, offset)[0]
            assert row[key + "_relocations"] == (":".join(relocs[offset][0]) if offset in relocs else "-")
        assert row["omit"] == "false" and not row["insert_after"]
    retail = list(struct.unpack(">68I", slot[:272]))
    assert bound_blob(fitted, bindings, elf_order=True) == retail
    source = (GAME / SOURCE).read_text()
    start = source.index("s32 " + NAME + "(struct127 *origin")
    body = source[start:source.index("\n}", start) + 2]
    with tempfile.TemporaryDirectory() as temp:
        suite = checks.ActorTypeQueryTests()
        suite.out = Path(temp)
        suite.receipts = {}
        suite.images = [retail, bound_blob(raw, refs, elf_order=True), retail]
        suite.test_02_guest_order_return_values_homes_and_float_bits()
        suite.test_03_original_normalized_fault_prefixes_and_missing_tables()
        g = checks.g
        lookup = g.lookup_code(rom)
        for kind in range(256):
            case = g.Case(actor_type=kind, kind=kind, match_at=24 if kind & 1 else 0,
                          result=0x80000000, mutation=8 if kind & 2 else 0)
            suite.compare(case, connected=lookup)
        print(suite.receipts, flush=True)
        native(body, suite.out)
        print("256 connected lookups, 3072 native cases and six controls per optimization passed.")


if __name__ == "__main__":
    verify()
