"""Verify the installed walker using the local N298 guest and SDK32 fixtures."""
import csv
import os
from pathlib import Path
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
C = ROOT / "conker"
FIXTURES = C / "build/game-next-function-1506ad30-n298-private"
os.environ["CBFD_ANIMATION_EVENT_WALKER_1506AD30_OUT"] = str(FIXTURES)
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import game_animation_event_walker_1506ad30_match_guest as guest


def programs(out):
    name = "func_1506AD30"
    target = "build/src/game_981E0.c.o"
    plan = subprocess.check_output(["make", "-Bn", target], cwd=C, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if line.startswith("../ido/") and target + ".compact " in line]
    obj = out / "walker.o"
    command[command.index(target + ".compact")] = str(obj)
    subprocess.run(command, cwd=C, check=True)
    raw, refs = guest.payload(obj, name)
    fitted, bindings = guest.payload(C / target, name)
    assert refs == bindings and len(refs) == 20
    elf = (C / "build/conker.us.elf").read_bytes()
    rom = (C / "conker.us.bin").read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    for rows in refs.values():
        for _, symbol in rows:
            assert syms[symbol] == guest.SYMBOLS[symbol]
    for address, data in ((guest.TABLE, guest.TABLE_BYTES), (guest.FILTER, guest.FILTER_BYTES)):
        pos = elf_slot_offset(elf, address, len(data))
        assert elf[pos:pos + len(data)] == data
    assert syms[name] == 0x1506AD30
    pos = elf_slot_offset(elf, syms[name], 580)
    retail = struct.unpack_from(">145I", rom, 0x981E0)
    assert retail == struct.unpack_from(">145I", elf, pos)
    with (C / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == name]
    # Only s3/s4 differ. Both are saved before use and restored by the epilogue.
    fields = {40: (16,), 41: (16,), 55: (16,), 57: (21, 16),
              68: (21,), 69: (21,), 80: (16,), 118: (16,)}
    assert [int(r["offset"], 0) for r in rows] == [i * 4 for i in fields]
    words = list(struct.unpack(">145I", raw))
    for i, shifts in fields.items():
        for shift in shifts:
            assert (words[i] >> shift) & 31 in (19, 20)
            words[i] ^= (19 ^ 20) << shift
    assert struct.pack(">145I", *words) == fitted
    natural, linked = [tuple(guest.bound_blob(code, refs, syms, elf_order=True))
                       for code in (raw, fitted)]
    assert linked == retail
    return retail, natural, linked


def check_native(out):
    from tools.tests import game_animation_event_walker_1506ad30_match_native as native
    from tools.tests import game_animation_event_walker_1506ad30_match_native_support as support

    native.O = support.O = out
    shutil.copyfile(C / "src/game_981E0.c", out / "candidate-v32.c")
    shutil.copyfile(C / "include/structs.h", out / "candidate-v32-structs.h")
    support.prepare()
    for opt in ("-O0", "-O2", "-O3"):
        native.compile_run(opt)
    source = (out / "native-root-v38.c").read_text()
    for label, before, after in [
        ("numeric", "event->payload.floating", "(f32)event->payload.word"),
        ("filter", "if (mode) {", "if (0) {"),
        ("dispatch", "if (command != 0)", "if (0)"),
        ("result", "return D_800D1878;", "return D_800D1874;"),
        ("gate", "actor->unk5 == 4", "actor->unk5 == 3"),
    ]:
        assert source.count(before) == 1
        path = out / (label + ".c")
        path.write_text(source.replace(before, after))
        native.compile_run("-O2", "negative-" + label, path, True)


def check_callers(streams):
    guest.O = FIXTURES
    from tools.tests import game_animation_event_walker_1506ad30_match_callers as callers

    rom = (C / "conker.us.bin").read_bytes()
    for name, pc, _ in callers.PARENTS:
        words = callers.PWORDS[name]
        offset = pc - 0x15000000 + 0x2D4B0
        assert struct.unpack_from(f">{len(words)}I", rom, offset) == words
    sites, live = set(), set()
    for seed in range(512):
        case = callers.p.Case(
            seed=seed, slot=seed % 26, view=seed % 4, heading=seed & 255,
            moving=(seed * 73) & 255, route=seed % 5, camera=bool(seed & 1),
            mutation=0, phase=(seed & 1) * 8, flag=seed & 1,
            mode=(0, 1, 0xFFFFFFFF, 0x80000000)[seed % 4])
        for index in range(len(callers.PARENTS)):
            models = [callers.Parent(w, case, index).run() for w in streams]
            for model in models:
                model.verify()
            a, b, e = models
            assert callers.observables(a) == callers.observables(b) == callers.observables(e)
            assert (a.memory, a.trace, a.events) == (e.memory, e.trace, e.events)
            sites.update(a.root_sites)
            live.update(v != 0 for site, v in a.live_results if site == 0x1507BF0C)
    assert sites == {0x1505BC00, 0x1507BF0C, 0x1507C208, 0x150854D8}
    assert live == {False, True}
    print("Passed 1536 caller cases across four sites")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        out = Path(folder)
        streams = programs(out)
        guest.O = out
        guest.streams = lambda: streams
        guest.main()
        check_native(out)
        check_callers(streams)
