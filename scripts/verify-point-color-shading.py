"""Check point shading against retail helpers, caller windows and SDK32 fixtures."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from tools.experiments import game_point_color_shade_1515e278_compile as owner
from tools.experiments.game_actor_classifier_candidates import sections
from tools.tests import game_point_color_shade_1515e278_guest as guest
from tools.tests import game_point_color_shade_1515e278_native as native

GAME = ROOT / "conker"
SOURCE = owner.SOURCE
NAME = owner.FN


def verify(folder):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and obj + ".compact " in line]
    raw = folder / "selected-owner.o"
    assert command[-2:] == [obj + ".compact", SOURCE]
    command[-2] = str(raw)
    subprocess.run(command, cwd=GAME, check=True)
    data, refs = owner.payload(raw, NAME)
    code, bindings = owner.payload(GAME / obj, NAME)
    assert len(data) == len(code) == 452 and len(refs) == len(bindings) == 8
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == NAME]
    offsets = [i for i in range(0, 452, 4)
               if data[i:i+4] != code[i:i+4] or refs.get(i) != bindings.get(i)]
    assert offsets == [136, 140] == [int(row["offset"], 0) for row in rows]
    for i, row in zip(offsets, rows):
        for key, blob, relocs in (("expected", data, refs), ("replacement", code, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", blob, i)[0]
            assert row[key + "_relocations"] == ":".join(relocs[i][0])
        other = offsets[1] if i == offsets[0] else offsets[0]
        assert data[i:i+4] == code[other:other+4] and refs[i] == bindings[other]

    # Supply the historical oracles with the current three streams.
    elf = GAME / "build/conker.us.elf"
    base, game = sections(elf)[".game"]
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: v[1] for _, n, v, _ in owner.symbol_rows(elf.read_bytes()) if n}

    def retail(addr, size):
        offset = addr - 0x15000000 + 0x2D4B0
        blob = rom[offset:offset+size]
        assert blob == game[addr-base:addr-base+size]
        return blob

    original = struct.unpack(">113I", retail(guest.ENTRY, 452))
    images = [original, tuple(owner.bound_blob(data, refs, symbols)),
              tuple(owner.bound_blob(code, bindings, symbols))]
    assert images[0] == images[2]

    def instructions(addr, count):
        words = struct.unpack(f">{count}I", retail(addr, count * 4))
        return dict(zip(range(addr, addr + count * 4, 4), words))

    for begin, end in ((0x1515D914, 0x1515E278), (0x1515E888, 0x1515EB84)):
        (folder / f"original-caller-func_{begin:X}.bin").write_bytes(retail(begin, end - begin))
    owner.O = folder
    guest.load = lambda: (images, instructions(guest.COLOR, 66), instructions(guest.QUERY, 61))
    source = (GAME / SOURCE).read_bytes()

    class Live:
        ROOT = GAME.parent
        MANIFEST = {"source": "conker/" + SOURCE}

        @staticmethod
        def installed():
            return (GAME / SOURCE).read_bytes() == source

        @classmethod
        def prepare(cls):
            assert cls.installed()

    guest.target_packet = native.target_packet = Live
    guest.main()
    native.main()


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
