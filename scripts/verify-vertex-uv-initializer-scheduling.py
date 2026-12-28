"""Check the installed UV initializer with the N262 guest and SDK32 tests."""
import csv
import inspect
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments import game_vertex_uv_initializer_1511d9e4_match as p
from tools.tests import game_vertex_uv_initializer_1511d9e4_models as guest
from tools.tests import game_vertex_uv_initializer_1511d9e4_caller as caller
from tools.tests import game_vertex_uv_initializer_1511d9e4_native as native

C = ROOT / "conker"
FIXTURES = C / "build/game-next-function-1511d9e4-n262-private"


def programs(out):
    target = "build/src/game/generated_142560.c.o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=C, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if line.startswith("../ido/") and target + ".compact " in line]
    obj = out / "initializer.o"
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
    ]:
        file = "original-" + name + ".bin"
        data = (FIXTURES / file).read_bytes()
        pos = p.elf_slot_offset(elf, address, len(data))
        assert elf[pos:pos + len(data)] == data == rom[offset:offset + len(data)], name
        (out / file).write_bytes(data)
    with (C / "retail_word_patches.us.csv").open() as ledger:
        offsets = [int(r["offset"], 0) for r in csv.DictReader(ledger) if r["function"] == p.FN]
    # The second loop uses v0 instead of v1. On exit v0 is overwritten
    # with the packed word, which retail holds in t1. T uses t9 then t1.
    fields = {40: [(11, 2, 3)]}
    for i in (44, 46, 51, 56, 58, 62, 67, 69, 73):
        fields[i] = [(16, 2, 3)]
    fields.update({
        76: [(21, 2, 3), (16, 2, 3)],
        81: [(16, 2, 9)], 84: [(16, 2, 9)], 87: [(16, 2, 9)],
        96: [(16, 2, 9), (11, 25, 8)], 97: [(21, 25, 8), (16, 9, 25)],
        101: [(16, 2, 9)], 112: [(16, 9, 25)],
    })
    assert offsets == [4 * i for i in fields]
    words = list(struct.unpack(">120I", raw))
    for i, changes in fields.items():
        for shift, before, after in changes:
            assert (words[i] >> shift) & 31 == before
            words[i] ^= (before ^ after) << shift
    assert struct.pack(">120I", *words) == fitted
    assert len(refs) == 8 and refs == bindings
    pos = p.elf_slot_offset(elf, p.ENTRY, 480)
    retail = struct.unpack_from(">120I", rom, 0x14AE94)
    linked = tuple(p.bound_blob(fitted, bindings, syms))
    assert retail == linked == struct.unpack_from(">120I", elf, pos)
    (out / "original-target.bin").write_bytes(rom[0x14AE94:0x14B074])
    shutil.copyfile(obj, out / "selected-owner-v29.o")
    shutil.copyfile(C / target, out / "selected-v30-generated.o")


def native_checks():
    # Adapt only the mutation strings that referred to the old packed local.
    source = inspect.getsource(native.main)
    assert source.count("packed") == 4
    source = source.replace("packed", "*(s32 *)(record + 0x3C)")
    scope = vars(native).copy()
    exec(compile(source, native.__file__, "exec"), scope)
    scope["main"]()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        p.O = Path(folder)
        programs(p.O)
        shutil.copyfile(ROOT / p.SRC, p.O / "selected-source-v29.c")
        guest.main()
        caller.main()
        native_checks()
