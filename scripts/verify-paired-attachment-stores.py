"""Verify the US attachment, hit effect and popup stores from the Make compiler command."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import symbol_rows
from tools.experiments.game_actor_classifier_candidates import sections
from verify_ido_slots import bind_literal_base, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game/generated_1E73B0.c"
# Retail entry, words, raw relocation sites and stores that must compile directly.
CASES = (
    (0x151BD828, 345, 41, (*range(0x3C0, 0x3D8, 4), 0xD4, 0xD8, 0xF0, 0xF4, 0xF8, 0x13C, *range(0x17C, 0x190, 4), *range(0x220, 0x248, 4))),
    (0x151BEEE0, 122, 8, (0x74, 0x88)),
    (0x151BF340, 311, 20, (0x1D8,)),
)


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = list(csv.DictReader(stream))
    elf = GAME / "build/conker.us.elf"
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    check_owner(SOURCE, CASES, rows, symbols, base, game)
    check_owner("src/game/generated_100810.c", (
        (0x150D3360, 450, 35, (0x318, 0x31C, 0x3BC, 0x3C0, 0x3C4, 0x408, 0x414, 0x4A4)),
    ), rows, symbols, base, game)
    check_owner("src/game/generated_126F60.c", (
        (0x150F9BB0, 386, 45, (0xD8, 0xDC, 0xF4, 0xF8, 0xFC, 0x140, *range(0x180, 0x194, 4), *range(0x224, 0x24C, 4))),
    ), rows, symbols, base, game)


def check_owner(source, cases, rows, symbols, base, game):
    obj = "build/" + source + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + obj + ".compact " + source)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "attachments.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        for entry, words, sites, stores in cases:
            name = f"func_{entry:08X}"
            guards = {int(row["offset"], 0) for row in rows if row["function"] == name}
            if guards.intersection(stores):
                raise ValueError(f"{name} lost a direct instruction")
            if entry in (0x151BD828, 0x150F9BB0):
                raw, refs = payload(target, name)
                fitted, bindings = payload(GAME / obj, name)
                for row in (r for r in rows if r["function"] == name):
                    pos = int(row["offset"], 0)
                    for key, code, table in (("expected", raw, refs), ("replacement", fitted, bindings)):
                        reloc = "|".join(":".join(pair) for pair in table.get(pos, ())) or "-"
                        if (int(row[key], 0) != struct.unpack_from(">I", code, pos)[0]
                                or row[key + "_relocations"] != reloc):
                            raise ValueError(f"{name} stale {key} guard at {pos:#x}")
            start = entry - base
            verify(target, obj, name, entry, words, sites, guards, symbols, game[start:start + words * 4])


def verify(target, obj, name, entry, words, sites, guards, symbols, linked):
    size = words * 4
    raw, refs = payload(target, name)
    if entry == 0x150D3360:
        refs = bind_literal_base(refs, "D_800A09EC")
    if entry == 0x151BF340:
        for offset, kind in ((576, "R_MIPS_HI16"), (584, "R_MIPS_LO16")):
            if refs[offset] != [(kind, ".rodata")]:
                raise ValueError("Unexpected number popup scale binding")
            refs[offset] = [(kind, "D_800AA914")]
    fitted, bindings = payload(GAME / obj, name)
    if len(raw) != size or len(refs) != sites:
        raise ValueError("Unexpected compiler extent or relocation count")
    delta = {i for i in range(0, size, 4)
             if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)}
    if entry == 0x151BEEE0:
        # IDO groups the scale and angle stores differently. They write ten
        # independent floats in the descriptor before it escapes to the factory.
        stores = struct.unpack_from(">10I", raw, 0x70)
        expected = struct.unpack_from(">10I", fitted, 0x70)
        if (sorted(stores) != sorted(expected)
                or any(word >> 21 != (57 << 5 | 29) for word in stores)
                or {word & 0xFFFF for word in stores} != set(range(0x44, 0x6C, 4))):
            raise ValueError("Actor hit descriptor stores changed")
    if len(delta) > {0x151BD828: 90, 0x151BEEE0: 9, 0x150F9BB0: 99, 0x150D3360: 74}.get(entry, words):
        raise ValueError("Paired attachment guard count increased")
    if delta != guards:
        raise ValueError(f"Guard offsets disagree with the compiler at {sorted(delta ^ guards)}")
    with (GAME / "conker.us.bin").open("rb") as stream:
        stream.seek(0x2D4B0 + entry - 0x15000000)
        retail = stream.read(size)
    if symbols[name] != entry or struct.pack(f">{words}I", *bound_blob(fitted, bindings, symbols)) != linked or linked != retail:
        raise ValueError("Bound fitted code, linked slot or retail image differ")
    print(f"{name} matches all {words} fitted words with {len(delta)} guards")


if __name__ == "__main__":
    main()
