"""Replay actor sound checks using the live source, object, ELF and US image."""
import contextlib
import io
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15138120"
SOURCE = "src/game_161520.c"


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "actor.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    assert NAME not in (GAME / "retail_word_patches.us.csv").read_text()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}

    def retail(address, size):
        offset = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, size)
        data = rom[offset:offset+size]
        assert elf[pos:pos+size] == data
        return struct.unpack(f">{size // 4}I", data)

    words = retail(0x15138120, 448)
    streams = [("retail", words)]
    for label, path in [("raw", raw), ("fitted", GAME / obj)]:
        code, refs = payload(path, NAME)
        assert len(code) == 448 and len(refs) == 10
        assert (code, refs) == payload(raw, NAME)
        linked = tuple(bound_blob(code, refs, symbols))
        assert linked == words
        streams.append((label, linked))

    # Supply current paths to the historical fixtures instead of replaying
    # their old candidate build and two-guard manifest.
    live = SimpleNamespace(R=GAME.parent, B=GAME.parent, O=tmp, FN=NAME, LIVE=True,
                           MANIFEST={"source": "conker/" + SOURCE})
    with patch.dict(sys.modules, {"tools.experiments.game_actor_effect_sound_15138120_compile": live}):
        from tools.tests import game_actor_effect_sound_15138120_guest as guest
        from tools.tests import game_actor_effect_sound_15138120_native as native
        from tools.experiments import game_actor_effect_sound_15138120_abi as abi

        original_words = abi.words

        def checked_words(text, fn):
            rows = original_words(text, fn)
            assert tuple(row[2] for row in rows) == retail(rows[0][1], len(rows) * 4)
            return rows

        with patch.object(guest, "streams", return_value=streams), patch.object(abi, "words", checked_words):
            with contextlib.redirect_stdout(io.StringIO()):
                results = guest.main()
                host = native.main()
        print(NAME, results["cases"], results["coverage_words"], results["original_caller_window_executions"],
              results["fired_fault_prefix_executions"], host["cases"], host["negative_controls"])


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
