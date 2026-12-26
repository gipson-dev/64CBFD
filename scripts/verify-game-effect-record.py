"""Check IDO effect construction, both callers and the nested allocators."""
import contextlib
import io
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME
from tools.experiments import game_effect_record_151580b0_match as effect
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import (
    game_effect_record_151580b0_callers as callers,
    game_effect_record_151580b0_connected as connected,
    game_effect_record_151580b0_native as native,
    game_effect_record_151580b0_oracle as guest,
)

SOURCE = "src/game/generated_185560.c"


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "independent-selected.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert effect.NAME not in (GAME / "retail_word_patches.us.csv").read_text()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    code, refs = effect.payload(raw)
    fitted = effect.payload(GAME / obj)
    assert len(code) == 296 and len(refs) == 6 and (code, refs) == fitted
    direct = struct.pack(">74I", *effect.bound_blob(code, refs, symbols))
    for address, size in [(effect.ENTRY, 296), (callers.WRAPPER, 76), (callers.WINDOW, 60)]:
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+size] == rom[offset:offset+size]
    assert direct == rom[effect.ROM:effect.ROM+296]

    # The historical oracle's third run used a two-word normalization.
    # Supply the actual fitted object for that run after checking raw equality.
    def checked_fit(data, relocations):
        assert (data, relocations) == fitted
        return fitted

    (tmp / "selected-source.c").write_bytes((GAME / SOURCE).read_bytes())
    with patch.object(effect, "out", tmp), patch.object(effect, "normalize", checked_fit):
        # Historical reports contain fixed staging flags from the initial recovery.
        # Report only measurements from this execution.
        for suite in (guest, callers, connected, native):
            with contextlib.redirect_stdout(io.StringIO()):
                report = suite.main()
            if suite is guest:
                assert report["retail_words_visited"] == 74
            print(suite.__name__, {key: value for key, value in report.items()
                                   if key not in ("source_installed", "byte_exact")})
    print("Verified live constructor directly from IDO, fitted object, ELF and ROM")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
