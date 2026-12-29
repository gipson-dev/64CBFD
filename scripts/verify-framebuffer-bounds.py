"""Check projectFramebufferBounds against the US callback, literal and SDK32 model."""
import csv
from pathlib import Path
import struct
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner
from tools.tests import game_framebuffer_bounds_150ce200_match_caller as caller
from tools.tests import game_framebuffer_bounds_150ce200_match_guest as guest
from tools.tests import game_framebuffer_bounds_150ce200_match_native_base as native
from tools.tests.game_framebuffer_bounds_150ce200_match_native_fixture import varied_records
from tools.check_framebuffer_bounds_150ce200_pool import verify, LITERAL

C = ROOT / 'conker'
SOURCE = C / 'src/game/generated_FB600.c'
LEDGER = C / 'retail_word_patches.us.csv'


def check(tmp):
    with LEDGER.open() as stream:
        assert all(row['function'] != guest.FN for row in csv.DictReader(stream))
    raw, _ = compile_owner(ROOT, tmp, SOURCE.read_text(), guest.FN)
    assert verify(raw)['verified']
    data = raw.read_bytes()
    assert data.count(LITERAL) == 1
    for offset in (0, 15):
        changed = bytearray(data)
        changed[data.index(LITERAL) + offset] ^= 1
        bad = tmp / 'changed.o'
        bad.write_bytes(changed)
        try:
            verify(bad)
        except ValueError as error:
            assert 'literal bits' in str(error)
        else:
            raise AssertionError('Changed pool accepted')

    # Move the high relocation back to its old instruction, preserving text.
    from tools.check_rate_driven_emitter_150e9e34_pool import _sections
    sections, _ = _sections(data)
    reloc, = [s for _, name, s in sections if name == '.rel.text']
    changed = bytearray(data)
    sites = range(reloc[4], reloc[4] + reloc[5], reloc[9])
    high, = [i for i in sites if struct.unpack_from('>I', data, i)[0] == 348]
    struct.pack_into('>I', changed, high, 372)
    bad.write_bytes(changed)
    try:
        verify(bad)
    except ValueError as error:
        assert 'relocations' in str(error)
    else:
        raise AssertionError('Moved literal relocation accepted')

    rom = (C / 'conker.us.bin').read_bytes()
    elf = (C / 'build/conker.us.elf').read_bytes()
    symbols = {name: row[1] for _, name, row, _ in guest.symbol_rows(elf) if name}
    assert symbols['D_800A0800'] == guest.LIMIT
    for addr, offset, expected in (
        (guest.LIMIT, 0x22FB90 + guest.LIMIT - 0x8008B0D0, LITERAL[:4]),
        (0x8008B0D0, 0x22FB90, struct.pack('>II', 0x151600D8, guest.ENTRY)),
        (guest.ENTRY, 0xFB6B0, rom[0xFB6B0:0xFB900]),
    ):
        start = guest.elf_slot_offset(elf, addr, len(expected))
        assert elf[start:start+len(expected)] == expected == rom[offset:offset+len(expected)]
    symbols['.rodata'] = guest.LIMIT
    words = tuple(guest.bound_blob(*guest.payload(raw, guest.FN), symbols))
    assert words == struct.unpack_from('>148I', rom, 0xFB6B0)
    seen = set()
    cases = list(guest.corpus())
    for case in cases:
        initial = guest.fixture(case)
        machine = guest.Machine(words, case, initial)
        expected, calls, answer = guest.reference(case, initial, machine.before[31])
        machine.run()
        assert machine.memory == expected and machine.calls == calls
        assert machine.r[2] == answer and machine.f[20:] == machine.saved_f
        seen.update(machine.visits)
    count = len(seen.intersection(range(guest.ENTRY, guest.ENTRY + 592, 4)))
    assert count >= 144
    print(len(cases), 'guest cases,', count, 'words reached', flush=True)

    caller.O = tmp
    offset = caller.CALLER - 0x15000000 + 0x2D4B0
    parent = rom[offset:offset+164]
    start = guest.elf_slot_offset(elf, caller.CALLER, len(parent))
    assert elf[start:start+164] == parent
    (tmp / 'func_1515FFEC-original-v21.bin').write_bytes(parent)
    visits = set()
    parents = list(caller.caller_corpus())
    for case in parents:
        initial = caller.caller_fixture(case)
        expected, calls = caller.caller_reference(case, initial)
        machine = caller.CallerMachine(words, case, initial).run()
        assert caller.public(machine.memory) == expected and machine.calls == calls
        assert machine.f[20:] == machine.saved_f
        visits.update(machine.visits)
    assert set(range(caller.CALLER, caller.CALLER+164, 4)) <= visits
    print(len(parents), 'dispatcher cases', flush=True)

    native.O, native.SELECTED = tmp, SOURCE
    head, body, support, total = native.prepare()
    support = varied_records(support)
    for opt in ('-O0', '-O2', '-O3'):
        assert native.build_run(head, body, support, 'bounds' + opt, opt)['exit'] == 0
    for index, (old, new) in enumerate((
        ('!= payload->identity', '== payload->identity'),
        ('payload->enabled |= 1', 'payload->enabled &= ~1'),
        ('payload->lastY = 215', 'payload->lastY = 214'),
    )):
        assert body.count(old) == 1
        result = native.build_run(head, body.replace(old, new), support, f'bad{index}', '-O2')
        assert result['exit'] > 0
    print(total, 'native cases per profile, three mutations rejected')


if __name__ == '__main__':
    with tempfile.TemporaryDirectory(dir=C / 'build') as folder:
        check(Path(folder))
