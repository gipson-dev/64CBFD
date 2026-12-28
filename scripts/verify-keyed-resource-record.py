#!/usr/bin/env python3
"""Check the keyed resource lookup against the retail slot, guest model and native harness."""
import csv
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_keyed_record_reuse_150234a4_match import function_blob
from tools.tests import game_keyed_record_reuse_150234a4_oracle as oracle
from tools.tests.test_game_projected_packet_draw import native_command

GAME = ROOT / "conker"
ENTRY = 0x150234A4
NAME = "func_150234A4"
SOURCE = "src/game/generated_49D30.c"


def native(core, folder):
    body = core.SELECTED
    controls = [
        ("key++;", "key = (u16)(key + 1);"),
        ("(u32)(s32)entry->unk0", "(u32)(u16)entry->unk0"),
        ("(struct163 *)(u32)D_800C3CA0", "entry"),
        ("func_15023440(entry, 1);", "(void)entry;"),
        ("return existing;", "return selected;"),
        ("selected->unk0 = key;", "selected->unk0 = key + 1;"),
    ]
    exe = folder / "lookup"
    for opt in ("-O0", "-O2", "-O3"):
        variants = [body]
        for old, new in controls:
            assert body.count(old) == 1
            variants.append(body.replace(old, new))
        for i, variant in enumerate(variants):
            subprocess.run([*native_command(opt), "-mstackrealign", "-x", "c", "-", "-o", exe],
                           cwd=ROOT, input=oracle.native_text(core, variant), text=True, check=True)
            status = subprocess.run([exe]).returncode
            assert status in ((1, 2) if i else (0,)), (opt, i, status)


def verify():
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def linked(address, size):
        offset = elf_slot_offset(elf, address, size)
        start = 0x2D4B0 + address - 0x15000000
        code = rom[start:start + size]
        assert len(code) == size and elf[offset:offset + size] == code
        return code

    slot = linked(ENTRY, 312)
    linked(0x15023440, 100)
    linked(0x15024720, 52)
    with (GAME / "retail_word_patches.us.csv").open(newline="") as f:
        guards = [row for row in csv.DictReader(f) if row["function"] == NAME]
    flags = """
        -c -32 -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared
        -Wab,-r4300_mul -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
        -woff 649,838 -I . -I include -I include/2.0L -I include/2.0L/PR
        -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io
        -O2 -g3 -Wo,-loopunroll,0 -mips2 -o32
    """.split()
    with tempfile.TemporaryDirectory(dir=GAME / "build") as temp:
        obj = Path(temp).relative_to(GAME) / "scan.o"
        subprocess.run(["../ido/ido5.3_recomp/cc", *flags, "-o", obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(GAME / obj, NAME)

    fitted, bindings = payload(GAME / "build" / (SOURCE + ".o"), NAME)
    assert len(raw) == len(fitted) == 312 and len(refs) == len(bindings) == 13
    sites = [i for i in range(0, 312, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert sites == [12, 16] == [int(row["offset"], 0) for row in guards]
    assert raw[12:20] == fitted[16:20] + fitted[12:16]
    assert refs[12] == bindings[16] and refs[16] == bindings[12]
    for offset, row in zip(sites, guards):
        for key, code, relocs in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", code, offset)[0]
            assert row[key + "_relocations"] == ":".join(relocs[offset][0])
        assert row["omit"] == "false" and not row["insert_after"]
    assert bound_blob(fitted, bindings, elf_order=True) == list(struct.unpack(">78I", slot))
    source = (GAME / SOURCE).read_text()
    start = source.index("struct163 *" + NAME + "(u32 key, s32 reset) {")
    body = source[start:source.index("\n}", start) + 2]
    with tempfile.TemporaryDirectory() as temp:
        folder = Path(temp)
        asm = folder / "frozen/conker/asm/49D30.s"
        asm.parent.mkdir(parents=True)
        asm.write_bytes((GAME / "asm/49D30.s").read_bytes())
        core = SimpleNamespace(ROOT=ROOT, BUILD=folder, FUNCTION=NAME, SELECTED=body,
                               bound_blob=bound_blob, function_blob=function_blob)
        data = dict(raw=raw, refs=refs, normal=fitted, normal_refs=bindings)
        native(core, folder)
        guest = oracle.guest(core, data)
        connections = oracle.connections(core, data)
        print(guest, connections)
        print("88,000 native cases and six controls passed at each of -O0, -O2 and -O3.")


if __name__ == "__main__":
    verify()
