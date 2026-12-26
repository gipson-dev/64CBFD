"""Check the owner mask effect against the US image and its original caller."""
from pathlib import Path
import contextlib
import io
import shlex
import shutil
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler
from tools.tests import game_owner_mask_effect_151b9f00_guest as guest
from tools.tests import game_owner_mask_effect_151b9f00_callers_links as caller
from tools.tests import game_owner_mask_effect_151b9f00_native as native

OBJ = "build/src/game/generated_1E73B0.c.o"
NAME = "func_151B9F00"


def exercise(streams):
    coverage = set()
    cases = faults = 0
    for case in guest.corpus():
        machine = guest.compare(streams, case)
        cases += 1
        coverage.update((pc - guest.ENTRY) // 4 for pc in machine.visits
                        if guest.ENTRY <= pc < guest.ENTRY + guest.SIZE)
    assert coverage == guest.static_reachable(streams[0])
    for case in (guest.Case(), guest.Case(delta=-812, mode=4), guest.Case(null=1),
                 guest.Case(outcome=0, mutation=1)):
        for cut in range(guest.compare(streams, case).all_accesses):
            states = []
            for words in streams:
                model = guest.Machine(words, case, guest.fixture(case))
                model.cut = cut
                try:
                    model.run()
                except guest.AccessBoundary:
                    states.append(guest.state(model))
                else:
                    raise AssertionError("Missing access cut")
            assert states[0] == states[1] == states[2]
            faults += 1
    print("Guest cases, reachable words, fault prefixes", cases, len(coverage), faults)


def check_native(tmp, owner):
    # Use the project's size_t declaration for the fixture's instrumented memcpy.
    fixture = Path(native.__file__).with_suffix(".c.in").read_text()
    prototype = "void *memcpy(void *destination, const void *source, u32 count)"
    assert fixture.count(prototype) == 1
    fixture = fixture.replace(prototype, prototype.replace("u32 count", "size_t count"))
    start = owner.index("typedef struct {")
    end = owner.index("typedef struct {\n    u8 retained00[0x54];")
    declarations = "#include <string.h>\n" + owner[start:end]
    body = native.body(owner, NAME)
    functions = [body.replace(NAME, "selected")]
    checks = []
    for i, (old, new) in enumerate([
        ("mask = 253", "mask = 252"), ("251 : 247", "250 : 246"),
        ("index < 2", "index < 1"), ("field34 = 429", "field34 = 428"),
        ("&scratch, 8", "&scratch, 4"), ("return created;", "return NULL;"),
    ]):
        assert body.count(old) == 1
        functions.append(body.replace(NAME, f"bad_{i}").replace(old, new))
        checks.append(f"if (!check(bad_{i})) return {20 + i};")
    start_code = native.START.replace("void _start(void)", "__attribute__((force_align_arg_pointer)) void _start(void)")
    for key, value in [("DECL", declarations), ("FUNCTIONS", "\n".join(functions)),
                       ("CONTROLS", "\n".join(checks)), ("START", start_code)]:
        fixture = fixture.replace(f"@@{key}@@", value)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / "native"
        subprocess.run(native.native_command(opt) + ["-fstrict-aliasing", "-x", "c", "-", "-o", exe],
                       input=fixture.encode(), cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True)
        print(opt, "native cases and six controls passed")


def verify(tmp):
    check_compiler({OBJ: [(NAME, 388, 8)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines() if f" -o {OBJ}.compact " in line))
    raw = tmp / "raw.o"
    subprocess.run(args[:-2] + [raw, args[-1]], cwd=GAME, check=True)
    elf = GAME / "build/conker.us.elf"
    image = elf.read_bytes()
    offset = caller.elf_slot_offset(image, guest.ENTRY, guest.SIZE)
    retail = (GAME / "conker.us.bin").read_bytes()[0x1E73B0:0x1E7534]
    assert image[offset:offset + guest.SIZE] == retail
    streams = [struct.unpack(">97I", retail)]
    for obj in (raw, GAME / OBJ):
        streams.append(tuple(guest.bound_blob(*guest.payload(obj, NAME), guest.SYMS)))
    assert streams[0] == streams[1] == streams[2]
    baseline = tmp / "baseline/conker/build"
    baseline.mkdir(parents=True)
    shutil.copyfile(elf, baseline / elf.name)
    check_native(tmp, (GAME / args[-1]).read_text())
    with patch.multiple(guest.packet, ROOT=GAME.parent, OUT=tmp), \
         patch.multiple(caller, root=GAME.parent, out=tmp), \
         patch.object(guest, "programs", lambda: streams):
        # The legacy census assumes Game offsets for both providers and checks
        # installation against the previous guarded revision. Reuse only its
        # direct-call and pointer inventory for the existing caller test.
        with contextlib.redirect_stdout(io.StringIO()):
            guest.packet.census()
            report = caller.caller_checks()
        print("Caller cases per stream", report["cases_per_stream"], report["effective_controls"])
        rom = (GAME / "conker.us.bin").read_bytes()
        for address, start, size in [(guest.COPY, 0x22EC0, 44),
                                     (guest.FACTORY, guest.FACTORY - 0x15000000 + 0x2D4B0, 440)]:
            at = caller.elf_slot_offset(image, address, size)
            assert image[at:at + size] == rom[start:start + size]
        print("Init memcpy and Game effect factory match retail")
        exercise(streams)


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
