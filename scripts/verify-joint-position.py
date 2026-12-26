"""Check the direct joint callback, its caller and the seven retail joint mappings."""
from itertools import product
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
from tools.tests import test_game_record_actor_position_match as tests
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

OBJ = "build/src/game/generated_204660.c.o"
screen = tests.screen


class JointChecks(tests.GameRecordActorPositionMatchTests):
    def run_host(self, body):
        source = self.fixture + "int run(void) {\n" + body + "\nreturn 0;\n}\n" + START
        exe = self.path / "native"

        def run(opt, code):
            flags = ["-fno-strict-aliasing", "-mstackrealign", "-x", "c", "-", "-o", exe]
            subprocess.run(native_command(opt) + flags, cwd=self.root, input=code.encode(), check=True)
            return subprocess.run([exe]).returncode

        for opt in ("-O0", "-O2", "-O3"):
            assert run(opt, source) == 0
        for old, new in [("flags |= 1", "flags |= 2"), ("callback != -1", "callback != -2"),
                         ("binding->identity !=", "binding->identity ==")]:
            assert source.count(old) == 1
            assert run("-O2", source.replace(old, new)) > 0


def verify(tmp):
    check_compiler({OBJ: [(screen.FUNCTION, 352, 7)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    source = (GAME / args[-1]).read_text()
    body = re.search(r"^s32 func_151D75C4\([^;]+?\) \{.*?^\}", source, re.M | re.S)[0]
    case = JointChecks()
    case.root = GAME.parent
    case.path = case.out = tmp
    case.raw, case.words = [list(bound_blob(*payload(obj, screen.FUNCTION), screen.SYMBOLS))
                            for obj in (raw, GAME / OBJ)]
    case.retail = list(struct.unpack_from(">88I", (GAME / "conker.us.bin").read_bytes(), screen.ROM))
    assert case.raw == case.words == case.retail
    with patch.object(screen, "SELECTED", body):
        case.test_07_actual_native32_unsigned_joint_signed_callback_and_canaries()
    case.test_08_complete_point_helper_with_real_joint_tables()
    case.test_10_actual_slot_zero_caller_capture_distance_and_clear()
    faults = 0
    for gate, callback, mode in product(range(8), (128, 255), (0, 1, 3)):
        memory = tests.fixture(callback=callback, gate=gate)
        ref = tests.PositionReference(memory, mode).run()
        for address in {e[1]+i for e in ref.events if e[0] in ("R", "W") for i in range(e[2])}:
            missing = memory.copy()
            del missing[address]
            case.compare(missing, mode)
            faults += 1
    case.test_02_complete_entry_unsigned_joint_signed_callback_live_mutations()
    print({name: json.loads((tmp / (name + ".json")).read_text())["cases"]
           for name in ("guest", "native", "connected", "caller")}, "faults", faults)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
