"""Check the actor piece spray against its linked and retail US slots."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAME = "func_151CFA4C"
OWNER = "build/src/game/generated_1FA770.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "spray.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 1496 and len(refs) == len(bindings) == 40
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 1496, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 136 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x151CFA4C
    at = elf_slot_offset(elf, symbols[NAME], 1496)
    rom = (GAME / "conker.us.bin").read_bytes()

    retail = rom[0x1FCEFC:0x1FD4D4]
    assert elf[at:at+1496] == retail
    for caller in (0x1507D88C, 0x150289B0):
        call = elf_slot_offset(elf, caller, 8)
        offset = caller - 0x15000000 + 0x2D4B0
        # JAL to the emitter, setting context to 1 in the delay slot.
        assert elf[call:call+8] == rom[offset:offset+8] == bytes.fromhex("0D473E93 24060001")
    truth = struct.unpack(">374I", retail)
    assert tuple(bound_blob(fitted, bindings, symbols)) == truth

    # The compiler pool starts with the ten floats named separately in retail.
    pool = tmp / "pool.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", obj, pool],
                   check=True)
    symbols[".rodata"] = 0x800AB028
    pos = elf_slot_offset(elf, symbols[".rodata"], 40)
    assert pool.read_bytes()[:40] == elf[pos:pos+40]
    words = list(bound_blob(raw, refs, symbols))
    assert sum(x == y for x, y in zip(words, truth)) == 258

    # During the duration setup t8 and t7 trade roles. The two immediates
    # feed separate halfword stores without changing the store order.
    assert words[306:308] == [0x24180078, 0x240F0078]
    assert words[320:322] == [0xA7B800EC, 0xA7AF00EE]
    assert 306 * 4 not in offsets and 320 * 4 not in offsets
    print("374 words verified, 136 guards, 40 relocation sites, two callers and both duration stores checked")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
