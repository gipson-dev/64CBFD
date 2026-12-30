"""Verify the menu orbit camera schedule and execute its US caller."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_orbit_151e6c1c_guest as guest
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_151E6C1C"
SOURCE = "src/game/generated_20AE20.c"
OBJECT = "build/" + SOURCE + ".o"
CALLER = 0x1512A360


def verify(source, compact, fitted, ledger):
    code, refs = payload(compact, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 4516 and len(refs) == len(bindings) == 108
    assert hashlib.sha256(code).hexdigest() == "9efe90424c35ae6ae0011876dfa45fcd919275ea87ed693c35fc385be438a468"
    assert code == output and refs == bindings
    with ledger.open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}

    def bind(blob, relocations):
        return struct.pack(">1129I", *bound_blob(blob, relocations, symbols, elf_order=True))

    def linked(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        start = addr - 0x15000000 + 0x2D4B0
        assert elf[pos:pos+size] == guest.rom[start:start+size]
        return elf[pos:pos+size]

    assert bind(output, bindings) == linked(guest.pc, len(code)) == guest.slot
    wrapper = linked(CALLER, 36)
    assert struct.unpack_from(">II", wrapper, 12) == (0x0C000000 | ((guest.pc >> 2) & 0x3FFFFFF), 0x90A4023D)

    # Enter the real wrapper with a synthetic owner. Its jal delay slot reads
    # the player byte, and its epilogue returns to the fixture stop address.
    original_start = guest.Uc.emu_start

    def through_caller(cpu, begin, end, **kwargs):
        assert begin == guest.pc
        cpu.mem_write(CALLER, wrapper)
        cpu.mem_write(0x18023D, bytes([cpu.reg_read(guest.UC_MIPS_REG_A0)]))
        cpu.reg_write(guest.UC_MIPS_REG_A0, 0x80180000)
        original_start(cpu, CALLER, end, **kwargs)

    retail, visited = guest.vm(guest.slot)
    candidate, _ = guest.vm(bind(code, refs))
    seen = set()
    cases = list(guest.cases())
    with patch.object(guest.Uc, "emu_start", through_caller):
        for index, case in enumerate(cases):
            expected = retail(case)
            assert expected == candidate(case), index
            seen.update(expected[0])
    assert set(guest.calls) <= seen and len(cases) == 512
    print(len(cases), "paired caller cases,", len(visited), "retail block starts")
    subprocess.run([sys.executable, "-B", "-m", "tools.experiments.game_orbit_151e6c1c_native",
                    source], cwd=GAME.parent, check=True)


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "orbit.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(GAME / SOURCE, raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
