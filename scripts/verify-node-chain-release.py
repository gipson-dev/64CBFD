"""Check direct release-chain compilation and replay the retail callback tests."""
import json
import re
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments import game_node_chain_release_match as source
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_node_chain_release_oracle as oracle


def main(temp):
    unit = "src/game_1FFF60.c"
    obj = "build/" + unit + ".o"
    name = "func_151D3130"
    check_compiler({obj: [(name, 196, 6)]})
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if " -o " + obj + ".compact " in line)
    raw = temp / "chain.o"
    subprocess.run([*cmd[:-2], raw, unit], cwd=GAME, check=True)
    text = (GAME / unit).read_text()
    start = text.index("void " + name + "(void *ownerData) {")
    body = text[start:text.index("\n}", start) + 2] + "\n"
    oracle.source = SimpleNamespace(SELECTED=body, HEADERS=source.HEADERS)
    oracle.r, oracle.o = GAME.parent, temp
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = source.elf_slot_offset(elf, source.ENTRY, source.SIZE)
    retail = rom[source.ROM:source.ROM + source.SIZE]
    assert elf[pos:pos + 196] == retail

    def sites(word):
        return [m.start() for m in re.finditer(re.escape(struct.pack(">I", word)), rom)
                if m.start() % 4 == 0]

    target = (source.ENTRY >> 2) & 0x3FFFFFF
    census = dict(aligned_ROM_JALs=sites(0x0C000000 | target),
                  aligned_ROM_Js=sites(0x08000000 | target),
                  aligned_ROM_pointer_literals=sites(source.ENTRY),
                  callers=[dict(ROM=0x2006A4, entry=0x151D31F4, final=0x15169804),
                           dict(ROM=0x2006D0, entry=0x151D3220, final=0x15169824)])
    (temp / "caller-census.json").write_text(json.dumps(census))

    def programs(index):
        symbols = oracle.symbols(index)
        entry = (source.ENTRY, 0x17038000, 0x1F00FFFC)[index]
        slots = [oracle.link(path, "chain-" + str(n), entry, symbols)
                 for n, path in enumerate((raw, GAME / obj))]
        slots.extend(list(bound_blob(*payload(path, name), symbols)) for path in (raw, GAME / obj))
        assert all(slot == slots[0] for slot in slots)
        if not index:
            assert struct.pack(">49I", *slots[0]) == retail
        return symbols, entry, slots

    with patch.object(oracle, "programs", programs):
        guest, slots = oracle.guest()
        print(guest, oracle.faults(slots), oracle.connected(slots), oracle.callers(slots))
        print(oracle.native("skipKind != kind"))


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        main(Path(folder))
