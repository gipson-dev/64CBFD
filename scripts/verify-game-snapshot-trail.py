"""Verify trail RNG order, both exposed vectors and all 18 submission arguments."""
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_snapshot_trail_151b0050_match as trail
from tools.experiments import game_strip_update_151ad174_private_recovery as strip
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

SOURCE = "src/game/generated_1DD500.c"
NAME = "func_151B0050"


def verify(tmp):
    # Bind the historical models to the current ELF and ROM before importing them.
    from tools.tests import game_snapshot_trail_151b0050_caller as caller
    from tools.tests import game_snapshot_trail_151b0050_native as native
    from tools.tests import game_snapshot_trail_151b0050_oracle as guest

    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "trail.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert NAME not in (GAME / "retail_word_patches.us.csv").read_text()
    code, refs = payload(raw, NAME)
    assert len(code) == 360 and len(refs) == 18
    fitted, bindings = payload(GAME / obj, NAME)
    assert (code, refs) == (fitted, bindings)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}

    def retail(address, size):
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return rom[offset:offset+size]

    original = list(struct.unpack(">90I", retail(guest.ENTRY, 360)))
    direct = list(bound_blob(code, refs, symbols))
    production = list(bound_blob(fitted, bindings, symbols))
    assert direct == production == original
    retail(caller.START, 64)
    pos = elf_slot_offset(elf, 0x8008AA00 + 21*4, 4)
    assert elf[pos:pos+4] == struct.pack(">I", guest.ENTRY)
    with patch.object(guest, "p", tmp):
        print(guest.main(original, direct, production))
        print(caller.run([original, direct]))

    source = (GAME / SOURCE).read_text()
    start = source.index("s32 func_151B0050(s32 kind,")
    body = source[start:source.index("\n}", start) + 2]
    with patch.dict(trail.PIN, body=body), patch.object(native, "p", tmp):
        native.main()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory, \
            patch.object(trail, "FROZEN", GAME.parent), patch.object(strip, "FROZEN", GAME.parent):
        verify(Path(directory))
