"""Verify the retail coordinate query directly, including literal stack accesses."""
import itertools
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path.cwd()))
from tools.tests import game_coordinate_query_result_oracle as query
from tools.experiments.game_coordinate_query_result_match import SELECTED
from verify_ido_slots import check_compiler


def check_faults(retail, compiled):
    count = 0
    for case in (query.Case(verdict=0), query.Case(), query.Case(mutation=2, phase=8)):
        initial = query.fixture(case)
        for cut in range(query.Oracle(retail, initial, case).run().all_accesses):
            states = []
            for code in (retail, compiled):
                machine = query.Oracle(code, initial, case)
                machine.cut = cut
                try:
                    machine.run()
                except query.faults.AccessBoundary:
                    states.append((query.state(machine), machine.current_pc, machine.delay_of))
                else:
                    raise AssertionError(("missing access boundary", cut))
            assert states[0] == states[1]
            count += 1
    print(count, "literal fault prefixes")


def check_callers(rom, code):
    for entry, size, ra, offset in ((0x15058A38, 5, 0x15058A48, 0x118),
                                    (0x151161A4, 10, 0x151161B8, 0x7C)):
        window = struct.unpack_from(f">{size}I", rom, entry - 0x15000000 + 0x2D4B0)
        end = entry + size * 4
        count = 0
        for xyz, verdict, mutation, phase in itertools.product(
                ((-32768, -1, 32767), (0, 0, 0), (123, 456, -789)), (0, 1), range(3), (0, 8)):
            case = query.Case(*(query.bits(float(x)) for x in xyz),
                              verdict=verdict, mutation=mutation, phase=phase)
            initial = query.fixture(case)
            if offset == 0x118:
                for i, value in enumerate((case.x, case.y, case.z)):
                    query.put(initial, query.ACTOR + 20 + i * 4, value)
            else:
                query.put(initial, query.STACK + phase + 0x28, query.ACTOR)
                query.put(initial, query.ACTOR + 0x12, xyz[1], 2)
            expected, calls, result = query.reference(initial, case)
            query.put(expected, query.ACTOR + offset, result)
            connected = {query.ENTRY + 4*i: word for i, word in enumerate(code)}
            connected[end] = 0
            machine = query.Oracle(window, initial, case, entry=entry, connected=connected)
            if offset == 0x118:
                machine.r[16] = query.ACTOR
            else:
                for reg, value in zip((4, 6, 8), xyz):
                    machine.f[reg] = query.u32(value)
            machine.before = machine.r[:]
            machine.expected_target_ra = ra
            machine.code = query.WindowCode(machine.code, machine)
            machine.code.ends = (end,)
            try:
                machine.run()
            except query.WindowBoundary:
                pass
            else:
                raise AssertionError("missing caller boundary")
            assert query.public(machine.memory) == query.public(expected)
            assert machine.calls == [(query.ENTRY, (case.x, case.y, case.z))] + calls
            count += 1
        print(hex(entry), count, "caller cases")


def verify(work):
    root = Path("conker")
    source = "src/game/generated_13BB20.c"
    owner = "build/" + source + ".o"
    check_compiler({owner: [("func_1510F648", 216, 12)]})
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
    assert words == padded == retail
    check_faults(retail, words)
    check_callers((root / "conker.us.bin").read_bytes(), words)
    visited = set()
    for count, case in enumerate(query.cases(), 1):
        initial = query.fixture(case)
        ref = query.Oracle(retail, initial, case).run()
        compiled = query.Oracle(words, initial, case).run()
        for machine in (ref, compiled):
            query.verify(machine, initial, case)
        assert ref.r == compiled.r and ref.actual_calls == compiled.actual_calls
        assert query.state(ref) == query.state(compiled)
        visited.update(compiled.visits)
    assert visited == set(range(query.ENTRY, query.ENTRY + 216, 4))
    print(count, "guest cases,", len(visited), "words")

    text = (root / source).read_text()
    start = text.index("/* Return the coordinate query's")
    body = text[start:text.index("\n}", start)+2]
    # Keep the archived negative controls and replace only the positive
    # function with the installed body. Match the current global and helper types.
    archived = SELECTED.replace("func_150A64C8(intX, intZ,", "func_150A64C8((s16)intX, (s16)intZ,")
    harness = query.native_harness("#include <ultra64.h>\n" + archived)
    selected = archived.replace(query.F, "test_selected")
    assert harness.count(selected) == 1
    harness = harness.replace(selected, "/* installed body */")
    harness = harness.replace("D_800D3300", "D_800D3300[0]").replace(
        "s32 D_800D3300[0];", "s32 D_800D3300[1];")
    harness = harness.replace("func_150A64C8(s16 x,s16 z,", "func_150A64C8(s32 x,s32 z,")
    harness = harness.replace("/* installed body */", body.replace(query.F, "test_selected"))
    assert "s32 D_800D3300[1];" in harness
    assert "func_150A64C8(s32 x,s32 z," in harness
    assert harness.count("test_selected(") == 1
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
