"""Verify the installed point particle factory, including spawn and memcpy."""
import itertools
from pathlib import Path
import struct
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_particle_factory_native as native
from tools.tests import game_particle_factory_oracle as oracle

SOURCE = "src/game/generated_17CAF0.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_15152520"


def image():
    check_compiler({OBJ: [(NAME, 852, 16)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    words = bound_blob(*payload(GAME / OBJ, NAME), symbols)
    start = elf_slot_offset(elf, oracle.ENTRY, 852)
    offset = oracle.ENTRY - 0x14FD2B50
    assert struct.pack(">213I", *words) == elf[start:start+852] == rom[offset:offset+852]
    jal = 0x0C000000 | ((oracle.ENTRY >> 2) & 0x3FFFFFF)
    assert [i + 0x14FD2B50 for i in range(0x2D4B0, 0x230000, 4)
            if struct.unpack_from(">I", rom, i)[0] == jal] == [0x151937DC]
    return words


def guest(words, tmp):
    connected = oracle.configure(GAME.parent, tmp)
    seen, outcomes = set(), set()
    cases = submissions = copies = 0
    mutations = (0, 1, 2, 3, 8, 11, 16, 17, 18, 19, 24, 27)
    for seed, mutation, phase, empty in itertools.product(range(4), mutations, (0, 8), (False, True)):
        case = oracle.old.Case(seed=seed, mutation=mutation, phase=phase, pattern=0,
                               mode=(0, 255, 0x80000000, 0xFFFFFFFF)[seed],
                               extra=(0, 1, 0x80000000, 0xFFFFFFFF)[seed])
        initial, packet = oracle.fixture(case, empty)
        wanted, calls, spawns, copied = oracle.expected(initial, packet, case)
        model = oracle.Machine(words, initial, case).run()
        assert oracle.old.public(model.memory, case) == oracle.old.public(wanted, case), case
        assert [oracle.canonical_call(v, False, case) for v in model.calls] == calls, case
        assert [(oracle.canonical_call((oracle.old.SPAWN, args), False, case)[1], desc, state)
                for args, desc, state in model.spawns] == spawns, case
        assert model.copy_snapshots == copied and model.r[29] == oracle.old.STACK + phase, case
        seen.update(model.visits)
        outcomes.add(bool(copied))
        cases += 1
        submissions += len(spawns)
        copies += len(copied)
    traps = {oracle.ENTRY + 4*i for i, w in enumerate(words) if (w & 0xFC00003F) == 13}
    assert len(traps) == 4 and not seen.intersection(traps)
    assert set(range(oracle.ENTRY, oracle.ENTRY + 852, 4)) - traps <= seen
    assert len(connected) == 43 and set(connected) <= seen and outcomes == {False, True}
    print(cases, "guest cases,", submissions, "spawn calls,", copies, "complete 56-byte copies")


def host(tmp):
    text = (GAME / SOURCE).read_text()
    start = text.index("typedef struct {\n    s32 baseCount, countRange;\n    f32 position[3];")
    body = text.index("void func_15152520(", start)
    end = text.index("\n}", body) + 2
    headers = "#include <ultra64.h>\n" + text[start:body]
    report = native.qualify(GAME.parent, tmp, text[body:end], headers, oracle)
    assert report["success"] and report["effective_controls_each"] == 10
    print(report["cases_per_profile"], "native cases per profile", report["profiles"])


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        guest(image(), Path(folder))
        host(Path(folder))
