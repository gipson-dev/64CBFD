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
    assert hashlib.sha256(code).hexdigest() == "8db05d1dd9749d61a00622e3001029d195b8ed6a8ada4df6a6ad86ebe9ed9f53"
    # The base and stride now agree without a t6/t7 exchange.
    order = list(range(1129))
    order[530:533] = [532, 530, 531]
    order[999:1099] = [*range(1000, 1097), 1098, 1097, 999]
    words = struct.unpack(">1129I", code)
    assert struct.pack(">1129I", *(words[j] for j in order)) == output
    assert {4*i: refs[4*j] for i, j in enumerate(order) if 4*j in refs} == bindings

    def ref(entries, pos):
        return ";".join(":".join(pair) for pair in entries.get(pos, [])) or "-"

    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    changed = [i for i in range(0, len(code), 4)
               if code[i:i+4] != output[i:i+4] or refs.get(i) != bindings.get(i)]
    assert len(rows) == 102 and [int(r["offset"], 0) for r in rows] == changed
    for i, row in zip(changed, rows):
        assert row["omit"] == "false" and not row["insert_after"]
        for key, data, entries in (("expected", code, refs), ("replacement", output, bindings)):
            assert int(row[key], 0) == struct.unpack_from(">I", data, i)[0]
            assert row[key + "_relocations"] == ref(entries, i)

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
