"""Check the record state updater. Pass --replay for guest and 32-bit native tests."""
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
NAME = "func_150A09D0"
OWNER = "build/src/game/generated_CDE80.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def schedule(raw, refs):
    """Derive retail's viewer loop using the original register lifetimes."""
    words = list(struct.unpack(">209I", raw))
    order = [*range(142), 193, *range(142, 152), 153, 152, 155, 156, 154,
             *range(159, 190), 157, 158, 190, 191, 192, *range(194, 209)]
    assert sorted(order) == list(range(209))
    result = [words[i] for i in order]

    def reg(i, shift, old, new):
        assert (result[i] >> shift) & 31 == old, (i, shift, old, result[i] >> shift & 31)
        result[i] += (new - old) << shift

    for i, shift in ((149, 11), (189, 21), (189, 16), (191, 16)):
        reg(i, shift, 4, 3)
    for i, shift in ((150, 11), (157, 16), (190, 21), (190, 16)):
        reg(i, shift, 5, 4)
    for i in (39, 43, 81, 85, 157):
        assert result[i] >> 26 == 5 or result[i] & 0xfc00003f == 33
        delta = ((result[i] >> 21) ^ (result[i] >> 16)) & 31
        result[i] ^= (delta << 21) | (delta << 16)

    # Each coordinate reloads the live record base before the next store.
    temps = [*range(8, 16), 24, 25]
    for i, first in ((155, 3), (163, 6), (170, 9), (177, 2), (184, 5)):
        base, addr, value, dest = [temps[(first+j) % 10] for j in range(4)]
        if i != 155:
            reg(i-1, 16, base, addr)
            reg(i, 21, base, addr)
        reg(i, 11, 6 if i == 155 else addr, value)
        reg(i+1, 21, 6 if i == 155 else addr, value)
        reg(i+1, 16, 3 if i == 184 else value, dest)
        reg(i+3 if i in (155, 184) else i+2, 16, 3 if i == 184 else value, dest)
    reg(188, 16, 15, 25)
    reg(191, 21, 15, 25)
    # The taken loop branch repeats the first base load in its delay slot.
    # IDO starts with the view base. Retail starts with the record base.
    assert words[191] >> 26 == 20 and 192 + (words[191] & 0xffff) - 65536 == 153
    assert result[193] == result[154] and result[153] >> 26 == result[154] >> 26 == 35
    result[193] = result[153]
    return (struct.pack(">209I", *result),
            {4*j: refs[4*i] for j, i in enumerate(order) if 4*i in refs})


def replay_checks(body, raw, refs, fitted, bindings, out):
    from tools.tests import test_game_record_state_150a09d0_match as replay
    from unittest.mock import patch
    case = replay.RecordStateTests()
    case.root = replay.source.ROOT
    case.out = out.resolve()
    case.rom = (case.root / 'conker/conker.us.bin').read_bytes()
    case.truth = list(struct.unpack_from('>209I', case.rom, replay.source.ROM))
    case.words = replay.source.bound_blob(fitted, bindings, replay.symbols())
    case.raw = replay.source.bound_blob(raw, refs, replay.symbols())
    case.receipts = {}
    with patch.object(replay.source, 'SELECTED', body):
        case.test_02_ordered_record_states_raw_C_and_saved_lifetimes()
        case.test_03_original_caller_and_SDK_low_half_argument()
        case.test_04_literal_fault_prefixes_and_private_frame_alias()
        case.test_05_native32_typed_ABI_and_effective_semantic_controls()
    print(case.receipts, flush=True)


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "record.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 836 and len(refs) == len(bindings) == 25
    assert schedule(raw, refs) == (fitted, bindings)
    assert sorted(refs.values()) == sorted(bindings.values())
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 836, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == 55 and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["filename"] == "generated_CDE80"
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x150A09D0
    at = elf_slot_offset(elf, symbols[NAME], 836)
    image = (GAME / "conker.us.bin").read_bytes()
    retail = image[0xCDE80:0xCE1C4]
    assert struct.pack(">209I", *bound_blob(fitted, bindings, symbols)) == elf[at:at+836] == retail
    jal = struct.pack(">I", 0x0C000000 | ((symbols[NAME] >> 2) & 0x03ffffff))
    sites = [i for i in range(0x2D4B0, 0x240000, 4) if image[i:i+4] == jal]
    assert len(sites) == 2
    for i in sites:
        caller = elf_slot_offset(elf, 0x15000000 + i - 0x2D4B0, 8)
        assert elf[caller:caller+8] == image[i:i+8]
    print("209 words verified, 55 guards, both calls and delay slots")
    if "--replay" in sys.argv:
        text = (GAME / "src/game/generated_CDE80.c").read_text()
        start = text.index("void func_150A09D0(s32 unused) {")
        body = text[start:text.index("\n}", start) + 2]
        with tempfile.TemporaryDirectory(dir=GAME / "build") as out:
            replay_checks(body, raw, refs, fitted, bindings, Path(out))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
