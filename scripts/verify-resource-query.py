"""Verify the resource record query against the installed build and US image."""
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import game_resource_record_query_150eb484_guest as guest
from tools.tests import game_resource_record_query_150eb484_callers as callers
from tools.tests import game_resource_record_query_150eb484_native as native
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
OWNER = "build/src/game/generated_1188E0.c.o"
NAME = "func_150EB484"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {OWNER}.compact " in line]
    obj = tmp / "owner.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert raw == fitted and len(raw) == 400 and refs == bindings and len(refs) == 16
    with (GAME / "retail_word_patches.us.csv").open() as table:
        assert all(row["function"] != NAME for row in csv.DictReader(table))

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    assert all(symbols[n] == addr for n, addr in guest.symbols.items())

    def retail(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        offset = addr - 0x14FD2B50
        data = rom[offset:offset + size]
        assert elf[pos:pos + size] == data
        return list(struct.unpack(f">{size // 4}I", data))

    code = list(bound_blob(raw, refs, symbols))
    assert code == retail(guest.ENTRY, 400)
    assert code[0] == 0x27BDFFB0 and code[-1] == 0x27BD0050
    table = elf_slot_offset(elf, 0x80088AA0, 52)
    assert elf[table:table + 52] == rom[0x22D560:0x22D594]
    assert struct.unpack_from(">13I", elf, table) == (*guest.tables, 0x437F0000)
    seen = set()
    for case in guest.cases():
        expected = guest.reference(guest.fixture(case), case)
        m = guest.Machine(code, case).run()
        assert (guest.public(m.memory, case), m.r[2], m.calls, m.observations) == (
            guest.public(expected[0], case), *expected[1:])
        assert all(m.r[i] == m.before[i] for i in (*range(16, 24), 28, 29, 30, 31))
        seen.update(m.visits)
    print(len(guest.cases()), "query cases,", len(seen), "words visited", flush=True)

    parent = {callers.PARENT + 4*i: w for i, w in enumerate(retail(callers.PARENT, 0x748))}
    for ctx, hit, mutation, phase in itertools.product((0, 1), (-1, 0, 3, 4, 11), range(8), (0, 8)):
        case = guest.Case(context=ctx, hit=hit, mutation=mutation, phase=phase)
        callers.Connected(code, case, parent).finish()
    wrapper = list(bound_blob(*payload(obj, "func_150EB430"), symbols))
    assert wrapper == retail(0x150EB430, 84)
    for alias, phase in itertools.product(range(5), (0, 8)):
        case = guest.Case(alias=alias, phase=phase)
        result = callers.Sum(wrapper, case).run()
        assert result.observations == [((0x3F800000, 0x40000000, 0x40800000),
                                        (0x40000000, 0x40800000, 0x41000000), guest.args(case)[2])]
    report = native.main(checkout=GAME, output=tmp)
    assert len(report["profiles"]) == 3 and len(report["effective_controls"]) == 8


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
