"""Verify record HUD scheduling from fresh IDO output and US fixtures."""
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

NAME = "func_151EC3E8"
SOURCE = "src/game/generated_215960.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 608 and len(refs) == 28
    assert hashlib.sha256(code).hexdigest() == "64e31657ff4b2e74457ac0118db25cff7e2e75a231c24bf35b93777c47a0118f"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 41 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151EC3E8
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x219898:0x219AF8]
    assert elf[pos:pos+608] == retail
    truth = struct.unpack(">152I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    from tools.tests import game_record_hud_151ec3e8_models as model
    from tools.tests import game_record_hud_151ec3e8_native as native

    programs = (truth, tuple(bound_blob(code, refs, symbols)))
    coverage = [set(), set()]
    model.p.O = raw.parent
    model.fp.main()
    for count, case in enumerate(model.corpus(), 1):
        expected = model.reference(case)
        for i, words in enumerate(programs):
            machine = model.Machine(words, case, entry=model.ENTRY).run()
            assert machine.preserved() and machine.observable() == expected, (i, case)
            coverage[i].update(machine.visits)
    assert [len(v) for v in coverage] == [152, 152]
    print(count, "paired record HUD cases, all words exercised")
    (raw.parent / "selected-source.c").write_bytes((GAME / SOURCE).read_bytes())
    native.main()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "record.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
