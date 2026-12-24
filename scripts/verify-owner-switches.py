"""Verify the owner classifier and mode switch tables against the US build and SDK32."""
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
from tools.tests import game_owner_action_classifier_1514ca80_guest as classifier
from tools.tests import game_owner_mode_1514ea1c_direct_oracle as mode
from itertools import product


C = ROOT / 'conker'
UNITS = [('', 0x1514CA80, 439, 0x800A59AC, 270),
         ('.owner_mode', 0x1514EA1C, 84, 0x800A5E20, 10)]


def verify(private=None):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    obj = private/'generated_179F30.o' if private else C/'build/src/game/generated_179F30.c.o'
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        guards = {row['function'] for row in csv.DictReader(ledger)}
    for unit, entry, count, address, size in UNITS:
        name, base = f'func_{entry:08X}', f'jtbl_{address:08X}'
        assert name not in guards and syms[name] == entry and syms[base] == address
        data, refs = payload(obj, name)
        assert len(data) == 4*count
        start = elf_slot_offset(elf, entry, len(data))
        off = entry - 0x15000000 + 0x2D4B0
        words = bound_blob(data, refs, syms, elf_order=True)
        assert struct.pack(f'>{count}I', *words) == elf[start:start+len(data)] == rom[off:off+len(data)]
        pos = elf_slot_offset(elf, address, size*4)
        literals = elf[pos:pos+size*4]
        orig = address - 0x800A5E20 + 0x24A8E0
        assert literals == rom[orig:orig+size*4]
        raw = Path(str(obj)+unit+'.compact')
        if private or raw.exists():
            body, original = payload(raw, name)
            translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                          for i, rows in original.items()}
            assert body == data and list(translated.items()) == list(refs.items())
            pool = sections(raw)
            rel = list(struct.iter_unpack('>II', pool['.rel.rodata'][1]))
            assert rel == [(4*i, 0x102) for i in range(size)]
            for i, _ in rel:
                offset = struct.unpack_from('>I', pool['.rodata'][1], i)[0]
                assert offset % 4 == 0 and offset < len(data)
                assert entry + offset == struct.unpack_from('>I', literals, i)[0]
        pairs = [i for i, rows in refs.items() if rows[0][1] == base]
        offsets = [0] if unit else [0, 0x2EC, 0x3C4, 0x410]
        assert len(pairs) == len(offsets)*2
        assert [int.from_bytes(data[i+2:i+4], 'big') for i in pairs[1::2]] == offsets
        for address in range(0x80408000-size*4, 0x80408004, 4):
            moved = bound_blob(data, refs, {**syms, base: address}, elf_order=True)
            for hi, lo in zip(pairs[::2], pairs[1::2]):
                assert refs[hi] == [('R_MIPS_HI16', base)] and refs[lo] == [('R_MIPS_LO16', base)]
                actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
                assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
        print(name, 'and switch bindings verified')
        if not unit:
            tables = {0x800A59AC+i: b for i, b in enumerate(literals)}
            seen = set()
            cases = classifier.cases()
            for c in cases:
                initial = classifier.fixture(c)
                initial.update(tables)
                args = (classifier.g.BASE, *classifier.ALIASES[c.alias])
                seen.update(classifier.check(words, c, initial, args).visits)
            assert len(seen) == count
            print(len(cases), 'classifier cases')
        else:
            modes = (-0x80000000, -1, *range(15), 0x7fffffff)
            for values in product(modes, (0, 1, 2, 3, 255), (0, -1), (0, 0x87654321), (0, 1)):
                c = mode.Case(mode=values[0], state=values[1], context=values[2],
                              returned=values[3], mutation=values[4])
                m = mode.Machine(words, c, mode.fixture(c)).run()
                assert (mode.public(m.memory, c), m.calls, m.r[2]) == mode.expected(c)
            print('720 mode cases')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
