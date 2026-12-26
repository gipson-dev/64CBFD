"""Verify the live ring sprite callback, its caller and the native packet layout."""
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_ring_sprite_150c9dc4_callers as caller
from tools.tests import game_ring_sprite_150c9dc4_guest as guest
from tools.tests import game_ring_sprite_150c9dc4_native as native
from tools.tests.test_game_projected_packet_draw import native_command

TARGETS = {"build/src/game/generated_F5800.c.o": [("func_150C9DC4", 696, 30)]}


def connected(rom, words):
    window = list(struct.unpack_from(">11I", rom, 0xF6168))
    code = dict(zip(range(guest.ENTRY, guest.ENTRY+696, 4), words))
    assert struct.unpack_from(">I", rom, 0x22D31C)[0] == guest.ENTRY
    for phase, angle, mode, result in product((0, 8), (0, 127, 128, 255), (0, 7, 15), (0, 1)):
        case = guest.Case(phase=phase, angle=0xABCDEF00 | angle, mode=mode, outcome=result,
                          point_override=guest.STACK+phase+0x74)
        memory = guest.fixture(case)
        guest.put(memory, guest.OWNER+0x3C, 1, 1)
        guest.put(memory, caller.TABLE, guest.ENTRY)
        model = guest.Oracle(window, case, entry=caller.WINDOW, memory=dict(memory),
                             arguments=(), connected=code)
        model.r[16], model.r[17] = guest.OWNER, case.angle
        model.r[23], model.r[30] = guest.point(case), caller.TABLE-4
        model.f[20], model.f[2] = case.unused_sine, case.unused_cosine
        model.before, model.before_f = model.r[:], model.f[:]
        wanted, calls, observations, fcsr = guest.reference(memory, case)
        caller.run(model)
        args = (guest.OWNER, guest.point(case), angle, case.unused_sine, case.unused_cosine)
        assert model.calls == [(guest.ENTRY, args), *calls]
        assert guest.public(model.memory, case) == guest.public(wanted, case)
        assert model.observations == observations and model.fcsr == fcsr
        assert model.r[29] == guest.STACK+phase and model.r[16:24] == model.before[16:24]
        assert model.r[30] == model.before[30] and model.f[20:] == model.before_f[20:]


def check_native(tmp):
    source = (GAME / "src/game/generated_F5800.c").read_text()
    # Reuse the oracle's vectors with the current callback and owner declarations.
    with patch.dict(native.p.MANIFEST, selected_source=source):
        text, count = native.generate()
    exe = tmp / "sprite"

    def run(opt, code):
        cmd = native_command(opt) + ["-frounding-math", "-fno-builtin", "-x", "c", "-", "-o", exe]
        subprocess.run(cmd, input=code.encode(), cwd=GAME.parent, check=True)
        return subprocess.run([exe], timeout=20).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(opt, text) == 0
    for old, new in [("LIFETIME_COUNT = 41", "LIFETIME_COUNT = 40"), ("MIN_LIFETIME = 40", "MIN_LIFETIME = 41"),
                     ("packet.field50 = 0x29E8", "packet.field50 = 0x29E9")]:
        assert run("-O2", text.replace(old, new)) == 42
    print(count, "native cases per profile and three negative controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    check_compiler(TARGETS)
    rom = (GAME / "conker.us.bin").read_bytes()
    linked = (GAME / "build/conker.us.bin").read_bytes()
    for start, size in [(0xF6168, 44), (0xF7274, 696), (0x22D31C, 4)]:
        assert linked[start:start+size] == rom[start:start+size]
    words = list(struct.unpack_from(">174I", linked, 0xF7274))
    cases = guest.cases()
    for case in cases:
        guest.check(words, case)
    connected(rom, words)
    print(len(cases), "direct cases and 48 caller cases")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        check_native(Path(folder))
