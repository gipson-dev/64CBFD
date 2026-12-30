"""Verify chapter settings save code, jump targets, caller and native behavior."""
import csv
from pathlib import Path
import re
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, bind_literal_base, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments import game_menu_record_submit_guard_match as match
from tools.tests.test_game_menu_record_submit_guard_match import MenuRecordSubmitGuardMatchTests
from tools.tests import game_menu_record_submit_native as native
from tools.tests import game_menu_record_submit_oracle as oracle

OBJ = "build/src/game/generated_20AE20.c.o"
UNIT = "chapter_settings_save"
TABLE = "jtbl_800AB9BC"


def replay(raw, fitted, source, linked, tmp):
    code, refs = payload(raw, match.FUNCTION)
    assert len(code) == 236 and len(refs) == 11
    assert (code, bind_literal_base(refs, TABLE)) == payload(fitted, match.FUNCTION)
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = linked.read_bytes()
    pos = elf_slot_offset(elf, match.ENTRY, 236)
    assert elf[pos:pos + 236] == rom[match.ROM:match.ROM + 236]
    pos = elf_slot_offset(elf, oracle.JUMP_TABLE, 40)
    assert elf[pos:pos + 40] == rom[0x25047C:0x2504A4] == struct.pack(">10I", *oracle.TARGETS)

    # IDO emits ten offsets relative to .text. Each needs one R_MIPS_32.
    relocs = subprocess.check_output(
        ["mips-linux-gnu-objdump", "-r", "-j", ".rodata", raw], text=True)
    rows = re.findall(r"^([0-9a-f]+)\s+(R_MIPS_\w+)\s+(\S+)", relocs, re.M)
    assert rows == [(f"{4*i:08x}", "R_MIPS_32", ".text") for i in range(10)]
    pool = tmp / "table.bin"
    subprocess.run(["mips-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata",
                    raw, pool], check=True)
    offsets = struct.unpack_from(">10I", pool.read_bytes())
    assert tuple(match.ENTRY + x for x in offsets) == oracle.TARGETS

    jal = 0x0C000000 | ((match.ENTRY >> 2) & 0x03FFFFFF)
    assert struct.unpack_from(">3I", rom, 0x20DF64) == (0x11200003, 0, jal)
    assert [i*4 for i, (w,) in enumerate(struct.iter_unpack(">I", rom)) if w == jal] == [0x20DF6C]
    words = MenuRecordSubmitGuardMatchTests.relocated(code, bind_literal_base(refs, TABLE), match.SYMBOLS)
    assert words == struct.unpack_from(">59I", rom, match.ROM)
    report = oracle.qualify([words, struct.unpack_from(">59I", rom, match.ROM),
                             struct.unpack_from(">59I", elf, elf_slot_offset(elf, match.ENTRY, 236))])
    assert report["cases"] == 28 and report["covered_words"] == 59
    body = source.read_text()
    with patch.object(native, "selected_body", return_value=body[body.index("void func_151E2404("):]):
        tests = native.qualify(GAME.parent, tmp)
    assert len(tests) == 3 and all(t["controls"] == 7 and t["cases_per_variant"] == 168
                                   and t["UBSan"] for t in tests)
    print("Chapter settings save passed", report, "native profiles", len(tests))


if __name__ == "__main__":
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert all(row["function"] != match.FUNCTION for row in csv.DictReader(stream))
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    output = f"{OBJ}.{UNIT}.compact"
    command, = [part for line in plan.splitlines() for part in line.split(" && ")
                if f" -o {output} " in part]
    args = shlex.split(command)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        raw = tmp / "save.o"
        subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
        replay(raw, GAME / OBJ, GAME / args[-1], GAME / "build/conker.us.elf", tmp)
