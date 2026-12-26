"""Check the texture scrolling with the production recipe and the Note 2738 oracles."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_vertex_texture_offset_15062fc0_guest as guest
from tools.tests import game_vertex_texture_offset_15062fc0_native as native
from tools.tests import game_vertex_texture_offset_15062fc0_callers as caller
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_15062FC0"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    command = next(line for line in plan.splitlines() if "/cc -c " in line and obj + ".compact " in line)
    args = shlex.split(command)
    recipe = next(line for line in plan.splitlines() if line.endswith(" > " + args[-1]))
    processed = tmp / "owner.c"
    with processed.open("wb") as stream:
        subprocess.run(shlex.split(recipe.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    raw = tmp / "raw.o"
    subprocess.run([*args[:-2], raw, processed], cwd=GAME, check=True)
    code, refs = payload(raw, name)
    padded, bindings = payload(GAME / obj, name)
    assert refs == bindings and len(refs) == 4
    assert len(code) == len(padded) == 424
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    raw = bound_blob(code, refs)
    target = bound_blob(padded, bindings)
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()

    def retail(address, words):
        start = address - 0x15000000 + 0x2D4B0
        pos = elf_slot_offset(elf, address, words*4)
        data = rom[start:start+words*4]
        assert data == elf[pos:pos+words*4]
        return list(struct.unpack(f">{words}I", data))

    assert target == retail(guest.ENTRY, 106)
    changes = [i for i in range(106) if raw[i] != target[i]]
    assert changes == [9, 10, 11, 13, *range(17, 28)]
    assert [int(row["offset"], 0) for row in rows] == [4*i for i in changes]
    for i in changes:
        # Only scratch register fields may differ.
        mask = 0x03FFF800 if target[i] >> 26 == 0 else 0x03FF0000
        assert (raw[i] ^ target[i]) & ~mask == 0
    rows = guest.corpus()
    for words in (raw, target):
        visited = set()
        for case in rows:
            memory = guest.fixture(case)
            want, trace, result = guest.reference(memory, case)
            m = guest.Oracle(words, case, memory)
            m.run()
            assert (m.memory, m.trace, m.r[2]) == (want, trace, result)
            assert all(m.r[i] == m.before[i] for i in (*range(16, 24), *range(26, 32)))
            assert m.f == m.before_f and (m.fcsr, m.condition, m.hi, m.lo) == m.before_control
            visited.update(m.visits)
        assert set(range(guest.ENTRY, guest.ENTRY+424, 4)) <= visited
        callers(words, retail(caller.PARENT, 68), retail(caller.WINDOW, 4))
    print("Guest cases per body", len(rows), flush=True)
    source = (GAME / "src/game_83300.c").read_text()
    start, end = native.function_span(source, name)
    native_checks(tmp, source[start:end])


def callers(words, parent, window):
    angles = (-46, -45, -44, 0, 44, 45, 46)
    for identity, bank, present, a, b in itertools.product((40, 7), range(2), range(2), angles, angles):
        case = guest.Case(identity=identity, mesh=2, bank=bank, present=present, part=-1,
                          count=124 if identity == 40 else 28, alias=0)
        memory = guest.fixture(case)
        want, calls, _ = caller.reference(memory, case, a, b)
        m = caller.run(caller.Connected(parent, words, case, memory, a, b, poison=0x76543210))
        assert (caller.public(m.memory), m.calls) == (want, calls) and m.poisoned == 2
    for bank, part, dt in itertools.product(range(2), (-1, 0, 1), (0, -40, 0x80000000)):
        case = guest.Case(mesh=2, bank=bank, part=part, count=12, sp=4096, tp=4096,
                          ds=0, dt=guest.u32(dt), unused=0, alias=2)
        memory = guest.fixture(case)
        want, _, _ = guest.reference(memory, case)
        m = caller.run(caller.Connected(window, words, case, memory, window=True))
        assert caller.public(m.memory) == caller.public(want)
        assert m.calls == [(guest.ENTRY, guest.arguments(case))]


def native_checks(tmp, body):
    (tmp / "native-vertices.h").write_text(native.HEADER)
    sources = []
    for name, text in (("provider", native.PROVIDER), ("reference", native.REFERENCE),
                       ("fixture", native.HARNESS)):
        path = tmp / (name + ".c")
        path.write_text(text)
        sources.append(path)
    flags = ("cc -m32 -std=gnu11 -ffreestanding -fno-builtin -nostdlib -static -fno-pie -no-pie "
             "-fno-stack-protector -fstrict-aliasing -fsanitize=undefined -fno-sanitize-recover=all "
             "-fsanitize-undefined-trap-on-error -flto -Werror=lto-type-mismatch").split()
    path = tmp / "scroll.c"
    for opt, text in [("-O0", body), ("-O2", body), ("-O3", body),
                      ("-O2", body.replace("bank == 0", "bank != 0")),
                      ("-O2", body.replace("tOffset += tPeriod", "tOffset -= tPeriod"))]:
        path.write_text('#include "native-vertices.h"\n__attribute__((noipa))\n' + text + "\n")
        exe = tmp / "scroll"
        subprocess.run([*flags, opt, path, *sources, "-o", exe], check=True)
        result = subprocess.run([exe], capture_output=True, timeout=60)
        assert result.returncode == (0 if text == body else 42)
        if text == body:
            assert struct.unpack("<4I", result.stdout) == (409120, 0, 0, 0)
    print("Native checks passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
