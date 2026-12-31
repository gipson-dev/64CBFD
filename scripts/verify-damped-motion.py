"""Verify damped motion scheduling from fresh IDO output and US fixtures."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = "func_15158684"
SOURCE = "src/game/generated_185560.c"
OBJECT = "build/" + SOURCE + ".o"


def verify(raw, fitted, ledger, source, folder):
    code, refs = payload(raw, NAME)
    output, bindings = payload(fitted, NAME)
    assert len(code) == len(output) == 668 and len(refs) == len(bindings) == 6
    assert hashlib.sha256(code).hexdigest() == "14c7ec32bf70786858659f1325dc75cb6883952b2251dd2b177152314f576686"

    assert (code, refs) == (output, bindings)
    with ledger.open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == 0x15158684
    pos = elf_slot_offset(elf, symbols[NAME], len(code))
    retail = rom[0x185B34:0x185DD0]
    assert elf[pos:pos+668] == retail
    truth = struct.unpack(">167I", retail)
    assert tuple(bound_blob(output, bindings, symbols)) == truth
    from tools.experiments.game_damped_motion_15158684_block import suffix
    from tools.tests import game_damped_motion_15158684_guest as guest
    from tools.tests import game_damped_motion_15158684_native as native

    words = bound_blob(code, refs, symbols)
    assert tuple(words) == truth
    _, writes, _, operations, swaps = suffix(words)
    assert len(writes) == 7 and len(operations) == 27 and not swaps
    print("167 direct words, six relocations, zero guards")
    images = [("retail", truth), ("raw", words)]
    cases = list(guest.corpus())
    assert len(cases) == 512
    for case in cases:
        guest.compare(case, images)
    caller = struct.unpack_from(">41I", rom, 0x1856D4)
    offset = elf_slot_offset(elf, guest.CALLER, 164)
    assert struct.unpack_from(">41I", elf, offset) == caller
    assert guest.check_dispatch(caller, images) == 64

    text = source.read_text()
    start = text.rindex("typedef struct", 0, text.index("} MotionVector15158684;"))
    end = text.index("} MotionPayload15158684;") + len("} MotionPayload15158684;")
    body = text[start:end]
    for signature in ("s32 func_15158684(", "void func_15158224("):
        start = text.index(signature)
        body += "\n" + text[start:text.index("\n}", start)+2]
    rows = folder / "rows.bin"
    with rows.open("wb") as stream:
        for case in cases:
            initial = guest.fixture(case)
            expected, answer = guest.reference(initial, case)
            stream.write(struct.pack("<4I", case.tick, case.time, case.inverse, answer))
            for memory in (initial, expected):
                stream.write(native.native(guest.data(memory, guest.OWNER, 304)))
    asm = folder / "rows.S"
    asm.write_text(f'.section .rodata\n.balign 4\n.global rows\nrows:\n.incbin "{rows}"\n'
                   '.section .note.GNU-stack,"",@progbits\n')
    src, exe = folder / "motion.c", folder / "motion"
    start = native.START.replace("void _start(void)", "__attribute__((force_align_arg_pointer)) void _start(void)")
    src.write_text(native.HEADER + body + "\n#define ROW_COUNT 512\n" + native.RUNTIME + start)
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run(native.native_command(opt, True) + [
            "-fstrict-aliasing", "-fno-inline", "-Wno-unused-function", src, asm, "-o", exe
        ], cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
    print("512 motion cases, 64 dispatcher cases and three native profiles passed")


if __name__ == "__main__":
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True).splitlines()
    cmd, = [shlex.split(line) for line in plan if f" -o {OBJECT}.compact " in line]
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        raw = Path(folder) / "actor.o"
        subprocess.run([*cmd[:-2], raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / OBJECT, GAME / "retail_word_patches.us.csv", GAME / SOURCE, Path(folder))
