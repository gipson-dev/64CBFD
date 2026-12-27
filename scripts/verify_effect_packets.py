"""Check the installed wide packet emitter against IDO, the US image and live input fixtures."""
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_17CAF0.c"
OBJ = "build/" + SOURCE + ".o"


def guest(oracle, refs, callers, traps, make_case):
    name = f"func_{oracle.ENTRY:08X}"
    offset = oracle.ENTRY - 0x14FD2B50
    check_compiler({OBJ: [(name, oracle.SIZE, refs)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    words = bound_blob(*payload(GAME / OBJ, name), symbols)
    start = elf_slot_offset(elf, oracle.ENTRY, oracle.SIZE)
    assert struct.pack(f">{oracle.WORDS}I", *words) == elf[start:start+oracle.SIZE] == rom[offset:offset+oracle.SIZE]
    jal = 0x0C000000 | ((oracle.ENTRY >> 2) & 0x3FFFFFF)
    assert [i + 0x14FD2B50 for i in range(0x2D4B0, 0x230000, 4)
            if struct.unpack_from(">I", rom, i)[0] == jal] == callers
    seen, counts = set(), set()
    for mode in range(256):
        case = make_case(mode)
        initial = oracle.fixture(case)
        memory, *expected = oracle.reference(initial, case, symbols)
        model = oracle.Machine(words, initial, case, oracle.ENTRY, symbols).run()
        assert oracle.public(model.memory, case) == oracle.public(memory, case)
        assert [model.calls, model.payloads, model.rng_i, model.rng_f,
                model.trig_i, model.submits] == expected, case
        seen.update(model.visits)
        counts.add(model.submits)
    assert counts == {0, 1, 2}
    assert sum((w & 0xFC00003F) == 13 for w in words) == traps
    assert seen == {oracle.ENTRY + 4*i for i, w in enumerate(words) if (w & 0xFC00003F) != 13}
    print(f"{name} verified {len(callers)} caller(s), 256 guest cases, {len(seen)} non-trap words")


def native(source, harness, controls):
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        path, exe = tmp/"test.c", tmp/"test"
        for opt in ("-O0", "-O2", "-O3"):
            for old, new in [("", ""), *controls]:
                assert old in source
                path.write_text(source.replace(old, new) + harness + START)
                subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
                assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
        print("256 native cases and two negative controls per profile passed")
