"""Check the installed EEPROM settings writer against synthetic pages only."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_settings_packet_write_oracle as oracle

GAME = ROOT / "conker"
OWNER = "build/src/game_33990.c.o"
NAME = oracle.F


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "writer.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(raw) == len(fitted) == 236 and refs == bindings and len(refs) == 15
    with (GAME / "retail_word_patches.us.csv").open() as table:
        rows = [r for r in csv.DictReader(table) if r["function"] == NAME]
    # IDO starts two bytes later and stores at -1 after advancing the cursor.
    pair = {0x1C: (0x24420002, 0x24420000), 0x34: (0xA04EFFFF, 0xA04E0001)}
    assert len(rows) == 2
    assert {int(r["offset"], 0): (int(r["expected"], 0), int(r["replacement"], 0))
            for r in rows} == pair
    assert {i: (x, y) for i, x, y in zip(range(0, 236, 4), struct.unpack(">59I", raw),
            struct.unpack(">59I", fitted)) if x != y} == pair

    image = GAME / "conker.us.bin"
    rom = image.read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert all(syms[n] == address for n, address in oracle.SYMS.items())
    for addr, offset, length in [(oracle.ENTRY, oracle.ROM, 236), (0x1501C6E4, 0x49B94, 24)]:
        pos = elf_slot_offset(elf, addr, length)
        assert elf[pos:pos+length] == rom[offset:offset+length]
    retail = list(struct.unpack_from(">59I", rom, oracle.ROM))
    assert bound_blob(fitted, bindings, syms) == retail

    def images(label, entry=oracle.ENTRY, s=oracle.SYMS):
        # Independently link both objects at each test address, including aliases.
        linked = oracle.linked(GAME / OWNER, label + "-fit", entry, s)
        compiled = oracle.linked(obj, label + "-raw", entry, s)
        assert compiled == bound_blob(raw, refs, s)
        assert linked == bound_blob(fitted, bindings, s)
        if s == oracle.SYMS:
            assert linked == retail
        return [linked, bound_blob(fitted, bindings, s)], compiled

    source = (GAME / cmd[-1]).read_text()
    start = source.index("/* Copy the settings payload")
    body = source[start:source.index("\n}", start) + 2]
    (tmp / "before-conker_conker.us.bin").symlink_to(image)
    headers = oracle.source.HEADERS.replace("D_800BE35A[28]", "D_800BE35A[126]").replace(
        "OSMesgQueue *, s32,", "OSMesgQueue *, u8,")
    stub = oracle.PREAMBLE.replace("OSMesgQueue *q,s32 address", "OSMesgQueue *q,u8 address")
    with patch.object(oracle, "o", tmp), patch.object(oracle, "images", images), \
            patch.object(oracle.source, "SELECTED", body), patch.object(oracle.source, "HEADERS", headers), \
            patch.object(oracle, "PREAMBLE", stub):
        guest = oracle.guest_suite()
        print("Guest", guest["cases"], "aliases", guest["aliases"], "cuts", guest["access_prefix_cases"])
        print("Caller", oracle.caller_suite()["cases"])
        native = oracle.native_suite()
        print("Native", native["positive_cases_each"], native["profiles"], "controls", native["effective_controls"])


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
