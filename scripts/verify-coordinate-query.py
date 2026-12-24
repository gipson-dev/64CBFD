"""Verify the retail coordinate query and its two remaining private spill pairs."""
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path.cwd()))
from tools.tests import game_coordinate_query_result_oracle as query


class SpillOracle(query.Oracle):
    def mapped(self, address):
        # Only intZ and intX differ. The output pointer is already literal.
        start = query.STACK + self.case.phase - 24
        if self.raw and start <= address < start + 8:
            return address + 4
        return address


def verify(work):
    root = Path("conker")
    source = "src/game/generated_13BB20.c"
    owner = "build/" + source + ".o"
    plan = subprocess.check_output(["make", "-Bn", owner], cwd=root, text=True)
    command = shlex.split(plan.splitlines()[0])
    assert command[-3:] == ["-o", owner + ".compact", source]
    raw = work / "raw.o"
    subprocess.run(command[:-2] + [raw, source], cwd=root, check=True)
    query.o = work
    words = query.linked(raw, "compiler")
    padded = query.linked(root / owner, "padded")
    with (root / "conker.us.bin").open("rb") as image:
        image.seek(0x13CAF8)
        retail = list(struct.unpack(">54I", image.read(216)))
    assert padded == retail and len(words) == 54
    assert [4*i for i, pair in enumerate(zip(words, retail)) if pair[0] != pair[1]] == [
        0x5C, 0x64, 0x84, 0x88]
    visited = set()
    for count, case in enumerate(query.cases(), 1):
        initial = query.fixture(case)
        ref = SpillOracle(retail, initial, case).run()
        compiled = SpillOracle(words, initial, case, raw=True).run()
        for machine in (ref, compiled):
            query.verify(machine, initial, case)
        assert ref.r == compiled.r and ref.actual_calls == compiled.actual_calls
        assert query.raw_observable(ref) == query.raw_observable(compiled)
        visited.update(compiled.visits)
    assert visited == set(range(query.ENTRY, query.ENTRY + 216, 4))
    print(count, "guest cases,", len(visited), "words")

    text = (root / source).read_text()
    start = text.index("/* Return the coordinate query's")
    body = text[start:text.index("\n}", start)+2]
    # The historical native fixture models the first height element as a scalar.
    prefix = "#include <ultra64.h>\n"
    harness = query.native_harness(prefix + body.replace("D_800D3300[0]", "D_800D3300"))
    test = work / "test.c"
    test.write_text(harness)
    for opt in ("-O0", "-O2", "-O3"):
        exe = work / "native"
        subprocess.run(["gcc", "-m32", opt, "-ffreestanding", "-nostdlib", "-static",
                        "-fno-pie", "-fno-stack-protector", "-Iinclude", "-Iinclude/2.0L",
                        "-Iinclude/2.0L/PR", "-Iinclude/libc", "-D_LANGUAGE_C", "-D_MIPS_SZLONG=32",
                        "-fsanitize=undefined", "-fsanitize-undefined-trap-on-error",
                        test, "-o", exe], cwd=root, check=True)
        subprocess.run([exe], check=True)
        print(opt, "native fixture and eight mutations passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
