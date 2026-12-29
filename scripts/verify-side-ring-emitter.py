"""Verify side-ring emitter scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_side_ring_emitter_1519f7f0_match import PIN
from tools.tests import game_side_ring_emitter_1519f7f0_callers as callers
from tools.tests import game_side_ring_emitter_1519f7f0_native as native
from tools.tests import game_side_ring_emitter_1519f7f0_oracle as guest

NAME = "func_1519F7F0"
SOURCE = "src/game/generated_1CC440.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1660 and len(refs) == len(bindings) == 15
    assert hashlib.sha256(code).hexdigest() == "3f9d9d4f65fb0498296b63d8ff8284b3c3a8b8a6b573a276779b48a7d40cb6e1"
    assert code[:4] == output[:4] == bytes.fromhex("27bdfee8")
    literals = bytes.fromhex("38d1b717469c4000c6147000")
    assert sections(raw)[".rodata"][1][:12] == literals
    moved = dict(refs)
    # Each literal becomes a named US symbol. Only the last pair moves.
    for src, dst, name in [((104, 105), (104, 105), "D_800A8CF4"),
                           ((234, 241), (234, 241), "D_800A8CF8"),
                           ((286, 301), (298, 299), "D_800A8CFC")]:
        for i, j, kind in zip(src, dst, ("R_MIPS_HI16", "R_MIPS_LO16")):
            assert moved.pop(i*4) == [(kind, ".rodata")]
            assert j*4 not in moved
            moved[j*4] = [(kind, name)]
    assert moved == bindings

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 91 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    pos = elf_slot_offset(elf, symbols["D_800A8CF4"], 12)
    assert elf[pos:pos+12] == literals
    assert symbols[NAME] == 0x1519F7F0
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    assert elf[pos:pos+1660] == rom[0x1CCCA0:0x1CD31C]
    streams = {
        "retail": list(struct.unpack_from(">415I", rom, 0x1CCCA0)),
        "candidate": bound_blob(code, refs, {**symbols, ".rodata": symbols["D_800A8CF4"]}),
        "guarded": bound_blob(output, bindings, symbols),
    }
    assert streams["guarded"] == streams["retail"]
    guest.qualify_match(streams, folder)
    callers.main(streams, folder)
    text = source.read_text()
    start = text.index("s32 " + NAME + "(SideEmitter1519F7F0 *effect) {")
    body = text[start:text.index("\n}", start)+2]
    native.main(dict(PIN, source=body+"\n"), folder)


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "emitter.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, Path(folder))
