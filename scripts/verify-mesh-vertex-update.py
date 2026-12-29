"""Check the mesh vertex callback against its linked and retail US slots."""
import csv
import hashlib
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
NAME = "func_1511B7D4"
OWNER = "build/src/game/generated_142560.c.o"


def check_allocation(raw):
    # Undo the compiler's temporary rotation to reproduce the previously
    # qualified instruction stream. The only other changes are two disjoint
    # uses of a1, before the first call and after the second.
    words = list(struct.unpack(">148I", raw))
    assert words[0] == 0x27BDFF70 and words[-1] == 0x27BD0090
    temps = (*range(8, 16), 24, 25)
    rename = dict(zip(temps, temps[1:] + temps[:1]))
    for i, word in enumerate(words):
        op = word >> 26
        if op == 0:
            fields = (21, 16, 11)
        elif op in (5, 9, 15, 33, 35, 36, 41, 43):
            fields = (21, 16)
        elif op == 49:
            fields = (21,)
        elif op == 17 and ((word >> 21) & 31) in (0, 4):
            fields = (16,)  # mfc1 or mtc1
        else:
            continue
        for shift in fields:
            reg = (word >> shift) & 31
            old = rename.get(reg, reg)
            if reg == 5:
                if i in (13, 16):
                    old = 14  # setup flag was t6
                elif i in (95, 132):
                    old = 4   # vertex Z was a0
            words[i] ^= (reg ^ old) << shift
    digest = hashlib.sha256(struct.pack(">148I", *words)).hexdigest()
    assert digest == "b782895b2f563cab75190be2369972df906674f952d6af138f75acfe90e394f9"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "mesh.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    check_allocation(raw)
    assert refs == {
        284: [("R_MIPS_26", "sinf")], 296: [("R_MIPS_26", "cosf")],
        **{site: [(kind, symbol)]
           for hi, lo, symbol in [(76, 88, "D_800A2F70"), (72, 84, "D_800A2F71"),
                                  (216, 224, "D_800A31CC"), (220, 228, "D_800BE9C0")]
           for site, kind in [(hi, "R_MIPS_HI16"), (lo, "R_MIPS_LO16")]}
    }
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 592, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 97 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1511B7D4
    at = elf_slot_offset(elf, symbols[NAME], 592)
    retail = (GAME / "conker.us.bin").read_bytes()[0x148C84:0x148ED4]
    assert struct.pack(">148I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+592] == retail
    for path in ("conker.us.bin", "build/conker.us.bin"):
        image = (GAME / path).read_bytes()
        assert image[0x22D7EC:0x22D7F0] == struct.pack(">I", symbols[NAME])
    print("148 words verified, 97 guards, 144-byte frame, callback slot 13")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
