"""Verify the Game radial burst and owner lookup without scheduling guards."""
import csv
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_owner_record_lookup_native as native
from tools.tests import game_owner_record_lookup_oracle as guest
from tools.tests.test_game_projected_packet_draw import native_command


def owner_checks(tmp, source, words, rom):
    symbols = guest.symbols()
    cases = list(guest.cases())
    for case in cases:
        initial = guest.fixture(case, symbols, guest.ENTRY)
        expected = guest.reference(initial, case, symbols)
        actual = guest.Oracle(words, initial, case, s=symbols, entry=guest.ENTRY,
                              connected=guest.helper_code(rom, case, symbols)).run()
        assert guest.public(actual.memory, case) == guest.public(expected["memory"], case)
        assert (actual.calls, actual.packets, actual.r[2]) == (
            expected["calls"], expected["packets"], expected["value"]), case

    text, _, count = native.program()
    start = source.index("void *func_1518BA90(")
    body = source[start:source.index("\n}", start) + 2]
    assert text.count(native.c.SELECTED) == 1
    path = tmp / "owner.c"
    path.write_text(text.replace(native.c.SELECTED, body))
    exe = tmp / "owner"
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run([*native_command(opt), "-Wno-switch-outside-range", "-mstackrealign",
                        "-fno-strict-aliasing", path, "-o", exe], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print("Owner cases", len(cases), "guest,", count, "per native profile")


def verify(tmp):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guarded = {row["function"] for row in csv.DictReader(stream)}
    for unit, name, size, count, pool in [
        ("10C170", "func_150DF4B8", 860, 35, "D_800A0F04"),
        ("1B8F40", "func_1518BA90", 356, 13, "jtbl_800A7410"),
    ]:
        obj = f"build/src/game/generated_{unit}.c.o"
        plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
        cmd = next(shlex.split(line) for line in plan.splitlines()
                   if "/cc -c " in line and f" -o {obj}.compact " in line)
        raw = tmp / "raw.o"
        subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
        code, refs = payload(raw, name)
        assert name not in guarded and len(code) == size and len(refs) == count
        bindings = {i: [(kind, pool if sym == ".rodata" else sym) for kind, sym in rows]
                    for i, rows in refs.items()}
        assert (code, bindings) == payload(GAME / obj, name)
        address = int(name[5:], 16)
        at = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        words = bound_blob(code, bindings, symbols)
        assert struct.pack(f">{size // 4}I", *words) == elf[at:at+size] == rom[offset:offset+size]
        print(name, size, "bytes", count, "bindings")
        if address == guest.ENTRY:
            owner_checks(tmp, (GAME / cmd[-1]).read_text(), words, rom)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
