"""Check the installed matrix pass and viewport helper without historical guard fixtures."""
from pathlib import Path
import runpy
import struct
import tempfile

from verify_ido_slots import check_compiler, GAME
from tools.tests import game_view_matrix_pass_oracle as model
from tools.tests import game_view_matrix_pass_native as native

ENTRY = 0x1510B690


def check_pass(text):
    words = list(struct.unpack_from(">73I", text, ENTRY - 0x15000000))
    coverage = set()
    cases = 0
    for row in model.cases():
        for phase in (0, 8):
            args = row["memory"], row["mode"], phase, row["seed"]
            expected, calls = model.reference(*args)
            actual = model.MatrixPassOracle(words, *args).run()
            assert model.family.parent.external(actual.memory) == model.family.parent.external(expected)
            assert model.canonical_calls(actual.calls) == model.canonical_calls(calls)
            coverage.update(actual.visits)
            cases += 1
    assert coverage == set(range(ENTRY, ENTRY + 292, 4))
    print(cases, "matrix pass guest cases", flush=True)


def check_native():
    owner = (GAME / "src/game/generated_138520.c").read_text()
    layout = owner[owner.index("typedef struct {"):owner.index("\n", owner.index("#define PROJECTION_VIEWS_138520"))]
    start = owner.index("void func_1510B690(void) {")
    body = "typedef unsigned short u16;\n" + layout + "\n" + owner[start:owner.index("\n}", start) + 2]
    rows = native.vectors()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        out = Path(folder)
        for name, path in (("owner", "game/generated_138520.c"), ("sdk", "libultra/gu/mtxutil2.c"),
                           ("frustum_owner", "game_476D0.c")):
            (out / ("before-" + name)).write_bytes((GAME / "src" / path).read_bytes())
        assert native.run(out, "installed", rows, body) == [0, 0]
    print(len(rows), "matrix pass native cases at -O2 and -O0", flush=True)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable Python assertions")
    check_compiler({"build/src/game/generated_138520.c.o": [
        ("func_1510B690", 292, 18), ("func_1510B7B4", 420, 8)]})
    read_elf = runpy.run_path(str(Path(__file__).with_name("verify-assembly-inventory.py")))["read_elf"]
    sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
    text = sections[".game"][1]
    assert text == (GAME / "conker.us.bin").read_bytes()[0x2D4B0:0x2275E0]
    check_native()
    check_pass(text)
