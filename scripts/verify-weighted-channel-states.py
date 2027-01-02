"""Check the interpolated and centroid vertex callbacks against their linked and retail US slots."""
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
NAMES = ("func_1500B1F4", "func_1500B714", "func_1500B8F4", "func_1500BAB8", "func_1500BC7C")
OWNER = "build/src/game_36680.c.o"


def check_dispatch(image, symbols):
    """Pin the five retail presets and the live vertex cursor at the indirect call."""
    assert symbols["D_8008CEB8"] == 0x8008CEB8
    assert symbols["D_8008CF00"] == 0x8008CF00
    assert symbols["D_800DDD20"] == 0x800DDD20
    table = 0x231978
    rules = table + symbols["D_8008CF00"] - symbols["D_8008CEB8"]
    slots = [struct.unpack_from(">I", image, table + 12*i)[0] for i in range(6)]
    expected = {2: range(1, 8), 3: range(1, 8), 5: range(1, 7)}
    observed = {i: [] for i in expected}
    for i, name in zip(expected, NAMES[2:]):
        assert slots[i] == symbols[name]
    for row in range(5 * 8):
        handler, count = struct.unpack_from(">hh", image, rules + 4*row)
        assert 0 <= handler < len(slots)
        if handler in observed:
            observed[handler].append(count)
    for i, counts in expected.items():
        assert observed[i] == list(counts), (i, observed[i])

    # $s3 addresses the cursor. The fifth argument passes its old value,
    # and the store after jalr consumes the new value directly from $v0.
    caller = symbols["func_1500BEC0"]
    assert caller == 0x1500BEC0
    code = struct.unpack_from(">117I", image, 0x2D4B0 + caller - 0x15000000)
    assert code[65:67] == (0x3C13800E, 0x2673DD20)
    assert code[95] == 0x8E6E0000 and code[105] == 0xAFAE0010
    assert code[103] == 0x84640002
    assert code[108:] == (0x8F39CEB8, 0x0320F809, 0, 0x3C0C800C, 0x258CE478,
                          0x00115840, 0x016C1821, 0x946D0000, 0xAE620000)


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "weighted.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    image = (GAME / "conker.us.bin").read_bytes()
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] in NAMES]

    check_dispatch(image, symbols)
    check_dispatch((GAME / "build/conker.us.bin").read_bytes(), symbols)
    for name in NAMES:
        raw, refs = payload(obj, name)
        fitted, bindings = payload(GAME / OWNER, name)
        rows = [row for row in guards if row["function"] == name]
        if name == "func_1500B714":
            assert not rows and raw == fitted and len(raw) == 480
            assert refs == bindings == {
                328: [("R_MIPS_26", "func_1500AF08")],
                452: [("R_MIPS_26", "func_1000FA64")],
            }
        else:
            check_interpolation(name, raw, fitted, refs, bindings, rows)
        size = len(fitted)
        address = int(name[5:], 16)
        assert symbols[name] == address
        slot = elf_slot_offset(elf, address, size)
        offset = 0x2D4B0 + address - 0x15000000
        linked = struct.pack(f">{size // 4}I", *bound_blob(fitted, bindings, symbols))
        assert linked == elf[slot:slot+size] == image[offset:offset+size]
        if name in NAMES[2:]:
            # Positive counts execute the publisher. Its last return survives
            # through the state byte store and the complete register restore.
            words = struct.unpack(">113I", linked)
            assert words[91] == 0x0C000000 | ((symbols["func_1500AF08"] >> 2) & 0x03FFFFFF)
            assert words[95:98] == (0x1634FFB8, 0x00409825, 0xAFA20060)
            assert words[98:100] == (0x3C01800E, 0x00370821)
            assert words[100] == 0x240E0000 | (0x57, 8, 0x21)[NAMES.index(name) - 2]
            assert words[101:103] == (0xA02EDBD0, 0x8FBF004C)
            assert words[103:111] == tuple(0x8FB0002C + i*0x10004 for i in range(8))
            assert words[111:] == (0x03E00008, 0x27BD0050)
        print(name, size // 4, "retail words,", "guards", len(rows))


def check_interpolation(name, raw, fitted, refs, bindings, rows):
    if name == "func_1500B1F4":
        assert not rows and raw == fitted and len(raw) == 444
        assert refs == bindings and len(refs) == 3
        branch = 96
    else:
        assert len(raw) == 456 and len(fitted) == 452
        assert len(refs) == 5 and 404 not in refs
        assert {(i - 4 if i > 404 else i): v for i, v in refs.items()} == bindings
        # Only C defines the zero-count return for the state callbacks.
        row, = rows
        assert int(row["offset"], 0) == 404 and row["omit"] == "true"
        assert int(row["expected"], 0) == int(row["replacement"], 0) == 0x8FA20060
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert not row["insert_after"] and not row["insert_after_relocations"]
        assert raw[404:408] == bytes.fromhex("8fa20060")
        assert raw[:404] + raw[408:] == fitted
        branch = 95

    # IDO advances weights before the branch and copies nextIndex in its delay slot.
    advance, loop, copy = struct.unpack_from(">3I", raw, 4 * (branch - 1))
    assert (advance, loop >> 26, copy) == (0x26100008, 5, 0x00409825)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
