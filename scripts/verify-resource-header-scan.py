"""Check the live resource header scanner without historical build snapshots."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_resource_header_scan_oracle as guest

UNIT = "src/game_305D0.c"
NAME = "func_15003570"


def verify(folder):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    fresh = folder / "scan.o"
    subprocess.run([*cmd[:-2], fresh, UNIT], cwd=GAME, check=True)
    raw = payload(fresh, NAME)
    fitted = payload(GAME / obj, NAME)
    for code, refs in (raw, fitted):
        assert len(code) == 248 and len(refs) == 11
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    sites = [i for i in range(0, 248, 4) if raw[0][i:i+4] != fitted[0][i:i+4]
             or raw[1].get(i) != fitted[1].get(i)]
    assert [i // 4 for i in sites] == [14, 15, 16, 19, 20, 21, 38, *range(44, 51)]
    assert sites == [int(r["offset"], 0) for r in rows]
    for i, row in zip(sites, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for key, (code, refs) in (("expected", raw), ("replacement", fitted)):
            assert int(row[key], 0) == struct.unpack_from(">I", code, i)[0]
            assert row[key + "_relocations"] == (",".join(":".join(r) for r in refs.get(i, [])) or "-")

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    target = (GAME / "conker.us.bin").read_bytes()[0x30A20:0x30B18]
    offset = elf_slot_offset(elf, guest.ENTRY, 248)
    assert elf[offset:offset+248] == target
    roots = [struct.unpack(">62I", target), tuple(bound_blob(*raw, symbols)),
             tuple(bound_blob(*fitted, symbols))]
    assert roots[0] == roots[2]
    cases = [guest.Case(), guest.Case(pattern=1, mutation=1, phase=8),
             guest.Case(pattern=2, mutation=2, alias=1),
             guest.Case(pattern=3, mutation=3, alias=2, phase=8), guest.Case(fail=1)]
    for case in cases:
        initial = guest.fixture(case, symbols)
        expected, calls = guest.reference(initial, case, symbols)
        states = []
        for words in roots:
            model = guest.Oracle(words, initial, case, symbols, guest.ENTRY)
            try:
                model.run()
                assert not case.fail and model.dmas == guest.N
            except guest.CallBoundary:
                assert case.fail
            assert guest.public(model.memory, case) == expected and model.calls == calls
            if not case.fail:
                states.append(guest.state(model))
        if states:
            assert states[0] == states[1] == states[2]

    # The startup oracle expects the reference ELF under this fixture name.
    (folder / "before-conker_build_conker.us.elf").write_bytes(elf)
    with patch.object(guest, "programs", return_value=(guest.ENTRY, symbols, roots)):
        report = guest.callers(GAME.parent, folder)
        assert report["executions"] == 6 and report["all_window_words_executed"]
    print("14 guards, four scans per stream, null DMA prefix and startup window passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory() as tmp:
        verify(Path(tmp))
