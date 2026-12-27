"""Check direct IDO output, guest execution and the attached random emitter's dispatch window."""
import csv
from pathlib import Path
import struct
import itertools
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_attached_random_emitter_150e06d8_guest as guest
from tools.tests import game_attached_random_emitter_150e06d8_callers as caller

GAME = ROOT / 'conker'
OWNER = Path('src/game/generated_10CD70.c')
NAME = 'func_150E06D8'


def verify(tmp, source, manifest):
    with manifest.open() as stream:
        assert not any(r['function'] == NAME for r in csv.DictReader(stream))
    text = source.read_text()
    obj, _ = compile_owner(ROOT, tmp, text, 'current')
    code, refs = payload(obj, NAME)
    assert len(code) == 404 and len(refs) == 17
    assert (code, refs) == payload(GAME / 'build' / OWNER.with_suffix('.c.o'), NAME)
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    symbols = {row[1]: row[2][1] for row in symbol_rows(elf)}
    raw = struct.pack('>101I', *bound_blob(code, refs, symbols))
    pos = elf_slot_offset(elf, guest.ENTRY, len(raw))
    rom = (GAME / 'conker.us.bin').read_bytes()
    assert raw == elf[pos:pos + 404] == rom[0x10DB88:0x10DD1C]
    print('All 101 words and 17 relocation sites match without guards.')
    assert rom[0x10DD1C:0x10DD20] == elf[pos+404:pos+408] == bytes(4)
    (tmp / 'table-presets.bin').write_bytes(rom[0x245A30:0x245A60])
    parent = dict(zip(range(caller.PARENT, caller.PARENT + 3451*4, 4),
                      struct.unpack_from('>3451I', rom, 0x53A7C)))
    streams = [struct.unpack_from('>101I', rom, 0x10DB88), struct.unpack('>101I', raw)]
    seen = set()
    with patch.object(guest, 'o', tmp):
        for count, case in enumerate(guest.cases(), 1):
            left, right = [guest.check(words, case) for words in streams]
            assert guest.state(left) == guest.state(right)
            seen.update(right.visits)
        assert set(range(guest.ENTRY, guest.ENTRY + 404, 4)) <= seen
        routes = itertools.product(range(3), (0, 1), (0, 1), range(4), (0, 8))
        children = 0
        for i, (route, enabled, variant, mutation, phase) in enumerate(routes):
            case = guest.Case(enabled=enabled, variant=variant, selector=0x87654380 if i & 1 else 255,
                              mutation=mutation, phase=phase, rm=i & 3, seed=i)
            left, right = [caller.Connected(words, case, route, parent).run().verify() for words in streams]
            assert guest.state(left) == guest.state(right)
            children += right.child_returns
        assert i + 1 == 96 and children == 32
        for poison in (0, 0xFFFFFFFF, 0x13579BDF):
            model = caller.Connected(streams[1], guest.Case(), 1, parent, poison=poison).run().verify()
            assert model.r[2] == 1
    print(count, 'guest cases per stream, 96 dispatch cases,', children, 'child calls')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as folder:
        verify(Path(folder), GAME / OWNER, GAME / 'retail_word_patches.us.csv')
