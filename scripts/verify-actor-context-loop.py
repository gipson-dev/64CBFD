"""Verify actor context scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from types import SimpleNamespace

from verify_ido_slots import GAME, payload
from tools.tests import game_actor_context_1504add0_oracle as guest
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_1504ADD0"
SOURCE = "src/game_77AD0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 292 and len(refs) == len(bindings) == 16
    assert hashlib.sha256(code).hexdigest() == "6cc3637c3b3b372cf5a75655fc2ea2eff846f9f1164dbf9fb4e5d27428a5a3c0"

    # Preserve the 88-byte frame and the direct load of actor ID 0x28.
    assert code[:4] == output[:4] == bytes.fromhex("27bdffa8")
    assert code[104:108] == output[104:108] == bytes.fromhex("241e0028")
    # Both streams place the six-byte input at the caller's sp - 16.
    assert code[156:160] == bytes.fromhex("27b20048")
    assert output[112:116] == bytes.fromhex("27b30048")

    # After the dispatch call the loop increments the slot directly.
    assert code[232:236] == output[232:236] == bytes.fromhex("26100001")

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 37 and [int(r["offset"], 0) for r in rows] == changed
    for pos, row in zip(changed, rows):
        assert not row["insert_after_relocations"] and not row["insert_after"] and row["omit"] == "false"
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, pos)[0]
            assert row[key + "_relocations"] == ref(entries, pos)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x1504ADD0
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x78280:0x783A4]
    assert elf[pos:pos+292] == retail
    truth = struct.unpack(">73I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    caller = elf_slot_offset(elf, 0x15019218, 16)
    assert elf[caller:caller+16] == rom[0x466C8:0x466D8]
    assert struct.unpack_from(">I", elf, caller)[0] == 0x0C000000 | ((symbols[NAME] >> 2) & 0x03ffffff)
    text = source.read_text()
    start = text.index("void " + NAME + "(void) {")
    body = text[start:text.index("\n}", start) + 2]
    core = SimpleNamespace(ROOT=GAME.parent, SELECTED=body, bound_blob=bound_blob)
    programs = dict(raw=code, refs=refs, normal=output, normal_refs=bindings, retail_words=truth)
    print(guest.guest(core, programs), flush=True)
    print(guest.connected(core, programs), flush=True)
    print(guest.native(core, folder), flush=True)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    pre, = [shlex.split(line.split(" > ")[0]) for line in plan if line.endswith(" > build/" + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        folder = Path(tmp)
        processed = folder / "context.c"
        raw = folder / "context.o"
        processed.write_bytes(subprocess.check_output(pre, cwd=GAME))
        subprocess.run([*cmd[:-2], raw, processed], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, folder)
