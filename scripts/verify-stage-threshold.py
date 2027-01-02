"""Check the direct stage threshold factory against the US image."""
import csv
import hashlib
from types import SimpleNamespace
from tools.tests import game_stage_threshold_factory_1516295c_guest as guest
from tools.tests import game_stage_threshold_factory_1516295c_guest_qualification as qualification
from tools.tests import game_stage_threshold_factory_1516295c_fp32 as fp
from tools.tests import game_stage_threshold_factory_1516295c_native as native
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game_18D770.c"
TARGET = "build/" + UNIT + ".o"
NAME = "func_1516295C"


def verify(tmp, objects):
    plan = subprocess.check_output(["make", "-n", "-W", UNIT, TARGET], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if "/cc -c " in line and f" -o {TARGET}.compact " in line]
    obj = objects / "raw.o"
    subprocess.run([*cmd[:-2], obj, cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(obj, NAME)
    fitted, links = payload(GAME / TARGET, NAME)
    assert len(raw) == 460 and raw == fitted
    assert len(refs) == 14 and refs == links
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row["function"] == NAME for row in csv.DictReader(stream))
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == 0x1516295C
    pos = elf_slot_offset(elf, symbols[NAME], 460)
    words = bound_blob(raw, refs, symbols)
    offset = symbols[NAME] - 0x15000000 + 0x2D4B0
    assert struct.pack(">115I", *words) == elf[pos:pos+460] == rom[offset:offset+460]

    source = (GAME / UNIT).read_text()
    (tmp / "selected-source.c").write_text(source)
    end = source.index("} StageThresholdPayload1516295C;") + len("} StageThresholdPayload1516295C;")
    signature, = [line[:-2] for line in source.splitlines() if line.startswith("struct225 *" + NAME + "(") and line.endswith(" {")]
    context = SimpleNamespace(R=ROOT, O=tmp, FN=NAME, SIGNATURE=signature,
                              TYPE=source[source.rindex("typedef struct", 0, end):end],
                              sha=lambda path: hashlib.sha256(path.read_bytes()).hexdigest())
    fp.prepare(context)
    seen = set()
    with patch.object(guest, "symbols", return_value=symbols):
        with patch.object(guest, "args", qualification.arguments):
            for count, case in enumerate(qualification.cases(), 1):
                m = guest.Machine(words, case).run()
                expected, calls, observations, env, result = guest.reference(m.initial, case)
                assert m.calls == calls and m.observations == observations
                assert public(m.memory) == public(expected)
                assert m.r[2] == result and m.env.flags == env.flags
                assert m.r[29] == guest.STACK + case.phase
                assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:]
                assert m.f[20:] == m.before_f[20:]
                seen.update(m.visits)
        print(NAME, count, "guest cases,", len(seen), "words visited", flush=True)
        assert count == 3752
        native.main(context)


def public(memory):
    return {a: b for a, b in memory.items() if not guest.STACK - 1024 <= a < guest.STACK + 1024}


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as tmp, tempfile.TemporaryDirectory(dir="/tmp") as obj:
        verify(Path(tmp), Path(obj))
