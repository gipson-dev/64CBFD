"""Verify matrix decomposition scheduling from fresh IDO output and US fixtures."""
import csv
import itertools
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

from tools.tests import test_game_matrix_decompose_match as model

NAME = "func_1503E5F8"
SOURCE = "src/game/generated_6B320.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 564 and len(refs) == len(bindings) == 14
    assert hashlib.sha256(code).hexdigest() == "500771a1f05f8721d2f834eea43bf689a70210f61400281acc784d7def7d9d01"

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 44 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x1503E5F8
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x6BAA8:0x6BCDC]
    assert elf[pos:pos+564] == retail
    truth = struct.unpack(">141I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    assert all(symbols[name] == address for name, address in model.SYMBOLS.items())
    # Reuse the semantic oracle without loading the original conversion's frozen objects.
    class CurrentMatrix(model.GameMatrixDecomposeMatchTests):
        _guarded = list(bound_blob(output, bindings, symbols))

    test = CurrentMatrix()
    test.out = raw.parent
    test.retail = list(truth)
    test.raw = list(bound_blob(code, refs, symbols))
    test.connected = {}
    for name, words in (("func_150AD8B0", 19), ("func_150AD900", 12),
                        ("func_150AD930", 11), ("func_15049148", 13)):
        address = symbols[name]
        offset = elf_slot_offset(elf, address, 4 * words)
        start = address - 0x15000000 + 0x2D4B0
        data = elf[offset:offset + 4 * words]
        assert data == rom[start:start + 4 * words]
        for i, word in enumerate(struct.unpack(f">{words}I", data)):
            test.connected[address + 4 * i] = word

    visited = set()
    for pattern, alias, phase, cosine, pitch in itertools.product(
            range(6), range(6), (0, 8), (0.0, 0.5), (0.25, -0.25)):
        memory, args = model.fixture(pattern, alias, phase)
        result = test.compare(memory, args, phase, cosine=cosine, pitch=pitch)
        visited.update(result[0].visits)
    entry = symbols[NAME]
    assert set(range(entry, entry + 564, 4)) - visited == {entry + 0xCC}
    test.test_02_effective_global_pointer_and_alias_lifetimes()
    print("288 guest cases and pointer lifetime controls passed")

    source = (GAME / SOURCE).read_text()
    begin = source.index("void func_1503E5F8(f32 input")
    body = source[begin:source.index("\n}", begin) + 2]
    for opt in ("-O0", "-O2", "-O3"):
        result = test.run_native("matrix" + opt, model.NATIVE + body + model.NATIVE_MAIN, opt)
        assert result == (0, ""), result
        print(opt, "432 native cases passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "matrix.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
