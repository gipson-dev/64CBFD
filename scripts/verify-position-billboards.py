"""Check the position billboard traversal against its linked and retail US slot."""
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_billboard_1517bbac_schedule import rows
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAME = "func_1517BBAC"
OWNER = "build/src/game/generated_1A89B0.c.o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "billboards.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 5144
    assert len(refs) == len(bindings) == 163
    ledger = (GAME / "retail_word_patches.us.csv").read_text().splitlines()
    guards = [line for line in ledger if line.startswith(f"generated_1A89B0,{NAME},")]
    assert len(guards) == 865 and guards == list(rows(raw, refs))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1517BBAC
    at = elf_slot_offset(elf, symbols[NAME], 5144)
    rom = (GAME / "conker.us.bin").read_bytes()

    offset = symbols[NAME] - 0x15000000 + 0x2D4B0
    retail = rom[offset:offset+5144]
    assert elf[at:at+5144] == retail
    truth = struct.unpack(">1286I", retail)
    assert tuple(bound_blob(fitted, bindings, symbols)) == truth

    # The reverse X scan uses step + 1 as the zero test for step == -1.
    words = struct.unpack(">1286I", raw)
    # RGB setup and all three copied alpha bytes now emit directly.
    for index in (738, 739, 754, 755, 756):
        assert words[index] == truth[index]
        assert refs.get(index * 4) == bindings.get(index * 4)
    # Frame-span setup and the two phase-loop instructions now match directly.
    for index in (520, 1025, 1026):
        assert words[index] == struct.unpack_from(">I", fitted, index * 4)[0]
        assert refs.get(index * 4) == bindings.get(index * 4)
    assert words[216] == 0x25180001 and words[218] == 0x1700000D
    assert words[0] == truth[0] == 0x27BDFF28
    caller = elf_slot_offset(elf, 0x1517DF04, 4)
    call = struct.pack(">I", 0x0C000000 | ((symbols[NAME] >> 2) & 0x03FFFFFF))
    assert elf[caller:caller+4] == rom[0x1AB3B4:0x1AB3B8] == call
    print("1286 billboard words verified, 865 guards, 163 relocation sites and caller checked")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
