"""Verify both display-list rows from normal-profile C through the linked image."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = "src/game_476D0.c"
NAME = "func_1501A39C"
ENTRY = 0x1501A39C


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert "nounroll" not in plan
    assert "--preserve-relocation-order " + NAME in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "rows.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 244 and code == fitted and len(refs) == 12
    assert list(refs.items()) == list(bindings.items())
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert all(r["function"] != NAME for r in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols["D_800BE9E0"] == symbols["D_800BE9D8"] + 8
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    assert words == struct.unpack_from(">61I", rom, 0x4784C)
    assert [i for i, r in refs.items() if r[0][1] == "D_800BE9D8"] == [32, 68, 36, 64]

    assert struct.unpack_from(">H", code, 66)[0] == 8
    return words


def check_rows(tmp, words):
    from tools.tests import game_view_list_setup_native as native
    from tools.tests import game_view_list_setup_oracle as model
    from tools.tests.test_game_projected_packet_draw import native_command

    seen = set()
    cases = 0
    for memory, args in model.corpus():
        expected = model.public(model.reference(memory))
        for phase in (0, 8):
            machine = model.ListSetupOracle(words, memory, phase).run()
            assert model.public(machine.memory) == expected, args
            assert len(machine.trace) == 38 and not machine.calls
            for reg in (*range(16, 24), 28, 29, 30, 31):
                assert machine.r[reg] == machine.before[reg]
            seen.update(machine.visits)
        cases += 1
    assert seen == set(range(ENTRY, ENTRY + 244, 4))

    source = (GAME / UNIT).read_text()
    start = source.index("void " + NAME + "(void) {")
    body = source[start:source.index("\n}", start) + 2]
    harness = tmp / "harness.c"
    harness.write_text(native.program())
    unit = tmp / "unit.c"
    exe = tmp / "rows"
    for opt, candidate, status in [
        ("-O0", body, 0), ("-O2", body, 0), ("-O3", body, 0),
        ("-O2", body.replace("row < 2", "row < 1"), 21),
        ("-O2", body.replace("+ 0x40", "+ 0x50"), 21),
    ]:
        unit.write_text(native.HEADER + candidate + "\n")
        subprocess.run([*native_command(opt), "-mstackrealign", "-fno-strict-aliasing",
                        unit, harness, "-o", exe], cwd=GAME.parent, check=True)
        assert subprocess.run([exe], timeout=30).returncode == status
    print(f"61 words, {2 * cases} guest cases, {cases} native cases per profile, two controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder)
        check_rows(path, images(path))
