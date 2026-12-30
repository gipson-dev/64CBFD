"""Compare the current position burst dispatcher with the US caller and helpers."""
from collections import Counter
import csv
import itertools
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments import game_position_burst_dispatch_15108120_packet as packet
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

SOURCE = "src/game/generated_1355D0.c"
NAME = "func_15108120"


def run_native(native, body, tmp):
    harness = """
int run(void) {
    u32 i;
    for (i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        current = &cases[i];
        actor.x_position = point.unk0 = floating(0x3F800001);
        actor.y_position = point.unk4 = floating(current->y);
        actor.z_position = point.unk8 = floating(0xC0400001);
        D_800A2430 = 226;
        D_800A2434 = 1.0f;
        D_800A2438 = floating(0x3E9C28F6);
        D_800A243C = floating(0xBF4CCCCD);
        D_800A2440 = floating(0x3EB020C5);
        D_800A2444 = floating(0x41D349BB);
        stage = error = 0;
        func_15108120(&actor, current->channel, (s32)current->context);
        if (error || stage != 4) return 1;
    }
    return 0;
}
"""
    src = tmp / "burst.c"
    exe = tmp / "burst"
    for opt, speed, pitch in [("-O0", 8, -64), ("-O2", 8, -64), ("-O3", 8, -64),
                              ("-O2", 9, -64), ("-O2", 8, -63)]:
        variant = body.replace("packet.speed = 8.0f;", f"packet.speed = {speed}.0f;")
        variant = variant.replace("packet.pitch = -64;", f"packet.pitch = {pitch};")
        src.write_text("\n".join([native.fixture(), variant, harness, native.START]))
        subprocess.run(native.native_command(opt) + [
            "-fstrict-aliasing", "-fno-inline", "-fno-builtin", "-Wno-unused-variable",
            "-o", exe, src], cwd=GAME.parent, check=True)
        assert subprocess.run([exe]).returncode == (0 if speed == 8 and pitch == -64 else 1)


def verify(raw, fitted, ledger, source, tmp):
    # The historical fixture imports declarations from selected-source.c.
    # Supply today's owner in isolation, without using its old build snapshot.
    packet.OUT = tmp
    text = source.read_text()
    (tmp / "selected-source.c").write_text(text)
    from tools.experiments import game_position_burst_dispatch_15108120_block as block
    from tools.tests import game_position_burst_dispatch_15108120_guest as guest
    from tools.tests import game_position_burst_dispatch_15108120_native as native

    code, refs = payload(raw, NAME)
    target, bindings = payload(fitted, NAME)
    assert len(code) == len(target) == 420 and len(refs) == len(bindings) == 16
    start, end = block.BEGIN, block.END
    before, after = (struct.unpack(">105I", data) for data in (code, target))
    changes = [i for i in range(105) if before[i] != after[i] or refs.get(i*4) != bindings.get(i*4)]
    assert len(changes) == 33 and min(changes) >= start and max(changes) < end
    assert before[69] == after[69] == 0xA7AE004C and 69 not in changes
    with ledger.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(row["offset"], 0) for row in rows] == [4*i for i in changes]
    for row, i in zip(rows, changes):
        for field, words, reloc in (("expected", before, refs), ("replacement", after, bindings)):
            assert int(row[field], 0) == words[i]
            spec = ";".join(":".join(pair) for pair in reloc.get(i*4, [])) or "-"
            assert row[field + "_relocations"] == spec

    def schedule(words, reloc):
        return Counter((block.without_FP_names(words[i]), tuple(reloc.get(i*4, [])))
                       for i in range(start, end))

    assert schedule(before, refs) == schedule(after, bindings)
    block.compare(after[start:end], before[start:end], bindings, refs)
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == guest.ENTRY
    slot = elf_slot_offset(elf, guest.ENTRY, 432)
    assert elf[slot:slot+432] == rom[0x1355D0:0x135780] and elf[slot+420:slot+432] == bytes(12)
    truth = struct.unpack_from(">105I", elf, slot)
    assert tuple(bound_blob(target, bindings, symbols)) == truth
    candidate = tuple(bound_blob(code, refs, symbols))
    block.compare(truth[start:end], candidate[start:end])
    constants = elf_slot_offset(elf, guest.GLOBALS, 24)
    (tmp / "original-globals.bin").write_bytes(elf[constants:constants+24])
    table = elf_slot_offset(elf, guest.TABLE, 208)
    entries = elf[table:table+208]
    (tmp / "original-caller-table.bin").write_bytes(entries)
    assert struct.unpack(">52I", entries)[47] == 0x1509D1EC
    caller = struct.unpack_from(">384I", rom, guest.CALLER - 0x14FD2B50)
    caller_slot = elf_slot_offset(elf, guest.CALLER, 1536)
    assert caller == struct.unpack_from(">384I", elf, caller_slot)
    helpers = {}
    for addr, offset, size in [(guest.TIMED, 0x11585C, 49), (guest.BURST, 0x17F640, 228),
                               (guest.EVENT, 0x1640EC, 197), (guest.FACTORY, 0x1765E0, 49),
                               (guest.COPY, 0x22EC0, 11), (guest.ZERO, 0x226F0, 39)]:
        helpers.update(zip(range(addr, addr + size*4, 4), struct.unpack_from(f">{size}I", rom, offset)))
    cases = list(guest.cases())
    assert len(cases) == 321
    assert sum(c.y & 0x7F800000 != 0x7F800000 for c in cases) == 289
    for case in cases:
        guest.pair(truth, candidate, case)
    for x, phase in itertools.product((0, 1, 200, 201, 0x80000000, 0xFFFFFFFF), (0, 8)):
        case = guest.Case(random=x, channel=255, context=1, phase=phase,
                          mutation=x % 8, alias=(x >> 1) & 1, success=x & 1)
        guest.pair(truth, candidate, case, helpers)
        guest.pair(truth, candidate, case, helpers, caller, 47)
    guest.pair(truth, candidate, guest.Case(channel=255, context=1), helpers, caller, 47, True)
    run_native(native, text[text.index("void " + NAME + "("):], tmp)
    print("346 paired MIPS scenarios, three native profiles and speed and pitch mutations passed")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if line.endswith(" -o " + obj + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        raw = tmp / "dispatcher.o"
        subprocess.run(cmd[:-2] + [raw, SOURCE], cwd=GAME, check=True)
        verify(raw, GAME / obj, GAME / "retail_word_patches.us.csv", GAME / SOURCE, tmp)
