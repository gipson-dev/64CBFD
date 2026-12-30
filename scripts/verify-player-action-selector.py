"""Check the player action selector against its linked and retail US slot."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import parse_object
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
NAME = "func_150642AC"
OWNER = "build/src/game/generated_90840.c.o"


def relocations(table, offset):
    return "|".join(f"{kind}:{symbol}" for kind, symbol in table.get(offset, ())) or "-"


def check_guards(obj, name, size, sites, count):
    raw, refs = payload(obj, name)
    fitted, bindings = payload(GAME / OWNER, name)
    assert len(raw) == len(fitted) == size and len(refs) == len(bindings) == sites
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    # The padder binds the compiler pool to the existing retail jump table.
    assert refs[128] == [("R_MIPS_HI16", ".rodata")]
    assert refs[136] == [("R_MIPS_LO16", ".rodata")]
    for i in (128, 136):
        refs[i] = [(refs[i][0][0], "jtbl_800997A0")]
    offsets = [i for i in range(0, size, 4) if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(offsets) == count and offsets == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        assert row["expected_relocations"] == relocations(refs, i)
        assert row["replacement_relocations"] == relocations(bindings, i)
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert int(row["expected"], 0) == struct.unpack_from(">I", raw, i)[0]
        assert int(row["replacement"], 0) == struct.unpack_from(">I", fitted, i)[0]

    return raw, refs, fitted, bindings, offsets


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {OWNER}.compact " in line]
    obj = tmp / "selector.o"
    pre, = [line.split(" > ")[0] for line in plan.splitlines()
            if line.endswith(" > " + cmd[-1])]
    source = tmp / "selector.c"
    source.write_bytes(subprocess.check_output(shlex.split(pre), cwd=GAME))
    subprocess.run([*cmd[:-2], obj, source], cwd=GAME, check=True)
    raw, refs, fitted, bindings, offsets = check_guards(obj, NAME, 1780, 40, 98)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x150642AC
    at = elf_slot_offset(elf, symbols[NAME], 1780)
    rom = (GAME / "conker.us.bin").read_bytes()

    offset = symbols[NAME] - 0x15000000 + 0x2D4B0
    retail = rom[offset:offset+1780]
    assert elf[at:at+1780] == retail
    truth = struct.unpack(">445I", retail)
    assert tuple(bound_blob(fitted, bindings, symbols)) == truth

    assert symbols["jtbl_800997A0"] == 0x800997A0
    pool = tmp / "switch.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", obj, pool],
                   check=True)
    start = parse_object(obj)[1][NAME]["value"]
    targets = struct.unpack_from(">12I", pool.read_bytes())
    assert all(start <= target < start + 1780 for target in targets)
    table = struct.pack(">12I", *(symbols[NAME] + target - start for target in targets))
    pos = elf_slot_offset(elf, symbols["jtbl_800997A0"], 48)
    assert table == elf[pos:pos+48] == rom[0x23E260:0x23E290]
    caller = elf_slot_offset(elf, 0x1506075C, 4)
    call = struct.pack(">I", 0x0C000000 | ((symbols[NAME] >> 2) & 0x03FFFFFF))
    assert elf[caller:caller+4] == rom[0x8DC0C:0x8DC10] == call
    assert raw[:4] == fitted[:4] == bytes.fromhex("27bdff90")
    print("445 selector words, 98 guards, 40 relocations, 12 switch targets and caller verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
