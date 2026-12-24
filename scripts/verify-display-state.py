"""Verify the display state update, switch targets and transition fixtures."""
import csv
import subprocess
from pathlib import Path
import struct
import sys
import tempfile


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_remaining_donor_candidates import compile_owner, sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

GAME = ROOT / 'conker'
NAME = 'func_15179008'
ENTRY = 0x15179008
TABLE = 0x800A71F0


def verify(tmp, sources, guards):
    rom = (GAME / 'conker.us.bin').read_bytes()
    path = GAME / 'build/conker.us.elf'
    elf = path.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(elf) if name}
    with guards.open() as stream:
        rows = list(csv.reader(stream))
        assert NAME not in {row[1] for row in rows}
    source = (sources / 'generated_1A6360.c').read_text()
    obj, _ = compile_owner(ROOT, tmp, source, NAME)
    assert symbols[NAME] == ENTRY and symbols['jtbl_800A71F0_game'] == TABLE
    raw = tuple(bound_blob(*payload(obj, NAME), {**symbols, '.rodata': TABLE}))
    off = elf_slot_offset(elf, ENTRY, 1216)
    assert struct.pack('>304I', *raw) == elf[off:off+1216] == rom[0x1A64B8:0x1A6978]
    assert raw[62] == 0x12230006
    _, functions, _ = parse_object(obj)
    start = functions[NAME]['value']
    pool = sections(obj)['.rodata'][1]
    offsets = [x for x, _ in struct.iter_unpack('>II', sections(obj)['.rel.rodata'][1])]
    assert sorted(offsets)[:5] == list(range(0, 20, 4))
    table = b''.join(struct.pack('>I', x - start + ENTRY)
                     for x in struct.unpack_from('>5I', pool))
    off = elf_slot_offset(elf, TABLE, 20)
    assert table == elf[off:off+20] == rom[0x24BCB0:0x24BCC4]
    from tools.tests.test_game_display_state_match import DisplayStateTests
    DisplayStateTests('test_display_states').test_display_states()
    fixture = GAME / 'build/game-display-15179008-n783-private/native.c'
    harness = fixture.read_text()

    def body(text):
        i = text.index('void func_15179008(s32 player) {')
        return text[i:text.index('\n}', i) + 2]

    candidate = body(source)
    control = candidate.replace('startMode = 4;', 'startMode = 3;')
    assert control != candidate
    for level in ('-O0', '-O2', '-O3'):
        for code, expected in ((candidate, 0), (control, 1)):
            path = tmp / 'display.c'
            path.write_text(harness.replace(body(harness), code))
            exe = tmp / 'display'
            subprocess.run(['gcc', '-m32', level, '-nostdlib', '-static', '-fno-pie',
                            '-fno-stack-protector', '-ffreestanding', path, '-o', exe], check=True)
            status = subprocess.run([exe]).returncode
            assert status == expected, (level, expected, status)
    print('304 words, 5 targets, 420 guest fixtures per order, native O0/O2/O3 and controls passed')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    with tempfile.TemporaryDirectory(dir=GAME / 'build') as directory:
        verify(Path(directory), GAME / 'src/game', GAME / 'retail_word_patches.us.csv')
