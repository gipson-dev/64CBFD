"""Verify the owner record constructor against the installed build and US image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_owner_record_151b09bc_callers as callers
from tools.tests import game_owner_record_151b09bc_proof as proof
from tools.tests import game_owner_record_151b09bc_native as native
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_1DD500.c.o"
NAME = "func_151B09BC"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "owner.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 460 and refs == bindings and len(refs) == 6
    indices = [60, 61, 62, 63, 64, 65, 75, 76]
    sources = [61, 64, 60, 65, 76, 63, 62, 75]
    assert sorted(sources) == indices
    with (GAME / "retail_word_patches.us.csv").open() as table:
        rows = [r for r in csv.DictReader(table) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [i * 4 for i in indices]
    before = struct.unpack(">115I", raw)
    ordered = list(before)
    for row, i, j in zip(rows, indices, sources):
        assert i * 4 not in refs and not row["insert_after"] and row["omit"] == "false"
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert int(row["expected"], 0) == before[i] != before[j] == int(row["replacement"], 0)
        ordered[i] = before[j]
    assert struct.pack(">115I", *ordered) == fitted

    guest = callers.g
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    for addr, count, _ in [*callers.PARENTS, (guest.ENTRY, 115, True)]:
        offset = addr - 0x14FD2B50
        pos = elf_slot_offset(elf, addr, count * 4)
        assert elf[pos:pos+count*4] == rom[offset:offset+count*4]
    truth = list(struct.unpack_from(">115I", rom, guest.ENTRY - 0x14FD2B50))
    code = list(bound_blob(raw, refs, symbols))
    linked = list(bound_blob(fitted, bindings, symbols))
    assert linked == truth
    relation = proof.prove(code, truth, remap=False)
    assert relation["paths"] == 38
    print(relation, flush=True)

    source = (GAME / cmd[-1]).read_text()
    assert guest.recovery.PIN["declarations"] in source
    start = source.index("u8 *" + NAME + "(")
    body = source[start:source.index("\n}", start) + 2]
    with (patch.object(guest.recovery, "FROZEN", ROOT),
          patch.object(guest, "p", tmp), patch.object(native, "p", tmp),
          patch.dict(guest.recovery.PIN, body=body)):
        assert guest.main(truth, code, linked, remap_raw=False)["cases_per_stream"] == 928
        report = callers.run([truth, code, linked], remap_raw=False)
        print(report, flush=True)
        assert len(report["effective_argument_controls"]) == 3
        assert all(c["cases_per_stream"] == 104 for c in report["callers"])
        result = native.main()
        assert result["cases"] == 928 and len(result["runs"]) == 12


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
