"""Check the ground explosion slot and ordered guest calls."""
from pathlib import Path
import runpy
import struct
import sys

HERE = Path(__file__).resolve().parent
GAME = HERE.parent / "conker"
sys.path.insert(0, str(HERE))
from verify_ido_slots import check_compiler
from tools.tests import game_ground_explosion_15103e40_oracle as g

if not __debug__:
    raise SystemExit("Enable Python assertions")

check_compiler({"build/src/game/generated_1312F0.c.o": [("func_15103E40", 808, 17)]})
read_elf = runpy.run_path(str(HERE / "verify-assembly-inventory.py"))["read_elf"]
sections, _ = read_elf((GAME / "build/conker.us.elf").read_bytes())
rom = (GAME / "conker.us.bin").read_bytes()
images = rom[0x2D4B0:0x2275E0], sections[".game"][1]
assert images[0] == images[1]
entry = g.match.ENTRY
programs = [struct.unpack_from(">202I", image, entry - 0x15000000) for image in images]
seen = set()
for count, case in enumerate(g.cases(), 1):
    initial = g.fixture(case)
    pair = [g.Oracle(code, initial, case).run() for code in programs]
    for model in pair:
        g.check(model, initial, case)
    assert g.state(pair[0]) == g.state(pair[1])
    seen.update(pair[0].visits)
# Both contact branches skip the duplicate move at word 92. The last draw
# is bounded to 200..255, so the unsigned correction path cannot run.
missing = {i for i in range(202) if entry + 4 * i not in seen}
assert missing == {92, 185, 186, 187, 188}, missing
print(count, "cases per image, 197 words reached, 202 matched, 17 relocations")
