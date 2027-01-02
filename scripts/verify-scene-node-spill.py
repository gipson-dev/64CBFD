"""Compare the raw and retail scene-node stack traces, including private data."""
from collections import Counter
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.tests.test_game_scene_node_renderer import NodeMachine, SceneNodeTests, STACK, cases

RAW = 0x88
RETAIL = 0x50
BUFFER = 0x90000
SITES = (185, 192, 193, 226, 233)


def observe(words, case, seed, slot):
    machine = NodeMachine(words, case, seed)
    machine.run()
    frame = STACK + machine.phase - 280
    accesses = []
    trace = []
    for op, addr, size, value in machine.trace:
        for offset in (RAW, RETAIL):
            base = frame + offset
            if addr < base + 4 and base < addr + size:
                if (addr, size, offset) != (base, 4, slot):
                    raise AssertionError("Unexpected light-slot access")
                accesses.append((op, value))
                addr = frame + RETAIL
                break
        trace.append((op, addr, size, value))
    return tuple(accesses), trace


def expected(case):
    enabled, matrices, _, bits, override, global_light, storage, *_ = case
    if not enabled or not matrices or not (bits == 12 or (bits == 8 or override) and global_light):
        return ()
    initial = BUFFER if storage == 1 else 0
    final = BUFFER if storage else 0
    events = [("W", initial)]
    if not initial:
        events.append(("W", final))
    events.append(("R", final))
    if final:
        events.append(("R", final))
    return tuple(events)


def verify():
    SceneNodeTests.setUpClass()
    test = SceneNodeTests("test_linked_slot_and_caller_sites")
    test.test_linked_slot_and_caller_sites()
    counts = Counter()
    pending = set(SITES)
    for seed, case in enumerate(cases()):
        retail = observe(test.retail, case, seed, RETAIL)
        raw = observe(test.words, case, seed, RAW)
        assert retail[0] == expected(case), (seed, case, retail[0])
        assert raw == retail, seed
        counts[raw[0]] += 1
        for site in tuple(pending):
            changed = list(test.words)
            changed[site] = test.retail[site]
            try:
                result = observe(changed, case, seed, RAW)
            except AssertionError:
                pending.remove(site)
            else:
                if result != retail:
                    pending.remove(site)
    assert not pending, pending
    assert sorted(counts.values()) == [32, 32, 32, 98]
    print(sum(counts.values()), "traces matched across", len(counts), "paths")
    print(len(SITES), "single-site mutations detected")


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    verify()
