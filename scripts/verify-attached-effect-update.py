"""Verify the direct attached-effect update and its retail dispatcher."""
from pathlib import Path
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_remaining_donor_candidates import function_span
from tools.tests import game_attached_effect_updater_1515589c_guest as guest
from tools.tests import game_attached_effect_updater_1515589c_native as native

NAME = "func_1515589C"
SOURCE = "src/game/generated_182C30.c"


def check_native(tmp, cases):
    source = (GAME / SOURCE).read_text()
    start, end = function_span(source, NAME)
    body = source[start:end]
    rows = tmp / "rows.bin"
    rows.write_bytes(b"".join(native.row(case) for case in cases))
    asm = tmp / "rows.S"
    asm.write_text('.section .rodata\n.balign 4\n.global rows\nrows:\n.incbin "'
                   + str(rows) + '"\n.section .note.GNU-stack,"",@progbits\n')
    header = '#include <ultra64.h>\n#include "structs.h"\n' + native.DECL
    harness = (f"\n#define ROW_COUNT {len(cases)}\n" + native.RUNTIME
               + native.START.replace("void _start(void)",
                                      "__attribute__((force_align_arg_pointer)) void _start(void)"))
    controls = [
        ("case 3:", "case 4:"),
        ("+ 160.0f", "+ 161.0f"),
        ("wave * 15.0f", "wave * 14.0f"),
        ("owner->timer = 120", "owner->timer = 121"),
        ("owner->child = NULL", "owner->child = (void *)1"),
        ("kind != 0x2A", "kind != 0x29"),
    ]
    src = tmp / "update.c"
    exe = tmp / "update"
    for before, after in [("", ""), *controls]:
        assert before in body
        src.write_text(header + body.replace(before, after) + harness)
        for opt in (["-O2"] if before else ["-O0", "-O2", "-O3"]):
            subprocess.run(native.native_command(opt, True) + [
                "-fstrict-aliasing", "-fno-inline", src, asm, "-o", exe
            ], check=True, cwd=GAME.parent)
            result = subprocess.run([exe], capture_output=True)
            assert not result.stderr and (result.returncode == 0) == (not before), (before, opt)
    print(len(cases), "native cases per profile and six negative controls passed")


def main():
    check_compiler({"build/" + SOURCE + ".o": [(NAME, 1120, 15)]})
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = elf_slot_offset(elf, guest.ENTRY, 1120)
    offset = guest.ENTRY - 0x15000000 + 0x2D4B0
    linked = elf[pos:pos+1120]
    assert linked == rom[offset:offset+1120]
    images = [("linked", struct.unpack(">280I", linked))]
    cases = list(guest.corpus())
    for case in cases:
        guest.compare(case, images)
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        start = 0x151670C0 - 0x15000000 + 0x2D4B0
        (tmp / "original-func_151670C0.bin").write_bytes(rom[start:start+0xB8])
        with patch.object(guest.r, "O", tmp):
            assert guest.callers(images) == 5
        print(len(cases), "guest cases and five dispatcher cases passed")
        check_native(tmp, cases)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    main()
