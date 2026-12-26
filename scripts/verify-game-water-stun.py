"""Check the water and stun update using the production recipe and Note 2239 oracles."""
import csv
from dataclasses import replace
from unittest.mock import patch
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments import game_water_stun_150585f0_match as match


def verify(tmp):
    obj = "build/src/game_83300.c.o"
    name = "func_150585F0"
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
    assert refs == bindings and len(refs) == 18
    assert len(code) == len(padded) == 680
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == name]
    assert not rows and code == padded

    rom = (GAME / "conker.us.bin").read_bytes()
    elf = (GAME / "build/conker.us.elf").read_bytes()
    pos = match.elf_slot_offset(elf, match.ENTRY, match.SIZE)
    target = bound_blob(code, refs, match.SYMS)
    assert struct.pack(">170I", *target) == rom[match.ROM:match.ROM+680] == elf[pos:pos+680]

    # The original oracle obtains the float constants from its frozen build at import.
    snapshot = tmp / "frozen" / match.ELF
    snapshot.parent.mkdir(parents=True)
    snapshot.write_bytes(elf)
    with patch.object(match, "BUILD", tmp):
        from tools.tests import game_water_stun_150585f0_oracle as guest
        from tools.tests import game_water_stun_150585f0_caller as caller
        from tools.tests import game_water_stun_150585f0_native as native

    seen = set()
    cases = guest.cases()
    for case in cases:
        model = guest.Oracle(target, guest.fixture(case), case)
        model.run()
        guest.check(model, case)
        assert not model.argument_home_store
        seen.update(model.visits)
    missed = [i for i in range(170) if guest.ENTRY + i*4 not in seen]
    assert len(cases) == 428 and len(missed) <= 4
    print("guest", len(cases), "unvisited word indices", missed)
    for low in (0, 0x7FFC, 0x8000, 0xFFFC):
        symbols = {n: (0x15300000 + i*256 if n in guest.CALL_NAMES else 0x80300000 + low + i*65536)
                   for i, n in enumerate(guest.SYMS)}
        for case in (guest.Case(), guest.Case(stun=1, timer=0, effects=15), guest.Case(stun=255)):
            model = guest.Oracle(bound_blob(code, refs, symbols), guest.fixture(case, symbols),
                                 case, entry=guest.ENTRY+0x4000, s=symbols)
            model.run()
            guest.check(model, case, symbols)
    callers(rom, elf, guest, caller, target)
    source = (GAME / "src/game_83300.c").read_text()
    # Only the historical mutation templates depend on the old variable names.
    selected = native.body(source, name)
    mutations = native.mutations(selected.replace("actor", "arg0").replace("motionScale", "motion_scale"))
    assert len(mutations) == 19
    with patch.object(native, "mutations", return_value=mutations):
        harness = native.program(selected)
    # The reaction helper now takes a signed word for its slot in functions.h.
    harness = harness.replace("void func_1505E874(u8 a,", "void func_1505E874(s32 a,")
    program = tmp / "native.c"
    program.write_text(harness)
    for opt in ("-O0", "-O2", "-O3"):
        exe = tmp / ("native" + opt)
        subprocess.run([*native.native_command(opt), "-fno-strict-aliasing", program, "-o", exe],
                       cwd=GAME.parent, check=True)
        subprocess.run([exe], check=True, timeout=30)
        print(opt, "native cases", len(native.cases()), "controls", len(mutations))


def callers(rom, elf, guest, caller, target):
    jal = 0x0C000000 | ((guest.ENTRY >> 2) & 0x3FFFFFF)
    offsets = {i*4 for i, (word,) in enumerate(struct.iter_unpack(">I", rom)) if word == jal}
    assert offsets == {w["call"] - 0x15000000 + 0x2D4B0 for w in caller.WINDOWS}
    runs = 0
    for index, w in enumerate(caller.WINDOWS):
        code = {}
        for address, count in w["segments"]:
            start = address - 0x15000000 + 0x2D4B0
            pos = match.elf_slot_offset(elf, address, count*4)
            window = rom[start:start+count*4]
            assert window == elf[pos:pos+count*4]
            code.update(zip(range(address, address+count*4, 4), struct.unpack(f">{count}I", window)))
        cases = [guest.Case(), guest.Case(stun=255), guest.Case(stun=254),
                 guest.Case(stun=1, water=0), guest.Case(stun=1, timer=0), guest.Case(health=0, state=1)]
        cases.extend(guest.Case(effects=e, stun=1, timer=0) for e in (1, 2, 4, 8, 15))
        cases.extend(guest.Case(alias=a, stun=2, timer=0) for a in (1, 2, 3))
        paths = [(replace(c, phase=(j & 1)*8), False) for j, c in enumerate(cases)]
        if "gate" in w:
            paths.extend((guest.Case(stun=0 if w["gate"] == "stun" else 2, phase=p), True) for p in (0, 8))
        for c, skip in paths:
            ends = (w["stop"], w.get("reject", w["stop"]))
            connected = dict(zip(range(guest.ENTRY, guest.ENTRY+680, 4), target))
            connected.update(dict.fromkeys(ends, 0))
            entry, count = w["segments"][0]
            m = caller.CallerOracle(list(code.values())[:count], guest.fixture(c), c,
                                    entry=entry, connected=connected)
            m.code.update(code)
            m.code = caller.WindowCode(m.code, m)
            m.code.ends = ends
            m.window = w
            m.root_calls = 0
            m.argument_home_store = False
            m.r[4] = m.r[16] = guest.ACTOR
            m.r[5] = w["extra"] & 0xFFFF0000
            m.r[12] = int(skip and w.get("gate") == "register12")
            m.r[24] = int(not (skip and w.get("gate") == "register24"))
            m.r[14], m.r[11], m.r[15] = 1, 3, 10
            m.before, m.before_f = m.r[:], m.f[:]
            initial = dict(m.memory)
            try:
                m.run()
            except caller.WindowBoundary:
                pass
            else:
                raise AssertionError(w)
            assert m.root_calls == int(not skip)
            if skip:
                if index == 4:
                    initial[guest.ACTOR+128] = 10
                if index == 5:
                    initial[guest.ACTOR+135] = 0
                assert initial == m.memory and not m.calls
            else:
                m.initial = m.root_initial
                m.before[31] = w["call"]+8
                guest.check(m, m.root_case)
                if "post" in w:
                    assert m.r[w["post"]] == guest.read(m.memory, guest.ACTOR+122, 2)
                if w.get("restored_A0"):
                    assert m.r[4] == guest.ACTOR
            runs += 1
    print("caller cases", runs)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as scratch:
        verify(Path(scratch))
