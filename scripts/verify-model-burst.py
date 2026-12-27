"""Verify the installed randomized model burst and its live table accesses."""
from pathlib import Path
import struct
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_randomized_model_burst_15152190_match_native as native
from tools.tests import game_randomized_model_burst_15152190_match_guest as oracle

SOURCE = "src/game/generated_17CAF0.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_15152190"


def image():
    check_compiler({OBJ: [(NAME, 912, 16)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    words = bound_blob(*payload(GAME / OBJ, NAME), symbols)
    start = elf_slot_offset(elf, oracle.ENTRY, 912)
    offset = oracle.ENTRY - 0x14FD2B50
    assert struct.pack(">228I", *words) == elf[start:start+912] == rom[offset:offset+912]
    jal = 0x0C000000 | ((oracle.ENTRY >> 2) & 0x3FFFFFF)
    sites = [i + 0x14FD2B50 for i in range(0x2D4B0, 0x230000, 4)
             if struct.unpack_from(">I", rom, i)[0] == jal]
    assert sites == [
        0x15071CF0, 0x150B05F4, 0x150B0830, 0x150B0918, 0x150BE6EC,
        0x150C0318, 0x150F20CC, 0x151037C4, 0x1510827C, 0x1513A57C,
        0x1513A6C8, 0x1519EB74, 0x151BBECC, 0x151D2534, 0x151DCED0,
    ]
    return words


def guest(words):
    seen = set()
    cases = records = 0
    for case in oracle.cases():
        machine = oracle.Machine(words, case).run().verify()
        seen.update(machine.visits)
        cases += 1
        records += machine.services.model_count
    traps = {oracle.ENTRY + 4*i for i, w in enumerate(words) if w == 0x0007000D}
    assert len(traps) == 5
    assert seen == set(range(oracle.ENTRY, oracle.ENTRY + 912, 4)) - traps
    print(cases, "guest cases,", records, "models,", len(seen), "non-trap words", flush=True)


def host(words, tmp):
    # Supply the installed source and verified image to the historical SDK32 fixture.
    text = (GAME / SOURCE).read_text()
    native.O = tmp
    (tmp / "candidate-v10.c").write_text(text)
    (tmp / "original-target.bin").write_bytes(struct.pack(">228I", *words))
    root, harness, golden, count = native.prepare()
    end = text.index("} BurstModelDescriptor15152190;") + len("} BurstModelDescriptor15152190;")
    descriptor = text[text.rindex("typedef struct {", 0, end):end]
    start = text.index("/* IDO evaluates the draw arguments")
    macros = text[start:text.index("#endif", start) + len("#endif")]
    header = '#include "structs.h"'
    root = root.replace(header, header + "\n" + descriptor + "\n" + macros)
    harness = harness.replace(header, header + "\n" + descriptor)
    # The historical caller used a three-float array where the owner now uses struct17.
    assert "position!=d->position" in harness
    harness = harness.replace("position!=d->position", "position!=&d->position.unk0")
    for opt in ("-O0", "-O2", "-O3"):
        result = native.run_native(root, harness, golden, "burst" + opt, opt)
        assert result["exit_code"] == 0, result
        print(count, "native cases passed", opt, flush=True)


if __name__ == "__main__":
    words = image()
    guest(words)
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        host(words, Path(folder))
