"""Verify all three embedded integer oscillators from fresh IDO output."""
import csv
import itertools
from pathlib import Path
import struct
import sys
import tempfile
from types import SimpleNamespace

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments.game_remaining_donor_candidates import body, compile_owner
from tools.pad_generated_object import parse_object
from tools.tests import game_embedded_integer_oscillator_native as native
from tools.tests import game_embedded_integer_oscillator_oracle as oracle

GAME = ROOT / 'conker'
SYMBOLS = dict(clock=0x800BE9E4, integer=oracle.INTEGER, floating=oracle.FLOAT)
TARGETS = [('F3270', 0x150C5E0C, 0x22E750), ('F3BA0', 0x150C673C, 0x22E754),
           ('1D6E80', 0x151AB090, 0x22E74C)]


def providers(rom):
    image = (GAME / 'build/conker.us.elf').read_bytes()
    code = {}
    for entry, offset, count in [(oracle.INTEGER, 0xDAED0, 18), (oracle.FLOAT, 0xDAF18, 25)]:
        start = oracle.elf_slot_offset(image, entry, count * 4)
        assert image[start:start+count*4] == rom[offset:offset+count*4]
        code.update(zip(range(entry, entry + count*4, 4),
                        struct.unpack_from(f'>{count}I', rom, offset)))
    start = oracle.elf_slot_offset(image, oracle.FACTOR, 4)
    offset = oracle.FACTOR - 0x80082B20 + 0x2275E0
    assert image[start:start+4] == rom[offset:offset+4] == bytes.fromhex('37800080')
    return code


def guest(entry, words, code):
    seen = set()

    def check(case, connected=None):
        initial = oracle.fixture(case, SYMBOLS)
        expected = oracle.reference(initial, case, SYMBOLS, connected is not None)
        model = oracle.Oracle(words, initial, case, SYMBOLS, entry, connected=connected).run()
        assert (oracle.public(model.memory, case), model.calls, oracle.u32(model.r[2])) == expected
        seen.update(model.visits)

    count = excluded = 0
    for case in oracle.cases():
        try:
            check(case)
        except oracle.DomainBoundary:
            excluded += 1
        else:
            count += 1
    assert set(range(entry, entry+240, 4)) - seen == {entry+0x80}
    for rng, phase in itertools.product((0, 0x80000000, 0xFFFFFFFF), (0, 8)):
        case = oracle.Case(rng=rng, phase=phase)
        initial = oracle.fixture(case, SYMBOLS)
        oracle.put(initial, oracle.OWNER + 0xC8, -1, 2)
        model = oracle.Oracle(words, initial, case, SYMBOLS, entry)
        try:
            model.run()
        except oracle.ZeroDivisor:
            assert model.current_pc == entry + 0x6C and model.calls == [(oracle.INTEGER, ())]
        else:
            raise AssertionError('Expected zero divisor before division')
    seeds = (0, 1, 0xFFFFFFFFFFFFFFFF, 0x8000000000000000, 0x123456789ABCDEF0, 0xFEDCBA9876543210)
    for seed, remaining, ticks, flag, phase in itertools.product(
            seeds, (-1, 0, 32767), (0, 1, 0xFFFFFFFF), (0, 255), (0, 8)):
        check(oracle.Case(seed=seed, remaining=remaining, ticks=ticks,
                          notification=flag, phase=phase), code)
    assert set(code) <= seen
    print(hex(entry), count, 'guest cases,', excluded, 'excluded, 216 connected, 6 zero divisors',
          flush=True)


def verify(tmp):
    rom = (GAME / 'conker.us.bin').read_bytes()
    code = providers(rom)
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        guards = {row['function'] for row in csv.DictReader(stream)}
    bodies, layouts = set(), set()
    for unit, entry, slot in TARGETS:
        name = f'func_{entry:08X}'
        assert name not in guards and struct.unpack_from('>I', rom, slot)[0] == entry
        source = (GAME / 'src/game' / f'generated_{unit}.c').read_text()
        obj, _ = compile_owner(ROOT, tmp, source, unit)
        text, symbols, refs = parse_object(obj)
        start = symbols[name]['value']
        assert symbols[name]['size'] == 240
        reloc = {k-start: v for k, v in refs.items() if start <= k < start+240}
        assert reloc == {28: [('R_MIPS_HI16', 'D_800BE9E4')],
                         40: [('R_MIPS_LO16', 'D_800BE9E4')],
                         76: [('R_MIPS_26', 'func_150ADA20')],
                         136: [('R_MIPS_26', 'func_150ADA68')]}
        words = bound_blob(text[start:start+240], reloc)
        assert tuple(words) == struct.unpack_from('>60I', rom, entry - 0x15000000 + 0x2D4B0)
        guest(entry, words, code)
        bodies.add(body(source, name).replace(name, 'func_150C5E0C'))
        end = source.index('} EmbeddedIntegerOscillator;') + len('} EmbeddedIntegerOscillator;')
        layouts.add(source[source.rindex('typedef struct {', 0, end):end])

    # The native harness duplicates the canonical body. Prove all three inputs
    # are identical apart from the function name before testing it once.
    function, = bodies
    layout, = layouts
    headers = '#include <ultra64.h>\n' + layout + '\n'
    fixtures = SimpleNamespace(cases=oracle.cases, fixture=oracle.fixture, reference=oracle.reference,
                               OWNER=oracle.OWNER, read=oracle.read,
                               programs=lambda *_: (None, SYMBOLS, None))
    report = native.qualify(ROOT, tmp, function, headers, fixtures)
    print(report['cases_each_target_profile'], 'native cases per profile,',
          report['effective_controls_each'], 'controls rejected per profile')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory))
