"""Check extended owner packet scheduling using the Note 2932 model and frozen baseline."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_owner_packet_1514eecc_match_closed as proof
from tools.tests import game_owner_packet_1514eecc_match_guest as guest

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_179F30.c')
NAME = 'func_1514EECC'


def verify(tmp, source, manifest):
    obj, _ = compile_owner(ROOT, tmp, source.read_text(), 'current')
    raw, refs = payload(obj, NAME)
    target, bindings = payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    assert len(raw) == len(target) == 580 and len(refs) == len(bindings) == 17
    words = struct.unpack('>145I', raw)
    wanted = struct.unpack('>145I', target)
    with manifest.open() as stream:
        rows = [r for r in csv.DictReader(stream) if r['function'] == NAME]
    offsets = {4*i for i in range(145) if words[i] != wanted[i] or refs.get(4*i) != bindings.get(4*i)}
    assert len(rows) == len(offsets) == 66
    assert offsets == {int(r['offset'], 16) for r in rows}
    for row in rows:
        i = int(row['offset'], 16) // 4
        assert (words[i], wanted[i]) == (int(row['expected'], 16), int(row['replacement'], 16))

    # Only five operations still need reordering after restoring frame and COP1 roles.
    ops = [(proof.canonical(w, i), tuple(refs.get(i*4, []))) for i, w in enumerate(words)]
    goal = [(w, tuple(bindings.get(i*4, []))) for i, w in enumerate(wanted)]
    assert [i for i in range(145) if ops[i] != goal[i]] == list(range(40, 45))
    effects = proof.annotate(ops[32:139])
    order = list(range(145))
    for i in range(40, 45):
        j = next(j for j in range(i, 45) if ops[order[j]] == goal[i])
        while j > i:
            left, right = order[j-1:j+1]
            assert proof.independent(effects[left-32], effects[right-32])
            order[j-1:j+1] = [right, left]
            j -= 1
    assert [ops[i] for i in order] == goal

    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}

    def retail(address, count):
        size = count * 4
        offset = address - 0x15000000 + 0x2D4B0 if address >= 0x15000000 else address - 0x10000000
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
        return struct.unpack_from(f'>{count}I', rom, offset)

    original = retail(guest.ENTRY, 145)
    assert tuple(bound_blob(target, bindings, symbols)) == original
    candidate = tuple(bound_blob(raw, refs, symbols))
    providers = {}
    for addr, size in [(guest.ALLOC, 41), (guest.FACTORY, 53), (guest.FORWARD, 28), (guest.COPY, 11)]:
        providers.update(zip(range(addr, addr+4*size, 4), retail(addr, size)))
    seen = set()
    with patch.object(guest, 'connected', return_value=providers), patch.object(guest, 'SYMBOLS', symbols):
        for count, case in enumerate(guest.corpus(), 1):
            for code in (original, candidate):
                machine = guest.Machine(code, case)
                machine.run().verify(guest.reference(machine.initial, case))
                seen.update(machine.visits)
    assert count == 658 and set(range(guest.ENTRY, guest.ENTRY+580, 4)) <= seen
    print(count, 'cases per stream, 145 words visited, 66 guards verified')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
