"""Check the attachment callback against retail, raw IDO and padded output."""
from pathlib import Path
import json
import re
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.tests import test_game_record_callback_update_match as tests
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = "build/src/game/generated_204660.c.o"
screen = tests.screen


class AttachmentChecks(tests.GameRecordCallbackUpdateMatchTests):
    def run_host(self, body):
        source = self.fixture + "int run(void) {\n" + body + "\nreturn 0;\n}\n" + START
        exe = self.path / "native"

        def run(opt, code):
            flags = ["-fno-strict-aliasing", "-mstackrealign", "-x", "c", "-", "-o", exe]
            subprocess.run(native_command(opt) + flags, cwd=self.root, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new in [("owner[0xD] |= 1", "owner[0xD] |= 2"),
                         ("if (priorFlag)", "if (!priorFlag)"),
                         ("< record->threshold", "<= record->threshold")]:
            assert source.count(old) == 1
            assert run("-O2", source.replace(old, new)) in (11, 12, 13)


def verify(tmp):
    check_compiler({OBJ: [(screen.FUNCTION, 324, 7)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    source = (GAME / args[-1]).read_text()
    body = re.search(r"^void func_151D7264\([^;]+?\) \{.*?^\}", source, re.M | re.S)[0]
    case = AttachmentChecks()
    case.root = GAME.parent
    case.path = case.out = tmp
    case.raw, case.words = [list(bound_blob(*payload(obj, screen.FUNCTION), screen.SYMBOLS))
                            for obj in (raw, GAME / OBJ)]
    case.retail = list(struct.unpack_from(">81I", (GAME / "conker.us.bin").read_bytes(), screen.ROM))
    assert case.raw == case.words == case.retail
    rom = (GAME / "conker.us.bin").read_bytes()
    assert struct.unpack_from(">I", rom, 0x22F0B0)[0] == screen.ENTRY
    with patch.object(screen, "SELECTED", body):
        case.test_07_actual_native32_C_all_flag_selector_pairs_and_canaries()
    case.test_08_actual_callback_table_magnitude_and_attached_clear()
    case.test_09_full_constructor_allocation_connection()
    case.test_03_lazy_reads_and_real_missing_byte_fault_prefixes()
    case.test_02_full_unsigned_selector_live_mutations_and_float_edges()
    print({name: json.loads((tmp / (name + ".json")).read_text())["cases"]
           for name in ("guest", "native", "connected", "allocation")})
    print((tmp / "faults.json").read_text())


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
