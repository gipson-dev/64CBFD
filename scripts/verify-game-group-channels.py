"""Check the current indexed group scan with the Note 1870 callback model."""
import struct
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_group_channel_normalize_match import HEADERS
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_group_channel_normalize_oracle as oracle


def controls(source):
    # Adapt the original negative controls to the indexed loop.
    edits = {
        'wrong_type': ('record == 2', 'record == 3'),
        'first_threshold': ('actor[0x6C] >= 10', 'actor[0x6C] >= 9'),
        'second_threshold': ('actor[0x6D] >= 10', 'actor[0x6D] >= 11'),
        'wrong_pair': ('actor[0x6A] = 0', 'actor[0x6B] = 0'),
        'wrong_selector': ('record[2]', 'record[3]'),
        'wrong_stride': ('index * 8', 'index * 4'),
        'early_exit': ('continue;', 'return;'),
        'signed_first': ('actor[0x6C] >= 10', '(s8)actor[0x6C] >= 10'),
        'wrong_actor': ('func_1507EABC(actor);', 'func_1507EABC(actor + 1);'),
        'skip_single': ('index < D_800C363A[group]', 'D_800C363A[group] > 1 && index < D_800C363A[group]'),
    }
    bad = {name: source.replace(old, new) for name, (old, new) in edits.items()}
    for name, typ, expr in [('count', 's32', 'D_800C363A[group]'), ('table', 'u8 *', 'D_800C35F0[group]')]:
        bad[name] = source.replace(expr, 'cached').replace('s32 index;', f's32 index; {typ} cached = {expr};')
    bad['early_refresh'] = source.replace('func_1507EABC(actor);', '').replace(
        'if (actor[0x6C]', 'func_1507EABC(actor); if (actor[0x6C]')
    assert len(set([source, *bad.values()])) == len(bad) + 1
    return bad


def main():
    obj = 'build/src/game/generated_49D30.c.o'
    check_compiler({obj: [(oracle.F, 224, 6)]})
    elf = (GAME / 'build/conker.us.elf').read_bytes()
    rom = (GAME / 'conker.us.bin').read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert all(symbols[n] == value for n, value in oracle.SYMS.items())

    def images(address, size):
        at = elf_slot_offset(elf, address, size)
        pos = address - 0x14FD2B50
        linked = elf[at:at+size]
        assert linked == rom[pos:pos+size]
        return list(struct.unpack(f'>{size // 4}I', linked))

    words = images(oracle.ENTRY, 224)
    images(0x1501E8C0, 24)
    fitted = list(bound_blob(*payload(GAME / obj, oracle.F), symbols))
    assert fitted == words
    visits = set()
    for count, case in enumerate(oracle.cases(), 1):
        initial = oracle.fixture(case)
        run = oracle.Oracle(words, initial, case).run()
        oracle.verify(run, initial, case)
        visits.update(run.visits)
    assert set(range(oracle.ENTRY, oracle.ENTRY + 224, 4)) <= visits

    src = (GAME / 'src/game/generated_49D30.c').read_text()
    start = src.index('/* Normalize channel values')
    selected = HEADERS + src[start:src.index('\n}', start)+2]
    with tempfile.TemporaryDirectory(dir='/tmp') as tmp, patch.object(oracle, 'o', Path(tmp)):
        # Supply the current streams in place of the historical guarded snapshot.
        relinked = oracle.linked(GAME / obj, 'relinked')
        assert relinked == words
        with patch.object(oracle, 'linked', side_effect=[words, fitted, relinked]):
            caller = oracle.caller_suite()
        with patch.object(oracle, 'controls', controls):
            native = oracle.run_native(selected)
    print(count, 'guest cases,', caller['cases'], 'caller cases,', native['negative_controls'], 'controls')


if __name__ == '__main__':
    main()
