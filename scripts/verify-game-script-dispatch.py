"""Verify the direct IDO script-node dispatcher using Note 2758's execution fixtures."""
import hashlib
import itertools
import json
import shlex
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments import game_script_node_dispatch_1509ba04_packet as packet
from tools.experiments.game_script_node_dispatch_1509ba04_programs import ENTRY, SYMBOLS
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_script_node_dispatch_1509ba04_reference as guest
from tools.tests import game_script_node_dispatch_1509ba04_native as native
from tools.tests import game_script_node_dispatch_1509ba04_faults as faults
from tools.tests.test_game_character_effect_pair import WindowCode, WindowBoundary

SOURCE = "src/game_C8950.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_1509BA04"


def callers(retail, words):
    count = 0
    for site, force in ((0x15017800, 1), (0x150178FC, 0), (0x15019144, 0)):
        window = struct.unpack(">2I", retail(site, 8))
        assert window[0] == (0x0C000000 | ((ENTRY >> 2) & 0x3FFFFFF))
        for phase, dirty, pattern, effect in itertools.product((0, 8), (0, 255), range(8), (0, 3, 8, 32)):
            case = guest.Case(count=4, force=force, dirty=dirty, pattern=pattern, active=pattern % 4,
                              effects=effect, phase=phase, connected=True)
            initial = guest.fixture(case)
            want = guest.reference(initial, case)
            code = dict(zip(range(ENTRY, ENTRY+412, 4), words))
            code[site+8] = 0
            model = guest.Oracle(window, case, memory=initial, entry=site, arguments=(force,), connected=code)
            model.code = WindowCode(model.code, model)
            model.code.ends = (site+8,)
            try:
                model.run()
                raise AssertionError("Missing caller continuation")
            except WindowBoundary:
                pass
            assert model.calls == [(ENTRY, (force,))] + want["calls"]
            assert model.call_observations[1:] == want["observations"]
            assert guest.public(model.memory, case) == want["public"]
            count += 1
    print(count, "caller cases", flush=True)


def verify(out):
    check_compiler({OBJ: [(NAME, 412, 18)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cc = shlex.split(next(line for line in plan.splitlines() if "/cc -c " in line and f" -o {OBJ}.compact " in line))
    raw = out / "raw.o"
    subprocess.run([*cc[:-2], raw, SOURCE], cwd=GAME, check=True)
    shutil.copyfile(GAME / SOURCE, out / "selected-source.c")
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def retail(addr, size):
        offset = addr - 0x15000000 + 0x2D4B0
        at = elf_slot_offset(elf, addr, size)
        data = rom[offset:offset+size]
        assert data == elf[at:at+size]
        return data

    truth = list(struct.unpack(">103I", retail(ENTRY, 412)))
    direct, fitted = [bound_blob(*payload(p, NAME), SYMBOLS) for p in (raw, GAME / OBJ)]
    assert truth == direct == fitted
    helpers = []
    for addr, size in ((0x1509C228, 124), (0x1509B764, 172)):
        name = f"func_{addr:08X}-original.bin"
        data = retail(addr, size)
        digest = hashlib.sha256(data).hexdigest()
        assert digest == packet.MANIFEST["private_artifacts"][name]
        (out / name).write_bytes(data)
        helpers.append(dict(entry=addr, file=name, sha256=digest))
    (out / "original-helpers.json").write_text(json.dumps(helpers))

    # Pin the current inputs in place of the historical placeholder/guard build.
    def verify_inputs():
        assert (out / "selected-source.c").read_bytes() == (GAME / SOURCE).read_bytes()
        assert payload(raw, NAME) == payload(GAME / OBJ, NAME)
        assert hashlib.sha256(rom).hexdigest() == packet.MANIFEST["inputs"]["conker/conker.us.bin"]

    guest.O = faults.O = native.O = out
    with patch.object(packet, "prepare", verify_inputs), \
            patch.object(guest, "streams", return_value=(truth, direct, fitted)), \
            patch.object(faults, "streams", return_value=(truth, direct, fitted)):
        guest.main()
        callers(retail, direct)
        faults.main()
        native.main()


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        tempfile.tempdir = tmp
        verify(Path(tmp))
