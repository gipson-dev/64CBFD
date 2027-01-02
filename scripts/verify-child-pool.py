"""Verify the child-emission callback against the US build and SDK32."""
import csv
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_child_emission_callback import ChildMatchTests


C = ROOT / 'conker'
UNITS = [
    ('point_particle', 0x150E8470, 237, 0x800A1374, 1),
    ('weighted_emitter', 0x150E8B1C, 144, 0x800A1384, 3),
    ('child_emission', 0x150E8D5C, 224, 0x800A1390, 8),
    ('weighted_event', 0x150E9178, 153, 0x800A13B8, 4),
]


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    obj = private/'generated_113D60.o' if private else C/'build/src/game/generated_113D60.c.o'
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        guards = {row['function'] for row in csv.DictReader(ledger)}
    for unit, entry, count, address, size in UNITS:
        name, base = f'func_{entry:08X}', f'D_{address:08X}'
        assert name not in guards and syms[name] == entry and syms[base] == address
        data, refs = payload(obj, name)
        assert len(data) == 4*count
        start = elf_slot_offset(elf, entry, len(data))
        off = entry - 0x15000000 + 0x2D4B0
        words = bound_blob(data, refs, syms, elf_order=True)
        assert struct.pack(f'>{count}I', *words) == elf[start:start+len(data)] == rom[off:off+len(data)]
        pos = elf_slot_offset(elf, address, size*4)
        literals = elf[pos:pos+size*4]
        if unit == "child_emission":
            child_words = list(words)
        orig = 0x245E50 + (address - 0x800A1390)
        assert literals == rom[orig:orig+size*4]
        if private:
            raw = Path(str(obj)+'.'+unit+'.compact')
            body, original = payload(raw, name)
            translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                          for i, rows in original.items()}
            assert body == data and list(translated.items()) == list(refs.items())
            assert sections(raw)['.rodata'][1][:size*4] == literals
        pairs = [i for i, rows in refs.items() if rows[0][1] == base]
        assert len(pairs) == size*2
        assert sorted(int.from_bytes(data[i+2:i+4], 'big') for i in pairs[1::2]) == list(range(0, size*4, 4))
        for address in range(0x80408000-size*4, 0x80408004, 4):
            moved = bound_blob(data, refs, {**syms, base: address}, elf_order=True)
            for hi, lo in zip(pairs[::2], pairs[1::2]):
                assert refs[hi] == [('R_MIPS_HI16', base)] and refs[lo] == [('R_MIPS_LO16', base)]
                actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
                assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
        print(name, 'and literal bindings verified')
    for index, target in ((40, 0x150E8470), (51, 0x150E8B1C), (52, 0x150E8D5C), (55, 0x150E93DC)):
        at = elf_slot_offset(elf, 0x8008A4E8 + 4*index, 4)
        assert struct.unpack_from('>I', elf, at)[0] == target
    for addr, size in ((0x15149264, 180), (0x150E8B1C, 576), (0x150E93DC, 832)):
        pos = elf_slot_offset(elf, addr, size)
        off = addr-0x15000000+0x2D4B0
        assert elf[pos:pos+size] == rom[off:off+size]
    ChildMatchTests.setUpClass()
    assert ChildMatchTests.code == child_words
    ChildMatchTests().test_paths()
    print('Callback entries, neighboring bodies and guest paths verified')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
