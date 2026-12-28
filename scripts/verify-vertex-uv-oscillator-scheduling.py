"""Check the installed UV oscillator with the N263 guest and SDK32 tests."""
import csv
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_vertex_uv_oscillator_1511d7bc_match as p
from tools.tests import game_vertex_uv_oscillator_1511d7bc_models as guest
from tools.tests import game_vertex_uv_oscillator_1511d7bc_caller as caller
from tools.tests import game_vertex_uv_oscillator_1511d7bc_native as native

C = ROOT / "conker"
FIXTURES = C / "build/game-next-function-1511d7bc-n263-private"


def programs(out):
    target = "build/src/game/generated_142560.c.o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=C, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if line.startswith("../ido/") and target + ".compact " in line]
    obj = out / "oscillator.o"
    command[command.index(target + ".compact")] = str(obj)
    subprocess.run(command, cwd=C, check=True)
    raw, refs = p.payload(obj, p.FN)
    fitted, bindings = p.payload(C / target, p.FN)
    elf = (C / "build/conker.us.elf").read_bytes()
    rom = (C / "conker.us.bin").read_bytes()
    syms = {n: r[1] for _, n, r, _ in p.symbol_rows(elf) if n}
    assert syms[p.FN] == p.ENTRY
    for rows in refs.values():
        for _, symbol in rows:
            assert syms[symbol] == p.SYMBOLS[symbol]
    for name, address, offset in [
        ("dispatcher-func_15113E54", 0x15113E54, 0x141304),
        ("sine-lookup-func_15048A40", 0x15048A40, 0x75EF0),
        ("cosine-lookup-func_150489B0", 0x150489B0, 0x75E60),
        ("quarter-wave-v3", 0x8009A220, 0x23ECE0),
    ]:
        file = "original-" + name + ".bin"
        data = (FIXTURES / file).read_bytes()
        pos = p.elf_slot_offset(elf, address, len(data))
        assert elf[pos:pos + len(data)] == data == rom[offset:offset + len(data)], name
        (out / file).write_bytes(data)
    with (C / "retail_word_patches.us.csv").open() as ledger:
        offsets = [int(r["offset"], 0) for r in csv.DictReader(ledger) if r["function"] == p.FN]
    assert offsets == [356, 368, 372]
    # Independent writes to v0 (UV pointer), v1 (byte offset) and a0 (page address).
    words = list(struct.unpack(">138I", raw))
    assert (words[89], words[92], words[93]) == (0x01201025, 0x00001825, 0x24840000)
    words[89], words[92], words[93] = words[93], words[89], words[92]
    assert struct.pack(">138I", *words) == fitted
    moved = dict(refs)
    assert len(moved) == 9 and 356 not in moved
    moved[356] = moved.pop(372)
    assert moved == bindings
    pos = p.elf_slot_offset(elf, p.ENTRY, 552)
    retail = struct.unpack_from(">138I", rom, 0x14AC6C)
    linked = tuple(p.bound_blob(fitted, bindings, syms))
    assert retail == linked == struct.unpack_from(">138I", elf, pos)
    return retail, tuple(p.bound_blob(raw, refs, syms)), linked


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        p.O = Path(folder)
        streams = programs(p.O)
        guest.streams = lambda: streams
        shutil.copyfile(FIXTURES / "provider-demands-v31.json", p.O / "provider-demands-v31.json")
        shutil.copyfile(ROOT / p.SRC, p.O / "selected-source-v38.c")
        guest.main()
        caller.main()
        native.main()
