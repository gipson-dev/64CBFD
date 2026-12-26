"""Verify the unguarded actor attachment update and its dispatcher."""
from pathlib import Path
import json
import re
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler
from tools.experiments.alternative_source_draft_word_screen import emit_function
from tools.tests import test_game_actor_attachment_update_match as tests
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = "build/src/game/generated_58F80.c.o"
screen = tests.screen


class AttachmentChecks(tests.GameActorAttachmentUpdateMatchTests):
    def run_host(self, body):
        code = self.fixture + "int run(void) {\n" + body + "\nreturn 0;\n}\n" + START
        exe = self.out / "native"

        def run(opt, source):
            flags = ["-mstackrealign", "-fno-strict-aliasing", "-x", "c", "-", "-o", exe]
            subprocess.run(native_command(opt) + flags, cwd=GAME.parent, input=source.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, code) == 0
        if "static s32 counts[]" in body:
            for old, new in [("matrix[12]", "matrix[13]"), ("flags & 0x20", "flags & 0x40"),
                             ("actor->field20 = -4.0f", "actor->field20 = 4.0f")]:
                assert code.count(old) == 1
                assert run("-O2", code.replace(old, new)) == 1


def verify(tmp):
    check_compiler({OBJ: [(screen.FUNCTION, 356, 4)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    source = (GAME / args[-1]).read_text()
    body = re.search(r"^void func_1502F264\(s32 slot\) \{.*?^\}", source, re.M | re.S)[0]
    fixture = Path(tests.__file__).read_text().split("cls.fixture='''", 1)[1].split("''' + screen.SELECTED", 1)[0]
    AttachmentChecks.out = tmp
    case = AttachmentChecks()
    case.fixture = fixture + body + "\n"
    for obj, name in [(raw, "selected"), (GAME / OBJ, "fitted")]:
        text, symbols, refs = tests.parse_object(obj)
        asm, unknown = emit_function(text, symbols[screen.FUNCTION], refs, screen.FUNCTION,
                                     screen.recovery.SYMBOLS)
        assert not unknown
        case.assemble(name, asm)
    assembly = (GAME / "asm/58F80.s").read_text().split("glabel " + screen.FUNCTION, 1)[1]
    case.assemble("original", ".text\n.set noat\n.set noreorder\n.globl func_1502F264\n"
                  ".type func_1502F264,@function\nfunc_1502F264:\n" +
                  assembly.split("endlabel " + screen.FUNCTION, 1)[0] +
                  "\n.size func_1502F264,.-func_1502F264\n")
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    case.retail = list(struct.unpack_from(">89I", rom, screen.ROM))
    case.current = list(struct.unpack_from(">89I", elf, tests.elf_slot_offset(elf, screen.ENTRY, 356)))
    case.raw = case.link("selected", tests.LINKS[0])
    case.linked = case.link("fitted", tests.LINKS[0])
    assert case.link("original", tests.LINKS[0]) == case.retail == case.raw == case.linked == case.current
    case.banked = {}
    for entry, offset, size in [(tests.dispatch.ENTRY, 0x59234, 88), (0x1502EEF4, 0x5C3A4, 74),
                                (0x1502EE8C, 0x5C33C, 26), (0x1507E3C0, 0xAB870, 80)]:
        words = struct.unpack_from(f">{size}I", elf, tests.elf_slot_offset(elf, entry, size * 4))
        assert words == struct.unpack_from(f">{size}I", rom, offset)
        case.banked.update({entry + i * 4: word for i, word in enumerate(words)})
    case.test_08_actual_native32_complete_C()
    case.test_12_actual_native_global_alias_decreases_loop_limit()
    case.test_03_matrix_aliases_and_fresh_global_limit()
    case.test_04_every_verified_fault_prefix()
    case.test_05_independent_links()
    case.test_11_complete_banked_dispatcher_and_slot_updater()
    case.test_02_all_flag_bytes_slots_attachments_and_float_bits()
    for file in sorted(tmp.glob("*.json")):
        print(file.stem, json.loads(file.read_text()))


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
