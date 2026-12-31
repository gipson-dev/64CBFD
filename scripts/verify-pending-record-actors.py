"""Verify dispatchPendingRecordActors in the current US build."""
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
NAME = "func_15114188"
SOURCE = "src/game/generated_13D350.c"
OWNER = "build/" + SOURCE + ".o"


def verify():
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and " -o " + OWNER + ".compact " in line]
    assert cmd[-1] == SOURCE
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "dispatch.o"
        subprocess.run(cmd[:-2] + [obj, SOURCE], cwd=GAME, check=True)
        raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 448 and len(refs) == 11
    assert raw[:4].hex() == "27bdffc0"
    assert hashlib.sha256(raw).hexdigest() == "f261b12249914a165f895cf5c651fb8a64ae3778ffdd51a726a3f5739bd8673b"
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    offsets = [i for i in range(0, 448, 4)
               if raw[i:i+4] != fitted[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == len(offsets) == 70
    for row, i in zip(rows, offsets):
        assert row["filename"] == "generated_13D350" and int(row["offset"], 0) == i
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        for key, code, relocations in (("expected", raw, refs), ("replacement", fitted, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", code, i)[0]
            rel = ";".join(":".join(pair) for pair in relocations.get(i, [])) or "-"
            assert row[key + "_relocations"] == rel

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15114188
    linked = struct.pack(">112I", *bound_blob(fitted, bindings, symbols, elf_order=True))
    for addr, code in [(symbols[NAME], linked), (0x150191B0, struct.pack(">II", 0x0D445062, 0))]:
        pos = elf_slot_offset(elf, addr, len(code))
        off = addr - 0x14FD2B50
        assert elf[pos:pos+len(code)] == code == rom[off:off+len(code)]
    print("112 linked words, 70 guards and the caller JAL and delay slot verified")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    verify()
