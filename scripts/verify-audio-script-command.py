"""Verify the unguarded audio script switch, its table and its indirect callers."""
import csv
import hashlib
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments import game_audio_command_dispatch_1509e730_recovery as recovery
from tools.tests import game_audio_command_dispatch_1509e730_callers as callers
from tools.tests import game_audio_command_dispatch_1509e730_guest as guest
from tools.tests import game_audio_command_dispatch_1509e730_native as native
from tools.tests.game_owner_pool import normalized_pools

NAME = "func_1509E730"
OWNER = "build/src/game/generated_CBAF0.c.o"


def verify(tmp):
    screen = tmp / "qualified-source-screen"
    screen.mkdir()
    obj = screen / "candidate.o"
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + OWNER + ".compact " in line]
    assert args[-3] == "-o"
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    code, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(code) == 368 and code == fitted and len(refs) == 17
    assert {i: [(kind, "jtbl_8009F3D0" if n == ".rodata" else n)
                for kind, n in items] for i, items in refs.items()} == bindings
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    offsets = (56, 128, 80, 148, 220, 104, 300)
    assert normalized_pools(obj)[".rodata"] == (
        bytes(32), tuple((4*i, NAME, dest) for i, dest in enumerate(offsets)))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    for address, offset, size in [(guest.ENTRY, 0xcbbe0, 368), (guest.TABLE, 0x243e90, 28),
                                  (0x800884d4, 0x22cf94, 60), (0x1509c0d8, 0xc9588, 72),
                                  (0x150ae12c, 0xdb5dc, 104)]:
        slot = elf_slot_offset(elf, address, size)
        assert elf[slot:slot+size] == rom[offset:offset+size], hex(address)
    assert struct.unpack_from(">I", rom, 0x22cfb8)[0] == guest.ENTRY
    retail = struct.unpack_from(">92I", rom, 0xcbbe0)
    table = struct.unpack_from(">7I", rom, 0x243e90)
    direct = guest.program(obj)
    assert direct == (retail, table)
    for count, case in enumerate(guest.corpus(), 1):
        guest.compare({"retail": (retail, table), "direct": direct}, case)
    assert count == 7446
    print("92 direct words, 7 destinations, 7446 guest cases")

    # Run the archived caller harness against the current object. Its third
    # stream is the linked ELF in place of the obsolete word permutation.
    def program(path, normalized=False):
        assert path == obj
        if not normalized:
            return direct
        return tuple(struct.unpack_from(fmt, elf, elf_slot_offset(elf, address, size))
                     for fmt, address, size in [(">92I", guest.ENTRY, 368), (">7I", guest.TABLE, 28)])

    (tmp / "baseline").mkdir()
    (tmp / "baseline/fingerprints.json").write_text(json.dumps({"inputs": recovery.SPEC["inputs"]}))
    inputs = {}
    for name in ("conker/asm/DAFA0.s", "conker/asm/nonmatchings/game_C8950/func_1509BFB0.s",
                 "conker/asm/data/22BEF0.rodata.s"):
        data = (GAME.parent / name).read_bytes()
        dest = tmp / "caller-baseline" / name
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)
        inputs[name] = hashlib.sha256(data).hexdigest()
    (tmp / "extra-inputs.json").write_text(json.dumps(inputs))
    with patch.object(callers, "out", tmp), patch.object(guest, "program", program):
        report = callers.run()
        assert [w["cases_per_stream"] for w in report["windows"].values()] == [432, 432]

    source = (GAME / args[-1]).read_text()
    (screen / "selected-owner.c").write_text(source)
    (tmp / "source-reconstruction.json").write_text(json.dumps({
        "complete_source_sha256": hashlib.sha256(source.encode()).hexdigest()}))
    with patch.object(native, "out", tmp):
        report = native.run()
        assert len(report["valid"]) == 3 and len(report["rejected"]) == 6


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require Python assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
