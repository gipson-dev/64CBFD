"""Check the five remaining selector guards and run the appearance callback suite."""
import csv
import shlex
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_subtype_appearance_oracle as oracle
from tools.tests.test_game_projected_packet_draw import native_command


def verify(tmp):
    obj = "build/src/game/generated_1B74A0.c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "selected.o"
    original = tmp / ("original-" + oracle.F + ".o")
    fitted = tmp / "qualified-padded.o"
    subprocess.run([*cmd[:-2], raw, cmd[-1]], cwd=GAME, check=True)
    # The repository's endlabel macro leaves the ELF symbol size unset.
    asm = (GAME / "asm/1B74A0.s").read_text()
    end = "endlabel " + oracle.F
    ref = tmp / "reference.s"
    ref.write_text(asm.replace(end, f".size {oracle.F}, . - {oracle.F}"))
    subprocess.run(["mips-linux-gnu-as", "-EB", "-march=vr4300", "-mabi=32", "-I", "include",
                    "-o", original, ref], cwd=GAME, check=True)
    shutil.copyfile(GAME / obj, fitted)
    code, refs = payload(raw, oracle.F)
    retail, bindings = payload(original, oracle.F)
    assert payload(fitted, oracle.F) == (retail, bindings)
    assert len(code) == len(retail) == 212 and refs == bindings and len(refs) == 6
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        guards = [row for row in csv.DictReader(stream) if row["function"] == oracle.F]
    assert [int(row["offset"], 0) for row in guards] == [4, 8, 12, 16, 20]
    words = list(struct.unpack(">53I", code))
    for row in guards:
        i = int(row["offset"], 0) // 4
        assert not row["insert_after"] and row["omit"] == "false"
        assert words[i] == int(row["expected"], 0) != int(row["replacement"], 0)
        words[i] = int(row["replacement"], 0)
    assert struct.pack(">53I", *words) == retail

    source = (GAME / cmd[-1]).read_text()
    start = source.index("/* Apply the descriptor subtype")
    test = tmp / "native.c"
    test.write_text(oracle.native_harness(source[start:source.index("\n}", start)+2]))
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("native" + opt)
        subprocess.run(native_command(opt) + ["-fno-strict-aliasing", test, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=60)
        print(opt, "92160 native cases and eight controls passed", flush=True)

    result = oracle.run_suite(tmp)
    assert result["unvisited"] == ["0x1518a270"] and result["caller_cases"] == 1024
    print(result, flush=True)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    pos = elf_slot_offset(elf, oracle.ENTRY, 212)
    linked = struct.pack(">53I", *bound_blob(retail, refs, elf_order=True))
    assert linked == elf[pos:pos+212] == rom[0x1B76C4:0x1B7798]


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
