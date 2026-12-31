"""Verify camera-facing ribbon scheduling from fresh IDO output and US fixtures."""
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

from unittest.mock import patch

NAME = "func_151A3BE4"
SOURCE = "src/game/generated_1D0840.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 2476 and len(refs) == len(bindings) == 14
    assert hashlib.sha256(code).hexdigest() == "2748e676e6fb9b91bb02a6484a5d47e21674c34e8ddd23a2b5537b1cf8798741"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 169 and [int(r["offset"], 0) for r in rows] == changed
    # The wrap checks recover the mark load and three late draw instructions.
    assert all(i * 4 not in changed for i in (188, 595, 596, 597))
    # Direction before eye vector recovers these two sets of geometry words.
    direct = (247, 250, 254, 258, 262, 263, 266, 268, 272, 274, 276, 278,
              386, 389, 393, 397, 400, 401, 403, 404, 406, 408, 410, 412)
    assert set(changed).isdisjoint(i * 4 for i in direct)
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x151A3BE4
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x1D1094:0x1D1A40]
    assert elf[pos:pos+2476] == retail
    truth = struct.unpack(">619I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    assert refs == bindings
    return dict(retail=list(truth), raw=list(bound_blob(code, refs, symbols)),
                padded=list(bound_blob(output, bindings, symbols)))


def prove(streams):
    from tools.tests import game_ribbon_renderer_151a3be4_proof as proof
    from tools.tests import game_ribbon_renderer_151a3be4_composition as composition

    # Current IDO output uses retail's forward loop, width argument and
    # phase/alpha registers. The backward index is still in a0, not v0.
    with patch.dict(proof.CUTS, raw=proof.CUTS["retail"]), \
            patch.object(proof, "RETAIL_FORWARD_AND_SEED", {"raw", "retail"}):
        raw, retail = streams["raw"], streams["retail"]
        for check in (proof.opening_proof, proof.setup_proof, proof.seed_proof,
                      proof.first_pair_proof, proof.loop_geometry_proof,
                      proof.second_pair_proof, proof.seam_proof, proof.tail_proof,
                      proof.epilogue_proof):
            check(raw, retail)
        report = composition.prove(raw, retail)
        assert report["complete_reachable_CFG"] and report["whole_function"]
        print("Composed ribbon proof passed", report["coverage"])


def replay(streams, folder):
    from tools.tests import game_ribbon_renderer_151a3be4_oracle as guest
    from tools.tests import game_ribbon_renderer_151a3be4_native as native
    from tools.tests import game_ribbon_renderer_151a3be4_callers as callers

    text = (GAME / SOURCE).read_text()
    begin = text.index("Gfx *func_151A3BE4(u8 *owner")
    body = text[begin:text.index("\n}", begin) + 2] + "\n"
    assert guest.source.PIN["declarations"] in text
    # Supply live code while keeping the historical inputs and reports intact.
    with patch.object(guest, "programs", return_value=streams), \
            patch.dict(guest.source.PIN, body=body), patch.object(guest, "O", folder), \
            patch.object(native, "O", folder), patch.object(callers, "O", folder):
        result = guest.main()
        assert result["cases_per_stream"] == 1052
        assert not any(result["FP_order_disagreement_cases"].values())
        assert callers.main()["cases_per_stream"] == 2048
        report = native.main()
        assert report["cases_per_profile"] == 992 and len(report["runs"]) == 15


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
        replay(streams, Path(folder))
