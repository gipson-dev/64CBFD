"""Verify the animated packet renderer against a fresh IDO build and retail."""
import csv
import json
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_animated_packet_renderer_guest as guest
from tools.tests import game_animated_packet_renderer_native as native
from tools.tests import game_animated_packet_renderer_window as window

SOURCE = "src/game_1944C0.c"
NAME = "func_15167C58"


def verify(tmp):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {obj}.compact " in line]
    raw = tmp / "candidate.o"
    subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == len(fitted) == 300 and refs == bindings and len(refs) == 5
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changes = [i for i in range(0, 300, 4) if code[i:i+4] != fitted[i:i+4]]
    assert len(changes) == 39 and changes == [int(r["offset"], 0) for r in rows]
    for i, row in zip(changes, rows):
        assert i not in refs and row["omit"] == "false" and not row["insert_after"]
        before, after = (struct.unpack_from(">I", block, i)[0] for block in (code, fitted))
        assert (before, after) == (int(row["expected"], 0), int(row["replacement"], 0))
        # Only the three GPR fields can differ. Keep immediates and opcodes intact.
        mask = 0x03FFF800 if not (before >> 26) else 0x03FF0000
        assert not (before ^ after) & ~mask
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    pos = elf_slot_offset(elf, guest.ENTRY, 300)
    with (GAME / "conker.us.bin").open("rb") as rom:
        rom.seek(0x195108)
        assert rom.read(300) == elf[pos:pos+300] == struct.pack(">75I", *bound_blob(fitted, bindings, symbols))

    # The original fixtures expect a candidate directory. Keep the historical
    # evidence intact and supply only the freshly compiled object and source.
    (tmp / "candidate_source.c").write_bytes((GAME / SOURCE).read_bytes())
    with patch.object(guest, "out", tmp), patch.object(native, "out", tmp):
        cases = guest.cases()
        cases.extend(guest.Case(0, 0, mode, 0, 0) for mode in range(256)
                     if mode not in (0, 0x7F, 0x80, 0xFF))
        with patch.object(guest, "cases", return_value=cases):
            report = guest.main()
        assert report["cases"] == 492
        # The signed mode byte can never equal positive 255.
        assert report["unvisited_words"] == [hex(guest.ENTRY + i*4) for i in (51, 52, 53)]
        assert window.main()["cases"] == 240
        native.main()
    profiles = json.loads((tmp / "native_screen.json").read_text())["profiles"]
    assert set(profiles) == {"-O0", "-O2", "-O3"}
    for report in profiles.values():
        assert report["cases"] == 40 and report["negative_controls"] == 10
    print("39 register-only guards, 492 guest cases, 240 caller cases and three native profiles passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
