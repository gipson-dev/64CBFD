"""Check the live attachment updater against retail and modeled callback effects."""
import csv
import itertools
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path

from tools.experiments import game_attachment_1518a094_match as owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.tests import game_attachment_1518a094_caller as caller
from tools.tests import game_attachment_1518a094_native as native
from tools.tests import game_attachment_1518a094_oracle as guest


def context_trace(machine, slot):
    """Check the private context spill across calls that clobber v1."""
    frame = machine.before[29] - 0x50
    events = []
    trace = []
    for op, addr, size, value in machine.trace:
        if addr < frame + 0x40 and addr + size > frame + 0x38:
            assert (addr - frame, size, value) == (slot, 4, guest.OBJ + 0x170)
            events.append(op)
            addr = frame + 0x3C
        trace.append((op, addr, size, value))
    # Lookup, subtype callback and the first transform each need a pair.
    # The second transform has no subsequent use of the context.
    targets = [target for target, _ in machine.calls]
    needed = tuple(t for t in (guest.LOOK, guest.CB, guest.TRANS) if t in targets)
    assert targets.count(guest.TRANS) in (0, 2)
    assert events == ["W", "R"] * len(needed)
    return needed, trace


def verify(tmp):
    game = owner.root / "conker"
    obj = "build/src/" + owner.OWNER + ".c.o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=game, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "attachment.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=game, check=True)
    code, refs = owner.payload(raw)
    fitted, links = owner.payload(game / obj)
    assert len(code) == len(fitted) == 384 and refs == links and len(refs) == 5
    elf = (game / "build/conker.us.elf").read_bytes()
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    with (game / "conker.us.bin").open("rb") as stream:
        stream.seek(owner.ROM)
        retail = stream.read(384)
    pos = elf_slot_offset(elf, owner.ENTRY, 384)
    assert retail == elf[pos:pos+384] == struct.pack(">96I", *owner.bound_blob(fitted, links, symbols))
    candidate = owner.bound_blob(code, refs, symbols)
    original = struct.unpack(">96I", retail)
    with (game / "retail_word_patches.us.csv").open() as ledger:
        offsets = [int(r["offset"], 0) for r in csv.DictReader(ledger) if r["function"] == owner.NAME]
    # Only the context pointer spill differs. Verify its register, stack
    # base and both offsets before accepting any scheduling change.
    assert offsets == [4*i for i in (10, 11, 35, 37, 58, 63)]
    for offset in offsets:
        i = offset // 4
        op = 0xAFA30000 if i in (10, 35, 58) else 0x8FA30000
        assert candidate[i] == op + 0x38 and original[i] == op + 0x3C
    assert offsets == [4*i for i in range(96) if candidate[i] != original[i]]

    binary = (0, 1)
    cases = itertools.product(*([binary]*4), (-2, -1, 0, 1), binary, binary, binary, range(4))
    paths = set()
    for i, values in enumerate(cases):
        case = guest.Case(*values, phase=(i & 1)*8, seed=i % 3)
        traces = []
        for words, slot in ((original, 0x3C), (candidate, 0x38)):
            machine = guest.Oracle(words, case)
            machine.run()
            traces.append(context_trace(machine, slot))
            expected, calls, value = guest.reference(case, machine.initial)
            assert guest.public(machine.memory) == guest.public(expected), case
            assert guest.normalize(machine.calls) == calls and machine.r[2] == value, case
            assert machine.r[16:24] == machine.before[16:24] and machine.r[28:] == machine.before[28:]
            assert machine.f[20:] == machine.before_f[20:]
        assert traces[0] == traces[1], case
        paths.add(traces[0][0])
    assert len(paths) == 8, paths
    print("All eight context spill paths matched")
    assert i + 1 == 2048
    print("2048 guest fixtures passed for retail and raw IDO")
    with (game / "conker.us.bin").open("rb") as stream:
        stream.seek(0x22E780)
        assert struct.unpack(">I", stream.read(4))[0] == owner.ENTRY
        stream.seek(caller.WINDOW - 0x15000000 + 0x2D4B0)
        window = struct.unpack(">14I", stream.read(56))
    result = caller.replay(window, (original, candidate), tmp, source_installed=True)
    assert result["cases"] == 1024 and result["executions"] == 2048
    report = native.main((owner.root / owner.SOURCE).read_text(), tmp)
    assert set(report["profiles"]) == {"-O0", "-O2", "-O3"}
    for profile in report["profiles"].values():
        assert profile["cases"] == 1536 and profile["negative_controls"] == 8


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
