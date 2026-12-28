"""Replay the IDO ring update, its retail coordinate limit and the slot-5 caller."""
import csv
import struct
import tempfile
import subprocess
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments import game_side_effect_update_1519f4f0_match as source
from tools.tests import game_side_effect_update_1519f4f0_oracle as guest
from tools.tests import game_side_effect_update_1519f4f0_callers as callers
from tools.tests import game_side_effect_update_1519f4f0_native as native
from tools.tests.game_side_effect_update_1519f4f0_proof import dominance

NAME = "func_1519F4F0"
OWNER = "build/src/game/generated_1CC440.c.o"
LIMIT = "D_800A8CF0"
original_fixture = guest.fixture


def retail_fixture(case):
    memory = original_fixture(case)
    guest.put(memory, guest.symbols()[LIMIT], guest.bits(20000.0))
    return memory


def boundaries(words):
    case = guest.Case(cap=2, tail=1, count=2, scale=0)
    for axis in (0, 4):
        for sign in (0, 0x80000000):
            for delta in (-1, 0, 1):
                memory = retail_fixture(case)
                guest.put(memory, guest.RECORDS + axis, sign | (0x469C4000 + delta))
                machine = guest.Machine(words, memory, case).run()
                assert len(machine.calls) == int(delta <= 0)


def verify(tmp):
    raw = compile_literal_slot(tmp, OWNER, "side_effect_ring", LIMIT, 20000., source.ENTRY, 768)
    assert raw == payload(GAME / OWNER, NAME) and len(raw[1]) == 9
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        assert all(row["function"] != NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    offset = callers.elf_slot_offset(elf, 0x800A8CF0, 4)
    assert guest.symbols()[LIMIT] == 0x800A8CF0
    assert elf[offset:offset+4] == rom[0x24D7B0:0x24D7B4] == struct.pack(">f", 20000.)
    words = list(callers.retail(source.ENTRY, 192))
    boundaries(words)
    streams = {"linked": words}
    with patch.object(guest, "fixture", retail_fixture):
        print("dispatcher", callers.parent(streams), "query", callers.queries(streams), flush=True)
        seen = set()
        for count, case in enumerate(guest.cases(), 1):
            seen.update(guest.check(words, case).visits)
        assert {pc - source.ENTRY for pc in seen if source.ENTRY <= pc < source.ENTRY + 768} == dominance(words)
        print("guest", count, "controls", guest.controls({"retail": words}), flush=True)

        # Keep the historical synthetic fixture intact. Use the real header and
        # retail initial value for the native comparison, including callback writes.
        body = (GAME / "src/game/side_effect_ring.c").read_text()
        body = body[body.index("s32 func_1519F4F0"):]
        header = (GAME / "include/game/side_effect_ring.h").read_text()
        declarations = header + "\ns32 func_15045800(f32 *, u16, f32, void *);\n"
        with patch.dict(source.PIN, source=body, declarations=declarations), patch.dict(
                native.ctor.PIN, declarations=""), patch.object(source, "OUT", tmp):
            edges = {guest.Case(cap=2, count=-1, tail=1, scale=0, pattern=i, kind=6):
                     (axis, sign | (0x469C4000 + delta))
                     for i, (axis, sign, delta) in enumerate(
                         [(axis, 0, delta) for axis in (0, 4) for delta in (-1, 0, 1)])}

            def native_fixture(case):
                memory = retail_fixture(case)
                if case in edges:
                    axis, value = edges[case]
                    guest.put(memory, guest.RECORDS + axis, value)
                return memory

            corpus = list(guest.cases()) + list(edges)
            with patch.object(guest, "cases", return_value=corpus), patch.object(
                    guest, "fixture", native_fixture):
                text, n = native.source()
            assert text.count("D_800A8CF0=100000.f;") == 1
            text = text.replace("D_800A8CF0=100000.f;", "D_800A8CF0=20000.f;")
            with patch.object(native, "source", return_value=(text, n)):
                native.main()
            wrong = tmp / "wrong-limit.c"
            wrong.write_text(text.replace("20000.0f", "100000.0f"))
            exe = tmp / "wrong-limit"
            subprocess.run(native.native_command("-O2") + [
                "-mstackrealign", "-o", str(exe), str(wrong)], check=True)
            assert subprocess.run([str(exe)]).returncode in (151, 152, 153)
            print("Rejected synthetic limit in native C")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
