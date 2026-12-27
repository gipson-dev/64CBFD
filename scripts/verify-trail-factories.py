"""Validate the 17CAF0 literal pool at build time, or test the trail emitters standalone."""
import csv
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.pad_generated_object import ELF_HEADER, SECTION_HEADER, parse_object, read_c_string

GAME = ROOT / 'conker'
POOL = 0x800A5FF0
TARGETS = [(0x1514FF44, 564, 112, 156), (0x15150178, 648, 96, 140),
           (0x1515080C, 1296, 188, 192), (0x15153CCC, 588, 104, 148), (0x15153F18, 672, 88, 132)]


def check_pool(obj):
    data = obj.read_bytes()
    header = ELF_HEADER.unpack_from(data)
    if header[0][:6] != b'\x7fELF\x01\x02' or header[1:3] != (1, 8):
        raise ValueError('Expected big-endian MIPS ELF32 relocatable object')
    sections = [SECTION_HEADER.unpack_from(data, header[6] + i * header[11])
                for i in range(header[12])]
    names = sections[header[13]]
    strings = data[names[4]:names[4] + names[5]]
    pool, = [s for s in sections if read_c_string(strings, s[0]) == '.rodata']
    literals = data[pool[4]:pool[4] + pool[5]]
    if pool[1] != 1 or pool[2] & 3 != 2 or literals != struct.pack('>5I12x', 0x3FB33333, 0x3FB33333, 0x3F0F9DB3, 0x3FD9999A, 0x3FD9999A):
        raise ValueError('Expected the five 17CAF0 literals in retail order and zero alignment padding')
    text, symbols, refs = parse_object(obj)
    expected = {}
    for index, (entry, size, high, low) in enumerate(TARGETS):
        symbol = symbols[f'func_{entry:08X}']
        start = symbol['value']
        if (symbol['size'] != size or text[start+high+2:start+high+4] != bytes(2)
                or text[start+low+2:start+low+4] != struct.pack('>H', 4 * index)):
            raise ValueError('Trail literal addend or function extent changed')
        expected[start + high] = [('R_MIPS_HI16', '.rodata')]
        expected[start + low] = [('R_MIPS_LO16', '.rodata')]
    if {k: v for k, v in refs.items() if any(n == '.rodata' for _, n in v)} != expected:
        raise ValueError('Unexpected trail literal references')
    return text, symbols, refs


def guest(module, words, symbols, angular):
    count = 0
    for index in range(256):
        options = {} if angular else {'gate': int(index % 17 != 0)}
        case = module.Case(seed=index % 8, mutation=(index // 8) % 8,
                           phase=(index % 2) * 8, channel=index, **options)
        initial = module.fixture(case, symbols)
        module.put(initial, POOL + 12 + 4 * angular, 0x3FD9999A)
        memory, calls, payloads, integers, reals, submits = module.reference(initial, case, symbols)
        model = module.Machine(words, initial, case, module.ENTRY, symbols).run()
        assert module.public(model.memory, case) == module.public(memory, case)
        assert (model.rng_i, model.rng_f, model.submits) == (integers, reals, submits)
        if angular:
            assert module.normalize_calls(model) == module.normalize_expected(calls, symbols)
            assert module.normalize_payloads(model.payloads) == module.normalize_payloads(payloads)
        else:
            assert module.normalize_calls(model) == module.normalize_expected_calls(calls, symbols)
            assert module.normalize_payloads(model) == [
                (config, scratch, tuple(0x53524348 if i == 1 else value
                                        for i, value in enumerate(arguments)))
                for config, scratch, arguments in payloads]
        count += submits
    print(hex(module.ENTRY), '256 guest cases passed, requests checked', count)


def verify(tmp):
    from tools.experiments.game_path_heading_turn_roles import bound_blob
    from tools.experiments.game_remaining_donor_candidates import compile_owner
    from tools.tests import game_angular_trail_factory_oracle as angular
    from tools.tests import game_localized_trail_factory_oracle as localized

    source = (GAME / 'src/game/generated_17CAF0.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, 'trails')
    text, symbols, refs = check_pool(obj)
    rom = (GAME / 'conker.us.bin').read_bytes()
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    for (entry, size, _, _), module in zip(TARGETS[3:], (localized, angular)):
        name = f'func_{entry:08X}'
        assert name not in guards and entry == module.ENTRY
        start = symbols[name]['value']
        reloc = {k-start: v for k, v in refs.items() if start <= k < start+size}
        addresses = {'.rodata': POOL, 'D_800A5FFC': POOL+12, 'D_800A6000': POOL+16}
        for values in reloc.values():
            for _, target in values:
                if target.startswith('func_'):
                    addresses[target] = int(target[5:], 16)
        words = bound_blob(text[start:start+size], reloc, addresses)
        pos = entry - 0x15000000 + 0x2D4B0
        assert tuple(words) == struct.unpack_from(f'>{size//4}I', rom, pos)
        guest(module, words, addresses, module is angular)


if __name__ == '__main__':
    if len(sys.argv) == 2:
        check_pool(Path(sys.argv[1]))
    elif len(sys.argv) == 1 and __debug__:
        with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
            verify(Path(directory))
    else:
        raise SystemExit('Usage: verify-trail-factories.py [compact-object]')
