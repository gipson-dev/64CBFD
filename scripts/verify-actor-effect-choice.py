"""Verify the actor effect selector against the retail ID list and connected services."""

import runpy
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME

from tools.tests import game_actor_choice_15146970_oracle as guest
from tools.tests.test_game_projected_packet_draw import native_command


def main():
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    data = sections[".game_data"][1]
    assert data == rom[0x2275E0:0x255880]
    ids = struct.unpack_from(">5I", data, guest.CHOICES - 0x80082B20)
    assert ids == guest.IDS
    words = list(
        struct.unpack_from(">74I", sections[".game"][1], guest.ENTRY - 0x15000000)
    )
    assert words == list(struct.unpack_from(">74I", rom, 0x173E20))
    count = 0
    for case in guest.cases():
        initial = guest.fixture(case)
        expected = guest.reference(initial, case)
        m = guest.Oracle(words, initial, case)
        regs, floats = m.r[:], m.f[:]
        m.run()
        assert (guest.public(m.memory, case), m.semantic_calls, m.r[2]) == expected, (
            case
        )
        assert m.r[16:24] == regs[16:24] and m.f[20:] == floats[20:]
        assert (m.r[29], m.r[31]) == (regs[29], regs[31])
        count += 1
    print(count, "guest actor choices")
    s = (GAME / "src/game/generated_173D40.c").read_text()
    a = s.index("s32 func_15146970(s32 kind")
    body = s[a : s.index("\n}", a) + 2]
    table = (
        'const int actorEffectIds[5] __asm__("D_800A56D0") = {'
        + ",".join(map(str, ids))
        + "};\n"
    )
    src = table + guest.native_harness(body)
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        exe = Path(tmp) / "test"

        def run(code, opt):
            subprocess.run(
                native_command(opt) + ["-x", "c", "-", "-o", exe],
                input=code,
                text=True,
                check=True,
            )
            return subprocess.run([exe]).returncode

        for opt in ["-O0", "-O2", "-O3"]:
            assert run(src, opt) == 0
        for old, new in [
            ("D_800BE9F0 == 4", "D_800BE9F0 == 3"),
            ("5, choices.ids", "4, choices.ids"),
            ("/ 0x32C", "/ 0x330"),
            (str(ids[2]), str(ids[2] + 1)),
        ]:
            assert old in src and run(src.replace(old, new, 1), "-O2") == 1
    print(len(guest.native_cases()), "native cases per profile, four controls")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    main()
