"""Check actor distance selection against retail, its caller and native C."""
import ast
import inspect
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import test_game_actor_distance_tier_match as tier
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OWNER = "src/game/generated_58F80.c"
OBJ = f"build/{OWNER}.o"
NAME = "func_1502C6E8"


def native(test):
    source = (GAME / OWNER).read_text()
    start = source.index("void func_1502C6E8(s32 slot,")
    body = source[start:source.index("\n}", start)+2]
    # Reuse only the native fixture preamble, skipping historical build setup.
    tree = ast.parse(inspect.getsource(tier))
    preamble, = [n.value for n in ast.walk(tree) if isinstance(n, ast.Constant)
                 and isinstance(n.value, str) and "static s32 expected(" in n.value]

    def run_host(main):
        code = preamble + body
        code += "\nstatic int run(void) {\n" + main + "\nreturn 0;\n}\n"
        code += START.replace("void _start", "__attribute__((force_align_arg_pointer)) void _start")
        path = test.out / "distance.c"
        exe = test.out / "distance"

        def execute(text, opt):
            path.write_text(text)
            subprocess.run(native_command(opt) + ["-fno-strict-aliasing", path, "-o", exe], check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert execute(code, opt) == 0
        for old, new in [("if (selector < tier)", "if (0)"), ("< 3.0f", "<= 3.0f")]:
            assert old in body and execute(code.replace(old, new), "-O2") in (1, 2, 3)

    test.run_host = run_host
    test.test_08_actual_native32_complete_C()


def verify(tmp):
    check_compiler({OBJ: [(NAME, 652, 14)]})
    test = tier.GameActorDistanceTierMatchTests()
    test.root, test.out, test.path = GAME.parent, tmp, tmp
    test.elf = (GAME / "build/conker.us.elf").read_bytes()
    test.rom = (GAME / "conker.us.bin").read_bytes()
    test.retail = list(struct.unpack_from(">163I", test.rom, tier.screen.ROM))
    start = tier.elf_slot_offset(test.elf, tier.screen.ENTRY, 652)
    test.current = list(struct.unpack_from(">163I", test.elf, start))
    test.raw = list(bound_blob(*payload(GAME / OBJ, NAME), tier.LINKS[0]))
    assert test.raw == test.current == test.retail
    pos = tier.elf_slot_offset(test.elf, tier.IDENTITY, 44)
    helper = struct.unpack_from(">11I", test.elf, pos)
    assert helper == struct.unpack_from(">11I", test.rom, 0xB1E50)
    test.banked = {tier.IDENTITY + i*4: word for i, word in enumerate(helper)}
    test.receipt = lambda label, **data: print(label, data, flush=True)
    native(test)
    test.test_02_distance_boundaries_modes_and_signed_view_ABI()
    test.test_03_actual_banked_callee_and_mutations()
    test.test_05_complete_verified_fault_prefixes()
    test.test_11_literal_call_site_forwarding_not_complete_caller()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
