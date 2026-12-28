"""Verify the ground-contact callback, callers, draw order and SDK32 behavior."""
import csv
import os
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from verify_ido_slots import GAME, compile_literal_slot, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob

NAME = 'func_15192358'
OBJ = 'build/src/game/generated_1BF090.c.o'


def verify(tmp):
    from tools.tests import game_ground_contact_15192358_match_guest as g
    from tools.tests import game_ground_contact_15192358_match_native as native
    from tools.tests import game_ground_contact_15192358_match_callers as callers
    from tools.tests import game_ground_contact_15192358_match_connected as linked

    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()

    def retail(address, size):
        pos = elf_slot_offset(elf, address, size)
        offset = address - 0x15000000 + 0x2D4B0
        data = elf[pos:pos+size]
        assert len(data) == size and data == rom[offset:offset+size]
        return data

    pool = struct.pack('>8I', *g.CONSTANTS)
    pos = elf_slot_offset(elf, 0x800A80FC, 32)
    assert pool == rom[0x24CBBC:0x24CBDC] == elf[pos:pos+32]
    for i, name in enumerate(g.CONSTANT_NAMES):
        assert g.SYMBOLS[name] == 0x800A80FC + 4*i
    raw, refs = compile_literal_slot(tmp, OBJ, 'ground_contact_effect', g.CONSTANT_NAMES[0],
                                     struct.unpack('>8f', pool), g.ENTRY, 548)
    assert (raw, refs) == payload(GAME / OBJ, NAME) and len(refs) == 25
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))
    words = tuple(bound_blob(raw, refs, g.SYMBOLS))
    truth = struct.unpack('>137I', retail(g.ENTRY, 548))
    assert words == truth
    pos = elf_slot_offset(elf, 0x80089798, 4)
    assert elf[pos:pos+4] == rom[0x22E258:0x22E25C] == struct.pack('>I', g.ENTRY)

    seen = set()
    for count, case in enumerate(g.corpus(), 1):
        machine = g.Machine(words, case)
        machine.run()
        machine.verify(g.reference(machine.initial, case))
        seen.update(machine.visits)
    assert count == 221 and len(seen) == 137
    for case in (g.Case(3, mutation=7), g.Case(17, mutation=3, phase=8, alias=1), g.Case(y=0x7fc12345)):
        for cut in range(g.Machine(truth, case).run().all_accesses + 1):
            states = []
            for code in (truth, words):
                machine = g.Machine(code, case)
                machine.cut = cut
                try:
                    machine.run()
                    outcome = 'return'
                except g.AccessBoundary:
                    outcome = 'cut'
                states.append((outcome, g.state(machine)))
            assert states[0] == states[1]
    print(count, 'callback cases, 137 words and 25 relocations')

    for address, length in [(callers.FIRST, 20), (callers.PARENT, 18),
                            (g.RNG, 18), (g.RANDF, 25), (g.DIRECTION, 34)]:
        (tmp / f'func_{address:08X}-original-v3.bin').write_bytes(retail(address, 4*length))
    body = struct.unpack('>16I', retail(callers.WINDOW, 64))
    visited = set()
    for seed in range(22):
        case = g.Case(seed, mutation=seed % 4, phase=(seed & 1)*8)
        parent = callers.Parent(words, case, connect_first=True).run()
        parent.verify(g.reference(g.fixture(case), case))
        assert [p for p, _ in parent.boundaries] == [callers.FIRST, callers.UPDATE, g.ENTRY]
        case = g.replace(case, y=(0xbf800000, 0x3f800000)[seed & 1])
        for answer in (0, 1, 0x100, 0x80000000, 0xffffffff):
            parent = callers.Parent(words, case, answer).run()
            parent.verify(g.reference(g.fixture(case), case) if answer else (g.fixture(case), [], [], 0))
            assert len(parent.boundaries) == (2 if answer else 1)
            visited.update(parent.visits)
        for index, gate in ((14, 0), (-1, 0), (14, 1)):
            dispatch = callers.Dispatch(words, case, body, index, gate)
            try:
                dispatch.run()
            except callers.WindowBoundary:
                pass
            else:
                raise AssertionError('Dispatch boundary not reached')
            if index == 14 and gate == 0:
                memory, calls, observations, result = g.reference(g.fixture(case), case)
                assert dispatch.calls == calls and dispatch.observations == observations
                assert g.public(dispatch.memory, case) == g.public(memory, case)
                assert dispatch.r[7] == int(result == 0) and len(dispatch.boundaries) == 1
            else:
                assert not dispatch.calls and not dispatch.boundaries
    assert set(range(callers.PARENT, callers.PARENT+72, 4)) <= visited
    print('132 parent and 66 dispatch cases')

    native.main()
    with patch.object(g, 'result', linked.connected_result), patch.object(g, 'direction', linked.connected_direction):
        seen.clear()
        for seed in range(len(linked.SEEDS)):
            for gate in (0xbf800000, 0x3f800000):
                for phase in (0, 8):
                    case = g.Case(seed, y=gate, phase=phase)
                    expected = g.reference(g.fixture(case), case)
                    machine = linked.Connected(words, case).run()
                    machine.verify(expected)
                    seen.update(machine.visits)
                    assert g.read(machine.memory, linked.SEED, 8) == (linked.chain(case)[5] if expected[3] == 0 else linked.SEEDS[seed])
                    assert len(machine.trig_calls) == (4 if expected[3] == 0 else 0)
        for address, length in [(g.RNG, 18), (g.RANDF, 25), (g.DIRECTION, 34)]:
            assert set(range(address, address + 4*length, 4)) <= seen
    print(4 * len(linked.SEEDS), 'connected cases, all 77 helper words')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        os.environ.update(CBFD_GROUND_CONTACT_LIVE='1', CBFD_CONSUMER_ROOT=str(ROOT),
                          CBFD_GROUND_CONTACT_15192358_OUT=folder)
        verify(Path(folder))
