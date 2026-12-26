"""Verify the live texture callback chain, including updates to the count."""
import json
import os
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler

OBJ = "build/src/game/generated_15F680.c.o"
NAME = "func_15133FD8"


def native(t, tmp):
    source = (GAME / t.SOURCE).read_text()
    body = '#include "callbacks-v24.h"\n'
    for entry in t.CALLBACKS:
        start = source.index(f"Gfx *func_{entry:X}(")
        body += source[start:source.index("\n}", start)+2] + "\n"
    (tmp / "callbacks-v24.h").write_text(t.HEADER)
    driver = tmp / "driver.c"
    driver.write_text(t.DRIVER)
    unit = tmp / "callbacks.c"
    exe = tmp / "native"
    for opt in ("-O0", "-O2", "-O3"):
        flags = t.native_command(opt) + ["-fstrict-aliasing", "-Werror=lto-type-mismatch"]
        if opt != "-O0":
            flags.append("-flto")
        for old, new, status in [
            ("", "", 0),
            ("cursor = next;", "(void)next;", 1),
            ("entries[index * 8 + 6]", "entries[index * 8 + 7]", 1),
            ("while (index < entries[0])", "u8 count = entries[0]; while (index < count)", 1),
        ]:
            unit.write_text(body.replace(old, new))
            subprocess.run(flags + [unit, driver, "-o", exe], cwd=GAME.parent, check=True)
            code = subprocess.run([exe], timeout=30).returncode
            assert code in ((1, 90) if status else (0,)), (opt, old, code)
    print("4608 callback runs including 1536 chains, nine mutation checks")


def verify(tmp):
    check_compiler({OBJ: [(NAME, 140, 1)]})
    # Supply the current ELF to the renderer fixture in a private baseline.
    manifest = GAME.parent / "tools/experiments/game_actor_display_renderer_15132b80_match_manifest.json"
    folder = tmp / json.loads(manifest.read_text())["build"] / "baseline/conker/build"
    folder.mkdir(parents=True)
    image = GAME / "build/conker.us.elf"
    (folder / image.name).symlink_to(image)
    os.environ["CBFD_CONSUMER_ROOT"] = str(tmp)
    os.environ["CBFD_ACTOR_DISPLAY_15132B80_OUT"] = str(tmp)
    from tools.tests import game_actor_display_renderer_15132b80_match_callbacks as t

    elf = image.read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    entry = t.CALLBACKS[2]
    for address, size, offset in ((entry, 152, 0x161488), (t.TABLE, 12, 0x22E464)):
        at = t.elf_slot_offset(elf, address, size)
        assert elf[at:at+size] == rom[offset:offset+size]
    assert struct.unpack_from(">3I", rom, 0x22E464) == t.CALLBACKS
    words = tuple(t.bound_blob(*t.payload(GAME / OBJ, NAME), t.SYMBOLS))
    assert words + (0, 0, 0) == struct.unpack_from(">38I", rom, 0x161488)
    (tmp / "original-callback-table.bin").write_bytes(rom[0x22E464:0x22E470])
    native(t, tmp)
    visited = set()
    for seed in range(256):
        case, memory = t.initial(2, seed)
        expected, calls, result = t.reference_callback(memory, 2, seed)
        machine = t.CallbackMachine(words, case, 2, memory).run()
        assert machine.calls == calls and machine.r[2] == result
        assert t.public(machine.memory) == t.public(expected)
        assert machine.r[16:24] == machine.before[16:24]
        assert machine.r[28:] == machine.before[28:] and machine.f[20:] == machine.before_f[20:]
        visited.update(machine.visits)
    assert set(range(entry, entry+140, 4)) <= visited
    print("256 guest cases, 35 words reached, three padding words verified")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
