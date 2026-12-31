"""Verify height interpolation scheduling from fresh IDO output and US fixtures."""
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

NAME = "func_151155C0"
SOURCE = "src/game/generated_142560.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 412 and len(refs) == len(bindings) == 0
    assert hashlib.sha256(code).hexdigest() == "0768db165a511d427890f3c6f9c86af171d52dce0f321f34bfa893167140ad07"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 49 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151155C0
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x142A70:0x142A70 + 412]
    assert elf[pos:pos+412] == retail
    truth = struct.unpack(">103I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    assert refs == bindings
    return dict(retail=list(truth), raw=list(bound_blob(code, refs, symbols)),
                padded=list(bound_blob(output, bindings, symbols)))


def prove(streams, folder, source, source_digest):
    from unittest.mock import patch
    from tools.tests import game_height_interpolation_151155c0_symbolic as proof
    from tools.tests import game_height_interpolation_151155c0_native as native
    from tools.tests import game_height_interpolation_151155c0_guest as guest

    raw, retail = streams["raw"], streams["retail"]
    for perturb_hold in (False, True):
        report = proof.prove(raw, retail, perturb_hold)
        assert report["paths"] == 132 and report["raw_words_visited"] == 100
        assert report["retail_unvisited"] == [34, 35, 36]
    cases = guest.cases()
    for case in cases:
        original = guest.check(retail, case)
        candidate = guest.check(raw, case)
        assert not case.divisor or original.r[2] == candidate.r[2]
    print(len(cases), "height cases per stream and both symbolic proofs passed")
    # Bind the native replay to the same owner compiled by IDO in this run.
    snapshot = source.read_bytes()
    assert hashlib.sha256(snapshot).hexdigest() == source_digest
    with patch.dict(native.p.MANIFEST, selected_source=snapshot.decode(),
                    selected_sha256=source_digest), \
            patch.object(native.p, "OUT", folder):
        result = native.main()
        assert result["source_installed"] and source.read_bytes() == snapshot
        assert len(result["effective_controls"]) == 7
        assert set(result["profiles"]) == {"O0", "O2", "O3"}


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        source_digest = hashlib.sha256((GAME / SOURCE).read_bytes()).hexdigest()
        raw = Path(folder) / "height.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        streams = verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
        prove(streams, Path(folder), GAME / SOURCE, source_digest)
