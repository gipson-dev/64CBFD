"""Verify record ring ribbon scheduling from fresh IDO output and US fixtures."""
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

NAME = "func_151D80C4"
SOURCE = "src/game/generated_204660.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 1620 and len(refs) == len(bindings) == 16
    assert hashlib.sha256(code).hexdigest() == "1c3e1f67e0de65487fe65c6f891d6ffbfebb6edc897c52f763752228af84ae86"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 183 and [int(r["offset"], 0) for r in rows] == changed
    assert 0x604 not in changed and 0x610 not in changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151D80C4
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x205574:0x205574 + 1620]
    assert elf[pos:pos+1620] == retail
    truth = struct.unpack(">405I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    assert refs == bindings
    return dict(retail=list(truth), raw=list(bound_blob(code, refs, symbols)),
                padded=list(bound_blob(output, bindings, symbols)))


def prove(streams):
    from tools.experiments.game_record_ring_renderer_proof import Proof

    raw, retail = streams["raw"], streams["retail"]
    report = Proof(raw, retail).run()
    assert report["reachable_nodes"] == 383 and report["checked_words"] == 404
    assert report["call_sites"] == 6 and report["obligations"] == 560
    assert report["missing_words"] == [0x1A8]
    assert raw[0x1A8 // 4] == retail[0x1A8 // 4]
    print("Record ring ribbon verified across 405 words and 183 guards")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "ribbon.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        streams = verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
        prove(streams)
