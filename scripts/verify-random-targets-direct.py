"""Replay the direct random target callback from the current Game unit."""
import csv
import hashlib
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import game_random_targets_1518f1a0_callers as caller
from tools.tests import game_random_targets_1518f1a0_guest as guest
from tools.tests import game_random_targets_1518f1a0_native as native

NAME = "func_1518F1A0"
SOURCE = "src/game/generated_1BA1D0.c"
OBJECT = "build/" + SOURCE + ".o"


def verify_native(tmp, source):
    text = source.read_text()
    start = text.index("s32 " + NAME + "(")
    body = text[start:text.index("\n}", start) + 2]
    packet = native.target_packet
    assert packet.MANIFEST["native_types"] in text
    (tmp / "selected-owner.c").write_text(text)
    # Keep the historical fixture immutable. Provide the live body in memory.
    with patch.object(native, "o", tmp), patch.dict(packet.MANIFEST, {
            "native_body": body, "selected_sha256": hashlib.sha256(source.read_bytes()).hexdigest()}):
        native.main()


def verify_dispatch(elf, rom, words):
    parent = rom[0x16A494:0x16A7A0]
    table = rom[0x22E820:0x22E8D0]
    for addr, data in [(caller.PARENT, parent), (caller.ram.SECOND, table)]:
        at = elf_slot_offset(elf, addr, len(data))
        assert elf[at:at+len(data)] == data
    assert struct.unpack_from(">I", table, 36)[0] == guest.ENTRY
    program = list(struct.unpack(">195I", parent))
    cases = itertools.product((0, 1), (0, 9), (0, 1, 0x18000000, 0x400, 0x800, 0x1000),
                              ((0, 10), (65530, 10), (-1, -10)), (0, 1, 2), (0, 1))
    children = 0
    for i, (enabled, second, flags, (cursor, rate), ticks, mode) in enumerate(cases):
        p = caller.ram.Case(enabled=enabled, second=second, flags=flags, timer=20,
                            threshold=301, scale=2, cursor=guest.u32(cursor), rate=guest.u32(rate),
                            ticks=ticks, second_answer=1)
        c = guest.Case(timers=(-1, 3, -1), delta=ticks, mode=mode, phase=8*mode, rm=mode, seed=i)
        children += caller.Connected(program, words, c, p).run().verify().children
    assert children > 0
    print(i + 1, "dispatcher cases,", children, "callback executions")


def check(tmp, source, ledger, raw, fitted):
    with ledger.open() as stream:
        assert all(r["function"] != NAME for r in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    assert symbols[NAME] == guest.ENTRY
    assert all(symbols[n] == v for n, v in guest.symbols().items())
    retail = rom[0x1BC650:0x1BC650+484]
    at = elf_slot_offset(elf, guest.ENTRY, 484)
    assert elf[at:at+484] == retail
    for obj in (fitted, raw):
        data, refs = guest.payload(obj, NAME)
        words = guest.bound_blob(data, refs, symbols, elf_order=True)
        assert struct.pack(">121I", *words) == retail
    seen = set()
    cases = guest.cases()
    for c in cases:
        seen.update(pc for pc in guest.check(words, c).visits if guest.ENTRY <= pc < guest.ENTRY+484)
    assert len(seen) == 121
    cuts = 0
    for c in (guest.Case(), guest.Case(timers=(3, 3, 3)),
              guest.Case(timers=(-32768, 0, 32767), mode=3, rm=3),
              guest.Case(object=guest.DELTA-0x30)):
        for cut in range(guest.Machine(words, c).run().all_accesses):
            states = []
            for stream in (words, list(struct.unpack(">121I", retail))):
                model = guest.Machine(stream, c)
                model.cut = cut
                try:
                    model.run()
                except guest.AccessBoundary:
                    states.append(guest.state(model))
                else:
                    raise AssertionError("Missing injected access fault")
            assert states[0] == states[1]
            cuts += 1
    print(len(cases), "guest cases,", cuts, "fault prefixes,", len(refs), "bindings", flush=True)
    verify_dispatch(elf, rom, words)
    verify_native(tmp, source)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions must be enabled")
    plan = subprocess.run(["make", "-Bn", OBJECT], cwd=GAME, check=True,
                          capture_output=True, text=True).stdout
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    assert "--function-object " + NAME + "=" not in plan
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        raw = tmp / "raw.o"
        subprocess.run([*command[:-2], raw, SOURCE], cwd=GAME, check=True)
        check(tmp, GAME / SOURCE, GAME / "retail_word_patches.us.csv", raw, GAME / OBJECT)
