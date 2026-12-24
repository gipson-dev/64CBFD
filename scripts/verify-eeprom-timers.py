"""Check EEPROM request and poller bindings against the full US image."""
import csv
from pathlib import Path
import struct
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / 'conker'
NAME = 'func_151DCEF0'
ENTRY = 0x151DCEF0
POLL = 'func_151DCFD8'


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert {NAME, POLL}.isdisjoint({row[1] for row in rows})
    caller = (sources.parent if sources.name == 'game' else sources) / 'game_33990.c'
    assert 's32 func_151DCEF0(OSMesgQueue *, u8, void *, s32);' in caller.read_text()
    source = (sources / 'generated_20A3A0.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    from tools.tests import game_eeprom_request_timer_oracle as request
    from tools.tests import game_eeprom_poller_151dcfd8_guest as poll
    from tools.tests import game_eeprom_poller_151dcfd8_native as native
    assert symbols['D_8002BD10'] + 4 == symbols['D_8002BD14'] == 0x8002BD14

    def streams(name, count, low):
        addr = symbols[name]
        pos = addr - 0x15000000 + 0x2D4B0
        offset = elf_slot_offset(elf, addr, count*4)
        retail = list(struct.unpack_from(f'>{count}I', rom, pos))
        linked = list(struct.unpack_from(f'>{count}I', elf, offset))
        text, refs = payload(obj, name)
        assert refs[low-4] == [('R_MIPS_HI16', 'D_8002BD10')]
        assert refs[low] == [('R_MIPS_LO16', 'D_8002BD10')]
        assert text[low:low+4] == bytes.fromhex('8ce70004')
        raw = list(bound_blob(text, refs, symbols))
        assert retail == raw == linked and raw[low//4] == 0x8CE7BD14
        return retail, raw, linked

    entry = streams(NAME, 58, 0x6C)
    assert entry[1][15] == 0x93AF002F
    worker = streams(POLL, 87, 0xD8)
    jal = 0x0C000000 | ((ENTRY >> 2) & 0x03FFFFFF)
    assert [4*i for i, (word,) in enumerate(struct.iter_unpack('>I', rom))
            if word == jal] == [0x344F0, 0x348D4, 0x34AD8]
    for pos in (0x344F0, 0x348D4, 0x34AD8):
        off = elf_slot_offset(elf, pos-0x2D4B0+0x15000000, 4)
        assert elf[off:off+4] == rom[pos:pos+4]

    count = 0
    visited = set()
    for case in request.corpus():
        program = entry[1]
        if case.alias:
            program = list(bound_blob(*payload(obj, NAME), request.symbols(case)))
        machine = request.Oracle(program, request.fixture(case), case).run()
        request.check(machine, case)
        visited.update(machine.visits)
        count += 1
    assert set(range(ENTRY, ENTRY+232, 4)) <= visited
    print(count, 'request cases passed', flush=True)
    padded = GAME / 'build/src/game/generated_20A3A0.c.o'
    assert list(bound_blob(*payload(padded, NAME), symbols)) == entry[1]
    fourth = list(bound_blob(*payload(padded, POLL), symbols))
    with patch.object(poll, 'words', return_value=[*worker, fourth]):
        poll.run()

    start = source.index('s32 func_151DCEF0(')
    body = source[start:source.index('\n}', start)+2] + '\n'
    assert 'u8 address' in body
    controls = request.controls

    def mutations(text):
        # The old fixture targets an explicit cast. Only the controls need it.
        edits = controls(text.replace('= address;', '= (u8)address;'))
        return {key: value.replace('= (u8)address;', '= address;') for key, value in edits.items()}

    original = request.native_harness

    def harness(text):
        code = original(text)
        before = '(*entry)(OSMesgQueue*,s32,void*,s32)'
        assert code.count(before) == 1
        return code.replace(before, '(*entry)(OSMesgQueue*,u8,void*,s32)')

    with (patch.object(request, 'native_harness', harness),
          patch.object(request, 'o', tmp), patch.object(request.source, 'SELECTED', body),
          patch.object(request, 'controls', mutations)):
        result = request.native_suite()
        print('request native', result['cases_per_profile'], result['negative_controls'], flush=True)
    (tmp / 'after.c').write_text(source)
    with patch.object(native, 'out', tmp):
        native.run()


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
