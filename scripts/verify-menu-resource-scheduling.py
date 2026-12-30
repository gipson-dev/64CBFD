"""Check the installed menu initializer under the production compiler profile."""
import csv
import os
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
C = ROOT / "conker"
ELF = C / "build/conker.us.elf"
os.environ["CBFD_MENU_RESOURCE_SYMBOL_ELF"] = str(ELF)

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments import game_menu_resource_init_151edf4c_match as packet
from tools.tests import game_menu_resource_init_151edf4c_models as models
from tools.tests import game_menu_resource_init_151edf4c_native as native
from tools.tests import game_menu_resource_init_151edf4c_caller as caller
from tools.tests import game_menu_resource_init_151edf4c_faults as faults


def verify(out):
    packet.O = out
    owner = ROOT / packet.SRC
    target = "build/" + owner.relative_to(C).as_posix() + ".o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=C, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if line.startswith("../ido/") and target + ".compact " in line]
    raw = out / "selected-owner.o"
    cmd[cmd.index(target + ".compact")] = str(raw)
    subprocess.run(cmd, cwd=C, check=True)
    fitted = out / "selected-generated.o"
    fitted.write_bytes((C / target).read_bytes())
    (out / "selected-source.c").write_bytes(owner.read_bytes())
    rom = (C / "conker.us.bin").read_bytes()
    original = rom[0x21B3FC:0x21B634]
    (out / "original-target.bin").write_bytes(original)
    elf = ELF.read_bytes()
    pos = elf_slot_offset(elf, packet.ENTRY, len(original))
    assert elf[pos:pos + len(original)] == original

    with (C / "retail_word_patches.us.csv").open() as f:
        guards = [r for r in csv.DictReader(f) if r["function"] == packet.FN]
    indices = [35, 41, 89, 90, 91, 92, 104, 106, 107]
    assert [int(r["offset"], 0) for r in guards] == [4 * i for i in indices]
    before, after = [packet.payload(o, packet.FN) for o in (raw, fitted)]
    assert len(before[0]) == len(after[0]) == 568
    for row in guards:
        off = int(row["offset"], 0)
        for (data, refs), key in ((before, "expected"), (after, "replacement")):
            assert struct.unpack_from(">I", data, off)[0] == int(row[key], 0)
            ref = row[key + "_relocations"]
            assert refs.get(off, []) == ([] if ref == "-" else [tuple(ref.split(":"))])
    retail, direct, linked = models.streams()
    assert retail == linked
    # KSEG0 high/low bindings resolve to the same fixed address components.
    assert [i for i in range(142) if direct[i] != retail[i]] == [41, 104, 106, 107]
    # The command word is read through t9, updated in v0 and stored through v1.
    # Both header pointers must now use the retail registers directly.
    assert tuple(direct[104:108:2]) == (0x8C790000, 0x033E1025)
    assert before[0][124*4:129*4] == after[0][124*4:129*4]
    for suite in (models, caller, faults, native):
        suite.main()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
