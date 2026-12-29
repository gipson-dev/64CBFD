"""Verify the linked effect constructor and its two connected retail helpers."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_linked_effect_constructor_151cd4c0_guest as guest
from tools.tests import game_linked_effect_constructor_151cd4c0_native as native

NAME = "func_151CD4C0"
SOURCE = "src/game/generated_1FA770.c"
OBJECT = "build/" + SOURCE + ".o"


def verify_guest(raw, fitted, patches):
    with patches.open() as stream:
        assert all(row["function"] != NAME for row in csv.DictReader(stream))
    code, refs = payload(raw, NAME)
    assert len(code) == 436 and len(refs) == 8 and code[:4] == bytes.fromhex("27bdff48")
    assert (code, refs) == payload(fitted, NAME)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    pos = elf_slot_offset(elf, guest.ENTRY, len(code))
    words = tuple(bound_blob(code, refs, symbols))
    assert words == struct.unpack_from(">109I", rom, 0x1FA970)
    assert words == struct.unpack_from(">109I", elf, pos)

    helpers = {}
    for entry, offset, size in [(guest.FACTORY, 0x174F30, 115), (guest.COPY, 0x22EC0, 11)]:
        instructions = struct.unpack_from(f">{size}I", rom, offset)
        helpers.update({entry + 4*i: word for i, word in enumerate(instructions)})
    visited = set()
    for count, case in enumerate(guest.cases(), 1):
        request, data, _ = guest.reference(case)
        model = guest.Oracle(words, case, helpers).run()
        visited.update(model.visits)
        args = guest.arguments(case)
        assert model.calls[0] == (guest.FACTORY, (80, 28, 9, 9, 9, 0, 0, 0,
                                                  args[3] & 255, args[4]), request)
        assert model.r[29] == guest.STACK + case.phase
        assert model.r[2] == (guest.OBJECT if case.success else 0)
        if case.success:
            assert guest.at(model.memory, guest.OBJECT + 0x10, 28) == request
            assert guest.at(model.memory, guest.OBJECT + 0xA0, 80) == data
            assert model.calls[-1] == (guest.COPY, guest.OBJECT + 0xA0, 80, data)
        else:
            assert all(call[0] != guest.COPY for call in model.calls)
    assert set(range(guest.ENTRY, guest.ENTRY + len(code), 4)) <= visited
    print(count, "guest cases, 109 direct words")


def verify_native(source, tmp):
    text = source.read_text()
    start = text.index("u8 *func_151CD4C0(const EffectSource151CD4C0 *source,")
    body = text[start:text.index("\n}", start) + 2]
    declarations = text[text.index("extern f32 D_800AAFB4"):text.index(");", text.index("u8 *func_151CD4C0("))+2]
    header = native.fixture().replace(native.r.DECLARATIONS, declarations)
    run = native.RUN.replace("func_151CD4C0((u8*)source,", "func_151CD4C0(source,")
    variants = [(opt, body, True) for opt in ("-O0", "-O2", "-O3")]
    for before, after in [("payload.width34 = payload.width24;", "payload.width34 = 0.0f;"),
                          ("request.selector = 35;", "request.selector = 34;"),
                          ("payload.variant = variant;", "payload.variant = 0;"),
                          ("NULL, channel, context);", "NULL, channel, 0);")]:
        assert body.count(before) == 1
        variants.append(("-O2", body.replace(before, after), False))
    unit, exe = tmp / "test.c", tmp / "test"
    for opt, candidate, valid in variants:
        unit.write_text("\n".join([header, candidate, run, native.START]))
        subprocess.run([*native.native_command(opt), "-fstrict-aliasing", "-fno-inline",
                        "-fno-builtin", "-Wno-unused-variable", "-o", exe, unit],
                       cwd=GAME.parent, check=True)
        result = subprocess.run([exe])
        assert result.returncode >= 0 and (result.returncode == 0) == valid
    print("Native O0/O2/O3 passed, four mutations detected")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    recipe, = [line for line in plan.splitlines() if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        folder = Path(directory)
        raw = folder / "raw.o"
        subprocess.run([*shlex.split(recipe)[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify_guest(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv")
        verify_native(GAME / SOURCE, folder)
